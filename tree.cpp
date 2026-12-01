#include <Arduino.h>
#include "tree.h"
#include "config.h"
#include "bus.h"
#include "LED.h"
#include <FastLED.h>
#include <string.h>

typedef struct
{
    Bus busses[num_busses];
    u16 lit_led_count;
    u64 lit_led_capacity;
    LED* lit_leds;
    CHSV background_color;
    u8 brightness;
} Tree;

static Tree tree = (Tree){0};
static b8 initialized;

void create_tree()
{
    if (initialized)
    {
        printf("Tree already initialized. Call 'destroy_tree()' first.");
        return;
    }
    tree.brightness = brightness_scalar;
    FastLED.setBrightness(brightness_scalar);
    // ignore this for now because we don't know the numbers (talk to coach ASAP)
    // FastLED.setMaxPowerInVoltsAndMilliamps(LED_max_volts, LED_max_amps);

    // default to no background color
    tree.background_color = CHSV(0, 0, 0);

    // Set up dynamic array for changes
    tree.lit_led_count = 0;
    tree.lit_led_capacity = 128;
    tree.lit_leds = (LED*)(malloc(sizeof(*tree.lit_leds) * tree.lit_led_capacity));
    if (!tree.lit_leds)
    {
        printf("Failed to allocate tree lit_leds array.");
        initialized = false;
        return;
    }
    memset(tree.lit_leds, 0, sizeof(*tree.lit_leds) * tree.lit_led_capacity);

    // This will work in the future, we NEED to have it in line. 16, 17, 18. Needs to go either left -> right, or right -> left. We cannot skip numbers, or the code will be ugly.
/*
    for (u8 i = 0; i < num_busses; i++)
    {
        tree.busses[i] = create_bus(i + starting_pin);
    }
*/

    // for now, since it is ugly, manually do it on the pins we do have.
    tree.busses[0] = create_bus(16);
    tree.busses[1] = create_bus(18);

    tree_clear();
    FastLED.show();
    initialized = true;
}

void destroy_tree()
{
    if (!initialized)
    {
        printf("Cannot destroy uninitialized tree. Call 'create_tree()' first.");
        return;
    }
    for (u8 i = 0; i < num_busses; i++)
    {
        destroy_bus(&tree.busses[i]);
    }
    free(tree.lit_leds);
    tree = (Tree){0};
    initialized = false;
}

void tree_set_brightness(u8 brightness)
{
    if (!initialized)
    {
        printf("Cannot configure brightness of uninitialized tree. Call 'create_tree()' first.");
        return;
    }
    FastLED.setBrightness(brightness);
    tree.brightness = brightness;
}

u8 tree_get_brightness()
{
    if (!initialized)
    {
        printf("Cannot retrieve brightness of uninitialized tree. Call 'create_tree()' first.");
        return 0;
    }
    return tree.brightness;
}

void set_background_color(CHSV color)
{
    if (!initialized)
    {
        printf("Cannot set background color of uninitialized tree. Call 'create_tree()' first.");
        return;
    }
    tree.background_color = color;
}

CHSV get_background_color(){
    if(!initialized)
    {
        printf("Cannot get background color of uninitialized tree. Call 'create_tree()' first.");
        return CHSV(0, 0,0);
    }
    return tree.background_color;
}

void light_led(u8 x, u8 y, CHSV color)
{
    if (!initialized)
    {
        printf("Cannot light LEDs on an uninitialized tree. Call 'create_tree()' first.");
        return;
    }
    if (x >= tree_width || y >= tree_height)
    {
        printf("Invalid tree coordinates (%d, %d).\n", x, y);
        return;
    }

    u8 bus_relative_x = x % bus_width;
    b8 success = light_bus_led(&tree.busses[x / bus_width], bus_relative_x, y, color);
    if (!success)
    {
        printf("Unsuccessful light_led call. View console.");
        return;
    }

    for (u64 i = 0; i < tree.lit_led_count; i++)
    {
        LED* led = &tree.lit_leds[i];
        // found existing LED
        if (led->x == x && led->y == y)
        {
            // we are "clearing" it, so instead just shrink the array
            if (color == tree.background_color)
            {
                memmove(led, led + 1, (tree.lit_led_count - i - 1) * sizeof(*led));
                tree.lit_led_count--;
            }
            // we are changing its color
            else
            {
                led->color = color;
            }

            // we are done tracking; we don't need to add the LED anymore
            return;
        }
    }

    // Only add LEDs that differ from the background.
    if (color != tree.background_color)
    {
        // Grow array (if we have too many changes, just refuse to light more LEDs)
        if (tree.lit_led_capacity == tree.lit_led_count)
        {
            u64 new_capacity = tree.lit_led_capacity * 2;
            LED* new_lit_leds = (LED*)(realloc(tree.lit_leds, new_capacity * sizeof(*tree.lit_leds)));
            // unlikely scenario.
            if (!new_lit_leds)
            {
                printf("Failed to grow tree lit_leds array.");
                // clear the LED color, since its not being tracked.
                light_bus_led(&tree.busses[x / bus_width], bus_relative_x, y, tree.background_color);
                return;
            }
            tree.lit_leds = new_lit_leds;
            tree.lit_led_capacity = new_capacity;
        }

        tree.lit_leds[tree.lit_led_count++] = (LED){x, y, color};
    }
}

void light_row(u8 y, CHSV color)
{
    if (!initialized)
    {
        printf("Cannot light LEDs for a row on an uninitialized tree. Call 'create_tree()' first.");
        return;
    }
    if (y >= tree_height)
    {
        printf("Invalid y for light_row. y must be < %d", tree_height);
        return;
    }

    for (u8 x = 0; x < tree_width; x++)
    {
        light_led(x, y, color);
    }
}

void light_column(u8 x, CHSV color)
{

    if (!initialized)
    {
        printf("Cannot light LEDs for a column on an uninitialized tree. Call 'create_tree()' first.");
        return;
    }
    if (x >= tree_width)
    {
        printf("Invalid x for light_column. x must be < %d", tree_width);
        return;
    }

    for (u8 y = 0; y < tree_height; y++)
    {
        light_led(x, y, color);
    }
}

void draw_rectangle_s(Rect rect)
{
    if (!initialized)
    {
        printf("Cannot draw rectangle on an uninitialized tree. Call 'create_tree()' first.");
        return;
    }

    for (u16 dx = 0; dx < rect.width; dx++)
    {
        if (dx > rect.thickness)
        {
            continue;
        }
        for (u16 dy = 0; dy < rect.height; dy++)
        {
            if (dy > rect.thickness)
            {
                continue;
            }

            i32 y = (i32)(rect.y + dy);
            i32 x = (i32)(rect.x + dx);
            if (y >= 0 && y < tree_height)
            {
                x = (x % num_strips + num_strips) % num_strips;
                light_led(rect.x + dx, rect.y + dy, rect.color);
            }
        }
    }
}

void draw_circle_s(Circle circle)
{
    if (!initialized)
    {
        printf("Cannot draw circle on an uninitialized tree. Call 'create_tree()' first.");
        return;
    }

    /*
     *  x^2 + y^2 = r^2 is the equation of a circle
     *  theta = inverse tan (y/x)
     *  just follow these constraints
    */

    u32 radius_squared = circle.radius * circle.radius;
    u32 inner_radius = circle.radius - circle.thickness;
    u32 inner_radius_squared = inner_radius * inner_radius;
    for (i16 dx = -((i16)(circle.radius)); dx <= ((i16)(circle.radius)); dx++)
    {
        for (i16 dy = -((i16)(circle.radius)); dy <= ((i16)(circle.radius)); dy++)
        {
            i32 length = dx * dx + dy * dy;
            if (length > radius_squared || length < inner_radius_squared)
            {
                continue;
            }
            i32 y = circle.y + dy;
            if (y < 0 || y >= tree_height)
            {
                continue;
            }
            f64 angle = fl::atan2(dy, dx);
            if (angle < 0)
            {
                angle += 2.0 * PI;
            }

            if (circle.starting_angle <= circle.ending_angle)
            {
                if (angle < circle.starting_angle || angle > circle.ending_angle)
                {
                    continue;
                }
            }
            else
            {
                if (angle < circle.starting_angle && angle > circle.ending_angle)
                {
                    continue;
                }
            }

            i32 x = circle.x + dx;
            x = (x % num_strips + num_strips) % num_strips;
            light_led(x, y, circle.color);
        }
    }
}

// Uses Bresenham's line algorithm
void draw_line_s(Line line)
{
    if (!initialized)
    {
        printf("Cannot draw line on an uninitialized tree. Call 'create_tree()' first.");
        return;
    }
    i32 horizontal_distance = abs(line.x2 - line.x1);
    i32 vertical_distance = abs(line.y2 - line.y1);

    i32 horizontal_direction = (line.x1 < line.x2) ? 1 : -1;
    i32 vertical_direction = (line.y1 < line.y2) ? 1 : -1;
    i32 error = horizontal_distance - vertical_distance;

    i32 x = line.x1;
    i32 y = line.y1;
    while (true)
    {
        if (y >= 0 && y < tree_height)
        {
            i32 renderx = (x % num_strips + num_strips) % num_strips;
            light_led(renderx, y, line.color);
        }

        if (x == line.x2 && y == line.y2)
        {
            break;
        }

        i32 doubled = error * 2;
        if (doubled > -vertical_distance)
        {
            error -= vertical_distance;
            x += horizontal_direction;
        }

        if (doubled < horizontal_distance)
        {
            error += horizontal_distance;
            y += vertical_direction;
        }
    }
}

void light_tree(CHSV color)
{
    if(!initialized)
    {
        printf("Cannot give busses to an uninitialized tree. Call 'create_tree()' first.");
        return (Bus*){0};
        return;
    }

    for (u8 i = 0; i < num_busses; i++)
    {
        light_bus(&tree.busses[i], color);
    }
}

void tree_clear()
{
    if (!initialized)
    {
        printf("Cannot clear uninitialized tree. Call 'create_tree()' first.");
        return;
    }

    for(u8 i = 0; i < tree.lit_led_count; i++)
    {
        u16 bus_relative_x = tree.lit_leds[i].x % bus_width;
        u16 y = tree.lit_leds[i].y;
        u8 index = tree.lit_leds[i].x / bus_width;
        if (index > 1)
        {
            continue;
        }
        light_bus_led(&tree.busses[index], bus_relative_x, y, tree.background_color);
    }

    tree.lit_led_count = 0;
}

void tree_show()
{
    if (!initialized)
    {
        printf("Cannot show uninitialized tree. Call 'create_tree()' first.");
        return;
    }
    if (tree.lit_led_count == 0)
    {
        return;
    }

    FastLED.show();
}

Bus* get_bus(u8 bus_num)
{
    if (!initialized)
    {
        printf("Cannot give busses to an uninitialized tree. Call 'create_tree()' first.");
        return NULL;
    }
    if (bus_num >= num_busses)
    {
        printf("Cannot get invalid bus %d; must be < %d", bus_num, num_busses);
        return NULL;
    }
    return &tree.busses[bus_num];
}

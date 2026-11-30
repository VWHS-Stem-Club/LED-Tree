#include <FastLED.h>
#include "bus.h"
#include "tree.h"
#include "config.h"

static u8 x = 0;
static u8 y = 0;
static u8 t = 0;
static CHSV color = CHSV(0, 255, 255);

void stripes()  
{
    for (u8 y = 0; y < LEDs_per_strip / 2; y++)
    {
        if (x == 0)
        {
          light_led(strips_per_bus * 2 - 1, y, CHSV(0, 0, 0));
        }
        else
        {
          light_led(x - 1, y, CHSV(0, 0, 0));
        }

        light_led(x, y, color);
    }
    tree_show();
    delay(30);
    x++;
    x %= (strips_per_bus * 2);
}

void spiral()
{
    const u8 snake_length = 25;
    const u8 tree_width = strips_per_bus * 2 * 4;
    const u8 tree_height = LEDs_per_strip / 2;

    static bool initialized = false;

    // Clear the previous tail.
    if (initialized)
    {
        u8 clearx = (x + snake_length - 2) % tree_width;
        u8 cleary = (y + snake_length - 2) % tree_height;

        light_led(clearx, cleary, CHSV(0, 0, 0));
    }

    // Draw the snake.
    for (u8 i = 0; i < snake_length; i++)
    {
        u8 renderx = (x + i) % tree_width;
        u8 rendery = (y + i) % tree_height;

        light_led(renderx, rendery, color);
    }

    initialized = true;

    // Advance the snake.
    x = (x + 1) % tree_width;
    y = (y + 1) % tree_height;

    tree_show();
    delay(30);
}

void setup() {
    create_tree();
    t = 0;
}

void loop() {
    t += 1;
    color = CHSV((u8)(lerp(0.0f, 255.0f, t)), 255, 255);
    // stripes();
    spiral();
    // light_tree(color);
    tree_show();
}

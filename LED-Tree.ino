#include <Arduino.h>
#include <FastLED.h>
#include "bus.h"
#include "tree.h"
#include "config.h"
#include "fill_by_row.h"

static u8 x = 0;
static u8 y = 0;
static u8 t = 0;
static CHSV color = CHSV(0, 255, 255);
static Fill_By_Row fill = create_fill_by_row(0, 0, 1, color);
void stripes()  
{
    tree_clear();
    light_column(x, color);
    tree_show();
    x = (x + 1) % tree_width;
}

void spiral()
{
    const u8 snake_length = 25;

    // Draw the snake.
    for (u8 i = 0; i < snake_length; i++)
    {
        u8 renderx = (x + i) % tree_width;
        u8 rendery = (y + i) % tree_height;

        light_led(renderx, rendery, color);
    }

    // Advance the snake.
    x = (x + 1) % tree_width;
    y = (y + 1) % tree_height;
}

void spiral_build(u8 del, CHSV color){
    for (u8 y = 0; y < tree_height; y+=2)
    {
        for (u8 x = 0; x < tree_width; x++)
        {
            light_led(x, y, color);
            light_led(x,y+1,color);
            tree_show();
            delayMicroseconds(del);
        }
    }

}

void setup() {
    create_tree();
    set_background_color(CHSV(0, 255, 255));
    light_tree(CHSV(0, 0, 0));
    t = 0;
}

void loop() {
    t += 1;
    color = CHSV((u8)(lerp(0.0f, 255.0f, t)), 255, 255);
    CHSV col = CHSV(0, 255, 255);
    fill.color=color;
    // draw_rectangle(tree_width / 2, tree_height / 2, 5, 5, 0, CHSV(0, 0, 255));
    //tree_clear();
    // stripes();
    //draw_circle(tree_width / 2, tree_height - y, 4, 0, 2 * PI, 0, color);
    fill_up(&fill);
    //spiral();

    tree_show();
    // light_tree(color);
    //delay(5);
}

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
    tree_clear();
    light_column(x, color);
    tree_show();
    x = (x + 1) % tree_width;
}

void spiral()
{
    const u8 snake_length = 25;
    tree_clear();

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
    //
    // spiral();
    // light_tree(color);
    tree_show();
}

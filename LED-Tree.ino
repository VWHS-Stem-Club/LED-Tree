#include <Arduino.h>
#include <FastLED.h>
#include "bus.h"
#include "tree.h"
#include "config.h"
#include "spiral.h"

static u8 x = 0;
static u8 y = 0;
static u8 t = 0;
static CHSV color = CHSV(0, 255, 255);
static Spiral s1 = (Spiral){0};
static Spiral s2 = (Spiral){0};

void stripes()  
{
    tree_clear();
    light_column(x, color);
    tree_show();
    x = (x + 1) % tree_width;
}

void setup() {
    create_tree();
    set_background_color(CHSV(90, 230, 120));
    tree_light(CHSV(0, 0, 0));
    s1 = create_spiral(0, 0, 25, 1, color);
    s2 = create_spiral(0, 5, 25, -1, color);
    t = 0;
}

void loop() {
    t += 1;
    color = CHSV((u8)(lerp(0.0f, 255.0f, t)), 255, 255);
    s1.color = color;
    s2.color = color;
    tree_clear();
    spiral_up(&s1);
    spiral_up(&s2);

    // draw_rectangle(tree_width / 2, tree_height / 2, 5, 5, 0, CHSV(0, 0, 255));
    // stripes();
    // draw_circle(tree_width / 2, tree_height - y, 4, 0, 2 * PI, 0, color);
    tree_show();
    // tree_light(color);
    delay(50);
}

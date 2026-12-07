#include <Arduino.h>
#include <FastLED.h>
#include "bus.h"
#include "tree.h"
#include "config.h"
#include "spiral.h"
#include "horizontal_stripes.h"

static u8 x = 0;
static u8 y = 0;
static u8 t = 0;
static CHSV color = CHSV(0, 255, 255);
static Spiral s1 = (Spiral){0};
static Spiral s2 = (Spiral){0};
static CHSV colors[] = {CHSV(0, 0, 150), CHSV(85, 255, 150), CHSV(0, 0, 150)};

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
    // stripes();
    //spiral();
    //draw_circle(tree_width / 2, tree_height - y, 4, 0, 2 * PI, 0, color);
    spiral_build(CHSV(90,255,255));
    spiral_build(CHSV(180,255,255));
    spiral_build(CHSV(255,255,255));
    spiral();
    tree_show();
    delay(1);
}

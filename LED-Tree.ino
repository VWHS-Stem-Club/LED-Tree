#include <Arduino.h>
#include <FastLED.h>
#include "bus.h"
#include "tree.h"
#include "config.h"
#include "spiral.h"
#include "horizontal_stripes.h"
#include "snowfall.h"
#include "vertical_stripes.h"
#include "snowman.h"
#include "candy_cane.h"

static u8 x = 0;
static u8 y = 0;
static u8 t = 0;
static CHSV color = CHSV(0, 255, 180);
static Spiral s1 = (Spiral){0};
static Spiral s2 = (Spiral){0};
static CHSV colors[] = {CHSV(0, 0, 150), CHSV(85, 255, 150), CHSV(0, 0, 150)};
static CHSV winter_colors[] = {CHSV(160, 255, 255),CHSV(128, 160, 255), CHSV(0, 0, 255), CHSV(192, 180, 255)  
};
static Snowfall snowfall = (Snowfall){0};
static Candy_Cane cane = (Candy_Cane){0};

void setup() {
    create_tree();
    set_background_color(CHSV(90, 230, 120));
    tree_light(CHSV(150, 255, 150));
    s1 = create_spiral(0, 0, 25, 1, color);
    s2 = create_spiral(0, 5, 25, -1, color);
    c = create_candy_cane();
    t = 0;
    snowfall = snowfall_create(30, 1, CHSV(0, 0, 255));
    cane = create_candy_cane(30);
}

void loop() {
    t += 1;
    color = CHSV((u8)(lerp(0.0f, 255.0f, t)), 255, 255);
    s1.color = color;
    s2.color = color;
    tree_clear();

    // spiral_build(CHSV(90,255,255));
    // spiral_build(CHSV(180,255,255));
    // spiral_build(CHSV(255,255,255));
    candy_cane(&c);
    // spiral_down(&s1);
    // spiral_up(&s2);
    snowfall_update(&snowfall);
    //vertical_stripes_right(3, winter_colors, 4);
    draw_snowman();
    // snowfall_update(&snowfall);
    candy_cane(&cane);

    tree_show();
    delayMicroseconds(1);
}

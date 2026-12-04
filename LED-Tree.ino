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

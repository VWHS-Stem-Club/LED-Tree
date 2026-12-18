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
#include "fill_by_row.h"

static u64 fn_ticks = 0;
static u8 tim = 0;
static CHSV color_lerped = CHSV(0, 255, 255);
static Spiral s1 = (Spiral){0};
static Spiral s2 = (Spiral){0};
static CHSV winter_colors[] = {CHSV(160, 255, 255),CHSV(128, 160, 255), CHSV(0, 0, 255), CHSV(192, 180, 255)  };
static CHSV colors[] = {CHSV(0, 0, 150), CHSV(120, 255, 150), CHSV(0, 0, 150)};
static Snowfall snowfall = (Snowfall){0};
static Candy_Cane cane = (Candy_Cane){0};
static Fill_By_Row row_filler = (Fill_By_Row){0};

void setup()
{
    create_tree();
    set_background_color(t_background_color);
    tree_light(t_background_color);

    s1 = create_spiral(0, 0, 25, 1, color_lerped);
    s2 = create_spiral(0, 5, 25, -1, color_lerped);

    // White
    snowfall = snowfall_create(30, 1, CHSV(0, 0, 255));
    cane = create_candy_cane(50);
    row_filler = create_fill_by_row(0, 0, 1, CHSV(0, 255, 255));
}

void loop()
{
    tim += 1;
    color_lerped = CHSV((u8)(lerp(0.0f, 255.0f, tim)), 255, 255);

    if (fn_ticks < 150)
    {
        tree_clear();
        tree_light(color_lerped);
        fn_ticks++;
        tree_show();
    }
    else if (fn_ticks < 1000)
    {
        tree_clear();
        // s1.color = color_lerped;
        // s2.color = color_lerped;
        spiral_down(&s1);
        spiral_up(&s2);
        fn_ticks++;
        tree_show();
        delayMicroseconds(450);
    }
    else if (fn_ticks < 1250)
    {
        tree_clear();
        tree_light(CHSV(128, 160, 140));
        snowfall_update(&snowfall, tim);
        fn_ticks++;
        tree_show();
        delayMicroseconds(1);
    }
    else if (fn_ticks < 1750)
    {
        tree_clear();
        snowfall_update(&snowfall, tim);
        draw_snowman();
        fn_ticks++;
        tree_show();
        delayMicroseconds(20);
    }
    else if (fn_ticks < 2250)
    {
        tree_clear();
        horizontal_stripes_bounce(3, colors, 3);
        fn_ticks++;
        tree_show();
        delayMicroseconds(3);
    }
    else if (fn_ticks < 3000)
    {
        tree_clear();
        candy_cane(&cane);
        fn_ticks++;
        tree_show();
        delayMicroseconds(25);
    }
    else if (fn_ticks < 3100)
    {
        tree_clear();
        vertical_stripes_bounce(3, winter_colors, 3);
        fn_ticks++;
        tree_show();
        delayMicroseconds(2);
    }
    else if (fn_ticks < 4500)
    {
        if (fn_ticks == 3100) {
            row_filler->x = 0;
            row_filler->y = 0;
            tree_clear();
            tree_show();
        }
        fill_up(&row_filler);
        fn_ticks++;
        tree_show();
        delayMicroseconds(1);
    }
    fn_ticks %= 4500;

    /*
      else if (fn_ticks < 105 * 1000 * 1000)
      {
          if (fn_ticks == 105 * 1000 * 1000)
          {
              snowfall_destroy(&snowfall);
              snowfall = snowfall_create(30, 1, CHSV(0, 0, 255));
          }
      }
    */
}

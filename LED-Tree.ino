#include <Arduino.h>
#include <FastLED.h>
#include "bus.h"
#include "tree.h"
#include "config.h"
#include "spiral.h"
#include "horizontal_stripes.h"
#include "snowfall.h"
<<<<<<< HEAD
#include "vertical_stripes.h"
=======
>>>>>>> 47f2c1a (Pattern-Cylcer: working cycle)
#include "snowman.h"

static u64 fn_ticks = 0;
static u8 tim = 0;
static CHSV color_lerped = CHSV(0, 255, 255);
static Spiral s1 = (Spiral){0};
static Spiral s2 = (Spiral){0};
static CHSV colors[] = {CHSV(0, 0, 150), CHSV(85, 255, 150), CHSV(0, 0, 150)};
static CHSV winter_colors[] = {CHSV(160, 255, 255),CHSV(128, 160, 255), CHSV(0, 0, 255), CHSV(192, 180, 255)  
};
static Snowfall snowfall = (Snowfall){0};

void setup()
{
    create_tree();

    set_background_color(t_background_color);
    tree_light(t_background_color);

    s1 = create_spiral(0, 0, 25, 1, color_lerped);
    s2 = create_spiral(0, 5, 25, -1, color_lerped);

    // White
    snowfall = snowfall_create(30, 1, CHSV(0, 0, 255));
}

void loop()
{
    tim += 1;
    color_lerped = CHSV((u8)(lerp(0.0f, 255.0f, tim)), 255, 255);
    tree_clear();

    if (fn_ticks < 250)
    {
        tree_light(color_lerped);
        fn_ticks++;
        tree_show();
    }
    else if (fn_ticks < 750)
    {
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
        tree_light(CHSV(128, 160, 140));
        if (fn_ticks == 5000)
        {
            snowfall_destroy(&snowfall);
            snowfall = snowfall_create(120, 1, CHSV(0, 0, 255));
        }
        snowfall_update(&snowfall, time);
        fn_ticks++;
        tree_show();
        delayMicroseconds(1);
    }
    else if (fn_ticks < 2500)
    {
        if (fn_ticks == 2500)
        {
            snowfall_destroy(&snowfall);
            snowfall = snowfall_create(30, 1, CHSV(190, 160, 255));
        }
        snowfall_update(&snowfall, time);
        draw_snowman();
        fn_ticks += 15;
        tree_show();
        delayMicroseconds(15);
    }
    fn_ticks %= 2500;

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
>>>>>>> 47f2c1a (Pattern-Cylcer: working cycle)
}

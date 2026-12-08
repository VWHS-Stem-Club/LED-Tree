#include "config.h"
#include "tree.h"
#include "snowfall.h"
#include "FastLED.h"

Snow snow_create(u8 x, u8 y, u8 speed, CHSV color)
{
    return(Snow){
        .x = x,
        .y = y,
        .speed = speed,
        .color = color
    };
}

Snowfall snowfall_create(u8 numFlakes, u8 speed,CHSV color)
{
    Snowfall snowfall;
    snowfall.array_size = numFlakes;
    snowfall.snowflakes = (Snow*)malloc(numFlakes * sizeof(Snow));
    for (u8 i = 0; i < numFlakes; i++)
    {
        snowfall.snowflakes[i] = snow_create(random(0, tree_width), random(tree_height, tree_height+100), speed, color);
    }
    return snowfall;
}

void snowfall_destroy(Snowfall* snowfall)
{
    free(snowfall->snowflakes);
    snowfall->snowflakes = NULL;
    snowfall->array_size = 0;
}

void snowfall_update(Snowfall* snowfall, u64 ti)
{
    for (u8 i = 0; i < snowfall->array_size; i++)
    {
        Snow* snowflake = &snowfall->snowflakes[i];
        i16 test_y = (i16)snowflake->y - (i16)snowflake->speed;
        if (test_y < 0)
        {
            snowflake->x = random(0, tree_width);
            snowflake->y = random(tree_height, tree_height + 50);
        }
        else
        {
            snowflake->y -= snowflake->speed;
            f32 test_x = 2 * cos(ti * 0.5 + random(-1, 1)) + (i16)snowflake->x;
            if (test_x < 0)
            {
                test_x = 0;
            }
            if (test_x >= tree_width)
            {
                test_x = tree_width - 1;
            }
            light_led((u8)(test_x), snowflake->y, snowflake->color);
        }

    }
}


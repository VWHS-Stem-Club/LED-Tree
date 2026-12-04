#pragma once
#include "ints.h"
#include <FastLED.h>

typedef struct
{
    u8 x;
    u8 y;
    u8 length;
    i8 direction;
    CHSV color;
} Spiral;

Spiral create_spiral(u8 x, u8 y, u8 length, i8 direction, CHSV color);
void spiral_up(Spiral* s);
void spiral_down(Spiral* s);


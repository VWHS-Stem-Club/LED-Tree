#pragma once
#include "ints.h"
#include <FastLED.h>

typedef struct
{
    u8 x;
    u8 y;
    i8 direction;
    CHSV color;
} Fill_By_Row;

Fill_By_Row create_fill_by_row(u8 x, u8 y, i8 direction, CHSV color);
void fill_up(Fill_By_Row* fill);
void fill_down(Fill_By_Row* fill);

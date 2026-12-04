#pragma once
#include "ints.h"
#include <FastLED.h>

typedef struct
{
    Spiral spirals[12];
} Candy_Cane;

Candy_Cane create_candy_cane(u8 x, u8 y, u8 length, i8 direction);
void candy_cane(Candy_Cane* cane);
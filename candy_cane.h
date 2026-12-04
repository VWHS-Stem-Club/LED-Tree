#pragma once
#include "ints.h"
#include <FastLED.h>

typedef struct
{
    Spiral spirals[12];
} Candy_Cane;

Candy_Cane create_candy_cane();
void candy_cane(Candy_Cane* cane);

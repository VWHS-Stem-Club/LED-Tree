#pragma once
#include "ints.h"
#include <FastLED.h>
#include "spiral.h"

typedef struct
{
    Spiral spirals*;
    u8 candy_cane_thickness;
} Candy_Cane;

Candy_Cane create_candy_cane(u8 candy_cane_thickness);
void destroy_candy_cane(Candy_Cane* cane);
void candy_cane(Candy_Cane* cane);

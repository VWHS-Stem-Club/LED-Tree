#pragma once
#include "config.h"
#include "tree.h"
#include "snowfall.h"
#include "Arduino.h"

typedef struct
{
    u8 x;
    u8 y;
    u8 speed;
    CHSV color;
} Snow;

typedef struct
{
    u8 array_size;
    Snow *snowflakes;
} Snowfall;

Snowfall snowfall_create(u8 numFlakes, u8 speed,CHSV color);

void snowfall_destroy(Snowfall* snowfall);

void snowfall_update(Snowfall* snowfall);





#include "rainbow_fill.h"
#include "ints.h"
#include "tree.h"
#include <FastLED.h>

static u8 c = 0;
static CHSV color = CHSV(0, 255, 255);

void rainbow_fill()
{
    c++;
    color = CHSV((u8)lerp(0.0f, 255.0f, c), 255, 255);
    tree_light(color);
}
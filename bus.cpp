#include "bus.h"
#include <stdlib.h>
#include <string.h>
#include <FastLED.h>
#include <stdio.h>

static_assert(starting_pin >= 16);
static_assert(starting_pin + num_busses - 1 <= 19);

static u8 bus_index = 0;

static b8 is_bus(Bus* b)
{
    return b && b->leds;
}

Bus create_bus(u8 pin)
{
    if (pin < starting_pin || pin >= starting_pin + num_busses)
    {
        printf("Invalid LED pin: %d. Must be in range [%d, %d]\n", pin, starting_pin, starting_pin + num_busses);
        return (Bus){0};
    }

    Bus b =  (Bus){
        .bus_index = bus_index,
        .pin = pin,
        .leds = (CRGB*)(malloc(sizeof(CRGB) * LEDs_per_bus))
    };
    if (!b.leds)
    {
        printf("LED allocation failed.\n");
        return (Bus){0};
    }
    memset(b.leds, 0, sizeof(CRGB) * LEDs_per_bus);

    // Make sure the lowest & highest case number reflects the static assert at the top.
    switch (pin)
    {
        case 16:
            FastLED.addLeds<WS2811, 16, RGB>(b.leds, 0, LEDs_per_bus);
            break;
        case 17:
            FastLED.addLeds<WS2811, 17, RGB>(b.leds, 0, LEDs_per_bus);
            break;
        case 18:
            FastLED.addLeds<WS2811, 18, RGB>(b.leds, 0, LEDs_per_bus);
            break;
        case 19:
            FastLED.addLeds<WS2811, 19, RGB>(b.leds, 0, LEDs_per_bus);
            break;
        default:
            printf("Invalid LED pin: %d\n", pin);
            free(b.leds);
            return (Bus){0};
    }

    bus_index++;
    return b;
}

void destroy_bus(Bus* b)
{
    if (!is_bus(b))
    {
        printf("Cannot destroy empty bus, ignoring call to destroy_bus\n");
        return;
    }
    free(b->leds);
    *b = (Bus){0};
}

/*
Shows the indices of a bus (assuming strips per bus = 3)
             TOP (y = 74)
  x=0       x=1       x=2       x=3       x=4       x=5
  ┌─────────┬─────────┬─────────┬─────────┬─────────┬─────────┐
  │   74    │   75    │   224   │   225   │   374   │   375   │
  │   73    │   76    │   223   │   226   │   373   │   376   │
  │   72    │   77    │   222   │   227   │   372   │   377   │
  │   ..    │   ..    │   ..    │   ..    │   ..    │   ..    │
  │   1     │   148   │   151   │   298   │   301   │   448   │
  │   0     │   149   │   150   │   299   │   300   │   449   │
  └─────────┴─────────┴─────────┴─────────┴─────────┴─────────┘
             BOTTOM (y = 0)
*/
b8 light_bus_led(Bus* b, u16 x, u16 y, CRGB color)
{
    if (!is_bus(b))
    {
        printf("Cannot light LED on empty bus.\n");
        return false;
    }
    if (x >= bus_width)
    {
        printf("Invalid bus x coordinate (%d) must be < %d\n", x, bus_width);
        return false;
    }
    if (y >= tree_height)
    {
        printf("Invalid bus y coordinate (%d) must be < %d\n", y, tree_height);
        return false;
    }

    if (x % 2 == 1)
    {
       y = tree_height - 1 - y;
    }
    u16 index = (x * tree_height) + y;
    b->leds[index] = color;
    return true;
}

void light_bus(Bus* b, CRGB color)
{
    if (!is_bus(b))
    {
        printf("Cannot light LED on empty bus.\n");
        return;
    }

    for (u16 i = 0; i < LEDs_per_bus; i++)
    {
        b->leds[i] = color;
    }
}

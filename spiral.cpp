#include "config.h"
#include "tree.h"
#include "spiral.h"

Spiral create_spiral(u8 x, u8 y, u8 length, i8 direction, CHSV color)
{
    return (Spiral){
        .x = x,
        .y = y,
        .length = length,
        .direction = direction,
        .color = color
    };
}

void spiral_up(Spiral* s)
{
    // Draw the snake.
    for (u8 i = 0; i < s->length; i++)
    {
        u8 renderx = (s->x + tree_width + (s->direction * i) % tree_width) % tree_width;
        u8 rendery = (s->y + i) % tree_height;
        light_led(renderx, rendery, s->color);
    }

    // Advance the snake.
    s->x = (s->x + s->direction + tree_width) % tree_width;
    s->y = (s->y + 1) % tree_height;
}

void spiral_down(Spiral* s)
{
    // Draw the snake.
    for (u8 i = 0; i < s->length; i++)
    {
        u8 renderx = (s->x + tree_width + (s->direction * i) % tree_width) % tree_width;
        u8 rendery = (s->y + tree_height - i) % tree_height;
        light_led(renderx, rendery, s->color);
    }

    // Advance the snake.
    s->x = (s->x + s->direction + tree_width) % tree_width;
    s->y = (s->y + tree_height - 1) % tree_height;
}


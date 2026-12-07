#include "rect.h"
#include "config.h"

Rect rect_create(u16 x, u16 y, u16 width, u16 height, u8 thickness, CHSV color)
{
    if (thickness > height || thickness > width)
    {
        printf("invalid thickness; must be <= height && less <= width (in this case, %d < %d && %d < %d, is not satisfied)\n", thickness, width, thickness, height);
        return (Rect){0};
    }
    return (Rect){
        .x = x,
        .y = y,
        .width = width,
        .height = height,
        .thickness = thickness,
        .color = color
    };
}

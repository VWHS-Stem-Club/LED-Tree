#include "config.h"
#include "tree.h"
#include "fill_by_row.h"
#include "Arduino.h"

Fill_By_Row create_fill_by_row(u8 x, u8 y, i8 direction, CHSV color)
{
    return (Fill_By_Row){
        .x = x,
        .y = y,
        .direction = direction,
        .color = color,
    };
}



void fill_up(Fill_By_Row* fill)
{
    // Fill the current LED with the specified color.
    light_led(fill->x, fill->y, fill->color);

    // Advance to the next LED in the current row.
    fill->x++;
    
    // If we've reached the end of the row, move to the next row.
    if(fill->x>=tree_width){
        fill->x = 0;
        fill->y++;

        // If we've reached the end of the tree start back at the bottom
        if(fill->y>tree_height){
            fill->y=0;
        }
    }
    delayMicroseconds(250);
}

void fill_down(Fill_By_Row* fill)
{
    // Fill the current LED with the specified color.
    light_led(fill->x, fill->y, fill->color);

    // Advance to the next LED in the current row.
    fill->x++;
    
    // If we've reached the end of the row, move to the next row.
    if(fill->x>=tree_width){
        fill->x = 0;
        fill->y--;

        // If we've reached the end of the tree start back at the bottom
        if(fill->y>0){
            fill->y=tree_height;
        }
    }
    delayMicroseconds(250);
}
        
#include <stdlib.h>
#include "candy_cane.h"
#include "config.h"

Candy_Cane create_candy_cane(u8 candy_cane_thickness)
{
    Candy_Cane cane = (Candy_Cane){0};
    cane.spirals = (Spiral*)malloc(sizeof(Spiral) * candy_cane_thickness);
    cane.candy_cane_thickness = candy_cane_thickness;
    for(u8 x = 0; x < candy_cane_thickness; x++){
        CHSV color;
        if(x % 2 == 0){
            color = CHSV(0, 255, 255);
        }
        else{
            color = CHSV(0, 0, 255);
        }

        cane.spirals[x] = create_spiral(0, x, tree_width, 1, color);
    }

    return cane;
}

void destroy_candy_cane(Candy_Cane* cane){
    cane->candy_cane_thickness = 0;
    free(cane->spirals);
    free(cane);
}

void candy_cane(Candy_Cane* cane)
{
    for(u8 i = 0; i < cane->candy_cane_thickness; i++)
    {
        spiral_up(&cane->spirals[i]);
    }
}

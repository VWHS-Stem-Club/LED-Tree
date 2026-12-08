#include "candy_cane.h"
#include "config.h"

Candy_Cane create_candy_cane()
{
    Candy_Cane cane = (Candy_Cane){0};
    for(u8 x = 0; x < 12; x++){
        CHSV color;
        if(x % 2==0){
            color = CHSV(0, 255, 255);
        }
        else{
            color = CHSV(0, 0, 255);
        }

        cane.spirals[x] = create_spiral(0, x, tree_width, 1, color);
    }

    return cane;
}

void candy_cane(Candy_Cane* cane)
{
    for(u8 i = 0; i < 12; i++)
    {
        spiral_up(&cane->spirals[i]);
    }
}

Candy_Cane create_candy_cane(u8 x, u8 y, u8 length, i8 direction, CHSV color)
{
    Candy_Cane cane = (Candy_Cane){0};
    for(u8 i = 0; i < 12; i++){
        CHSV color;
        if(x%2==0){
            color = CHSV(0, 255, 255);
        }
        else{
            color = CHSV(0, 0, 255);
        }


        cane.spirals[i] = create_spiral(i, 0, 15, 1, color);
    }

    return cane;
}

void candy_cane(Candy_Cane* cane)
{
    for(u8 i = 0; i < 12; i++){
        Spiral spiral = cane->spirals[i];
        spiral_up(&spiral);
    }
}
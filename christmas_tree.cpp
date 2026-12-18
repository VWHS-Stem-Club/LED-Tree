#include "tree.h"
#include <FastLED.h>
#include "christmas_tree.h"

void xmas_tree(u8 num_lights, CHSV* colors, u8 num_colors){
    CHSV green = CHSV(84,250,153);
    tree_light(green);
    for(int i = 0; i < num_colors; i++){
        tree_twinkle(num_lights, colors[i]);
    }
}

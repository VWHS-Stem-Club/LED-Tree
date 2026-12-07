#include "tree.h"
#include <Arduino.h>
#include "condig.h"
#include "twinkle.h"

void twinkle(u16 num_twinkles, CHSV color){
    for(int i = 0; i < num_twinkles; i++){
        light_led(random(0, tree_width), random(0, tree_height), color);
    }
}
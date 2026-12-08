#pragma once
#include "ints.h"
#include "tree.h"
#include "snowman.h"
#include "Arduino.h"

void draw_snow(){
    for(u8 i =0; i<24;i++){
        light_row(i,CHSV(90,255,180));
    }
}
void draw_body(){
    u8 center = tree_width/2;
    draw_circle(center,29,8,0,2*PI,0,CHSV(0,0,255));
    draw_circle(center,43,8,0,2*PI,0,CHSV(0,0,255));
    draw_circle(center,58,8,0,2*PI,0,CHSV(0,0,255));

    light_led(center,28,CHSV(160,255,150));
    light_led(center,27,CHSV(160,255,150));
    light_led(center-1,28,CHSV(160,255,150));
    light_led(center-1,27,CHSV(160,255,150));

    light_led(center,43,CHSV(160,255,150));
    light_led(center,42,CHSV(160,255,150));
    light_led(center-1,43,CHSV(160,255,150));
    light_led(center-1,42,CHSV(160,255,150));

}

void draw_face(){
    light_led(5,61,CHSV(160,255,150));
    light_led(5,62,CHSV(160,255,150));

    light_led(6,61,CHSV(160,255,150));
    light_led(6,62,CHSV(160,255,150));

    light_led(10,61,CHSV(160,255,150));
    light_led(10,62,CHSV(160,255,150));

    light_led(11,61,CHSV(160,255,150));
    light_led(11,62,CHSV(160,255,150));

    light_led(8,59,CHSV(17,255,255));
    light_led(8,58,CHSV(17,255,255));
    light_led(8,57,CHSV(17,255,255));
   
    light_led(9,58,CHSV(17,255,255));

    light_led(4,56,CHSV(160,255,150));
    light_led(5,55,CHSV(160,255,150));
    light_led(6,54,CHSV(160,255,150));
    light_led(7,53,CHSV(160,255,150));
    light_led(8,53,CHSV(160,255,150));
    light_led(9,53,CHSV(160,255,150));
    light_led(10,54,CHSV(160,255,150));
    light_led(11,55,CHSV(160,255,150));
    light_led(12,56,CHSV(160,255,150));
}
void draw_snowman(){
    draw_snow();
    draw_body();
    draw_face();
}

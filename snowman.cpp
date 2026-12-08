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

    light_led(center,26,CHSV(160,255,10));
    light_led(center,25,CHSV(160,255,10));

    light_led(center,41,CHSV(160,255,10));
    light_led(center,40,CHSV(160,255,10));

}
void draw_face(){
    light_led(5,63,CHSV(160,255,10));
    light_led(5,64,CHSV(160,255,10));

    light_led(6,63,CHSV(160,255,10));
    light_led(6,64,CHSV(160,255,10));

    light_led(10,63,CHSV(160,255,10));
    light_led(10,64,CHSV(160,255,10));

    light_led(11,63,CHSV(160,255,10));
    light_led(11,64,CHSV(160,255,10));

    light_led(8,61,CHSV(17,255,255));
    light_led(8,60,CHSV(17,255,255));
    light_led(8,59,CHSV(17,255,255));
   
    light_led(9,60,CHSV(17,255,255));

    light_led(4,56,CHSV(160,255,10));
    light_led(5,55,CHSV(160,255,10));
    light_led(6,54,CHSV(160,255,10));
    light_led(7,53,CHSV(160,255,10));
    light_led(8,53,CHSV(160,255,10));
    light_led(9,53,CHSV(160,255,10));
    light_led(10,54,CHSV(160,255,10));
    light_led(11,55,CHSV(160,255,10));
    light_led(12,56,CHSV(160,255,10));
}
void draw_snowman(){
    draw_snow();
    draw_body();
    draw_face();
}
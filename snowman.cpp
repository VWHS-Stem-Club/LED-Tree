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
    draw_circle(center,46,8,0,2*PI,0,CHSV(0,0,255));
    draw_circle(center,63,8,0,2*PI,0,CHSV(0,0,255));

    light_led(center,29,CHSV(170,100,70));
    light_led(center,28,CHSV(170,100,70));

    light_led(center,46,CHSV(170,100,70));
    light_led(center,45,CHSV(170,100,70));

}
void draw_face(){
    light_led(5,68,CHSV(170,100,70));
    light_led(5,69,CHSV(170,100,70));

    light_led(6,68,CHSV(170,100,70));
    light_led(6,69,CHSV(170,100,70));

    light_led(10,68,CHSV(170,100,70));
    light_led(10,69,CHSV(170,100,70));

    light_led(11,68,CHSV(170,100,70));
    light_led(11,69,CHSV(170,100,70));

    light_led(8,66,CHSV(17,255,255));
    light_led(8,65,CHSV(17,255,255));
    light_led(8,64,CHSV(17,255,255));
    light_led(8,63,CHSV(17,255,255));
    light_led(8,62,CHSV(17,255,255));

    light_led(9,65,CHSV(17,255,255));
    light_led(9,64,CHSV(17,255,255));
    light_led(9,63,CHSV(17,255,255));

    light_led(10,64,CHSV(17,255,255));

    light_led(4,61,CHSV(170,100,70));
    light_led(5,60,CHSV(170,100,70));
    light_led(6,59,CHSV(170,100,70));
    light_led(7,58,CHSV(170,100,70));
    light_led(8,58,CHSV(170,100,70));
    light_led(9,58,CHSV(170,100,70));
    light_led(10,59,CHSV(170,100,70));
    light_led(11,60,CHSV(170,100,70));
    light_led(12,61,CHSV(170,100,70));
}
void draw_snowman(){
    draw_snow();
    draw_body();
    draw_face();
}
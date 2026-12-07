#pragma once
#include "ints.h"
#include "tree.h"
#include "snowman.h"
#include "Arduino.h"

void draw_snow(){
    for(u8 i =0; i<22;i++){
        light_row(i,HUE_BLUE);
    }
}
void draw_body(){
    u8 center = tree_width/2;
    draw_circle_s(center,31,8,0,2*PI,0,HUE_WHITE);
    draw_circle_s(center,48,8,0,2*PI,0,HUE_WHITE);
    draw_circle_s(center,65,8,0,2*PI,0,HUE_WHITE);

    light_led(center,31,HUE_BLACK);
    light_led(center,30,HUE_BLACK);

    light_led(center,48,HUE_BLACK);
    light_led(center,47,HUE_BLACK);

    light_led(center,57,HUE_BLACK);
    light_led(center,58,HUE_BLACK);
}
void draw_face{
    light_led(5,70,HUE_BLACK);
    light_led(5,71,HUE_BLACK);

    light_led(6,70,HUE_BLACK);
    light_led(6,71,HUE_BLACK);

    light_led(10,70,HUE_BLACK);
    light_led(10,71,HUE_BLACK);

    light_led(11,70,HUE_BLACK);
    light_led(11,71,HUE_BLACK);

    light_led(8,68,HUE_ORANGE);
    light_led(8,67,HUE_ORANGE);
    light_led(8,66,HUE_ORANGE);
    light_led(8,65,HUE_ORANGE);
    light_led(8,64,HUE_ORANGE);

    light_led(9,67,HUE_ORANGE);
    light_led(9,66,HUE_ORANGE);
    light_led(9,65,HUE_ORANGE);

    light_led(10,66,HUE_ORANGE);

    light_led(4,63,HUE_BLACK);
    light_led(5,62,HUE_BLACK);
    light_led(6,61,HUE_BLACK);
    light_led(7,60,HUE_BLACK);
    light_led(8,60,HUE_BLACK);
    light_led(9,60,HUE_BLACK);
    light_led(10,61,HUE_BLACK);
    light_led(11,62,HUE_BLACK);
    light_led(12,63,HUE_BLACK);
}
void draw_snowman(){
    draw_snow();
    draw_body();
    draw_face();
}
#pragma once
#include "ints.h"

/**
 * @brief draws a christmas tree with lights
 * @param num_lights the number of lights to activate on the tree per color
 * @param colors all collors that will apear as lights
 * @param num_colors
 */
void xmas_tree(u8 num_lights, CHSV* colors, u8 num_colors);
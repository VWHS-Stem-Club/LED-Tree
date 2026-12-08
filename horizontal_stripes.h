#pragma once
#include "ints.h"
#include <FastLED.h>

/**
 *  @brief Initializes the horizontal stripes effect, called automatically by the other functions if not already set up.
 *  @param stripe_width The width of each stripe in pixels
 *  @param colors An array of colors to use for the stripes
 *  @param colors_length The number of colors in the colors array
 *  @status Untested
 */
static void horizontal_stripes_setup(u8 stripe_width, CHSV* colors, u8 colors_length);

/**
 *  @brief Renders the horizontal stripes effect on the tree.
 *  @param stripe_width The width of each stripe in pixels
 *  @param colors An array of colors to use for the stripes
 *  @param colors_length The number of colors in the colors array
 *  @status Untested
 */
static void horizontal_stripes_render(u8 stripe_width, CHSV* colors, u8 colors_length);

/**
 *  @brief Moves horizontal stripes up the tree
 *  @param stripe_width The width of each stripe in pixels
 *  @param colors An array of colors to use for the stripes
 *  @param colors_length The number of colors in the colors array
 *  @status Untested
 */
void horizontal_stripes_right(u8 stripe_width, CHSV* colors, u8 colors_length);

/**
 *  @brief Moves horizontal stripes down the tree
 *  @param stripe_width The width of each stripe in pixels
 *  @param colors An array of colors to use for the stripes
 *  @param colors_length The number of colors in the colors array
 *  @status Untested
 */
void horizontal_stripes_left(u8 stripe_width, CHSV* colors, u8 colors_length);

/**
 *  @brief Moves horizontal stripes back and forth on the tree
 *  @note The stripes will move up for 2 steps, then down for 2 steps, and repeat, this can be changed, I just thought this was a good default.
 *  @param stripe_width The width of each stripe in pixels
 *  @param colors An array of colors to use for the stripes
 *  @param colors_length The number of colors in the colors array
 *  @status Untested
 */
void horizontal_stripes_bounce(u8 stripe_width, CHSV* colors, u8 colors_length);

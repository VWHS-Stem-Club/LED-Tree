#pragma once
#include "bus.h"
#include "ints.h"
#include "rect.h"
#include "line.h"
#include "circle.h"

/**
 *  @brief Sets global FastLED configuration & initializes LEDs
 *  @status Working
 */
void create_tree();

/**
 *  @brief Destroys LEDs & Invalidates Tree
 *  @status Working
 */
void destroy_tree();

/**
 *  @brief Sets the global brightness (scalar value that all colors are mulitplied by) of the tree
 *  @param brightness The new brightness, 0 meaning off, 255 meaning max brightness
 *  @status Untested
 */
void tree_set_brightness(u8 brightness);

/**
 *
 *  @brief Returns the current global brightness
 *  @return The current global brightness
 *  @status Untested
 */
u8 tree_get_brightness();

/**
 *  @brief Sets the background color of the tree.
 *  @param color The color to set as the background.
 *  @status Untested
 */
void set_background_color(CHSV color);

/**
 *  @brief Gets the background of the tree.
 *  @return color of tree in HSV format.
 *  @status Untested
 */
CHSV get_background_color();

/**
 *  @brief Lights an LED at a specific position with a given color.
 *  @param x The x-coordinate of the LED.
 *  @param y The y-coordinate of the LED.
 *  @param color The color to set the LED to.
 * 
 *  @note This assumes the LEDs are arranged in a 2D grid with strands being x coordinates.
 *  @status Unsure (could be broken)
 */
void light_led(u8 x, u8 y, CHSV color);

/**
 *  @brief Lights an entire row of pixels at the specified y coordinate with the specified color.
 *  @param y The y-coordinate of the LED.
 *  @param color The color to set the LED to.
 *  @status Untested
 */
void light_row(u8 y, CHSV color);

/**
 *  @brief Lights an entire column of pixels at the specified x coordinate with the specified color.
 *  @param x The x-coordinate of the LED.
 *  @param color The color to set the LED to.
 *  @status Untested
 */
void light_column(u8 x, CHSV color);


// Helper macros to clean up code
#define draw_rectangle(x, y, width, height, thickness, color) (draw_rectangle_s(rect_create(x, y, width, height, thickness, color)))
#define draw_square(x, y, side, thickness, color) (draw_rectangle_s(square_create(x, y, side, thickness, color)))

/**
 *  @brief Draws the rectangle on the tree
 *  @param rect The rectangle being drawn
 *  @status Untested
 */
void draw_rectangle_s(Rect rect);

// Helper macro to clean up code
#define draw_circle(x, y, radius, starting_angle, ending_angle, thickness, color) (draw_circle_s(circle_create(x, y, radius, starting_angle, ending_angle, thickness, color)))

/**
 *  @brief Draws the circle on the tree
 *  @param circle The circle being drawn
 *  @status Untested
 */
void draw_circle_s(Circle circle);

// Helper macro to clean up code
#define draw_line(x1, y1, x2, y2, thickness, color) (draw_line_s(create_line(x1, y1, x2, y2, thickness, color)))

/**
 *  @brief Draws the line on the tree
 *  @param line The line being drawn
 *  @status Untested
 */
void draw_line_s(Line line);

/**
 * @brief flickers random lights on and off
 * @param num_twinkles the number of lights to be randomly activated per frame
 * @param color the color to randomly twinkle
 */
void tree_twinkle(u16 num_twinkles, CHSV color);

/**
 *  @brief Fills the entire tree with the specified color.
 *  @param color The color to set the LED to.
 *  @status Working
 */
void tree_light(CHSV color);

/**
 *  @brief Clears the tree by setting all changed LEDs to the background color.
 *  @note must call light_tree() before calling this function, or unchanged LEDs will remain unlit.
 *  @status Working
 */
void tree_clear();

/**
 *  @brief Displays the current state of the tree.
 *  @status Working
 */
void tree_show();

/**
 *  @brief Gets a pointer to a specific bus.
 *  @param bus_num The index of the bus to retrieve.
 *  @return A pointer to the requested bus.
 *  @status Working
 */
Bus* get_bus(u8 bus_num);

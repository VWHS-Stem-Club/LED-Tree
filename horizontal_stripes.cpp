#include "horizontal_stripes.h"
#include "tree.cpp"
#include "config.h"

void horizontal_stripes_up(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    u8 layer_stripe = 0;
    u8 current_color = 0;
    for(u8 y = 0; y < tree_height; y++)
    {
        if(layer_stripe >= stripe_width)
        {
            layer_stripe = 0;
            current_color++;
            light_row(y, colors[current_color%colors_length]);
            layer_stripe++;
        }else
        {
            light_row(y, colors[current_color%colors_length]);
            layer_stripe++;
        }
    }
}

void horizontal_stripes_down(u8 stripe_width, CHSV* color, u8 colors_length)
{
    u8 layer_stripe = 0;
    u8 current_color = 0;
    for(u8 y = tree_height; y >= 0; y--)
    {
        if(layer_stripe >= stripe_width)
        {
            layer_stripe = 0;
            current_color++;
            light_row(y, colors[current_color%colors_length]);
            layer_stripe++;
        }else
        {
            light_row(y, colors[current_color%colors_length]);
            layer_stripe++;
        }
    }
}

void horizontal_stripes_bounce(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    
}
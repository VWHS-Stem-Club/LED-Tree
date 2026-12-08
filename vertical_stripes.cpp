#include "vertical_stripes.h"
#include "tree.h"
#include "config.h"

static b8 initialize_setup = false;
static u16 stripe_offset = 0;
static b8 bounce_direction_up = true;
static u8 bounce_steps = 0;

static void vertical_stripes_setup(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    stripe_offset = 0;
    bounce_direction_up = true;
    bounce_steps = 0;
    initialize_setup = true;
    vertical_stripes_render(stripe_width, colors, colors_length);
}

static void vertical_stripes_render(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    u16 period = (u16)stripe_width * colors_length;
    for(u8 x = 0; x < tree_height; x++)
    {
        u16 stripe = ((u16)x + stripe_offset) % period;
        u8 current_color = stripe / stripe_width;
        light_column(x, colors[current_color % colors_length]);
    }
    //tree_show();
}

void vertical_stripes_right(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    if(!initialize_setup)
    {
        vertical_stripes_setup(stripe_width, colors, colors_length);
    }
    u16 period = (u16)stripe_width * colors_length;
    stripe_offset = (stripe_offset + 1) % period;
    vertical_stripes_render(stripe_width, colors, colors_length);
}

void vertical_stripes_left(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    if(!initialize_setup)
    {
        vertical_stripes_setup(stripe_width, colors, colors_length);
    }
    u16 period = (u16)stripe_width * colors_length;
    stripe_offset = (stripe_offset + period - 1) % period;
    vertical_stripes_render(stripe_width, colors, colors_length);
}

void vertical_stripes_bounce(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    if(!initialize_setup)
    {
        vertical_stripes_setup(stripe_width, colors, colors_length);
    }
    u16 period = (u16)stripe_width * colors_length;
    if(bounce_direction_up)
    {
        stripe_offset = (stripe_offset + 1) % period;
    }
    else
    {
        stripe_offset = (stripe_offset + period - 1) % period;
    }

    bounce_steps++;
    if(bounce_steps >= 2*stripe_width)
    {
        bounce_direction_up = !bounce_direction_up;
        bounce_steps = 0;
    }
    vertical_stripes_render(stripe_width, colors, colors_length);
}
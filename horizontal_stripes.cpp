#include "horizontal_stripes.h"
#include "tree.h"
#include "config.h"

static b8 initialize_setup = false;
static u16 stripe_offset = 0;
static b8 bounce_direction_up = true;
static u8 bounce_steps = 0;

static void horizontal_stripes_setup(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    stripe_offset = 0;
    bounce_direction_up = true;
    bounce_steps = 0;
    initialize_setup = true;
    horizontal_stripes_render(stripe_width, colors, colors_length);
}

static void horizontal_stripes_render(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    u16 period = (u16)stripe_width * colors_length;
    for(u8 y = 0; y < tree_height; y++)
    {
        u16 stripe = ((u16)y + stripe_offset) % period;
        u8 current_color = stripe / stripe_width;
        light_row(y, colors[current_color % colors_length]);
    }
    //tree_show();
}

void horizontal_stripes_up(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    if(!initialize_setup)
    {
        horizontal_stripes_setup(stripe_width, colors, colors_length);
    }
    u16 period = (u16)stripe_width * colors_length;
    stripe_offset = (stripe_offset + 1) % period;
    horizontal_stripes_render(stripe_width, colors, colors_length);
}

void horizontal_stripes_down(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    if(!initialize_setup)
    {
        horizontal_stripes_setup(stripe_width, colors, colors_length);
    }
    u16 period = (u16)stripe_width * colors_length;
    stripe_offset = (stripe_offset + period - 1) % period;
    horizontal_stripes_render(stripe_width, colors, colors_length);
}

void horizontal_stripes_bounce(u8 stripe_width, CHSV* colors, u8 colors_length)
{
    if(!initialize_setup)
    {
        horizontal_stripes_setup(stripe_width, colors, colors_length);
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
    horizontal_stripes_render(stripe_width, colors, colors_length);
}
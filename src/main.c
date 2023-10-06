#include "hagl.h"
#include "font6x9.h"
#include "color_util.h"
#include "stdlib.h"

#define DISPLAY_CENTER_X DISPLAY_WIDTH / 2
#define DISPLAY_CENTER_Y DISPLAY_HEIGHT / 2

static void draw_noisy_rectangle(
    uint16_t startX,
    uint16_t startY,
    uint16_t width,
    uint16_t height)
{
    const int endX = startX + width;
    const int endY = startY + height;
    for (int x = 0; x < endX; x++)
    {
        for (int y = 0; y < endY; y++)
        {
            hagl_put_pixel(x, y, RANDOM_RGB565_COLOR);
        }
        hagl_flush();
    }
}

static void draw_random_letters(uint32_t count, uint16_t flush_interval)
{
    for (uint32_t x = 0; x < count; x++)
    {
        const int x = rand() % DISPLAY_WIDTH;
        const int y = rand() % DISPLAY_HEIGHT;
        const char character = RANDOM_RGB565_COLOR;
        const int color = RANDOM_RGB565_COLOR;
        hagl_put_char(character, x, y, color, font6x9);

        if(x % flush_interval == 0) {
            hagl_flush();
        }
    }
}

// native entry point
int main()
{
    hagl_init();

    // draw_noisy_rectangle(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT);
    // hagl_draw_line(0, 0, DISPLAY_WIDTH, DISPLAY_HEIGHT, line_color);
    // hagl_draw_line(0, DISPLAY_HEIGHT, DISPLAY_WIDTH, 0, line_color);
    //hagl_put_pixel(DISPLAY_CENTER_X, DISPLAY_CENTER_Y, 0xFFFFFF);

    draw_random_letters(DISPLAY_WIDTH, DISPLAY_HEIGHT);
    hagl_draw_circle(
        DISPLAY_CENTER_X,
        DISPLAY_CENTER_Y,
        DISPLAY_CENTER_Y,
        0xFF00ff
    );
    hagl_draw_circle(
        DISPLAY_CENTER_X,
        DISPLAY_CENTER_Y,
        DISPLAY_CENTER_Y-1,
        0xFF00ff
    );
    draw_random_letters(DISPLAY_WIDTH*80, DISPLAY_HEIGHT);
    hagl_flush();

    hagl_close();
    return 0;
}

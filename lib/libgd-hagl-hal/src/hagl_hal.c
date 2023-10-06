/*

MIT License

Copyright (c) 2022-2023 Michael Kargl

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include "hagl_hal.h"
#include "stdio.h"
#include "stdbool.h"
#include "gd.h"
#include "color_util.h"

static gdImagePtr image;
static int gd_black;
static int gd_white;

static void export_bmp(const char *filename, bool compression_enabled)
{
    FILE *out = fopen(filename, "wb");
    gdImageBmp(image, out, compression_enabled);
    fclose(out);
}

bitmap_t *hagl_hal_init(void)
{
    //printf("hagl_hal_init: (%i/%i)\n", width, height);
    image = gdImageCreate(DISPLAY_WIDTH, DISPLAY_HEIGHT);
    gd_black = gdImageColorAllocate(image, 0, 0, 0);
    gd_white = gdImageColorAllocate(image, 255, 255, 255);
    return NULL;
}

size_t hagl_hal_flush()
{
    printf("hagl_hal_flush\n");
    export_bmp("image_hal2.bmp", true);
    return 0;
}

void hagl_hal_close()
{
    printf("hagl_hal_close\n");
    gdImageDestroy(image);
}

void hagl_hal_put_pixel(int16_t positionX, int16_t positionY, color_t color)
{
    int gd_color = RGB565_TO_GD(image, color);
    gdImageSetPixel(image, positionX, positionY, gd_color);    
}

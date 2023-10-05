#include "gd.h"
#include "jpeg_quality_levels.h"
#include "stdbool.h"
#include <gdfontl.h>
#include <gdfontt.h>

#ifdef  EXPORT_JPG

static void export_jpeg(gdImagePtr image, const char *filename, const enum jpg_quality_level quality) {
    // w: Create or override file
    // b: Binary file (important for jpeg files)
    FILE *out = fopen(filename, "wb");
    gdImageJpeg(image, out, quality);
    fclose(out);
}

#endif

#ifdef EXPORT_PNG

static void export_png(gdImagePtr image, const char *filename) {
    FILE *out = fopen(filename, "wb");
    gdImagePng(image, out);
    fclose(out);
}

#endif

static void export_bmp(gdImagePtr image, const char *filename, bool compression_enabled) {
    FILE *out = fopen(filename, "wb");
    gdImageBmp(image, out, compression_enabled);
    fclose(out);
}

static void export_image(gdImagePtr image) {
    export_bmp(image, "image.bmp", true);

#ifdef  EXPORT_JPG
    export_jpeg(image, "image.jpg", JPG_QUALITY_LEVEL__MAX);
#endif
#ifdef  EXPORT_PNG
    export_png(image, "image.png");
#endif
}

// native entry point
int main() {
    gdImagePtr image;
    FILE *out;

    // TODO: read from args
    const int imageSize = 512;
    const int imageCenterXY = imageSize / 2;

    image = gdImageCreate(imageSize, imageSize);
    int white = gdImageColorAllocate(image, 255, 255, 255);
    int red = gdImageColorAllocate(image, 96, 0, 15);
    int blue = gdImageColorAllocate(image, 0, 0, 255);
    int purple = gdImageColorAllocate(image, 210, 1, 222);
    int cyan = gdImageColorAllocate(image, 5, 113, 130);

    // The docs are not helpful, for references and examples use the tests:
    // https://github.com/libgd/libgd/tree/master/tests

    // draw rect
    const int squarePositionXY = 10;
    const int squareSize = imageSize - squarePositionXY;
    gdImageFilledRectangle(image, squarePositionXY, squarePositionXY, squareSize, squareSize, red);

    // draw circle
    const int circleCenterXY = imageCenterXY;
    const int circleSize = squareSize;
    gdImageFilledEllipse(image, circleCenterXY, circleCenterXY, circleSize, circleSize, purple);

    // draw line
    gdImageDashedLine(image, squarePositionXY, squarePositionXY, squareSize, squareSize, white);
    gdImageDashedLine(image, squarePositionXY, squareSize, squareSize, squarePositionXY, white);

    // draw arc
    const int arcCenterXY = circleCenterXY;
    const int arcSize = circleSize - 30;
    const int arcStart = 0;
    const int arcEnd = 350;
    gdImageFilledArc(image, arcCenterXY, arcCenterXY, arcSize, arcSize, arcStart, arcEnd, blue, gdArc);

    // draw char / string
    const char *text = "X";
    gdFontPtr largeFontPtr = gdFontGetLarge();
    gdFontPtr smallFontPtr = gdFontGetTiny();
    // origin is at the top left => we need to offset to center the X perfectly
    const int largeTextCenterX = circleCenterXY - largeFontPtr->w / 2;
    const int largTextCenterY = circleCenterXY - largeFontPtr->h / 2;
    const int smallTextCenterX = circleCenterXY - smallFontPtr->w / 2;
    const int smallTextCenterY = circleCenterXY - smallFontPtr->h / 2;
    gdImageString(image, largeFontPtr, largeTextCenterX, largTextCenterY, (unsigned char *) text, red);
    gdImageChar(image, smallFontPtr, smallTextCenterX, smallTextCenterY, text[0], cyan);

    // draw pixel
    const int pixelXY = circleCenterXY;
    gdImageSetPixel(image, pixelXY, pixelXY, white);

    export_image(image);

    gdImageDestroy(image);
    return 0;
}



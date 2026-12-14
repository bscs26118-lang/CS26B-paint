
#include "picture.h"

void init_picture(Picture& img, int width, int height,
    unsigned char r, unsigned char g, unsigned char b) {

    // Keep dimensions within the array boundaries.
    if (width < 1) width = 1;
    if (width > 1000) width = 1000;

    if (height < 1) height = 1;
    if (height > 1000) height = 1000;

    img.W = width;
    img.H = height;

    int y = 0;

    while (y < img.H) {
        int x = 0;

        while (x < img.W) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;

            x++;
        }

        y++;
    }
}

bool set_pixel(Picture& img, int x, int y,
    unsigned char r, unsigned char g, unsigned char b) {

    // Check whether the coordinates are inside the image.
    if (x < 0 || x >= img.W || y < 0 || y >= img.H) {
        return false;
    }

    img.pic[y][x][0] = r;
    img.pic[y][x][1] = g;
    img.pic[y][x][2] = b;

    return true;
}

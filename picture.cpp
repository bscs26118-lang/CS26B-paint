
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


void line(Picture& img,
    int x1, int y1,
    int x2, int y2,
    unsigned char r,
    unsigned char g,
    unsigned char b) {

    // Vertical line
    if (x1 == x2) {

        int startY, endY;

        if (y1 < y2) {
            startY = y1;
            endY = y2;
        }
        else {
            startY = y2;
            endY = y1;
        }

        int y = startY;

        while (y <= endY) {
            set_pixel(img, x1, y, r, g, b);
            y++;
        }
    }

    // Horizontal line
    else if (y1 == y2) {

        int startX, endX;

        if (x1 < x2) {
            startX = x1;
            endX = x2;
        }
        else {
            startX = x2;
            endX = x1;
        }

        int x = startX;

        while (x <= endX) {
            set_pixel(img, x, y1, r, g, b);
            x++;
        }
    }


    // Diagonal line
    else {

        int dx = x2 - x1;
        int dy = y2 - y1;

        double slope = (double)dy / dx;

        // Positive slope
        if (slope > 0) {

            int startX, endX;
            int startY, endY;

            // Arrange coordinates from left to right
            if (x1 < x2) {
                startX = x1;
                endX = x2;
                startY = y1;
                endY = y2;
            }
            else {
                startX = x2;
                endX = x1;
                startY = y2;
                endY = y1;
            }

            dx = endX - startX;
            dy = endY - startY;

            int error = 2 * dy - dx;

            int y = startY;

            for (int x = startX; x <= endX; x++) {

                set_pixel(img, x, y, r, g, b);

                if (error >= 0) {
                    y++;
                    error -= 2 * dx;
                }

                error += 2 * dy;
            }
        }

        // Negative slope
        else if (slope < 0) {

            int startX, endX;
            int startY, endY;

            // Arrange coordinates from left to right
            if (x1 < x2) {
                startX = x1;
                endX = x2;
                startY = y1;
                endY = y2;
            }
            else {
                startX = x2;
                endX = x1;
                startY = y2;
                endY = y1;
            }

            dx = endX - startX;
            dy = startY - endY;  // Absolute vertical distance

            int error = 2 * dy - dx;

            int y = startY;

            for (int x = startX; x <= endX; x++) {

                set_pixel(img, x, y, r, g, b);

                if (error >= 0) {
                    y--;
                    error -= 2 * dx;
                }

                error += 2 * dy;
            }
        }
    }
}
#include <cmath>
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

            // Shallow positive slope
            if (dy <= dx) {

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

            // Steep positive slope
            else {

                int error = 2 * dx - dy;
                int x = startX;

                for (int y = startY; y <= endY; y++) {

                    set_pixel(img, x, y, r, g, b);

                    if (error >= 0) {
                        x++;
                        error -= 2 * dy;
                    }

                    error += 2 * dx;
                }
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
            dy = startY - endY;

            // Shallow negative slope
            if (dy <= dx) {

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

            // Steep negative slope
            else {

                int error = 2 * dx - dy;
                int x = startX;

                for (int y = startY; y >= endY; y--) {

                    set_pixel(img, x, y, r, g, b);

                    if (error >= 0) {
                        x++;
                        error -= 2 * dy;
                    }

                    error += 2 * dx;
                }
            }
        }
    }
}



void grey(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            // Store original colour values
            int r = img.pic[y][x][0];
            int g = img.pic[y][x][1];
            int b = img.pic[y][x][2];

            // Calculate grayscale intensity
            int gray = 0.299 * r + 0.587 * g + 0.114 * b;

            // Assign grayscale to all three channels
            img.pic[y][x][0] = gray;
            img.pic[y][x][1] = gray;
            img.pic[y][x][2] = gray;

            x++;
        }

        y++;
    }
}

void red(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][1] = 0; // Green
            img.pic[y][x][2] = 0; // Blue

            x++;
        }

        y++;
    }
}

void tint(Picture& img, int r, int g, int b)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            int newR = img.pic[y][x][0] + r;
            int newG = img.pic[y][x][1] + g;
            int newB = img.pic[y][x][2] + b;

            if (newR > 255) newR = 255;
            if (newG > 255) newG = 255;
            if (newB > 255) newB = 255;

            img.pic[y][x][0] = newR;
            img.pic[y][x][1] = newG;
            img.pic[y][x][2] = newB;

            x++;
        }

        y++;
    }
}

void rectangle(Picture& img,
    int x1, int y1,
    int x2, int y2,
    unsigned char r,
    unsigned char g,
    unsigned char b)
{
    int startX, endX;
    int startY, endY;

    // Find horizontal boundaries
    if (x1 < x2) {
        startX = x1;
        endX = x2;
    }
    else {
        startX = x2;
        endX = x1;
    }

    // Find vertical boundaries
    if (y1 < y2) {
        startY = y1;
        endY = y2;
    }
    else {
        startY = y2;
        endY = y1;
    }

    // Top
    line(img, startX, startY, endX, startY, r, g, b);

    // Bottom
    line(img, startX, endY, endX, endY, r, g, b);

    // Left
    line(img, startX, startY, startX, endY, r, g, b);

    // Right
    line(img, endX, startY, endX, endY, r, g, b);
}

void triangle(Picture& img,
    int x1, int y1,
    int x2, int y2,
    int x3, int y3,
    unsigned char r,
    unsigned char g,
    unsigned char b)
{
    // First side
    line(img, x1, y1, x2, y2, r, g, b);

    // Second side
    line(img, x2, y2, x3, y3, r, g, b);

    // Third side: connect back to the first point
    line(img, x3, y3, x1, y1, r, g, b);
}




void circle(Picture& img,
    int cx, int cy,
    int radius,
    unsigned char r,
    unsigned char g,
    unsigned char b)
{
    const double PI = 3.14159265358979323846;

    for (int angle = 0; angle < 360; angle++) {

        // Convert degrees to radians
        double radians = angle * PI / 180.0;

        // Calculate circumference coordinates
        int x = cx + radius * cos(radians);
        int y = cy + radius * sin(radians);

        // Colour the calculated pixel
        set_pixel(img, x, y, r, g, b);
    }
}



void arc(Picture& img,
    int cx, int cy,
    int radius,
    double startAngle,
    double endAngle,
    unsigned char r,
    unsigned char g,
    unsigned char b)
{
    const double PI = 3.14159265358979323846;

    // Calculate the first point
    double radians = startAngle * PI / 180.0;

    int previousX = cx + radius * std::cos(radians);
    int previousY = cy + radius * std::sin(radians);

    // Move around the circumference
    for (double angle = startAngle + 1;
        angle < endAngle;
        angle += 1)
    {
        radians = angle * PI / 180.0;

        int currentX = cx + radius * std::cos(radians);
        int currentY = cy + radius * std::sin(radians);

        // Connect consecutive points
        line(img, previousX, previousY,
            currentX, currentY, r, g, b);

        previousX = currentX;
        previousY = currentY;
    }

    // Connect the final point exactly
    radians = endAngle * PI / 180.0;

    int finalX = cx + radius * std::cos(radians);
    int finalY = cy + radius * std::sin(radians);

    line(img, previousX, previousY,
        finalX, finalY, r, g, b);
}

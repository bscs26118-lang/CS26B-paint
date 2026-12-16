#include <iostream>
#include <cmath>
#include <fstream>
#include "picture.h"
using namespace std;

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



bool read_bmp(Picture& img, const char* filename)  // taking the starter code from lab 9 modified to wrk here.
{
    char data_header[54];
    char* data;

    int R;              // Number of rows
    int C;              // Number of columns
    int row_padding;    // Extra bytes at the end of each row
    int pixel_offset;   // Position where pixel data starts

    int r, c;
    int bytes;

    // Open the BMP file
    ifstream filein(filename, ios::in | ios::binary);

    if (!filein) {
        cout << "1. Cannot open file: " << filename << endl;
        return false;
    }

    else cout << "1. File opened successfully!" << endl;

    // Read the 54-byte header
    filein.read(data_header, 54);
    bytes = filein.gcount();

    if (bytes < 54) {
        cout << "2. Header too small. Bytes: " << bytes << endl;
        filein.close();
        return false;
    }

    // Check BMP signature
    if (data_header[0] != 0x42 || data_header[1] != 0x4D) {
        cout << "3. Invalid BMP signature" << endl;
        filein.close();
        return false;
    }

    // Check 24-bit colour depth
    if (data_header[28] != 0x18 || data_header[29] != 0) {
        cout << "4. Not a supported 24-bit BMP" << endl;
        filein.close();
        return false;
    }

    // Extract image information
    C = *((int*)&data_header[18]);
    R = *((int*)&data_header[22]);
    pixel_offset = *((int*)&data_header[10]);

    // Check dimensions and supported format
    if (C < 1 || C > 1000 || R < 1 || R > 1000 ||  // here im checking to make sure the image meets our 1000x1000 limit for the pic array and has the offset 54
        pixel_offset != 54) {
        filein.close();
        return false;
    }

    // Calculate row padding
    row_padding = 0;

    if ((C * 3) % 4 != 0) {
        row_padding = 4 - ((C * 3) % 4);
    }

    // Allocate temporary storage for pixel data
    data = new char[R * (3 * C + row_padding)];

    // Read pixel data
    bytes = R * (3 * C + row_padding);

    filein.read(data, bytes);

    if (filein.gcount() != bytes) {
        delete[] data;
        filein.close();
        return false;
    }

    // Store pixels inside our Picture
    for (r = 0; r < R; r++) {

        for (c = 0; c < C; c++) {

            int index = r * (3 * C + row_padding) + (3 * c);

            int y = R - 1 - r;

            // BMP stores BGR; Picture stores RGB
            img.pic[y][c][0] = (unsigned char)data[index + 2];
            img.pic[y][c][1] = (unsigned char)data[index + 1];
            img.pic[y][c][2] = (unsigned char)data[index];
        }
    }

    // Update Picture dimensions
    img.W = C;
    img.H = R;

    delete[] data;
    filein.close();

    return true;
}


bool write_bmp(const Picture& img, const char* filename)
{
    char data_header[54];
    char padding[3] = { 0, 0, 0 };

    int row_padding = 0;
    int r, c;

    // Calculate row padding
    if ((img.W * 3) % 4 != 0) {
        row_padding = 4 - ((img.W * 3) % 4);
    }

    // Open output file
    ofstream fileout(filename, ios::out | ios::binary | ios::trunc);

    if (!fileout) {
        cout << "Cannot create file: " << filename << endl;
        return false;
    }

    // We will construct a standard 54-byte BMP header.
    for (int i = 0; i < 54; i++) {
        data_header[i] = 0;
    }

    // BMP signature
    data_header[0] = 'B';
    data_header[1] = 'M';

    // File size
    int file_size = 54 + img.H * (img.W * 3 + row_padding);

    // Pixel data offset
    int pixel_offset = 54;

    // DIB header size
    int header_size = 40;

    // Image dimensions
    int width = img.W;
    int height = img.H;

    // Colour planes and bits per pixel
    short planes = 1;
    short bits_per_pixel = 24;

    // Write header information
    *((int*)&data_header[2]) = file_size;
    *((int*)&data_header[10]) = pixel_offset;
    *((int*)&data_header[14]) = header_size;
    *((int*)&data_header[18]) = width;
    *((int*)&data_header[22]) = height;
    *((short*)&data_header[26]) = planes;
    *((short*)&data_header[28]) = bits_per_pixel;

    // Write BMP header
    fileout.write(data_header, 54);

    // Write pixel data
    for (r = img.H - 1; r >= 0; r--) {

        for (c = 0; c < img.W; c++) {

            // BMP uses BGR, Picture uses RGB
            char pixel[3];

            pixel[0] = img.pic[r][c][2];
            pixel[1] = img.pic[r][c][1];
            pixel[2] = img.pic[r][c][0];

            fileout.write(pixel, 3);
        }

        // Write row padding
        fileout.write(padding, row_padding);
    }

    fileout.close();

    return true;
}
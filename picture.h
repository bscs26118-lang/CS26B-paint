#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};


void init_picture(Picture& img, int width, int height,
    unsigned char r, unsigned char g, unsigned char b);

bool set_pixel(Picture& img, int x, int y,
    unsigned char r, unsigned char g, unsigned char b);

void line(Picture& img,
    int x1, int y1,
    int x2, int y2,         // line function, it takes two points point 1 and point 2 and their coordinate X1,Y1 AND Y1,Y2 respectively, to draw a line between them by colouring the pixels between, them if boths y coorinates are same its a horizontal line, if both x coordinates are same its a vertical line
    unsigned char r,
    unsigned char g,
    unsigned char b);

void grey(Picture& img);

void red(Picture& img);

void tint(Picture& img, int r, int g, int b);

void rectangle(Picture& img,
    int x1, int y1,
    int x2, int y2,
    unsigned char r,
    unsigned char g,
    unsigned char b);

void triangle(Picture& img,
    int x1, int y1,
    int x2, int y2,
    int x3, int y3,
    unsigned char r,
    unsigned char g,
    unsigned char b);

void circle(Picture& img,
    int cx, int cy,
    int radius,
    unsigned char r,
    unsigned char g,
    unsigned char b);

void arc(Picture& img,
    int cx, int cy,
    int radius,
    double startAngle,
    double endAngle,
    unsigned char r,
    unsigned char g,
    unsigned char b);

bool read_bmp(Picture& img, const char* filename);

bool write_bmp(const Picture& img, const char* filename);
// Required function names (students choose parameters)
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch
scale
crop
border
frame
mirror
text
shape
rectangle
circle
triangle
arc
line
read_number
tint
grey
red

*/
#endif // PICTURE_H
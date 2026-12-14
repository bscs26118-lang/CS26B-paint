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
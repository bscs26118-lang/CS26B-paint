
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cmath>

using namespace std;

Picture img;

int main() {

    // Initialize a reasonably sized blue canvas
    //init_picture(img, 800, 600, 30, 120, 220);
    if (!read_bmp(img, "input.bmp")) {
        cout << "Could not load image!" << endl;
        return 1;
    }
    bool lineMode = false;
    bool firstPointSelected = false;
    bool tintMode = false;
    bool shapeMode = false;
    int selectedShape = 0;
    int pointCount = 0;

    int x1, y1;
    int x2, y2;
    int x3, y3;

    // 0 = no shape
    // 1 = rectangle
    // 2 = triangle

    int startX = 0;
    int startY = 0;
    line(img, 100, 50, 100, 200, 255, 0, 0);

    line(img, 50, 100, 300, 100, 0, 255, 0);
    line(img, 50, 50, 300, 150, 255, 0, 0);
    line(img, 50, 200, 300, 50, 255, 0, 0);

    cout << "Paint Application\n";
    cout << "-----------------\n";
    cout << "Hold left mouse: Paint yellow\n";
    cout << "Q: Quit\n";

    // Main application loop
    while (display(img, 60)) {



        // Quit application
        if (is_key_pressed('Q')) {
            close_display();
        }


        // SHAPES MODE
        if (shapeMode) {

            if (is_key_pressed('R')) {
                selectedShape = 1;
                firstPointSelected = false;
                pointCount = 0;
            }

            if (is_key_pressed('T')) {
                selectedShape = 2;
                firstPointSelected = false;
                pointCount = 0;
            }

            if (is_key_pressed('C')) {
                selectedShape = 3;
                firstPointSelected = false;
                pointCount = 0;
            }

            if (is_key_pressed('A')) {
                selectedShape = 4;
                firstPointSelected = false;
                pointCount = 0;
            }

            // Exit Shapes mode
            if (is_key_pressed('B')) {
                shapeMode = false;
                selectedShape = 0;
                firstPointSelected = false;
                pointCount = 0;
            }
        }

        // TINT MODE
        else if (tintMode) {

            if (is_key_pressed('T')) {
                tintMode = false;
            }

            if (is_key_pressed('R')) {
                tint(img, 40, 0, 0);
            }

            if (is_key_pressed('G')) {
                tint(img, 0, 40, 0);
            }

            if (is_key_pressed('B')) {
                tint(img, 0, 0, 40);
            }
        }

        // NORMAL MODE
        else {

            // Enter Shapes mode
            if (is_key_pressed('S')) {
                shapeMode = true;
                lineMode = false;
                firstPointSelected = false;
                pointCount = 0;
            }

            // Select Line
            if (is_key_pressed('L')) {
                lineMode = true;
                firstPointSelected = false;
            }

            // Select Brush
            if (is_key_pressed('B')) {
                lineMode = false;
                firstPointSelected = false;
            }

            // Enter Tint mode
            if (is_key_pressed('T')) {
                tintMode = true;
                lineMode = false;
                firstPointSelected = false;
            }

            // Grayscale filter
            if (is_key_pressed('G')) {
                grey(img);
            }

            // Red filter
            if (is_key_pressed('R')) {
                red(img);
            }
        }



        // RECTANGLE TOOL
        if (shapeMode && selectedShape == 1) {

            if (is_mouse_left_pressed()) {

                Position pos = get_mouse_pos();

                if (!firstPointSelected) {
                    startX = pos.x;
                    startY = pos.y;
                    firstPointSelected = true;
                }
                else {
                    rectangle(img, startX, startY,
                        pos.x, pos.y,
                        255, 0, 0);

                    firstPointSelected = false;
                }
            }
        }

        // TRIANGLE TOOL
        else if (shapeMode && selectedShape == 2) {

            if (is_mouse_left_pressed()) {

                Position pos = get_mouse_pos();

                if (pointCount == 0) {
                    x1 = pos.x;
                    y1 = pos.y;
                    pointCount++;
                }
                else if (pointCount == 1) {
                    x2 = pos.x;
                    y2 = pos.y;
                    pointCount++;
                }
                else if (pointCount == 2) {
                    x3 = pos.x;
                    y3 = pos.y;

                    triangle(img, x1, y1,
                        x2, y2,
                        x3, y3,
                        255, 0, 0);

                    pointCount = 0;
                }
            }
        }

        // CIRCLE TOOL
        else if (shapeMode && selectedShape == 3) {
            if (is_mouse_left_pressed()) {
                Position pos = get_mouse_pos();

                if (!firstPointSelected) {
                    // First click: save centre
                    startX = pos.x;
                    startY = pos.y;
                    firstPointSelected = true;
                }
                else {
                    // Second click: calculate radius
                    int dx = pos.x - startX;
                    int dy = pos.y - startY;

                    int radius = sqrt(dx * dx + dy * dy);

                    circle(img, startX, startY, radius, 255, 0, 0);

                    firstPointSelected = false;
                }
            }
        }

        // ARC TOOL
        else if (shapeMode && selectedShape == 4) {
            if (is_mouse_left_pressed()) {
                Position pos = get_mouse_pos();

                if (pointCount == 0) {
                    // First click: centre
                    x1 = pos.x;
                    y1 = pos.y;
                    pointCount++;
                }
                else if (pointCount == 1) {
                    // Second click: starting point
                    x2 = pos.x;
                    y2 = pos.y;
                    pointCount++;
                }
                else if (pointCount == 2) {
                    // Third click: ending point
                    x3 = pos.x;
                    y3 = pos.y;

                    // Calculate radius
                    int dx = x2 - x1;
                    int dy = y2 - y1;

                    int radius = sqrt(dx * dx + dy * dy);

                    if (radius > 0) {
                        const double PI = 3.14159265358979323846;

                        // Calculate starting angle
                        double startAngle =
                            atan2(y2 - y1, x2 - x1) * 180.0 / PI;

                        // Calculate ending angle
                        double endAngle =
                            atan2(y3 - y1, x3 - x1) * 180.0 / PI;

                        // Convert negative angles to positive
                        if (startAngle < 0) startAngle += 360;
                        if (endAngle < 0) endAngle += 360;

                        // Ensure we move forward around the circle
                        if (endAngle <= startAngle) {
                            endAngle += 360;
                        }

                        arc(img, x1, y1, radius,
                            startAngle, endAngle,
                            255, 0, 0);
                    }

                    pointCount = 0;
                }
            }
        }

        // LINE TOOL
        else if (lineMode) {

            if (is_mouse_left_pressed()) {

                Position pos = get_mouse_pos();

                if (!firstPointSelected) {
                    startX = pos.x;
                    startY = pos.y;
                    firstPointSelected = true;
                }
                else {
                    line(img, startX, startY,
                        pos.x, pos.y,
                        255, 0, 0);

                    firstPointSelected = false;
                }
            }
        }

        // BRUSH TOOL
        else if (!tintMode && !shapeMode && !lineMode) {

            if (is_mouse_left_down()) {

                Position pos = get_mouse_pos();

                int dy = -2;

                while (dy <= 2) {
                    int dx = -2;

                    while (dx <= 2) {
                        set_pixel(img, pos.x + dx, pos.y + dy,
                            255, 255, 0);
                        dx++;
                    }

                    dy++;
                }
            }
        }
      } 

            return 0;
} 
/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/
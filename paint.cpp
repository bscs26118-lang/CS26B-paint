
#include "picture.h"
#include "helper.h"
#include <iostream>

using namespace std;

Picture img;

int main() {

    // Initialize a reasonably sized blue canvas
    init_picture(img, 800, 600, 30, 120, 220);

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

        // Paint while holding the left mouse button
        if (is_mouse_left_down()) {

            Position pos = get_mouse_pos();

            // Create a 5 x 5 brush
            int dy = -2;

            while (dy <= 2) {

                int dx = -2;

                while (dx <= 2) {

                    set_pixel(
                        img,
                        pos.x + dx,
                        pos.y + dy,
                        255, 255, 0
                    );

                    dx++;
                }

                dy++;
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
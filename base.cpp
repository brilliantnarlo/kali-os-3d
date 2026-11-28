#include "base.h"
#include <cstdlib>


void kali3D::Base::setPixel(const int x, const int y, const Color color) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    framebuffer[y * WIDTH + x] = color;
}


void kali3D::Base::clearBuffer(const Color color) {

    for (Color &pixel : framebuffer) {
        pixel = color;
    }
}


void kali3D::Base::drawLine(int x0, int y0, int x1, int y1, const Color color) {

    int dx = std::abs(x1 - x0);
    int dy = -std::abs(y1 - y0);

    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;

    int error = dx + dy;

    while (true) {

        setPixel(x0, y0, color);

        if (x0 == x1 && y0 == y1) {
            break;
        }

        int e2 = 2 * error;

        if (e2 >= dy) {
            error += dy;
            x0 += sx;
        }

        if (e2 <= dx) {
            error += dx;
            y0 += sy;
        }
    }
}

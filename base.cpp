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


kali3D::Point2D kali3D::Base::project(const Point3D& point) {

    return {
        WIDTH / 2.0f + point.x,
        HEIGHT / 2.0f - point.y
    };
}

void kali3D::Base::drawPoint3D(const Point3D& point, const Color color) {

    Point2D projected = projectOblique(point);

    setPixel(
        static_cast<int>(std::round(projected.x)),
        static_cast<int>(std::round(projected.y)),
        color
    );
}

void kali3D::Base::drawLine3D(
    const Point3D& a,
    const Point3D& b,
    const Color color
) {

    Point2D p0 = projectOblique(a);
    Point2D p1 = projectOblique(b);

    drawLine(
        static_cast<int>(std::round(p0.x)),
        static_cast<int>(std::round(p0.y)),
        static_cast<int>(std::round(p1.x)),
        static_cast<int>(std::round(p1.y)),
        color
    );
}

kali3D::Point2D kali3D::Base::projectOblique(
    const Point3D& point
) {

    constexpr float depthFactor = 0.5f;

    return {
        WIDTH / 2.0f + point.x + point.z * depthFactor,

        HEIGHT / 2.0f - point.y + point.z * depthFactor
    };
}
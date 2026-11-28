#ifndef BASE_H
#define BASE_H

#include <vector>

namespace kali3D {

    constexpr int WIDTH = 680;
    constexpr int HEIGHT = 420;

    struct Point2D {
        float x;
        float y;
    };

    struct Point3D {
        float x;
        float y;
        float z;
    };

    struct Vector3D {
        float x;
        float y;
        float z;
    };

    struct Color {
        int red;
        int green;
        int blue;
    };

    inline std::vector<Color> framebuffer(WIDTH * HEIGHT);

    class Base {

        public:
            void setPixel(const int x, const int y, const Color color);
            void clearBuffer(const Color color);
            void drawLine(int x0, int x1, int y0, int y1, const Color color);

    };
}

#endif
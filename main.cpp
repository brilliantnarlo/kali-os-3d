#include "main.h"
#include <windows.h>
#include <cstdint>
#include <vector>

namespace {
    BITMAPINFO bitmapInfo = {};
    std::vector<std::uint32_t> displayBuffer(kali3D::WIDTH * kali3D::HEIGHT);

    void prepareDisplayBuffer()
    {
        for (std::size_t i = 0; i < kali3D::framebuffer.size(); ++i)
        {
            const kali3D::Color& color = kali3D::framebuffer[i];
            displayBuffer[i] =
                (static_cast<std::uint32_t>(color.red) << 16) |
                (static_cast<std::uint32_t>(color.green) << 8) |
                static_cast<std::uint32_t>(color.blue);
        }
    }
}


int kali3D::Main::main(int argc, char** argv) {

    kali3D::Base graphics;

    graphics.clearBuffer({0, 0, 0});

    Point3D vertices[8] = {

    // Back face
    {-50, -50, -50},  // Vertex 0
    { 50, -50, -50},  // Vertex 1
    { 50,  50, -50},  // Vertex 2
    {-50,  50, -50},  // Vertex 3

    // Front face
    {-50, -50,  50},  // Vertex 4
    { 50, -50,  50},  // Vertex 5
    { 50,  50,  50},  // Vertex 6
    {-50,  50,  50}   // Vertex 7
};

    graphics.clearBuffer({0, 0, 0});

    for (int i = 0; i < 8; i++) {

        graphics.drawPoint3D(
            vertices[i],
            {255, 255, 255}
        );
    }

    Color white {255, 255, 255};

    graphics.drawLine3D(vertices[0], vertices[1], white);
    graphics.drawLine3D(vertices[1], vertices[2], white);
    graphics.drawLine3D(vertices[2], vertices[3], white);
    graphics.drawLine3D(vertices[3], vertices[0], white);

    graphics.drawLine3D(vertices[4], vertices[5], white);
    graphics.drawLine3D(vertices[5], vertices[6], white);
    graphics.drawLine3D(vertices[6], vertices[7], white);
    graphics.drawLine3D(vertices[7], vertices[4], white);

    graphics.drawLine3D(vertices[0], vertices[4], white);
    graphics.drawLine3D(vertices[1], vertices[5], white);
    graphics.drawLine3D(vertices[2], vertices[6], white);
    graphics.drawLine3D(vertices[3], vertices[7], white);
    

    return 0;
}


// -----------------------------------------
// Windows window procedure
// -----------------------------------------

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam)
{
    switch (message)
    {
        case WM_DESTROY:
        {
            PostQuitMessage(0);
            return 0;
        }

        case WM_PAINT:
        {
            PAINTSTRUCT paint;
            HDC hdc = BeginPaint(hwnd, &paint);

            prepareDisplayBuffer();

            RECT rect;
            GetClientRect(hwnd, &rect);

            int windowWidth  = rect.right - rect.left;
            int windowHeight = rect.bottom - rect.top;

            StretchDIBits(
                hdc,

                // Window destination
                0,
                0,
                windowWidth,
                windowHeight,

                // Our framebuffer
                0,
                0,
                kali3D::WIDTH,
                kali3D::HEIGHT,

                displayBuffer.data(),
                &bitmapInfo,

                DIB_RGB_COLORS,
                SRCCOPY
            );

            EndPaint(hwnd, &paint);

            return 0;
        }
    }

    return DefWindowProc(
        hwnd,
        message,
        wParam,
        lParam
    );
}


// -----------------------------------------
// Program entry point
// -----------------------------------------

int WINAPI WinMain(
    HINSTANCE instance,
    HINSTANCE,
    LPSTR,
    int) {
    // -----------------------------------------
    // Describe our pixel framebuffer to Windows
    // -----------------------------------------

    bitmapInfo = {};

    bitmapInfo.bmiHeader.biSize =
        sizeof(BITMAPINFOHEADER);

    bitmapInfo.bmiHeader.biWidth =
        kali3D::WIDTH;

    // Negative means:
    // framebuffer starts at top-left
    bitmapInfo.bmiHeader.biHeight =
        -kali3D::HEIGHT;

    bitmapInfo.bmiHeader.biPlanes =
        1;

    bitmapInfo.bmiHeader.biBitCount =
        32;

    bitmapInfo.bmiHeader.biCompression =
        BI_RGB;

    kali3D::Main app;
    app.main(0, nullptr);


    // -----------------------------------------
    // Create window class
    // -----------------------------------------

    WNDCLASS windowClass = {};

    windowClass.lpfnWndProc = WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName =
        "MyGraphicsEngineWindow";

    RegisterClass(&windowClass);


    // -----------------------------------------
    // Create window
    // -----------------------------------------

    HWND hwnd = CreateWindowEx(
        0,

        "MyGraphicsEngineWindow",

        "Kali Graphic Library",

        WS_OVERLAPPEDWINDOW,

        CW_USEDEFAULT,
        CW_USEDEFAULT,

        kali3D::WIDTH,
        kali3D::HEIGHT,

        nullptr,
        nullptr,

        instance,

        nullptr
    );

    if (hwnd == nullptr)
    {
        return 0;
    }


    ShowWindow(hwnd, SW_SHOW);


    // -----------------------------------------
    // Main application loop
    // -----------------------------------------

    MSG message = {};

    bool running = true;

    while (running)
    {
        // Handle Windows messages
        while (PeekMessage(
            &message,
            nullptr,
            0,
            0,
            PM_REMOVE))
        {
            if (message.message == WM_QUIT)
            {
                running = false;
            }

            TranslateMessage(&message);
            DispatchMessage(&message);
        }


        // ---------------------------------
        // OUR GRAPHICS ENGINE
        // ---------------------------------

        // Tell Windows:
        // framebuffer changed
        InvalidateRect(
            hwnd,
            nullptr,
            FALSE
        );

        UpdateWindow(hwnd);


        // Roughly 60 FPS
        Sleep(16);
    }

    return 0;
}

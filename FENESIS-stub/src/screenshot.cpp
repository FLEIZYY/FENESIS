#include "screenshot.h"
#include <windows.h>
#include <vector>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

bool SaveScreenshotAsPNG(const std::string& filename, int width, int height) {
    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBitmap = CreateCompatibleBitmap(hdcScreen, width, height);
    SelectObject(hdcMem, hBitmap);

    BitBlt(hdcMem, 0, 0, width, height, hdcScreen, 0, 0, SRCCOPY);

    BITMAPINFOHEADER bmiHeader = { 0 };
    bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmiHeader.biWidth = width;
    bmiHeader.biHeight = -height;
    bmiHeader.biPlanes = 1;
    bmiHeader.biBitCount = 24;
    bmiHeader.biCompression = BI_RGB;

    DWORD dwBmpSize = ((width * bmiHeader.biBitCount + 31) / 32) * 4 * height;
    std::vector<BYTE> pixels(dwBmpSize);

    GetDIBits(hdcMem, hBitmap, 0, height, pixels.data(), (BITMAPINFO*)&bmiHeader, DIB_RGB_COLORS);

    for (int i = 0; i < width * height; ++i) {
        std::swap(pixels[i * 3], pixels[i * 3 + 2]);
    }

    int result = stbi_write_png(filename.c_str(), width, height, 3, pixels.data(), width * 3);

    DeleteObject(hBitmap);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);

    return result != 0;
}
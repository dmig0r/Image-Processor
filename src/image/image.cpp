#include "image.h"

Image::Image(int width, int height) : width_(width), height_(height), pixels_(height, std::vector<Color>(width)) {
}

int Image::GetWidth() const {
    return width_;
}

int Image::GetHeight() const {
    return height_;
}

Color Image::GetPixel(int x, int y) const {
    int clamped_x = x;
    if (clamped_x < 0) {
        clamped_x = 0;
    }
    if (clamped_x >= width_) {
        clamped_x = width_ - 1;
    }

    int clamped_y = y;
    if (clamped_y < 0) {
        clamped_y = 0;
    }
    if (clamped_y >= height_) {
        clamped_y = height_ - 1;
    }

    return pixels_[clamped_y][clamped_x];
}

void Image::SetPixel(int x, int y, const Color &color) {
    if (x >= 0 && x < width_ && y >= 0 && y < height_) {
        pixels_[y][x] = color;
    }
}

#include "negative.h"

void NegativeFilter::Apply(Image& image) const {
    for (int y = 0; y < image.GetHeight(); ++y) {
        for (int x = 0; x < image.GetWidth(); ++x) {
            Color pixel = image.GetPixel(x, y);
            pixel.r = 1.0 - pixel.r;
            pixel.g = 1.0 - pixel.g;
            pixel.b = 1.0 - pixel.b;
            image.SetPixel(x, y, pixel);
        }
    }
}
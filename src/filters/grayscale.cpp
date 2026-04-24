#include "grayscale.h"

const double RED_SHIFT = 0.299;
const double GREEN_SHIFT = 0.587;
const double BLUE_SHIFT = 0.114;

void GrayscaleFilter::Apply(Image& image) const {
    for (int y = 0; y < image.GetHeight(); ++y) {
        for (int x = 0; x < image.GetWidth(); ++x) {
            Color pixel = image.GetPixel(x, y);
            double gray_value = RED_SHIFT * pixel.r + GREEN_SHIFT * pixel.g + BLUE_SHIFT * pixel.b;
            pixel.r = gray_value;
            pixel.g = gray_value;
            pixel.b = gray_value;

            image.SetPixel(x, y, pixel);
        }
    }
}

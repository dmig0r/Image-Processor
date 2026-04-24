#include "edge_detection.h"
#include "grayscale.h"

const double FOUR = 4.0;

EdgeDetectionFilter::EdgeDetectionFilter(double threshold)
    : MatrixFilter({{0.0, -1.0, 0.0}, {-1.0, FOUR, -1.0}, {0.0, -1.0, 0.0}}), threshold_(threshold) {
}

void EdgeDetectionFilter::Apply(Image &image) const {
    GrayscaleFilter grayscale;
    grayscale.Apply(image);
    MatrixFilter::Apply(image);
    for (int y = 0; y < image.GetHeight(); ++y) {
        for (int x = 0; x < image.GetWidth(); ++x) {
            Color pixel = image.GetPixel(x, y);
            if (pixel.r > threshold_) {
                image.SetPixel(x, y, Color(1.0, 1.0, 1.0));
            } else {
                image.SetPixel(x, y, Color(0.0, 0.0, 0.0));
            }
        }
    }
}

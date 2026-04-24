#include "pudge.h"
#include <cmath>

const double TWO = 2.0;

PudgeFilter::PudgeFilter(double radius, double strength) : radius_(radius), strength_(strength) {
}

void PudgeFilter::Apply(Image &image) const {
    int width = image.GetWidth();
    int height = image.GetHeight();
    Image result(width, height);
    double center_x = width / TWO;
    double center_y = height / TWO;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double dx = x - center_x;
            double dy = y - center_y;
            double distance = std::sqrt(dx * dx + dy * dy);
            if (distance < radius_ && distance > 0) {
                double normalized_dist = distance / radius_;
                double distortion = std::pow(normalized_dist, strength_);
                double src_x = center_x + dx * distortion;
                double src_y = center_y + dy * distortion;
                result.SetPixel(x, y, image.GetPixel(static_cast<int>(src_x), static_cast<int>(src_y)));
            } else {
                result.SetPixel(x, y, image.GetPixel(x, y));
            }
        }
    }

    image = result;
}

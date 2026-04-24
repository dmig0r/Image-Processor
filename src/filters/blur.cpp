#include "blur.h"
#include <cmath>

const double SMALL = 0.0001;
const double THREE = 3.0;
const double TWO = 2.0;

GaussianBlurFilter::GaussianBlurFilter(double sigma) : sigma_(sigma) {
}

std::vector<double> GaussianBlurFilter::GenerateWeights() const {
    if (sigma_ < SMALL) {
        return {1.0};
    }

    int radius = std::ceil(THREE * sigma_);
    int size = 2 * radius + 1;
    std::vector<double> weights(size);
    double sum = 0.0;

    for (int x = -radius; x <= radius; ++x) {
        double weight = std::exp(-(x * x) / (TWO * sigma_ * sigma_)) / (std::sqrt(TWO * M_PI) * sigma_);
        weights[x + radius] = weight;
        sum += weight;
    }
    for (int i = 0; i < size; ++i) {
        weights[i] /= sum;
    }

    return weights;
}

void GaussianBlurFilter::Apply(Image &image) const {
    if (sigma_ < SMALL) {
        return;
    }

    std::vector<double> weights = GenerateWeights();
    int radius = static_cast<int>(weights.size()) / 2;
    int width = image.GetWidth();
    int height = image.GetHeight();

    Image temp_image(width, height);
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double new_r = 0;
            double new_g = 0;
            double new_b = 0;

            for (int dx = -radius; dx <= radius; ++dx) {
                Color neighbor = image.GetPixel(x + dx, y);
                double weight = weights[dx + radius];

                new_r += neighbor.r * weight;
                new_g += neighbor.g * weight;
                new_b += neighbor.b * weight;
            }
            temp_image.SetPixel(x, y, Color(new_r, new_g, new_b));
        }
    }

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double new_r = 0;
            double new_g = 0;
            double new_b = 0;

            for (int dy = -radius; dy <= radius; ++dy) {
                Color neighbor = temp_image.GetPixel(x, y + dy);
                double weight = weights[dy + radius];

                new_r += neighbor.r * weight;
                new_g += neighbor.g * weight;
                new_b += neighbor.b * weight;
            }

            new_r = std::min(1.0, std::max(0.0, new_r));
            new_g = std::min(1.0, std::max(0.0, new_g));
            new_b = std::min(1.0, std::max(0.0, new_b));

            image.SetPixel(x, y, Color(new_r, new_g, new_b));
        }
    }
}

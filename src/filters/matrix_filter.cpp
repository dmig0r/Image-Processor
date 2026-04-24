#include "matrix_filter.h"

MatrixFilter::MatrixFilter(const std::vector<std::vector<double> > &matrix) : matrix_(matrix) {
}

void MatrixFilter::Apply(Image &image) const {
    Image result(image.GetWidth(), image.GetHeight());
    int offset = static_cast<int>(matrix_.size()) / 2;

    for (int y = 0; y < image.GetHeight(); ++y) {
        for (int x = 0; x < image.GetWidth(); ++x) {
            double new_r = 0.0;
            double new_g = 0.0;
            double new_b = 0.0;

            for (int my = 0; my < matrix_.size(); ++my) {
                for (int mx = 0; mx < matrix_[my].size(); ++mx) {
                    int neighbor_x = x + mx - offset;
                    int neighbor_y = y + my - offset;
                    Color neighbor_color = image.GetPixel(neighbor_x, neighbor_y);
                    double weight = matrix_[my][mx];
                    new_r += neighbor_color.r * weight;
                    new_g += neighbor_color.g * weight;
                    new_b += neighbor_color.b * weight;
                }
            }
            new_r = std::min(1.0, std::max(0.0, new_r));
            new_g = std::min(1.0, std::max(0.0, new_g));
            new_b = std::min(1.0, std::max(0.0, new_b));
            result.SetPixel(x, y, Color(new_r, new_g, new_b));
        }
    }
    image = result;
}

#include "sharpening.h"

const double FIVE = 5.0;

SharpeningFilter::SharpeningFilter() : MatrixFilter({{0.0, -1.0, 0.0}, {-1.0, FIVE, -1.0}, {0.0, -1.0, 0.0}}) {
}

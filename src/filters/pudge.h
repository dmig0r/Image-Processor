#pragma once

#include "filter.h"

class PudgeFilter : public Filter {
public:
    PudgeFilter(double radius, double strength);

    void Apply(Image &image) const override;

private:
    double radius_;
    double strength_;
};

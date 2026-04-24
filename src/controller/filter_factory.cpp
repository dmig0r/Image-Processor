#include "filter_factory.h"

#include "../filters/crop.h"
#include "../filters/grayscale.h"
#include "../filters/negative.h"
#include "../filters/sharpening.h"
#include "../filters/edge_detection.h"
#include "../filters/blur.h"
#include "../filters/pudge.h"

FilterFactory::FilterFactory() {
    creators_["crop"] = [](const std::vector<std::string>& params) {
        if (params.size() != 2) {
            throw std::invalid_argument("Crop filter requires exactly 2 parameters (width height).");
        }
        try {
            int width = std::stoi(params[0]);
            int height = std::stoi(params[1]);
            return std::make_unique<CropFilter>(width, height);
        } catch (...) {
            throw std::invalid_argument("Invalid parameters for crop filter. Expected integers.");
        }
    };
    creators_["gs"] = [](const std::vector<std::string>& params) {
        if (!params.empty()) {
            throw std::invalid_argument("Grayscale filter does not take any parameters.");
        }
        return std::make_unique<GrayscaleFilter>();
    };
    creators_["neg"] = [](const std::vector<std::string>& params) {
        if (!params.empty()) {
            throw std::invalid_argument("Negative filter does not take any parameters.");
        }
        return std::make_unique<NegativeFilter>();
    };
    creators_["blur"] = [](const std::vector<std::string>& params) {
        if (params.size() != 1) {
            throw std::invalid_argument("Blur filter requires exactly 1 parameter (sigma).");
        }
        try {
            double sigma = std::stod(params[0]);
            return std::make_unique<GaussianBlurFilter>(sigma);
        } catch (...) {
            throw std::invalid_argument("Invalid parameter for blur filter. Expected a number.");
        }
    };
    creators_["sharp"] = [](const std::vector<std::string>& params) {
        if (!params.empty()) {
            throw std::invalid_argument("Sharpening filter does not take any parameters.");
        }
        return std::make_unique<SharpeningFilter>();
    };
    creators_["edge"] = [](const std::vector<std::string>& params) {
        if (params.size() != 1) {
            throw std::invalid_argument("Edge filter requires exactly 1 parameter (threshold).");
        }
        try {
            double threshold = std::stod(params[0]);
            return std::make_unique<EdgeDetectionFilter>(threshold);
        } catch (...) {
            throw std::invalid_argument("Invalid parameter for edge filter. Expected a number.");
        }
    };
    creators_["pudge"] = [](const std::vector<std::string>& params) {
        if (params.size() != 2) {
            throw std::invalid_argument("Pudge filter requires exactly 2 parameters (radius strength).");
        }
        try {
            double radius = std::stod(params[0]);
            double strength = std::stod(params[1]);
            return std::make_unique<PudgeFilter>(radius, strength);
        } catch (...) {
            throw std::invalid_argument("Invalid parameters for pudge filter. Expected numbers.");
        }
    };
}

std::unique_ptr<Filter> FilterFactory::CreateFilter(const FilterDescription& desc) const {
    auto it = creators_.find(desc.name);
    if (it == creators_.end()) {
        throw std::invalid_argument("Unknown filter: " + desc.name);
    }
    return it->second(desc.params);
}
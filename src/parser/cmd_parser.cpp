#include "cmd_parser.h"
#include <iostream>

CmdParser::CmdParser(int argc, char **argv) {
    if (argc == 1) {
        help_requested_ = true;
        return;
    }
    if (argc < 3) {
        throw std::invalid_argument("Not enough arguments. Expected input and output files.");
    }
    input_path_ = argv[1];
    output_path_ = argv[2];
    for (int i = 3; i < argc; ++i) {
        std::string current_arg = argv[i];
        if (!current_arg.empty() && current_arg[0] == '-') {
            FilterDescription desc;
            desc.name = current_arg.substr(1);
            filters_.push_back(desc);
        } else {
            if (filters_.empty()) {
                throw std::invalid_argument("Found filter parameter without filter name: " + current_arg);
            }
            filters_.back().params.push_back(current_arg);
        }
    }
}

std::string CmdParser::GetInputPath() const {
    return input_path_;
}

std::string CmdParser::GetOutputPath() const {
    return output_path_;
}

const std::vector<FilterDescription> &CmdParser::GetFilters() const {
    return filters_;
}

bool CmdParser::IsHelpRequested() const {
    return help_requested_;
}

void CmdParser::PrintHelp() {
    std::cout << "Image Processor\n";
    std::cout << "Usage:\n";
    std::cout << "  image_processor {input} {output} [-filter1 param1 ...] [-filter2 ...]\n\n";
    std::cout << "Available filters:\n";
    std::cout << "  -crop width height   : Crop image to given width and height\n";
    std::cout << "  -gs                  : Convert to grayscale\n";
    std::cout << "  -neg                 : Convert to negative\n";
    std::cout << "  -sharp               : Apply sharpening\n";
    std::cout << "  -edge threshold      : Apply edge detection\n";
    std::cout << "  -blur sigma          : Apply Gaussian blur\n";
    std::cout << "  -pudge radius force  : Apply Pudge distortion (fisheye)\n";
}

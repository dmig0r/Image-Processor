#pragma once

#include <string>
#include <vector>
#include <stdexcept>

struct FilterDescription {
    std::string name;
    std::vector<std::string> params;
};

class CmdParser {
public:
    CmdParser(int argc, char **argv);

    std::string GetInputPath() const;

    std::string GetOutputPath() const;

    const std::vector<FilterDescription> &GetFilters() const;

    static void PrintHelp();

    bool IsHelpRequested() const;

private:
    std::string input_path_;
    std::string output_path_;
    std::vector<FilterDescription> filters_;
    bool help_requested_ = false;
};

#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <functional>
#include <stdexcept>

#include "../filters/filter.h"
#include "../parser/cmd_parser.h"

class FilterFactory {
public:
    using FilterCreator = std::function<std::unique_ptr<Filter>(const std::vector<std::string>&)>;
    FilterFactory();
    std::unique_ptr<Filter> CreateFilter(const FilterDescription& desc) const;

private:
    std::unordered_map<std::string, FilterCreator> creators_;
};
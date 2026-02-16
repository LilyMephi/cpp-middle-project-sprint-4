#include <unistd.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <flat_set>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <utility>
#include <variant>
#include <vector>

#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"

namespace analyzer {

namespace rv = std::ranges::views;
namespace rs = std::ranges;

std::vector<std::pair<const function::Function, metric::MetricResults>>
AnalyseFunctions(const std::vector<std::string> &files, const analyzer::metric::MetricExtractor &metric_extractor) {

    function::FunctionExtractor f;
    using pair_func_metric = std::pair<const function::Function, metric::MetricResults>;

    auto all_pairs = std::vector<pair_func_metric>{};
    std::ranges::for_each(files, [&](const auto &file_name) {
        file::File file(file_name);
        std::ranges::for_each(f.Get(file), [&](const auto &func) { all_pairs.emplace_back(func, metric_extractor.Get(func)); });
    });

    return all_pairs;
}

}  // namespace analyzer
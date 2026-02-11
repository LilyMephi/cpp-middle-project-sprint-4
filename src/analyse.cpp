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

    std::flat_set<function::Function, function::CompFunc> functions;
    function::FunctionExtractor f;

    for (const auto &file_name : files) {
        file::File file(file_name);
        const auto &funcs = f.Get(file);
        functions.insert(funcs.begin(), funcs.end());
    }

    std::vector<std::pair<const function::Function, metric::MetricResults>> res;
    res.reserve(functions.size());
    std::ranges::transform(functions, std::back_inserter(res), [&](const function::Function &func) {
        return std::make_pair(func, metric_extractor.Get(func));
    });
    return res;
}

}  // namespace analyzer
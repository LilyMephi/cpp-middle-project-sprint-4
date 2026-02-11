

#include "metric_accumulator_impl/categorical_accumulator.hpp"
#include "file.hpp"
#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <print>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

#include "analyse.hpp"
#include "cmd_options.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"
#include "metric_accumulator_impl/accumulators.hpp"
#include "metric_impl/code_lines_count.hpp"
#include "metric_impl/metrics.hpp"

#include "metric_impl/cyclomatic_complexity.hpp"

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(TestCategoricalAccumulator, NamingStyleMetric) {
    using namespace analyzer::metric::metric_impl;
    analyzer::metric::MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CyclomaticComplexityMetric>());
    metric_extractor.RegisterMetric(std::make_unique<CodeLinesCountMetric>());
    metric_extractor.RegisterMetric(std::make_unique<NamingStyleMetric>());
    metric_extractor.RegisterMetric(std::make_unique<CountParametersMetric>());

    auto analysis = analyzer::AnalyseFunctions(
        {"../src/metric_impl/tests/files/if.py", "../src/metric_accumulator_impl/files/exceptions.py",
         "../src/metric_accumulator_impl/files/"
         "many_parameters.py",
         "../src/metric_accumulator_impl/files/many_lines.py", "../src/metric_accumulator_impl/files/loops.py"},
        metric_extractor);

    analyzer::metric_accumulator::MetricsAccumulator accumulator;
    using namespace analyzer::metric_accumulator::metric_accumulator_impl;
    ;
    accumulator.RegisterAccumulator(NamingStyleMetric::kName, std::make_unique<CategoricalAccumulator>());

    auto accumulated_analysis = [](const auto &accumulator) {
        auto &cc_acc_metric =
            accumulator.template GetFinalizedAccumulator<CategoricalAccumulator>(NamingStyleMetric::kName);
        std::ranges::for_each(cc_acc_metric.Get(), [](const auto &elem) {
            EXPECT_TRUE(elem.first == "Unknown" || elem.first == "Camel Case" || elem.first == "Snake Case" ||
                        elem.first == "Lower Case" || elem.first == "Pascal Case");
        });
    };

    auto analysis_by_files = analyzer::SplitByFiles(analysis);

    std::ranges::for_each(analysis_by_files, [&accumulator, &accumulated_analysis](const auto &analy) {
        analyzer::AccumulateFunctionAnalysis(analy, accumulator);
        accumulated_analysis(accumulator);
        accumulator.ResetAccumulators();
    });

    auto analysis_by_classes = analyzer::SplitByClasses(analysis);

    std::ranges::for_each(analysis_by_classes, [&accumulator, &accumulated_analysis](const auto &analy) {
        analyzer::AccumulateFunctionAnalysis(analy, accumulator);
        accumulated_analysis(accumulator);
        accumulator.ResetAccumulators();
    });

    analyzer::AccumulateFunctionAnalysis(analysis, accumulator);
    accumulated_analysis(accumulator);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test

#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <unistd.h>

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
#include <string>
#include <variant>
#include <vector>

#include "analyse.hpp"
#include "cmd_options.hpp"
#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"
#include "metric_accumulator_impl/accumulators.hpp"
#include "metric_impl/code_lines_count.hpp"
#include "metric_impl/cyclomatic_complexity.hpp"
#include "metric_impl/metrics.hpp"

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(TestSumAverageAccumulator, CodeLinesCountMetric) {
    using namespace analyzer::metric::metric_impl;
    analyzer::metric::MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CodeLinesCountMetric>());

    auto analysis = analyzer::AnalyseFunctions(
        {"../src/metric_impl/tests/files/if.py", "../src/metric_accumulator_impl/files/exceptions.py",
         "../src/metric_accumulator_impl/files/"
         "many_parameters.py",
         "../src/metric_accumulator_impl/files/many_lines.py", "../src/metric_accumulator_impl/files/loops.py"},
        metric_extractor);

    analyzer::metric_accumulator::MetricsAccumulator accumulator;
    using namespace analyzer::metric_accumulator::metric_accumulator_impl;
    ;
    accumulator.RegisterAccumulator(CodeLinesCountMetric::kName, std::make_unique<SumAverageAccumulator>());
    std::vector<int> res_sum = {3, 7, 1, 11, 6, 28};
    std::vector<float> res_average = {3.0, 7.0, 1.0, 11.0, 6.0, 5.6};
    int i = 0, y = 0 ;
    auto accumulated_analysis = [&](const auto &accumulator) {
        auto &cc_acc_metric =
            accumulator.template GetFinalizedAccumulator<SumAverageAccumulator>(CodeLinesCountMetric::kName);
        EXPECT_EQ(cc_acc_metric.Get().sum, res_sum[i++]);
        EXPECT_NEAR(cc_acc_metric.Get().average, res_average[y++], 0.01);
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

TEST(TestSumAverageAccumulator, CountParametersMetric) {
    using namespace analyzer::metric::metric_impl;
    analyzer::metric::MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CountParametersMetric>());

    auto analysis = analyzer::AnalyseFunctions(
        {"../src/metric_impl/tests/files/if.py", "../src/metric_accumulator_impl/files/exceptions.py",
         "../src/metric_accumulator_impl/files/"
         "many_parameters.py",
         "../src/metric_accumulator_impl/files/many_lines.py", "../src/metric_accumulator_impl/files/loops.py"},
        metric_extractor);

    analyzer::metric_accumulator::MetricsAccumulator accumulator;
    using namespace analyzer::metric_accumulator::metric_accumulator_impl;
    accumulator.RegisterAccumulator(CountParametersMetric::kName, std::make_unique<SumAverageAccumulator>());
    std::vector<int> res_sum = {1, 0, 5, 0, 1, 7};
    std::vector<float> res_average = {1.0, 0.0, 5.0, 0.0, 1.0, 1.4};
    int i = 0, y = 0 ;
    auto accumulated_analysis = [&](const auto &accumulator) {
        auto &cc_acc_metric =
            accumulator.template GetFinalizedAccumulator<SumAverageAccumulator>(CountParametersMetric::kName);
        EXPECT_EQ(cc_acc_metric.Get().sum, res_sum[i++]);
        EXPECT_NEAR(cc_acc_metric.Get().average, res_average[y++], 0.01);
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

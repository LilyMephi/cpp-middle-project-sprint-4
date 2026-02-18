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

// Fixture для параметризованных тестов
class SumAverageAccumulatorTest : public ::testing::TestWithParam<std::string> {
protected:
    void SetUp() override {
        metric_extractor_ = std::make_unique<analyzer::metric::MetricExtractor>();
        accumulator_ = std::make_unique<analyzer::metric_accumulator::MetricsAccumulator>();
        
        using namespace analyzer::metric_accumulator::metric_accumulator_impl;
        metric_name_ = GetParam();
        accumulator_->RegisterAccumulator(metric_name_, 
            std::make_unique<SumAverageAccumulator>());
    }

    std::unique_ptr<analyzer::metric::MetricExtractor> metric_extractor_;
    std::unique_ptr<analyzer::metric_accumulator::MetricsAccumulator> accumulator_;
    std::string metric_name_;
    
    const std::vector<std::string> test_files_ = {
        "../src/metric_impl/tests/files/if.py", 
        "../src/metric_accumulator_impl/files/exceptions.py",
        "../src/metric_accumulator_impl/files/many_parameters.py",
        "../src/metric_accumulator_impl/files/many_lines.py", 
        "../src/metric_accumulator_impl/files/loops.py"
    };
    
    std::pair<std::vector<int>, std::vector<float>> GetExpectedResults(const std::string& metric_name) {
        if (metric_name == analyzer::metric::metric_impl::CodeLinesCountMetric::kName) {
            return {{3, 7, 1, 11, 6, 28}, {3.0f, 7.0f, 1.0f, 11.0f, 6.0f, 5.6f}};
        } else {
            return {{1, 0, 5, 0, 1, 7}, {1.0f, 0.0f, 5.0f, 0.0f, 1.0f, 1.4f}};
        }
    }
};

// Тестовый случай для одного набора анализа
TEST_P(SumAverageAccumulatorTest, SumAndAverageAnalysis) {
    using namespace analyzer::metric::metric_impl;
    
    // Регистрируем нужную метрику в зависимости от параметра
    if (metric_name_ == CodeLinesCountMetric::kName) {
        metric_extractor_->RegisterMetric(std::make_unique<CodeLinesCountMetric>());
    } else {
        metric_extractor_->RegisterMetric(std::make_unique<CountParametersMetric>());
    }
    
    auto analysis = analyzer::AnalyseFunctions(test_files_, *metric_extractor_);
    auto [expected_sum, expected_average] = GetExpectedResults(metric_name_);
    int sum_index = 0, avg_index = 0;
    
    auto check_accumulator = [&](const auto& acc) {
        auto& sum_avg_acc = acc.template GetFinalizedAccumulator<SumAverageAccumulator>(metric_name_);
        EXPECT_EQ(sum_avg_acc.Get().sum, expected_sum[sum_index++]);
        EXPECT_NEAR(sum_avg_acc.Get().average, expected_average[avg_index++], 0.01f);
    };
    
    // Тестируем по файлам
    auto analysis_by_files = analyzer::SplitByFiles(analysis);
    std::ranges::for_each(analysis_by_files, [&](const auto& analy) {
        analyzer::AccumulateFunctionAnalysis(analy, *accumulator_);
        check_accumulator(*accumulator_);
        accumulator_->ResetAccumulators();
    });
    
    // Тестируем по классам  
    auto analysis_by_classes = analyzer::SplitByClasses(analysis);
    std::ranges::for_each(analysis_by_classes, [&](const auto& analy) {
        analyzer::AccumulateFunctionAnalysis(analy, *accumulator_);
        check_accumulator(*accumulator_);
        accumulator_->ResetAccumulators();
    });
    
    // Тестируем весь анализ целиком
    accumulator_->ResetAccumulators();
    analyzer::AccumulateFunctionAnalysis(analysis, *accumulator_);
    check_accumulator(*accumulator_);
}

// Инстанциация тестовой группы с параметрами
INSTANTIATE_TEST_SUITE_P(
    SumAverageAccumulatorMetrics,
    SumAverageAccumulatorTest,
    ::testing::Values(
        analyzer::metric::metric_impl::CodeLinesCountMetric::kName,
        analyzer::metric::metric_impl::CountParametersMetric::kName
    ),
    [](const testing::TestParamInfo<std::string>& info) {
        return info.param == analyzer::metric::metric_impl::CodeLinesCountMetric::kName 
            ? "CodeLinesCount" : "CountParameters";
    }
);

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test

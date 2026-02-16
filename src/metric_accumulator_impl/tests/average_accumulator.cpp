#include "metric_accumulator_impl/average_accumulator.hpp"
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

#include <gtest/gtest.h>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

// Fixture для параметризованных тестов
class AverageAccumulatorTest : public ::testing::TestWithParam<std::string> {
protected:
    void SetUp() override {
        metric_extractor_ = std::make_unique<analyzer::metric::MetricExtractor>();
        accumulator_ = std::make_unique<analyzer::metric_accumulator::MetricsAccumulator>();
        
        using namespace analyzer::metric_accumulator::metric_accumulator_impl;
        metric_name_ = GetParam();
        accumulator_->RegisterAccumulator(metric_name_, 
            std::make_unique<AverageAccumulator>());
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
    
    std::vector<float> GetExpectedResults(const std::string& metric_name) {
        if (metric_name == analyzer::metric::metric_impl::CountParametersMetric::kName) {
            return {1.0f, 0.0f, 5.0f, 0.0f, 1.0f, 1.4f};
        } else {
            return {2.0f, 4.0f, 2.0f, 2.0f, 4.0f, 2.8f};
        }
    }
};

// Тестовый случай для одного набора анализа
TEST_P(AverageAccumulatorTest, ByFilesAndClasses) {
    using namespace analyzer::metric::metric_impl;
    
    // Регистрируем нужную метрику в зависимости от параметра
    if (metric_name_ == CountParametersMetric::kName) {
        metric_extractor_->RegisterMetric(std::make_unique<CountParametersMetric>());
    } else {
        metric_extractor_->RegisterMetric(std::make_unique<CyclomaticComplexityMetric>());
    }
    
    auto analysis = analyzer::AnalyseFunctions(test_files_, *metric_extractor_);
    std::vector<float> expected = GetExpectedResults(metric_name_);
    int result_index = 0;
    
    auto check_accumulator = [&](const auto& acc) {
        auto& avg_acc = acc.template GetFinalizedAccumulator<AverageAccumulator>(metric_name_);
        EXPECT_NEAR(avg_acc.Get(), expected[result_index++], 0.01f);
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
    AverageAccumulatorMetrics,
    AverageAccumulatorTest,
    ::testing::Values(
        analyzer::metric::metric_impl::CountParametersMetric::kName,
        analyzer::metric::metric_impl::CyclomaticComplexityMetric::kName
    ),
    [](const testing::TestParamInfo<std::string>& info) {
        return info.param == analyzer::metric::metric_impl::CountParametersMetric::kName 
            ? "CountParameters" : "CyclomaticComplexity";
    }
);

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test
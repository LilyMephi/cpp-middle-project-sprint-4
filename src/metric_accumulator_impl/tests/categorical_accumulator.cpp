#include "metric_accumulator_impl/categorical_accumulator.hpp"
#include "file.hpp"
#include <gtest/gtest.h>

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
#include "metric_impl/cyclomatic_complexity.hpp"
#include "metric_impl/metrics.hpp"

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

// Fixture для параметризованных тестов
class CategoricalAccumulatorTest : public ::testing::TestWithParam<std::string> {
protected:
    void SetUp() override {
        metric_extractor_ = std::make_unique<analyzer::metric::MetricExtractor>();
        accumulator_ = std::make_unique<analyzer::metric_accumulator::MetricsAccumulator>();
        
        using namespace analyzer::metric_accumulator::metric_accumulator_impl;
        metric_name_ = GetParam();
        accumulator_->RegisterAccumulator(metric_name_, 
            std::make_unique<CategoricalAccumulator>());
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
    
    std::vector<std::string> GetExpectedResults() {
        return {"Camel Case", "Unknown", "Snake Case", "Lower Case",
                "Pascal Case", "Pascal Case", "Lower Case", "Snake Case",
                "Unknown", "Camel Case"};
    }
};

// Тестовый случай для одного набора анализа
TEST_P(CategoricalAccumulatorTest, NamingStyleAnalysis) {
    using namespace analyzer::metric::metric_impl;
    
    // Регистрируем метрику NamingStyleMetric
    metric_extractor_->RegisterMetric(std::make_unique<NamingStyleMetric>());
    
    auto analysis = analyzer::AnalyseFunctions(test_files_, *metric_extractor_);
    std::vector<std::string> expected = GetExpectedResults();
    int result_index = 0;
    
    auto check_accumulator = [&](const auto& acc) {
        auto& cat_acc = acc.template GetFinalizedAccumulator<CategoricalAccumulator>(metric_name_);
        std::ranges::for_each(cat_acc.Get(), [&](const auto& elem) {
            EXPECT_EQ(elem.first, expected[result_index++]);
        });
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
    CategoricalAccumulatorMetrics,
    CategoricalAccumulatorTest,
    ::testing::Values(analyzer::metric::metric_impl::NamingStyleMetric::kName),
    [](const testing::TestParamInfo<std::string>& info) {
        return "NamingStyle";
    }
);

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test

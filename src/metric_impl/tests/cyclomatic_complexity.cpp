#include "metric_impl/cyclomatic_complexity.hpp"

#include "analyse.hpp"
#include <flat_set>
#include <gtest/gtest.h>

using Type = std::vector<std::pair<analyzer::function::Function, analyzer::metric::MetricResults>>;
namespace analyzer::metric::metric_impl {
TEST(CyclomaticComplexityMetric, match_case) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CyclomaticComplexityMetric>());
    auto analysis = AnalyseFunctions({"../src/metric_impl/tests/files/match_case.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 4);
    }
}

TEST(CyclomaticComplexityMetric, Loops) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CyclomaticComplexityMetric>());
    Type analysis = AnalyseFunctions({"../src/metric_impl/tests/files/loops.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 4);
    }
}

TEST(CyclomaticComplexityMetric, If) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CyclomaticComplexityMetric>());
    decltype(auto) analysis = AnalyseFunctions({"../src/metric_impl/tests/files/if.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 2);
    }
}

}  // namespace analyzer::metric::metric_impl

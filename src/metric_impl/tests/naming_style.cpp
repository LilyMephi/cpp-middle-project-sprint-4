#include "metric_impl/naming_style.hpp"
#include "analyse.hpp"
#include <flat_set>
#include <gtest/gtest.h>

using Type = std::vector<std::pair<analyzer::function::Function, analyzer::metric::MetricResults>>;
namespace analyzer::metric::metric_impl {

TEST(NamingStyleMetric, ternary) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<NamingStyleMetric>());
    auto analysis = AnalyseFunctions({"../src/metric_impl/tests/files/ternary.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<std::string>(metrics[0].value), "Unknown");
    }
}

TEST(NamingStyleMetric, Simple) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<NamingStyleMetric>());
    Type analysis = AnalyseFunctions({"../src/metric_impl/tests/files/simple.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<std::string>(metrics[0].value), "Snake Case");
    }
}

TEST(NamingStyleMetric, exeptions) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<NamingStyleMetric>());
    Type analysis = AnalyseFunctions({"../src/metric_impl/tests/files/exceptions.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<std::string>(metrics[0].value), "Unknown");
    }
}

}  // namespace analyzer::metric::metric_impl

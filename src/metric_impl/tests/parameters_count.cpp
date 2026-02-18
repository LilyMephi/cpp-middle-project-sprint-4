#include "metric_impl/parameters_count.hpp"
#include "analyse.hpp"
#include <flat_set>
#include <gtest/gtest.h>

using Type = std::vector<std::pair<analyzer::function::Function, analyzer::metric::MetricResults>>;
namespace analyzer::metric::metric_impl {

TEST(CountParametersMetric, ternary) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CountParametersMetric>());
    auto analysis = AnalyseFunctions({"../src/metric_impl/tests/files/ternary.py"},
                                     const_cast<MetricExtractor &>(metric_extractor));

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 1);
    }
}

TEST(CountParametersMetric, Simple) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CountParametersMetric>());
    Type analysis = AnalyseFunctions({"../src/metric_impl/tests/files/simple.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 0);
    }
}

TEST(CountParametersMetric, many_parameters) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CountParametersMetric>());
    Type analysis = AnalyseFunctions({"../src/metric_impl/tests/files/many_parameters.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 5);
    }
}

}  // namespace analyzer::metric::metric_impl

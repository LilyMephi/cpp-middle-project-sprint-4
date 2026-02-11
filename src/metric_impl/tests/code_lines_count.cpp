#include "metric_impl/code_lines_count.hpp"
#include "analyse.hpp"
#include "cmd_options.hpp"
#include <flat_set>
#include <gtest/gtest.h>
using Type = std::vector<std::pair<analyzer::function::Function, analyzer::metric::MetricResults>>;
namespace analyzer::metric::metric_impl {

TEST(CodeLinesCountMetric, Comments) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CodeLinesCountMetric>());
    auto analysis = AnalyseFunctions({"../src/metric_impl/tests/files/comments.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 3);
    }
}

TEST(CodeLinesCountMetric, Simple) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CodeLinesCountMetric>());
    Type analysis = AnalyseFunctions({"../src/metric_impl/tests/files/simple.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 5);
    }
}

TEST(CodeLinesCountMetric, ManyLines) {
    MetricExtractor metric_extractor;
    metric_extractor.RegisterMetric(std::make_unique<CodeLinesCountMetric>());
    Type analysis = AnalyseFunctions({"../src/metric_impl/tests/files/many_lines.py"}, metric_extractor);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), 11);
    }
}

}  // namespace analyzer::metric::metric_impl
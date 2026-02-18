#include "metric_impl/code_lines_count.hpp"
#include "analyse.hpp"
#include "cmd_options.hpp"
#include <flat_set>
#include <gtest/gtest.h>
using Type = std::vector<std::pair<analyzer::function::Function, analyzer::metric::MetricResults>>;
namespace analyzer::metric::metric_impl {

struct CodeLinesCountParam {
    std::string test_file;
    int expected_lines;
};

class CodeLinesCountMetricTest : public testing::TestWithParam<CodeLinesCountParam> {
protected:
    void SetUp() override {
        metric_extractor_ = std::make_unique<MetricExtractor>();
        metric_extractor_->RegisterMetric(std::make_unique<CodeLinesCountMetric>());
    }

    std::unique_ptr<MetricExtractor> metric_extractor_;
};

TEST_P(CodeLinesCountMetricTest, CodeLinesCount) {
    auto analysis = AnalyseFunctions({GetParam().test_file}, *metric_extractor_);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), GetParam().expected_lines);
    }
}

INSTANTIATE_TEST_SUITE_P(CodeLinesCountTests, CodeLinesCountMetricTest,
                         testing::Values(CodeLinesCountParam{"../src/metric_impl/tests/files/comments.py", 3},
                                         CodeLinesCountParam{"../src/metric_impl/tests/files/simple.py", 5},
                                         CodeLinesCountParam{"../src/metric_impl/tests/files/many_lines.py", 11},
                                         CodeLinesCountParam{"../src/metric_impl/tests/files/match_case.py", 7},
                                         CodeLinesCountParam{"../src/metric_impl/tests/files/loops.py", 6 },
                                         CodeLinesCountParam{"../src/metric_impl/tests/files/if.py", 3})

);

}  // namespace analyzer::metric::metric_impl

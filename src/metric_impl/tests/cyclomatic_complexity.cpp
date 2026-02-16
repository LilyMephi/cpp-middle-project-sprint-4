//
#include "metric_impl/cyclomatic_complexity.hpp"
#include "analyse.hpp"
#include <flat_set>
#include <gtest/gtest.h>

using Type = std::vector<std::pair<analyzer::function::Function, analyzer::metric::MetricResults>>;
namespace analyzer::metric::metric_impl {

struct CyclomaticComplexityParam {
    std::string test_file;
    int expected_complexity;
};

class CyclomaticComplexityMetricTest : public testing::TestWithParam<CyclomaticComplexityParam> {
protected:
    void SetUp() override {
        metric_extractor_ = std::make_unique<MetricExtractor>();
        metric_extractor_->RegisterMetric(std::make_unique<CyclomaticComplexityMetric>());
    }

    std::unique_ptr<MetricExtractor> metric_extractor_;
};

TEST_P(CyclomaticComplexityMetricTest, CyclomaticComplexity) {
    auto analysis = AnalyseFunctions({GetParam().test_file}, *metric_extractor_);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<int>(metrics[0].value), GetParam().expected_complexity);
    }
}

INSTANTIATE_TEST_SUITE_P(CyclomaticComplexityTests, CyclomaticComplexityMetricTest,
                         testing::Values(CyclomaticComplexityParam{"../src/metric_impl/tests/files/match_case.py", 4},
                                         CyclomaticComplexityParam{"../src/metric_impl/tests/files/loops.py", 4},
                                         CyclomaticComplexityParam{"../src/metric_impl/tests/files/if.py", 2},
                                         CyclomaticComplexityParam{"../src/metric_impl/tests/files/comments.py", 1},
                                         CyclomaticComplexityParam{"../src/metric_impl/tests/files/simple.py", 2},
                                         CyclomaticComplexityParam{"../src/metric_impl/tests/files/many_lines.py", 2}));

}  // namespace analyzer::metric::metric_impl

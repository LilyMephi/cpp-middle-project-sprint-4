#include "metric_impl/naming_style.hpp"
#include "analyse.hpp"
#include <flat_set>
#include <gtest/gtest.h>

using Type = std::vector<std::pair<analyzer::function::Function, analyzer::metric::MetricResults>>;
namespace analyzer::metric::metric_impl {

struct NamingStyleParam {
    std::string test_file;
    std::string expected_style;
};

class NamingStyleMetricTest : public testing::TestWithParam<NamingStyleParam> {
protected:
    void SetUp() override {
        metric_extractor_ = std::make_unique<MetricExtractor>();
        metric_extractor_->RegisterMetric(std::make_unique<NamingStyleMetric>());
    }

    std::unique_ptr<MetricExtractor> metric_extractor_;
};

TEST_P(NamingStyleMetricTest, NamingStyle) {
    auto analysis = AnalyseFunctions({GetParam().test_file}, *metric_extractor_);

    ASSERT_FALSE(analysis.empty());
    for (const auto &[func, metrics] : analysis) {
        EXPECT_EQ(std::get<std::string>(metrics[0].value), GetParam().expected_style);
    }
}

INSTANTIATE_TEST_SUITE_P(NamingStyleTests, NamingStyleMetricTest,
                         testing::Values(NamingStyleParam{"../src/metric_impl/tests/files/ternary.py", "Unknown"},
                                         NamingStyleParam{"../src/metric_impl/tests/files/simple.py", "Snake Case"},
                                         NamingStyleParam{"../src/metric_impl/tests/files/exceptions.py", "Unknown"}));

}  // namespace analyzer::metric::metric_impl

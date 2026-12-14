#include <gtest/gtest.h>

#include <trace/analysis/stats/FoldsOfCoverage.hpp>
#include <trace/risesets/AccessArray.hpp>

using namespace astrea;
using namespace trace;

using mp_units::si::unit_symbols::s;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(FoldsOfCoverageTest, ConstructorBuildsFoldsAndStats)
{
    AccessArray accesses;
    accesses[1, 10] = RiseSetArray({ 0.0 * s, 10.0 * s, 20.0 * s, 30.0 * s });
    accesses[2, 10] = RiseSetArray({ 5.0 * s, 15.0 * s, 25.0 * s, 35.0 * s });
    accesses[3, 20] = RiseSetArray({ 0.0 * s, 5.0 * s });

    const FoldsOfCoverage folds(accesses, 40.0 * s);

    ASSERT_NO_THROW(folds.get_stats(10));
    ASSERT_NO_THROW(folds.get_stats(20));
    ASSERT_GE(folds.get_stats(10).max, 1.0);
    ASSERT_GE(folds.get_stats(10).avg, 0.0);
}

TEST(FoldsOfCoverageTest, IteratorCoverage)
{
    AccessArray accesses;
    accesses[1, 10] = RiseSetArray({ 0.0 * s, 10.0 * s });
    accesses[2, 20] = RiseSetArray({ 0.0 * s, 5.0 * s });

    const FoldsOfCoverage folds(accesses, 10.0 * s);

    std::size_t nReceivers = 0;
    for (const auto& [id, foldVec] : folds) {
        (void)id;
        (void)foldVec;
        ++nReceivers;
    }

    ASSERT_EQ(nReceivers, 2);
}

TEST(FoldsOfCoverageTest, MissingIdThrows)
{
    AccessArray accesses;
    accesses[1, 10] = RiseSetArray({ 0.0 * s, 10.0 * s });

    const FoldsOfCoverage folds(accesses, 10.0 * s);
    ASSERT_ANY_THROW(folds.get_stats(999));
}

TEST(FoldsOfCoverageTest, BriefAccessIsCountedExactly)
{
    // Folds come from the windows themselves, so an access of any length counts for exactly its duration
    AccessArray accesses;
    accesses[1, 10] = RiseSetArray({ 100.0 * s, 100.25 * s });

    const FoldsOfCoverage folds(accesses, 1000.0 * s);
    ASSERT_EQ(folds.get_stats(10).max, 1.0);
    ASSERT_DOUBLE_EQ(folds.get_stats(10).avg, 0.25 / 1000.0);
}

TEST(FoldsOfCoverageTest, AverageFoldsEqualsTheFractionOfTimeCovered)
{
    AccessArray accesses;
    accesses[1, 10] = RiseSetArray({ 0.0 * s, 30.0 * s });  // One fold for 30 of 40 s
    accesses[2, 10] = RiseSetArray({ 10.0 * s, 20.0 * s }); // A second fold for 10 s
    const FoldsOfCoverage folds(accesses, 40.0 * s);

    const auto& stats = folds.get_stats(10);
    ASSERT_DOUBLE_EQ(stats.avg, (1.0 + 2.0 + 1.0 + 0.0) / 4.0);
    ASSERT_EQ(stats.max, 2.0);
    ASSERT_EQ(stats.min, 0.0);
}


TEST(FoldsOfCoverageTest, PercentilesAreWeightedByTime)
{
    // No access for 30 s, one fold for 60 s and two folds for 10 s, out of 100 s
    AccessArray accesses;
    accesses[1, 10] = RiseSetArray({ 30.0 * s, 100.0 * s });
    accesses[2, 10] = RiseSetArray({ 80.0 * s, 90.0 * s });

    const FoldsOfCoverage folds(accesses, 100.0 * s);
    const auto& stats = folds.get_stats(10);
    ASSERT_EQ(stats.percentiles.size(), DEFAULT_PERCENTILES.size());
    for (std::size_t ii = 0; ii < DEFAULT_PERCENTILES.size(); ++ii) {
        const double pct      = DEFAULT_PERCENTILES[ii].numerical_value_in(mp_units::one);
        const double expected = pct <= 30.0 ? 0.0 : (pct <= 90.0 ? 1.0 : 2.0);
        EXPECT_EQ(stats.percentiles[ii], expected) << pct << "th percentile";
    }
    EXPECT_DOUBLE_EQ(stats.avg, (60.0 + 2.0 * 10.0) / 100.0);
}

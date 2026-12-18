#include <gtest/gtest.h>

#include <functional>
#include <iterator>
#include <string>
#include <vector>

#include "generic/algorithms/PatienceSort.h"
#include "generic/algorithms/SortableRecord.h"

namespace {

using generic::SortableRecord;

TEST(PatienceSortTest, SortsBuiltInArrayInAscendingOrder) {
    int values[] = {5, -1, 3, 3, 0};

    generic::patienceSort(values);

    const std::vector<int> expected = {-1, 0, 3, 3, 5};
    EXPECT_EQ(std::vector<int>(std::begin(values), std::end(values)), expected);
}

TEST(PatienceSortTest, SortsVectorOfStringsWithCustomComparator) {
    std::vector<std::string> words = {"pear", "apple", "orange"};

    generic::patienceSort(words, std::greater<>());

    const std::vector<std::string> expected = {"pear", "orange", "apple"};
    EXPECT_EQ(words, expected);
}

TEST(PatienceSortTest, SortsVectorOfRecordsByDefaultOrder) {
    std::vector<SortableRecord> records = {
        SortableRecord("Beta", 80),
        SortableRecord("Alpha", 90),
        SortableRecord("Gamma", 70),
    };

    generic::patienceSort(records);

    EXPECT_EQ(records[0], SortableRecord("Alpha", 90));
    EXPECT_EQ(records[1], SortableRecord("Beta", 80));
    EXPECT_EQ(records[2], SortableRecord("Gamma", 70));
}

TEST(PatienceSortTest, SortsRecordArrayByCustomComparator) {
    SortableRecord records[] = {
        SortableRecord("Beta", 80),
        SortableRecord("Alpha", 90),
        SortableRecord("Gamma", 70),
    };
    const auto byScore = [](const SortableRecord& left, const SortableRecord& right) {
        return left.score() < right.score();
    };

    generic::patienceSort(records, byScore);

    EXPECT_EQ(records[0].name(), "Gamma");
    EXPECT_EQ(records[1].name(), "Beta");
    EXPECT_EQ(records[2].name(), "Alpha");
}

TEST(PatienceSortTest, PreservesOrderOfEqualElementsAcrossPiles) {
    std::vector<SortableRecord> records = {
        SortableRecord("First", 20),
        SortableRecord("Second", 10),
        SortableRecord("Third", 20),
        SortableRecord("Fourth", 10),
    };
    const auto byScore = [](const SortableRecord& left, const SortableRecord& right) {
        return left.score() < right.score();
    };

    generic::patienceSort(records, byScore);

    EXPECT_EQ(records[0].name(), "Second");
    EXPECT_EQ(records[1].name(), "Fourth");
    EXPECT_EQ(records[2].name(), "First");
    EXPECT_EQ(records[3].name(), "Third");
}

TEST(PatienceSortTest, HandlesManyPilesForAscendingInput) {
    std::vector<int> values = {1, 2, 3, 4, 5};

    generic::patienceSort(values);

    const std::vector<int> expected = {1, 2, 3, 4, 5};
    EXPECT_EQ(values, expected);
}

TEST(PatienceSortTest, HandlesSinglePileForDescendingInput) {
    std::vector<int> values = {5, 4, 3, 2, 1};

    generic::patienceSort(values);

    const std::vector<int> expected = {1, 2, 3, 4, 5};
    EXPECT_EQ(values, expected);
}

TEST(PatienceSortTest, HandlesEmptyAndSingleElementRanges) {
    std::vector<int> empty;
    std::vector<int> single = {42};

    generic::patienceSort(empty);
    generic::patienceSort(single);

    EXPECT_TRUE(empty.empty());
    EXPECT_EQ(single.size(), 1u);
    EXPECT_EQ(single[0], 42);
}

TEST(PatienceSortTest, SortsByIteratorsWithDefaultComparator) {
    std::vector<int> values = {4, 1, 3, 2};

    generic::patienceSort(values.begin(), values.end());

    const std::vector<int> expected = {1, 2, 3, 4};
    EXPECT_EQ(values, expected);
}

} // namespace

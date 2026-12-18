#include <gtest/gtest.h>

#include <functional>
#include <iterator>
#include <string>
#include <vector>

#include "generic/algorithms/BubbleSort.h"
#include "generic/algorithms/SortableRecord.h"

namespace {

using generic::SortableRecord;

TEST(BubbleSortTest, SortsBuiltInArrayInAscendingOrder) {
    int values[] = {5, -1, 3, 3, 0};

    generic::bubbleSort(values);

    const std::vector<int> expected = {-1, 0, 3, 3, 5};
    EXPECT_EQ(std::vector<int>(std::begin(values), std::end(values)), expected);
}

TEST(BubbleSortTest, SortsVectorOfStringsWithCustomComparator) {
    std::vector<std::string> words = {"pear", "apple", "orange"};

    generic::bubbleSort(words, std::greater<>());

    const std::vector<std::string> expected = {"pear", "orange", "apple"};
    EXPECT_EQ(words, expected);
}

TEST(BubbleSortTest, SortsVectorOfRecordsByDefaultOrder) {
    std::vector<SortableRecord> records = {
        SortableRecord("Beta", 80),
        SortableRecord("Alpha", 90),
        SortableRecord("Gamma", 70),
    };

    generic::bubbleSort(records);

    EXPECT_EQ(records[0], SortableRecord("Alpha", 90));
    EXPECT_EQ(records[1], SortableRecord("Beta", 80));
    EXPECT_EQ(records[2], SortableRecord("Gamma", 70));
}

TEST(BubbleSortTest, SortsRecordArrayByCustomComparator) {
    SortableRecord records[] = {
        SortableRecord("Beta", 80),
        SortableRecord("Alpha", 90),
        SortableRecord("Gamma", 70),
    };
    const auto byScore = [](const SortableRecord& left, const SortableRecord& right) {
        return left.score() < right.score();
    };

    generic::bubbleSort(records, byScore);

    EXPECT_EQ(records[0].name(), "Gamma");
    EXPECT_EQ(records[1].name(), "Beta");
    EXPECT_EQ(records[2].name(), "Alpha");
}

TEST(BubbleSortTest, PreservesOrderOfEqualElements) {
    std::vector<SortableRecord> records = {
        SortableRecord("First", 10),
        SortableRecord("Second", 10),
        SortableRecord("Third", 10),
    };
    const auto byScore = [](const SortableRecord& left, const SortableRecord& right) {
        return left.score() < right.score();
    };

    generic::bubbleSort(records, byScore);

    EXPECT_EQ(records[0].name(), "First");
    EXPECT_EQ(records[1].name(), "Second");
    EXPECT_EQ(records[2].name(), "Third");
}

TEST(BubbleSortTest, HandlesEmptyAndSingleElementRanges) {
    std::vector<int> empty;
    std::vector<int> single = {42};

    generic::bubbleSort(empty);
    generic::bubbleSort(single);

    EXPECT_TRUE(empty.empty());
    EXPECT_EQ(single.size(), 1u);
    EXPECT_EQ(single[0], 42);
}

TEST(BubbleSortTest, KeepsAlreadySortedRangeUnchanged) {
    int values[] = {1, 2, 3, 4};

    generic::bubbleSort(values);

    EXPECT_EQ(values[0], 1);
    EXPECT_EQ(values[1], 2);
    EXPECT_EQ(values[2], 3);
    EXPECT_EQ(values[3], 4);
}

TEST(BubbleSortTest, SortsByIteratorsWithDefaultComparator) {
    std::vector<int> values = {4, 1, 3, 2};

    generic::bubbleSort(values.begin(), values.end());

    const std::vector<int> expected = {1, 2, 3, 4};
    EXPECT_EQ(values, expected);
}

} // namespace

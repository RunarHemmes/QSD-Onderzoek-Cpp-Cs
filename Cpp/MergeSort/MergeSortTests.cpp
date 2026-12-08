#include <gtest/gtest.h>
#include <algorithm>
#include <random>
#include <vector>

#include "Sorter.h" // your Sorter class

namespace mergsort_test
{
    class SorterTest : public ::testing::Test
    {
    protected:
        Sorter mergeSorter;
        std::mt19937 rand{ std::random_device{}() };
    };

    TEST_F(SorterTest, HappyFlow)
    {
        EXPECT_EQ(mergeSorter.Sort({ 1, 2 }), (std::vector<int>{1, 2}));
        EXPECT_EQ(mergeSorter.Sort({ 5, 2, 8, 1, 9, 10, 3, 6, 4, 7 }),
            (std::vector<int>{1, 2, 3, 4, 5, 6, 7, 8, 9, 10}));
        EXPECT_EQ(mergeSorter.Sort({ 3, 1 }), (std::vector<int>{1, 3}));
        EXPECT_EQ(mergeSorter.Sort({ 1, 0 }), (std::vector<int>{0, 1}));
        EXPECT_EQ(mergeSorter.Sort({ 913085, 580274 }), (std::vector<int>{580274, 913085}));
    }

    TEST_F(SorterTest, EdgeCases)
    {
        EXPECT_EQ(mergeSorter.Sort({}), (std::vector<int>{}));
        EXPECT_EQ(mergeSorter.Sort({ 1 }), (std::vector<int>{1}));
        EXPECT_EQ(mergeSorter.Sort({ 1, 1 }), (std::vector<int>{1, 1}));
    }

    TEST_F(SorterTest, BigList)
    {
        for (int size : {100, 1000, 5000})
        {
            std::uniform_int_distribution<int> dist(0, std::numeric_limits<int>::max());
            std::vector<int> list(size);
            for (auto& value : list)
                value = dist(rand);

            std::vector<int> sortedList = list;
            std::sort(sortedList.begin(), sortedList.end());

            EXPECT_EQ(mergeSorter.Sort(list), sortedList);
        }
    }
}
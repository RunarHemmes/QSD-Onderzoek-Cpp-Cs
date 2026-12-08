#include "pch.h"   // must stay the first include (precompiled header)

#include <gtest/gtest.h>
#include <algorithm>
#include <limits>
#include <random>
#include <vector>

#include "../BubbleSort/Sorter.h"

namespace mergesort_test
{
    // ---------- HappyFlow + EdgeCases (the [TestCase(unsorted, sorted)] ones) ----------

    struct SortCase
    {
        std::vector<int> unsorted;
        std::vector<int> sorted;
    };

    // Shows the input in the test name/output when a case fails
    void PrintTo(const SortCase& c, std::ostream* os)
    {
        *os << "{" << c.unsorted.size() << " items}";
    }

    class SorterTest : public ::testing::Test
    {
    protected:
        Sorter mergeSorter;   // fresh instance for every test, like [SetUp]
    };

    class SortCaseTest : public SorterTest, public ::testing::WithParamInterface<SortCase>
    {};

    TEST_P(SortCaseTest, SortsCorrectly)
    {
        const SortCase& c = GetParam();

        std::vector<int> result = mergeSorter.Sort(c.unsorted);

        EXPECT_EQ(result, c.sorted);
    }

    INSTANTIATE_TEST_CASE_P(HappyFlow, SortCaseTest, ::testing::Values(
        SortCase{ { 1, 2 },                                  { 1, 2 } },
        SortCase{ { 5, 2, 8, 1, 9, 10, 3, 6, 4, 7 },         { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 } },
        SortCase{ { 3, 1 },                                  { 1, 3 } },
        SortCase{ { 1, 0 },                                  { 0, 1 } },
        SortCase{ { 913085, 580274 },                        { 580274, 913085 } }
    ));

    INSTANTIATE_TEST_CASE_P(EdgeCases, SortCaseTest, ::testing::Values(
        SortCase{ {},        {} },
        SortCase{ { 1 },     { 1 } },
        SortCase{ { 1, 1 },  { 1, 1 } }
    ));

    // ---------- BigList (the [TestCase(size)] one) ----------

    class BigListTest : public SorterTest, public ::testing::WithParamInterface<int>
    {
    protected:
        std::mt19937 rand{ std::random_device{}() };
    };

    TEST_P(BigListTest, SortsRandomList)
    {
        const int size = GetParam();

        // Same range as Random.Next() in C#: 0 .. int.MaxValue
        std::uniform_int_distribution<int> dist(0, (std::numeric_limits<int>::max)());

        std::vector<int> list;
        for (int i = 0; i < size; i++)
        {
            list.push_back(dist(rand));
        }

        std::vector<int> sortedList = list;
        std::sort(sortedList.begin(), sortedList.end());

        std::vector<int> result = mergeSorter.Sort(list);

        EXPECT_EQ(result, sortedList);
    }

    INSTANTIATE_TEST_CASE_P(BigList, BigListTest, ::testing::Values(100, 1000, 5000));
}
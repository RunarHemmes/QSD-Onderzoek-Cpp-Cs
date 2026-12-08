#include "pch.h"   // must stay the first include (precompiled header)

#include <gtest/gtest.h>
#include <map>
#include <utility>
#include <vector>

#include "../DFS/PathFinder.h"   // adjust to the folder your PathFinder.h is in

namespace dfs_test
{
    using Matrix = std::map<int, std::map<int, int>>;

    // Port of ConvertArraysToDict: turns the flat "locs + dists" arrays into the matrix.
    // Like the C# version, it only keeps the entries to the right of the diagonal
    // (i > loc) and skips negative distances (-1 = no connection).
    Matrix ConvertArraysToDict(const std::vector<int>& locs, const std::vector<int>& dists)
    {
        Matrix matrix;
        const int n = static_cast<int>(locs.size());

        for (int loc : locs)
        {
            std::map<int, int> distances;
            std::vector<int> subArray(n);

            for (int i = loc * n; i < loc * n + n; i++)
            {
                subArray[i - (loc * n)] = dists[i];
            }
            for (int i = loc + 1; i < n; i++)
            {
                if (subArray[i] >= 0)
                {
                    distances[locs[i]] = subArray[i];
                }
            }
            matrix[loc] = distances;
        }

        return matrix;
    }

    // One [TestCase(...)] from the C# tests
    struct PathCase
    {
        std::vector<int> locations;
        std::vector<int> distances;
        int start;
        int goal;
        int expectedLength;
        std::vector<int> expectedRoute;
    };

    // Shows something readable in the test output when a case fails
    void PrintTo(const PathCase& c, std::ostream* os)
    {
        *os << "{" << c.locations.size() << " locations, start " << c.start
            << ", goal " << c.goal << "}";
    }

    class PathFinderTest : public ::testing::TestWithParam<PathCase>
    {
    protected:
        PathFinder finder;   // fresh instance for every test, like [SetUp]
    };

    TEST_P(PathFinderTest, FindsExpectedPath)
    {
        const PathCase& c = GetParam();

        Matrix matrix = ConvertArraysToDict(c.locations, c.distances);

        // Note: the C# tests call FindPath(matrix, goal, start), so the arguments
        // are deliberately passed in that order here too.
        std::pair<std::vector<int>, int> result = finder.FindPath(matrix, c.goal, c.start);

        EXPECT_EQ(result.second, c.expectedLength);
        EXPECT_EQ(result.first, c.expectedRoute);
    }

    // The matrices that are used by more than one test case
    static const std::vector<int> fiveLocations{ 0, 1, 2, 3, 4 };

    static const std::vector<int> sparseFive{
        -1, -1, -1, 2, 15,
        -1, -1, 8, -1, 5,
        -1, 8, -1, 13, 20,
        2, -1, 13, -1, -1,
        15, 5, 20, -1, -1,
    };

    static const std::vector<int> sevenLocations{ 0, 1, 2, 3, 4, 5, 6 };

    static const std::vector<int> starSeven{
        -1, 300, 1506, 13, 40, 3070, 1,
        300, -1, -1, -1, -1, -1, -1,
        1506, -1, -1, -1, -1, -1, -1,
        13, -1, -1, -1, -1, -1, -1,
        40, -1, -1, -1, -1, -1, -1,
        3070, -1, -1, -1, -1, -1, -1,
        1, -1, -1, -1, -1, -1, -1,
    };

    static const std::vector<int> completeFive{
        -1, 15, 3, 56, 200,
        15, -1, 30, 64, 110,
        3, 30, -1, 37, 90,
        56, 64, 37, -1, 77,
        200, 110, 90, 77, -1
    };

    // ---------- HappyFlow ----------

    INSTANTIATE_TEST_CASE_P(HappyFlow, PathFinderTest, ::testing::Values(
        PathCase{ fiveLocations, sparseFive, 1, 3, 21, { 1, 2, 3 } },
        PathCase{ fiveLocations, sparseFive, 2, 0, 15, { 2, 3, 0 } },
        PathCase{ fiveLocations, sparseFive, 3, 4, 17, { 3, 0, 4 } },
        PathCase{ { 0, 1, 2 },
                  { -1, 20, 5,
                    20, -1, 10,
                    5, 10, -1 },
                  0, 1, 15, { 0, 2, 1 } }
    ));

    // ---------- EdgeCases ----------

    INSTANTIATE_TEST_CASE_P(EdgeCases, PathFinderTest, ::testing::Values(
        PathCase{ {}, {}, 5, 11, 0, {} },
        PathCase{ { 0 }, { -1 }, 0, 0, 0, { 0 } },
        PathCase{ sevenLocations, starSeven, 2, 4, 1546, { 2, 0, 4 } },
        PathCase{ sevenLocations, starSeven, 6, 2, 1507, { 6, 0, 2 } },
        PathCase{ fiveLocations, completeFive, 4, 1, 108, { 4, 2, 0, 1 } },
        PathCase{ fiveLocations, completeFive, 0, 3, 40, { 0, 2, 3 } }
    ));
}
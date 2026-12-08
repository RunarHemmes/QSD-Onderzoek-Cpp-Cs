using System.Globalization;
using System.Numerics;

namespace DFS.Test
{
    public class Tests
    {
        PathFinder Finder;

        Random Rand;

        [SetUp]
        public void Setup()
        {
            Finder = new();
            Rand = new();
        }

        public Dictionary<int, Dictionary<int, int>> ConvertArraysToDict(int[] locs, int[] dists)
        {
            Dictionary<int, Dictionary<int, int>> matrix = new();

            foreach (int loc in locs)
            {
                Dictionary<int, int> distances = new();
                int[] subArray = new int[locs.Length];
                for (int i = loc * locs.Length; i < loc * locs.Length + locs.Length; i++)
                {
                    subArray[i - (loc * locs.Length)] = dists[i];
                }
                for (int i = loc + 1; i < locs.Length; i++)
                {
                    if (subArray[i] >= 0)
                    {
                        distances.Add(locs[i], subArray[i]);
                    }
                }
                matrix.Add(loc, distances);
            }

            return matrix;
        }

        [Test]
        [TestCase(new int[] { 0, 1, 2, 3, 4 }, new int[]
        {
            -1, -1, -1, 2, 15,
            -1, -1, 8, -1, 5,
            -1, 8, -1, 13, 20,
            2, -1, 13, -1, -1,
            15, 5, 20, -1, -1,
        }, 1, 3, 21, new int[] { 1, 2, 3 })]
        [TestCase(new int[] { 0, 1, 2, 3, 4 }, new int[]
        {
            -1, -1, -1, 2, 15,
            -1, -1, 8, -1, 5,
            -1, 8, -1, 13, 20,
            2, -1, 13, -1, -1,
            15, 5, 20, -1, -1,
        }, 2, 0, 15, new int[] { 2, 3, 0 })]
        [TestCase(new int[] { 0, 1, 2, 3, 4 }, new int[]
        {
            -1, -1, -1, 2, 15,
            -1, -1, 8, -1, 5,
            -1, 8, -1, 13, 20,
            2, -1, 13, -1, -1,
            15, 5, 20, -1, -1,
        }, 3, 4, 17, new int[] { 3, 0, 4 })]
        [TestCase(new int[] {0, 1, 2}, new int[]
        {
            -1, 20, 5,
            20, -1, 10,
            5, 10, -1,
        }, 0, 1, 15, new int[] {0, 2, 1})]
        public void HappyFlow(int[] locations, int[] distances, int start, int goal, int xpctdLenght, int[] xpctdRoute)
        {
            Dictionary<int, Dictionary<int, int>> matrix = ConvertArraysToDict(locations, distances);

            (List<int> foundRoute, int foundLenght) = Finder.FindPath(matrix, goal, start);

            Assert.That((foundLenght, foundRoute), Is.EqualTo((xpctdLenght, xpctdRoute.ToList())));
        }

        [TestCase(new int[] { }, new int[]
        {
            
        }, 5, 11, 0, new int[] { })]
        [TestCase(new int[] { 0 }, new int[]
        {
            -1,
        }, 0, 0, 0, new int[] { 0 })]
        [TestCase(new int[] { 0, 1, 2, 3, 4, 5, 6 }, new int[]
        {
            -1, 300, 1506, 13, 40, 3070, 1,
            300, -1, -1, -1, -1, -1, -1,
            1506, -1, -1, -1, -1, -1, -1,
            13, -1, -1, -1, -1, -1, -1,
            40, -1, -1, -1, -1, -1, -1,
            3070, -1, -1, -1, -1, -1, -1,
            1, -1, -1, -1, -1, -1, -1,
        }, 2, 4, 1546, new int[] { 2, 0, 4 })]
        [TestCase(new int[] { 0, 1, 2, 3, 4, 5, 6 }, new int[]
        {
            -1, 300, 1506, 13, 40, 3070, 1,
            300, -1, -1, -1, -1, -1, -1,
            1506, -1, -1, -1, -1, -1, -1,
            13, -1, -1, -1, -1, -1, -1,
            40, -1, -1, -1, -1, -1, -1,
            3070, -1, -1, -1, -1, -1, -1,
            1, -1, -1, -1, -1, -1, -1,
        }, 6, 2, 1507, new int[] { 6, 0, 2 })]
        [TestCase(new int[] { 0, 1, 2, 3, 4 }, new int[]
        {
            -1, 15, 3, 56, 200,
            15, -1, 30, 64, 110,
            3, 30, -1, 37, 90,
            56, 64, 37, -1, 77,
            200, 110, 90, 77, -1
        }, 4, 1, 108, new int[] { 4, 2, 0, 1 })]
        [TestCase(new int[] { 0, 1, 2, 3, 4 }, new int[]
        {
            -1, 15, 3, 56, 200,
            15, -1, 30, 64, 110,
            3, 30, -1, 37, 90,
            56, 64, 37, -1, 77,
            200, 110, 90, 77, -1
        }, 0, 3, 40, new int[] { 0, 2, 3 })]
        public void EdgeCases(int[] locations, int[] distances, int start, int goal, int xpctdLenght, int[] xpctdRoute)
        {
            Dictionary<int, Dictionary<int, int>> matrix = ConvertArraysToDict(locations, distances);

            (List<int> foundRoute, int foundLenght) = Finder.FindPath(matrix, goal, start);

            Assert.That((foundLenght, foundRoute), Is.EqualTo((xpctdLenght, xpctdRoute.ToList())));
        }
    }
}

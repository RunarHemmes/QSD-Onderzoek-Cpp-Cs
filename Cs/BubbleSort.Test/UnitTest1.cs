using System.Globalization;

namespace BubbleSort.Test
{
    public class Tests
    {
        Sorter MergeSorter;

        Random Rand;

        [SetUp]
        public void Setup()
        {
            MergeSorter = new();
            Rand = new();
        }

        [Test]
        [TestCase(new int[] { 1, 2 }, new int[] { 1, 2 })]
        [TestCase(new int[] { 5, 2, 8, 1, 9, 10, 3, 6, 4, 7 }, new int[] { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 })]
        [TestCase(new int[] { 3, 1 }, new int[] { 1, 3 })]
        [TestCase(new int[] { 1, 0 }, new int[] { 0, 1 })]
        [TestCase(new int[] { 913085, 580274 }, new int[] { 580274, 913085 })]
        public void HappyFlow(int[] unsorted, int[] sorted)
        {
            List<int> unsortedList = unsorted.ToList();
            List<int> sortedList = sorted.ToList();

            List<int> result = MergeSorter.Sort(unsortedList);

            Assert.That(result, Is.EqualTo(sortedList));
        }

        [Test]
        [TestCase(new int[] { }, new int[] { })]
        [TestCase(new int[] { 1 }, new int[] { 1 })]
        [TestCase(new int[] { 1, 1 }, new int[] { 1, 1 })]
        public void EdgeCases(int[] unsorted, int[] sorted)
        {
            List<int> unsortedList = unsorted.ToList();
            List<int> sortedList = sorted.ToList();

            List<int> result = MergeSorter.Sort(unsortedList);

            Assert.That(result, Is.EqualTo(sortedList));
        }

        [Test]
        [TestCase(100)]
        [TestCase(1000)]
        [TestCase(5000)]
        public void BigList(int size)
        {
            List<int> list = new();
            for (int i = 0; i < size; i++)
            {
                list.Add(Rand.Next());
            }
            List<int> sortedList = [.. list];
            sortedList.Sort();

            List<int> result = MergeSorter.Sort(list);

            Assert.That(result, Is.EqualTo(sortedList));
        }
    }
}

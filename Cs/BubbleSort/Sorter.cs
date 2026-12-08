using System;
using System.Collections.Generic;
using System.Text;

namespace BubbleSort
{
    public class Sorter
    {
        public List<int> Sort(List<int> list)
        {
            bool sorted = false;

            while (!sorted)
            {
                sorted = true;
                for (int index = 0; index < list.Count - 1; index++)
                {
                    if (list[index] > list[index + 1])
                    {
                        sorted = false;
                        int smaller = list[index + 1];
                        list[index + 1] = list[index];
                        list[index] = smaller;
                    }
                }
            }

            return list;
        }

    }
}

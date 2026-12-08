using System;
using System.Collections.Generic;
using System.Text;

namespace Onderzoek_Tests_C_
{
    public class Sorter
    {
        public List<int> Sort(List<int> list)
        {
            if (list.Count < 2)
            {
                return list;
            }
            
            List<int> left = Sort(list.Slice(0, list.Count / 2));
            List<int> right = Sort(list.Slice(list.Count / 2, list.Count - (list.Count / 2)));
            List<int> sortedList = new();

            while (sortedList.Count < list.Count)
            {
                if (left.Count == 0)
                {
                    sortedList.Add(right[0]);
                    right.RemoveAt(0);
                } else if (right.Count == 0)
                {
                    sortedList.Add(left[0]);
                    left.RemoveAt(0);
                } else if (right[0] < left[0])
                {
                    sortedList.Add(right[0]);
                    right.RemoveAt(0);
                } else
                {
                    sortedList.Add(left[0]);
                    left.RemoveAt(0);
                }
            }

            return sortedList;
        }
    }
}

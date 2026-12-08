using System;
using System.Collections.Generic;
using System.Text;

namespace DFS
{
    public class RunData
    {
        public Dictionary<int, Dictionary<int, int>> distances { get; set; }

        public List<Dictionary<string, int>> routes { get; set; }
    }
}

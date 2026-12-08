
using DFS;
using System.Globalization;
using System.Text.Json;

TimeSpan MeasureSortTime(PathFinder dfs, Dictionary<int, Dictionary<int, int>> matrix, int goal, int begin)
{
    TimeOnly start = TimeOnly.FromDateTime(DateTime.Now);
    dfs.FindPath(matrix, begin, goal);
    TimeOnly end = TimeOnly.FromDateTime(DateTime.Now);
    return end - start;
}

async Task<Dictionary<int, RunData>> ReadSortingData()
{
    string json = await File.ReadAllTextAsync("C:\\Users\\vuur0\\source\\repos\\Onderzoek_Data_Gen\\distances.json");
    Dictionary<int, RunData> lists = JsonSerializer.Deserialize<Dictionary<int, RunData>>(json);
    return lists;
}

Dictionary<int, RunData> allRuns = await ReadSortingData();
PathFinder dfs = new();

foreach (int key in allRuns.Keys)
{
    RunData run = allRuns[key];
    foreach (Dictionary<string, int> route in run.routes)
    {
        List<TimeSpan> searchTimes = new();
        int start = route["start"];
        int goal = route["goal"];
        for (int i = 0; i < 10; i++)
        {
            searchTimes.Add(MeasureSortTime(dfs, run.distances, goal, start));
        }
        searchTimes.Sort();
        TimeSpan minTime = searchTimes[0];
        TimeSpan meanTime = searchTimes[searchTimes.Count / 2];
        TimeSpan maxTime = searchTimes.Last();

        int count = run.distances.Keys.Count;
        Console.WriteLine($"{count}: {start}-{goal} --- Min: {minTime}\tMean: {meanTime}\tMax: {maxTime}");
    }
}

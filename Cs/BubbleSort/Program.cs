using BubbleSort;
using System.Text.Json;

TimeSpan MeasureSortTime(Sorter sort, List<int> list)
{
    List<int> copy = new(list);
    TimeOnly start = TimeOnly.FromDateTime(DateTime.Now);
    sort.Sort(copy);
    TimeOnly end = TimeOnly.FromDateTime(DateTime.Now);
    return end - start;
}

async Task<List<List<int>>> ReadSortingData()
{
    string json = await File.ReadAllTextAsync("C:\\Users\\vuur0\\source\\repos\\Onderzoek_Data_Gen\\lists.json");
    List<List<int>> lists = JsonSerializer.Deserialize<List<List<int>>>(json);
    return lists;
}

List<List<int>> allLists = await ReadSortingData();
Sorter sort = new();

foreach (List<int> list in allLists)
{
    List<TimeSpan> sortTimes = new();
    TimeSpan totalTime = new();
    for (int i = 0; i < 100; i++)
    {
        sortTimes.Add(MeasureSortTime(sort, list));
        totalTime += sortTimes.Last();
    }
    sortTimes.Sort();
    TimeSpan minTime = sortTimes[0];
    TimeSpan meanTime = sortTimes[sortTimes.Count / 2];
    TimeSpan maxTime = sortTimes.Last();
    TimeSpan avgTime = totalTime / 100;

    int count = list.Count;
    Console.WriteLine($"{count} --- Min: {minTime}  Mean: {meanTime}  Max: {maxTime}");
}

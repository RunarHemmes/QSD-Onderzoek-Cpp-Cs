#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include "json.hpp"
#include "Sorter.h"
using namespace std;


vector<vector<int>> ReadSearchData() {
    using json = nlohmann::json;

    ifstream file("C:\\Users\\vuur0\\source\\repos\\Onderzoek_Data_Gen\\lists.json");

    stringstream buffer;
    buffer << file.rdbuf();
    string jsonText = buffer.str();

    json parsed = json::parse(jsonText);
    return parsed.get<vector<vector<int>>>();
}

chrono::duration<double, milli> MeasureSortTime(Sorter sort, vector<int> list) {
    chrono::steady_clock::time_point start = chrono::steady_clock::now();
    sort.Sort(list);
    chrono::steady_clock::time_point end = chrono::steady_clock::now();
    return end - start;
}

int main()
{
    vector<vector<int>> allLists = ReadSearchData();
    Sorter sorter;

    for (vector<int> list : allLists) {
        vector<chrono::duration<double, milli>> sortTimes;
        chrono::duration<double, milli> totalTime;
        for (int i = 0; i < 100; i++) {
            sortTimes.push_back(MeasureSortTime(sorter, list));
            totalTime += sortTimes.back();
        }
        sort(sortTimes.begin(), sortTimes.end());
        chrono::duration<double, milli> minTime = sortTimes.front();
        chrono::duration<double, milli> meanTime = sortTimes[sortTimes.size() / 2];
        chrono::duration<double, milli> maxTime = sortTimes.back();
        chrono::duration<double, milli> avgTime = totalTime / 100;

        int count = list.size();
        //cout << count << " ---\tTotal: " << totalTime.count() << "\tAvg: " << avgTime.count() << "\tMin: " << minTime.count() << " \t Mean : " << meanTime.count() << "\t Max : " << maxTime.count();
        cout << count << " --- Min: " << minTime.count() << "  Mean : " << meanTime.count() << "  Max : " << maxTime.count() << "\n";
    }
}
#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>
#include <map>
#include "json.hpp"
#include "PathFinder.h"
#include "RunData.h"
#include "JsonData.h"
#include <algorithm>
#include <string>
using namespace std;


map<int, RunData> ReadSearchData() {
    using json = nlohmann::json;

    ifstream file("C:\\Users\\vuur0\\source\\repos\\Onderzoek_Data_Gen\\distances.json");

    stringstream buffer;
    buffer << file.rdbuf();
    string jsonText = buffer.str();

    json parsed = json::parse(jsonText);
    map<string, JsonData> data = parsed.get<map<string, JsonData>>();

    map<int, RunData> result;
    for (pair<string, JsonData> p : data) {
        RunData run;
        map<int, map<int, int>> matrix;
        for (pair<string, map<string, int>> node : p.second.distances) {
            map<int, int> dists;
            for (pair<string, int> n : node.second) {
                dists[stoi(n.first)] = n.second;
            }
            matrix[stoi(node.first)] = dists;
        }
        run.distances = matrix;
        run.routes = p.second.routes;
        result[stoi(p.first)] = run;
    }
    return result;
}

chrono::duration<double, milli> MeasureSearchTime(PathFinder dfs, map<int, map<int, int>> matrix, int begin, int goal) {
    chrono::steady_clock::time_point start = chrono::steady_clock::now();
    dfs.FindPath(matrix, begin, goal);
    chrono::steady_clock::time_point end = chrono::steady_clock::now();
    return end - start;
}

int main()
{
    try {
        map<int, RunData> allRuns = ReadSearchData();
        PathFinder dfs;

        for (pair<int, RunData> key : allRuns) {
            RunData run = allRuns[key.first];
            //vector<chrono::duration<double, milli>> runTimes = {};
            for (map<string, int> route : run.routes) {
                vector<chrono::duration<double, milli>> searchTimes;
                chrono::duration<double, milli> totalTime;
                int start = route["start"];
                int goal = route["goal"];
                for (int i = 0; i < 10; i++) {
                    searchTimes.push_back(MeasureSearchTime(dfs, run.distances, start, goal));
                    totalTime += searchTimes.back();
                }
                sort(searchTimes.begin(), searchTimes.end());
                chrono::duration<double, milli> minTime = searchTimes[0];
                chrono::duration<double, milli> meanTime = searchTimes[searchTimes.size() / 2];
                chrono::duration<double, milli> maxTime = searchTimes.back();
                //chrono::duration<double, milli> avgTime = totalTime / 3;

                int count = run.distances.size();
                cout << count << ": " << start << "-" << goal << " ---\tMin: " << minTime << "\tMean:" << meanTime << "  Max: " << maxTime.count() <<"\n";
                //runTimes.push_back(avgTime);
            }
            //chrono::duration<double, milli> t;
            //for (chrono::duration<double, milli> r : runTimes) {
            //    t += r;
            //}
            //chrono::duration<double, milli> avg = t / runTimes.size();
            //cout << key.second.distances.size() << "\tAvg: " << avg.count() << "\n";
        }
    }
    catch (const exception& e) {
        cout << e.what();
    }
}
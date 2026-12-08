#pragma once
#include <map>
#include <vector>
#include <string>

using namespace std;

struct RunData {
	map<int, map<int, int>> distances;
	vector<map<string, int>> routes;
};
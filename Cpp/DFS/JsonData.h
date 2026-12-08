#pragma once
#include <map>
#include <vector>
#include <string>
#include "json.hpp"

using namespace std;

struct JsonData
{
	map<string, map<string, int>> distances;
	vector<map<string, int>> routes;
};

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(JsonData, distances, routes)
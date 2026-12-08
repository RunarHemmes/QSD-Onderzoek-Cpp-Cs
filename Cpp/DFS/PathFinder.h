#pragma once
#include <vector>
#include <map>
#include <utility>
using namespace std;

class PathFinder
{
	public:
		pair<vector<int>, int> FindPath(map<int, map<int, int>> matrix, int currentNode, int goal, int bound = (numeric_limits<int>::max)());

	private:
		map<int, map<int, int>> RemoveFromMatrix(const map<int, map<int, int>>& matrix, int node);
};


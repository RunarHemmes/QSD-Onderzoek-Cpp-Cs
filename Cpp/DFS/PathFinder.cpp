#include <vector>
#include <map>
#include "PathFinder.h"
using namespace std;

pair<vector<int>, int> PathFinder::FindPath(map<int, map<int, int>> matrix, int currentNode, int goal, int bound) {
	if (matrix.size() == 0) {
		vector<int> result;
		return { result, 0 };
	}
	if (currentNode == goal) {
		vector<int> result;
		result.push_back(goal);
		return { result, 0 };
	}

	vector<int> connectedNodes;
	for (pair<int, map<int, int>> key : matrix) {
		for (pair<int, int> node : key.second) {
			if (node.first == currentNode) {
				connectedNodes.push_back(key.first);
			}
		}
	}
	for (pair<int, int> node : matrix[currentNode]) {
		connectedNodes.push_back(node.first);
	}

	vector<int> route;
	int routeLength = bound;

	map<int, map<int, int>> reducedMatrix = RemoveFromMatrix(matrix, currentNode);
	for (int node : connectedNodes) {
		int distance;
		if (node < currentNode) {
			distance = matrix[node][currentNode];
		}
		else {
			distance = matrix[currentNode][node];
		}
		if (distance < routeLength) {
			pair<vector<int>, int> result = FindPath(reducedMatrix, node, goal, routeLength - distance);
			vector<int> foundRoute = result.first;
			int foundLength = result.second;
			foundLength += distance;
			if (foundLength < routeLength && foundLength >= 0) {
				route = foundRoute;
				routeLength = foundLength;
			}
		}
	}

	route.push_back(currentNode);

	return { route, routeLength };
}

map<int, map<int, int>> PathFinder::RemoveFromMatrix(const map<int, map<int, int>>& matrix, int node) {
	map<int, map<int, int>> newMatrix;
	for (const pair<int, map<int, int>>& key : matrix) {
		if (key.first != node) {
			newMatrix[key.first] = key.second;
			newMatrix[key.first].erase(node);
		}
	}

	return newMatrix;
}
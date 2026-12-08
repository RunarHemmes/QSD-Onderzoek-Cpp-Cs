#include "Sorter.h"
#include <vector>

using namespace std;

vector<int> Sorter::Sort(vector<int> list) {
	if (list.size() < 2) {
		return list;
	}

	vector<int> left = Sort(vector<int>(list.begin(), list.begin() + list.size() / 2));
	vector<int> right = Sort(vector<int>(list.begin() + list.size() / 2, list.end()));
	vector<int> sortedList;

	while (sortedList.size() < list.size()) {
		if (left.size() == 0) {
			sortedList.push_back(right[0]);
			right.erase(right.begin());
		}
		else if (right.size() == 0) {
			sortedList.push_back(left[0]);
			left.erase(left.begin());
		}
		else if (right[0] < left[0]) {
			sortedList.push_back(right[0]);
			right.erase(right.begin());
		}
		else {
			sortedList.push_back(left[0]);
			left.erase(left.begin());
		}
	}

	return sortedList;
}
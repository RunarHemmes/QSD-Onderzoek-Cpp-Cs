#include "Sorter.h"
#include <vector>

using namespace std;

vector<int> Sorter::Sort(vector<int>& list) {
	bool sorted = false;

	while (!sorted) {
		sorted = true;
		int listSize = list.size();
		for (int index = 0; index < listSize - 1; index++) {
			if (list[index] > list[index + 1]) {
				sorted = false;
				int smaller = list[index + 1];
				list[index + 1] = list[index];
				list[index] = smaller;
			}
		}
	}

	return list;
}

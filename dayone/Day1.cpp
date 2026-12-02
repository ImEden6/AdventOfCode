#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <iostream>

using namespace std;

ifstream in("../inputs/input.txt");
long long sort_part_one(const unordered_map<int, int>& freq);
long long sort_part_two(const unordered_map<int, int>& freq);

long long sort_part_one(const unordered_map<int, int>& freq) {
	vector<pair<int, int>> sorted_count(freq.begin(), freq.end());
	sort(sorted_count.begin(), sorted_count.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
		return a.second > b.second;
		});
	int one = sorted_count[0].first;
	int two = sorted_count[1].first;
	int three = sorted_count[2].first;
	long long multiple = 1LL * one * two * three;
	return multiple;
}

long long sort_part_two(const unordered_map<int, int>& freq) {
	vector<pair<int, int>> sorted_count(freq.begin(), freq.end());
	sort(sorted_count.begin(), sorted_count.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
		return a.second < b.second;
		});
	int one = sorted_count[0].first;
	int two = sorted_count[1].first;
	int three = sorted_count[2].first;
	long long multiple = 1LL * one * two * three;
	return multiple;
}

string line;
unordered_map <int, int> frequency;
int main() {

	while (getline(in, line)) {

		if (line.empty()) {
			continue;
		}
		int id = stoi(line);
		frequency[id]++;
	}

	long long part_one_answer = sort_part_one(frequency);
	long long part_two_answer = sort_part_two(frequency);
	cout << "Part One Answer: " << part_one_answer << endl;
	cout << "Part Two Answer: " << part_two_answer << endl;
	return 0;
}
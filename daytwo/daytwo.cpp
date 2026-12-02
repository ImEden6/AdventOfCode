// daytwo.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <fstream>
#include <iostream>
#include <string>

using namespace std;
int main()
{
	const string colours = "roygbv";
	string program;
	char c;

	ifstream in("../inputs/daytwo.txt");

	while (in >> c) {
		program += c;
	}

	int curr = 0;
	long long part1 = 0;
	for (char instruction : program) {
		int next = static_cast<int>(colours.find(instruction));
		int step = (next - curr + 5) % 6 + 1;

		part1 += step;
		curr = next;
	}
	cout << "Part 1: " << part1 << '\n';

	int counts[6] = {};
	for (char instruction : program) {
		++counts[colours.find(instruction)];
	}

	curr = 0;
	long long part2 = 0;
	for (int c : {0, 5, 4, 3, 2, 1}) {
		if (counts[c] == 0) continue;
		int step = (c - curr + 5) % 6 + 1;
		part2 += step + 6LL * (counts[c] - 1);
		curr = c;
	}
	cout << "Part 2: " << part2 << '\n';
}

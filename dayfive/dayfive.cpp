// dayfive.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

long long press(const string& button, long long value)
{
	string screen = to_string(value);

	if (button == "oct") {
		long long result = 0;
		for (long long place = 1; value > 0; value /= 8, place *= 10) {
			result += value % 8 * place;
		}
		return result;
	}
	if (button == "bksp") {
		return value / 10;
	}
	if (button[0] == '*') {
		return value * stoll(button.substr(1));
	}
	if (button[0] == '/') {
		return value / stoll(button.substr(1));
	}

	size_t arrow = button.find("->");
	if (arrow == string::npos) {
		return stoll(screen + button);
	}

	string from = button.substr(0, arrow);
	string to = button.substr(arrow + 2);
	size_t pos = screen.find(from);
	while (pos != string::npos) {
		screen.replace(pos, from.size(), to);
		pos = screen.find(from, pos + to.size());
	}
	return stoll(screen);
}

int main()
{
	vector<string> buttons;
	string token;

	ifstream in("../inputs/dayfive.txt");

	while (in >> token) {
		buttons.push_back(token.substr(1, token.size() - 2));
	}

	set<long long> seen = { 0 };
	set<long long> latest = { 0 };

	for (int presses = 0; presses < 3; ++presses) {
		set<long long> next;
		for (long long value : latest) {
			for (const string& button : buttons) {
				next.insert(press(button, value));
			}
		}
		seen.insert(next.begin(), next.end());
		latest = next;
	}

	long long part1 = 0;
	for (long long value : seen) {
		part1 += value;
	}
	cout << "Part 1: " << part1 << '\n';

	seen = { 0 };
	latest = { 0 };

	while (!latest.empty()) {
		set<long long> next;
		for (long long value : latest) {
			for (const string& button : buttons) {
				long long result = press(button, value);
				if (result <= 9999 && seen.insert(result).second) {
					next.insert(result);
				}
			}
		}
		latest = next;
	}

	long long part2 = 0;
	for (long long value : seen) {
		part2 += value;
	}
	cout << "Part 2: " << part2 << '\n';
}

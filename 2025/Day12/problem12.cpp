#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <numeric>

using namespace std;

static vector<vector<string>> presents;
static vector<pair<pair<int, int>, vector<int>>> constraints;

static void parseInput() {
	string temp;
	fstream input("input12.txt");

	for (int i = 0; i < 6; i++) {
		input >> temp;
		vector<string> present;
		for (int j = 0; j < 3; j++) {
			input >> temp;
			present.push_back(temp);
		}
		presents.push_back(present);
	}

	while (input >> temp) {
		int split = find(temp.begin(), temp.end(), 'x') - temp.begin();
		pair<int, int> dimensions = { stoi(temp.substr(0, split)), stoi(temp.substr(split + 1, temp.size() - split - 2)) };
		vector<int> presentRequirements;
		for (int i = 0; i < presents.size(); i++) {
			input >> temp;
			presentRequirements.push_back(stoi(temp));
		}
		constraints.push_back({ dimensions, presentRequirements });
	}
}

static void part1() {
	parseInput();
	int output = 0;
	for (pair<pair<int, int>, vector<int>> constraint : constraints) {
		int maxPresents = constraint.first.first / 3 * constraint.first.second / 3;
		int numPresents = accumulate(constraint.second.begin(), constraint.second.end(), 0);
		if (maxPresents >= numPresents) output++;
	}
	cout << output;
}
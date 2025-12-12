#include <iostream>
#include <set>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>

using namespace std;

static void part1() {
	string temp;
	fstream input("input10.txt");
	long long output = 0;
	while (getline(input, temp)) {
		stringstream line(temp);
		vector<string> parsedLine;
		while (line >> temp) parsedLine.push_back(temp);

		int num = parsedLine[0].size() - 2;

		int desired = 0;
		for (int i = 1; i < parsedLine[0].size() - 1; i++) {
			desired = desired << 1;
			if (parsedLine[0][i] == '#') desired++;
		}

		vector<int> buttons;

		for (int i = 1; i < parsedLine.size() - 1; i++) {
			int hash = 0;
			line.clear();
			line.str(parsedLine[i].substr(1, parsedLine[i].size() - 2));
			while (getline(line, temp, ',')) {
				hash = hash | 1 << (num - 1 - stoi(temp));
			}
			buttons.push_back(hash);
		}
		
		set<int> visited;
		// Curr, ButtonsPressed
		queue<pair<int, int>> bfs;
		bfs.push({ 0, 0 });

		while (!bfs.empty()) {
			pair<int, int> next = bfs.front();
			bfs.pop();

			if (visited.count(next.first)) continue;
			visited.insert(next.first);

			if (next.first == desired) {
				output += next.second;
				break;
			}

			for (int i : buttons) bfs.push({ next.first ^ i, next.second + 1 });
		}
	}
	cout << output;
}
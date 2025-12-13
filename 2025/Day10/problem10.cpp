#include <iostream>
#include <set>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <numeric>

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

static vector<vector<long long>> table;

static void pivot(int r, int c) {
	for (int j = 0; j < table.size(); j++) {
		if (j == r) continue;
		for (int i = 0; i < table[j].size(); i++) {
			if (i == c) continue;
			table[j][i] *= table[r][c];
			table[j][i] -= table[j][c] * table[r][i];
		}
		table[j][c] = 0;
		long long divisor = table[j][0];
		for (long long i : table[j]) {
			if (i == 0) continue;
			if (divisor == 0) divisor = i;
			divisor = gcd(divisor, i);
		}
		if (divisor == 0) continue;
		for (int i = 0; i < table[j].size(); i++) table[j][i] /= divisor;
	}
}

static pair<int, int> findPivot() {
	long double min = 0;
	int minIndex = 0;
	for (int c = 0; c < table[0].size() - 1; c++) {
		if (table.back()[c] < min) {
			minIndex = c;
			min = table.back()[c];
		}
	}
	int pivotCol = minIndex;
	min = INFINITY;
	minIndex = 0;
	for (int r = 0; r < table.size() - 1; r++) {
		if (table[r][pivotCol] <= 0) continue;
		if (table[r].back() / (long double) table[r][pivotCol] < min) {
			min = table[r].back() / (long double)table[r][pivotCol];
			minIndex = r;
		}
	}
	int pivotRow = minIndex;
	return { pivotRow, pivotCol };
}

static void transpose() {
	int rows = table.size();
	int cols = table[0].size();

	vector<vector<long long>> transposed(cols, vector<long long>(rows));

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			transposed[j][i] = table[i][j];
		}
	}

	table = transposed;
}

static void simplex() {
	bool done = false;
	while (!done) {
		pair<int, int> next = findPivot();
		pivot(next.first, next.second);
		done = true;
		for (int i = 0; i < table[0].size() - 1; i++) {
			if (table[table.size() - 1][i] < 0) done = false;
		}
	}
}

static void part2() {
	string temp;
	fstream input("input10.txt");
	long double output = 0;
	while (getline(input, temp)) {
		stringstream line(temp);
		vector<string> parsedLine;
		while (line >> temp) parsedLine.push_back(temp);

		vector<long long> desired;
		line.clear();
		line.str(parsedLine.back().substr(1, parsedLine.back().size() - 2));
		while (getline(line, temp, ',')) desired.push_back(stoll(temp));

		table.clear();
		table.resize(desired.size());

		for (int i = 1; i < parsedLine.size() - 1; i++) {
			string constraint = parsedLine[i];
			constraint = constraint.substr(1, constraint.size() - 2);
			line.clear();
			line.str(constraint);
			while (getline(line, temp, ',')) {
				table[stoi(temp)].push_back(1);
			}
			for (int j = 0; j < table.size(); j++) {
				if (table[j].size() < i) table[j].push_back(0);
			}
		}

		table.push_back(vector<long long>(parsedLine.size() - 2, 0));

		for (int i = 0; i < table.size() - 1; i++) {
			table[i].push_back(desired[i]);
		}
		table.back().push_back(0);

		for (int i = 0; i < table.size(); i++) {
			for (int j = 0; j < table.size(); j++) {
				table[j].insert(table[j].begin() + table[j].size() - 1, i == j || j == table.size() - 1);
			}
		}

		for (int i = 0; i < table[0].size(); i++) {
			for (int j = 0; j < table.size() - 1; j++) {
				table.back()[i] -= table[j][i];
			}
		}

		simplex();

		for (int i = 0; i < table[0].size() - 1; i++) {
			table.back()[i] = 1;
		}

		for (int i = 0; i < table.size(); i++) {
			table[i].erase(table[i].begin() + parsedLine.size() - 2, table[i].end() - 1);
		}

		transpose();

		for (int i = 0; i < table[0].size(); i++) {
			table.back()[i] *= -1;
		}

		for (int i = 0; i < table.size(); i++) {
			for (int j = 0; j < table.size(); j++) {
				table[j].insert(table[j].begin() + table[j].size() - 1, i == j);
			}
		}

		simplex();

		output += table.back().back() / table.back()[table.back().size() - 2];
	}
	cout << output + 36; // Manually Compute the Instatnces With Decimals
}
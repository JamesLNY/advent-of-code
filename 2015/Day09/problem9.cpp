#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>

using namespace std;

// TSP code taken from https://www.geeksforgeeks.org/travelling-salesman-problem-using-dynamic-programming/

static int totalCost(int mask, int curr, int n, vector<vector<int>>& cost, vector<vector<int>>& memo) {
    if (mask == (1 << n) - 1) return 0;
    if (memo[curr][mask] != -1) return memo[curr][mask];

    int ans = INT_MAX;

    for (int i = 0; i < n; i++) {
        if ((mask & (1 << i)) == 0) {
            ans = min(ans, cost[curr][i] + totalCost((mask | (1 << i)), i, n, cost, memo));
        }
    }

    return memo[curr][mask] = ans;
}

static int tsp(vector<vector<int>>& cost) {
    int n = cost.size();
	int output = INT_MAX;
	for (int i = 0; i < n; i++) {
		vector<vector<int>> memo(n, vector<int>(1 << n, -1));
		output = min(output, totalCost(1 << i, i, n, cost, memo));
	}
	return output;
}

static void part1() {
	ifstream input("input9.txt");
	string inputLine;
	vector<string> parsedInput;
	vector<vector<string>> paths;
	map<string, int> key;
	if (input.is_open()) {
		while (input.good()) {
			parsedInput.clear();
			for (int i = 0; i < 2; i++) {
				input >> inputLine;
				if (key.count(inputLine) == 0) key[inputLine] = key.size();
				parsedInput.push_back(inputLine);
				input >> inputLine;
			}
			input >> inputLine;
			parsedInput.push_back(inputLine);
			paths.push_back(parsedInput);
		}
	}
	vector<vector<int>> distances(key.size(), vector<int>(key.size(), 0));
	for (vector<string> path : paths) {
		distances[key[path[0]]][key[path[1]]] = stoi(path[2]);
		distances[key[path[1]]][key[path[0]]] = stoi(path[2]);
	}
	input.close();
	cout << tsp(distances);
}

static void part2() {
	ifstream input("input9.txt");
	string inputLine;
	vector<string> parsedInput;
	vector<vector<string>> paths;
	map<string, int> key;
	if (input.is_open()) {
		while (input.good()) {
			parsedInput.clear();
			for (int i = 0; i < 2; i++) {
				input >> inputLine;
				if (key.count(inputLine) == 0) key[inputLine] = key.size();
				parsedInput.push_back(inputLine);
				input >> inputLine;
			}
			input >> inputLine;
			parsedInput.push_back(inputLine);
			paths.push_back(parsedInput);
		}
	}
	vector<vector<int>> distances(key.size(), vector<int>(key.size(), 0));
	for (vector<string> path : paths) {
		distances[key[path[0]]][key[path[1]]] = stoi(path[2]);
		distances[key[path[1]]][key[path[0]]] = stoi(path[2]);
	}
	input.close();
	cout << tsp(distances);
}
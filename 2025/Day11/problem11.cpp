#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>

using namespace std;

static map<string, vector<string>> m;
static map<string, int> cache;

static int check(string s) {
	if (cache.count(s)) return cache[s];

	int output = 0;
	for (string next : m[s]) {
		output += check(next);
	}

	cache[s] = output;
	return output;
}

static void parseInput() {
	string temp;
	fstream input("input11.txt");

	while (getline(input, temp)) {
		stringstream line(temp);
		line >> temp;
		string from = temp.substr(0, 3);
		while (line >> temp) {
			if (m.count(temp)) {
				m[temp].push_back(from);
			}
			else {
				m[temp] = { from };
			}
		}

	}
}

static void part1() {
	parseInput();
	cache["you"] = 1;
	cout << check("out");
}

static void part2() {
	parseInput();

	cache["svr"] = 1;
	cache["dac"] = 0;
	cache["out"] = 0;
	long long srvToFft = check("fft");
	cache.clear();
	cache["fft"] = 1;
	cache["svr"] = 0;
	cache["out"] = 0;
	long long fftToDac = check("dac");
	cache.clear();
	cache["dac"] = 1;
	cache["svr"] = 0;
	cache["fft"] = 0;
	long long dacToOut = check("out");

	long long output = srvToFft * fftToDac * dacToOut;

	cache.clear();
	cache["svr"] = 1;
	cache["fft"] = 0;
	cache["out"] = 0;
	long long srvToDac= check("dac");
	cache.clear();
	cache["dac"] = 1;
	cache["svr"] = 0;
	cache["out"] = 0;
	long long dacToFft = check("fft");
	cache.clear();
	cache["fft"] = 1;
	cache["svr"] = 0;
	cache["dac"] = 0;
	long long fftToOut = check("out");

	output += srvToDac * dacToFft * fftToOut;

	cout << output;
}
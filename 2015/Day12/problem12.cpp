#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

static void part1() {
	ifstream input("input12.txt");
	string inputLine, number;
	int output = 0;
	if (input.is_open()) {
		input >> inputLine;
		for (int i = 0; i < inputLine.size(); i++) {
			if (isdigit(inputLine[i])) {
				number = inputLine.substr(i, 1);
				if (inputLine[i - 1] == '-') number = '-' + number;
				while (isdigit(inputLine[++i])) number += inputLine[i];
				output += stoi(number);
			}
		}
	}
	cout << output;
}


static vector<int> parseObject(string s) {
	bool ignore = false;
	int result = 0, size = 1;
	for (int i = 0; i < s.size(); i++) {
		if (s[i] == ']') return result;
		if (s[i] == '}') return ignore ? 0 : result;
	}
}

static void part2() {
	ifstream input("input12.txt");
	string inputLine, number;
	int output = 0;
	if (input.is_open()) {
		input >> inputLine;
	}
	input.close();
	json data = json::parse(inputLine);
	for (auto element : data) {

	}
	cout << output;
}
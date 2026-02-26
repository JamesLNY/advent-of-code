#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

static vector<vector<string>> instructions;
static map<string, uint16_t> values;

static bool isNumber(string s) {
	return all_of(s.begin(), s.end(), isdigit);
}

static uint16_t dfs(string value) {
	if (values.count(value) != 0) return values[value];
	uint16_t result = 0;
	for (vector<string> instruction : instructions) {
		if (instruction.back() == value) {
			switch (instruction.size()) {
			case 3:
				if (isNumber(instruction[0])) {
					result = (uint16_t) stoi(instruction[0]);
				}
				else {
					result = dfs(instruction[0]);
				}
				break;
			case 4:
				if (isNumber(instruction[1])) {
					result = ~ (uint16_t) stoi(instruction[1]);
				}
				else {
					result = ~dfs(instruction[1]);
				}
				break;
			case 5:
				uint16_t paramater1 = isNumber(instruction[0]) ? (uint16_t) stoi(instruction[0]) : dfs(instruction[0]);
				uint16_t paramater2 = isNumber(instruction[2]) ? (uint16_t) stoi(instruction[2]) : dfs(instruction[2]);
				if (instruction[1] == "AND") {
					result = paramater1 & paramater2;
				}
				else if (instruction[1] == "OR") {
					result = paramater1 | paramater2;
				}
				else if (instruction[1] == "RSHIFT") {
					result = paramater1 >> paramater2;
				}
				else if (instruction[1] == "LSHIFT") {
					result = paramater1 << paramater2;
				}
				break;
			}
		}
	}
	values[value] = result;
	return result;
}

static void part1() {
	ifstream input("input7.txt");
	string inputLine;
	stringstream inputLineStream;
	vector<string> parsedInput;
	if (input.is_open()) {
		while (getline(input, inputLine)) {
			parsedInput.clear();
			inputLineStream.clear();
			inputLineStream.str(inputLine);
			while (inputLineStream >> inputLine) parsedInput.push_back(inputLine);
			instructions.push_back(parsedInput);
		}
	}
	input.close();
	cout << dfs("a");
}

static void part2() {
	ifstream input("input7.txt");
	string inputLine;
	stringstream inputLineStream;
	vector<string> parsedInput;
	if (input.is_open()) {
		while (getline(input, inputLine)) {
			parsedInput.clear();
			inputLineStream.clear();
			inputLineStream.str(inputLine);
			while (inputLineStream >> inputLine) parsedInput.push_back(inputLine);
			instructions.push_back(parsedInput);
		}
	}
	input.close();
	uint16_t temp = dfs("a");
	values.clear();
	values["b"] = temp;
	cout << dfs("a");
}
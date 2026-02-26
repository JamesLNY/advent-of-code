#include <iostream>
#include <fstream>
#include <string>

using namespace std;

static void part1() {
	ifstream input("input8.txt");
	string inputLine;
	int output = 0;
	if (input.is_open()) {
		while (input >> inputLine) {
			for (int i = 1; i < inputLine.size() - 1; i++) {
				if (inputLine[i] == '\\') {
					if (inputLine[i + 1] == '\\' || inputLine[i + 1] == '\"') {
						output++;
					}
					if (inputLine[i + 1] == 'x' && isxdigit(inputLine[i + 2]) && isxdigit(inputLine[i + 3])) {
						output += 3;
						i += 2;
					}
					i++;
				}
			}
			output += 2;
		}
	}
	input.close();
	cout << output;
}

static void part2() {
	ifstream input("input8.txt");
	string inputLine;
	int output = 0;
	if (input.is_open()) {
		while (input >> inputLine) {
			for (int i = 0; i < inputLine.size(); i++) {
				if (inputLine[i] == '\\' || inputLine[i] == '\"') {
					output++;
				}
			}
			output += 2;
		}
	}
	input.close();
	cout << output;
}
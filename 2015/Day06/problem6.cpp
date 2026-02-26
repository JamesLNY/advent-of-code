#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

static vector<vector<bool>> grid(1000, vector<bool>(1000, false));

static void toggle(int x1, int y1, int x2, int y2) {
	for (int y = y1; y <= y2; y++) {
		for (int x = x1; x <= x2; x++) {
			grid[y][x] = !grid[y][x];
		}
	}
}

static void turnOff(int x1, int y1, int x2, int y2) {
	for (int y = y1; y <= y2; y++) {
		for (int x = x1; x <= x2; x++) {
			grid[y][x] = false;
		}
	}
}

static void turnOn(int x1, int y1, int x2, int y2) {
	for (int y = y1; y <= y2; y++) {
		for (int x = x1; x <= x2; x++) {
			grid[y][x] = true;
		}
	}
}

static void part1() {
	ifstream input("input6.txt");
	string inputLine;
	stringstream inputLineStream;
	vector<int> parsedInput;
	int output = 0;
	if (input.is_open()) {
		while (input.good()) {
			getline(input, inputLine);
			inputLineStream.clear();
			inputLineStream.str(inputLine);
			parsedInput.clear();
			getline(inputLineStream, inputLine, ' ');
			if (inputLine == "toggle") {
				getline(inputLineStream, inputLine, ',');
				parsedInput.push_back(stoi(inputLine));
				getline(inputLineStream, inputLine, ' ');
				parsedInput.push_back(stoi(inputLine));
				getline(inputLineStream, inputLine, ' ');
				getline(inputLineStream, inputLine, ',');
				parsedInput.push_back(stoi(inputLine));
				getline(inputLineStream, inputLine, ' ');
				parsedInput.push_back(stoi(inputLine));
				toggle(parsedInput[0], parsedInput[1], parsedInput[2], parsedInput[3]);
			}
			else if (inputLine == "turn") {
				getline(inputLineStream, inputLine, ' ');
				if (inputLine == "off") {
					getline(inputLineStream, inputLine, ',');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					getline(inputLineStream, inputLine, ',');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					parsedInput.push_back(stoi(inputLine));
					turnOff(parsedInput[0], parsedInput[1], parsedInput[2], parsedInput[3]);
				}
				else {
					getline(inputLineStream, inputLine, ',');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					getline(inputLineStream, inputLine, ',');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					parsedInput.push_back(stoi(inputLine));
					turnOn(parsedInput[0], parsedInput[1], parsedInput[2], parsedInput[3]);
				}
			}
		}
	}
	input.close();
	for (int y = 0; y < 1000; y++) {
		for (int x = 0; x < 1000; x++) {
			if (grid[y][x]) output++;
		}
	}
	cout << output;
}

static vector<vector<int>> grid2(1000, vector<int>(1000, 0));

static void toggle2(int x1, int y1, int x2, int y2) {
	for (int y = y1; y <= y2; y++) {
		for (int x = x1; x <= x2; x++) {
			grid2[y][x] += 2;
		}
	}
}

static void turnOff2(int x1, int y1, int x2, int y2) {
	for (int y = y1; y <= y2; y++) {
		for (int x = x1; x <= x2; x++) {
			if (grid2[y][x] > 0) grid2[y][x]--;
		}
	}
}

static void turnOn2(int x1, int y1, int x2, int y2) {
	for (int y = y1; y <= y2; y++) {
		for (int x = x1; x <= x2; x++) {
			grid2[y][x]++;
		}
	}
}

static void part2() {
	ifstream input("input6.txt");
	string inputLine;
	stringstream inputLineStream;
	vector<int> parsedInput;
	int output = 0;
	if (input.is_open()) {
		while (input.good()) {
			getline(input, inputLine);
			inputLineStream.clear();
			inputLineStream.str(inputLine);
			parsedInput.clear();
			getline(inputLineStream, inputLine, ' ');
			if (inputLine == "toggle") {
				getline(inputLineStream, inputLine, ',');
				parsedInput.push_back(stoi(inputLine));
				getline(inputLineStream, inputLine, ' ');
				parsedInput.push_back(stoi(inputLine));
				getline(inputLineStream, inputLine, ' ');
				getline(inputLineStream, inputLine, ',');
				parsedInput.push_back(stoi(inputLine));
				getline(inputLineStream, inputLine, ' ');
				parsedInput.push_back(stoi(inputLine));
				toggle2(parsedInput[0], parsedInput[1], parsedInput[2], parsedInput[3]);
			}
			else if (inputLine == "turn") {
				getline(inputLineStream, inputLine, ' ');
				if (inputLine == "off") {
					getline(inputLineStream, inputLine, ',');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					getline(inputLineStream, inputLine, ',');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					parsedInput.push_back(stoi(inputLine));
					turnOff2(parsedInput[0], parsedInput[1], parsedInput[2], parsedInput[3]);
				}
				else {
					getline(inputLineStream, inputLine, ',');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					getline(inputLineStream, inputLine, ',');
					parsedInput.push_back(stoi(inputLine));
					getline(inputLineStream, inputLine, ' ');
					parsedInput.push_back(stoi(inputLine));
					turnOn2(parsedInput[0], parsedInput[1], parsedInput[2], parsedInput[3]);
				}
			}
		}
	}
	input.close();
	for (int y = 0; y < 1000; y++) {
		for (int x = 0; x < 1000; x++) {
			output += grid2[y][x];
		}
	}
	cout << output;
}
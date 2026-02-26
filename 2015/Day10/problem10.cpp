#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>

using namespace std;

static string evaluate(string s) {
	char previous = s[0];
	int count = 0;
	string output = "";
	for (int i = 0; i < s.size(); i++) {
		if (s[i] == previous) {
			count++;
		}
		else {
			output += to_string(count);
			output += previous;
			count = 1;
		}
		previous = s[i];
	}
	output += to_string(count);
	output += previous;
	return output;
}

static void part1() {
	ifstream input("input10.txt");
	string current;
	if (input.is_open()) {
		input >> current;
	}
	for (int i = 0; i < 40; i++) {
		current = evaluate(current);
	}
	cout << current.size();
}

static void part2() {
	ifstream input("input10.txt");
	string current;
	if (input.is_open()) {
		input >> current;
	}
	for (int i = 0; i < 50; i++) {
		current = evaluate(current);
	}
	cout << current.size();
}
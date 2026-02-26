#include <iostream>
#include <fstream>
#include <string>
#include <set>

using namespace std;

static int password[8];
static int invalidChars[] = { 'i' - 'a', 'o' - 'a', 'l' - 'a' };

static bool evaluatePassword(int password[8]) {
	bool increment = false;
	set<int> overlaps;
	for (int i = 0; i < 8; i++) {
		if (find(begin(invalidChars), end(invalidChars), password[i]) != end(invalidChars)) return false;
		if (i < 7 && password[i] == password[i + 1]) overlaps.insert(password[i]);
		if (i < 6 && password[i + 2] == password[i + 1] + 1 && password[i + 1] == password[i] + 1) increment = true;
	}
	return increment && overlaps.size() >= 2;
}

static void incrementPassword() {
	int i = 7;
	while (i >= 0) {
		password[i]++;
		if (password[i] >= 26) {
			password[i] = 0;
			i--;
		}
		else {
			break;
		}
	}
}

static void part1() {
	ifstream input("input11.txt");
	string current;
	if (input.is_open()) {
		input >> current;
		for (int i = 0; i < 8; i++) {
			password[i] = current[i] - 'a';
		}
	}
	while (!evaluatePassword(password)) {
		int i = 7;
		while (i >= 0) {
			password[i]++;
			if (password[i] >= 26) {
				password[i] = 0;
				i--;
			}
			else {
				break;
			}
		}
	}
	for (int i = 0; i < 8; i++) {
		cout << (char) (password[i] + 'a');
	}
}

static void part2() {
	ifstream input("input11.txt");
	string current;
	if (input.is_open()) {
		input >> current;
		for (int i = 0; i < 8; i++) {
			password[i] = current[i] - 'a';
		}
	}
	while (!evaluatePassword(password)) {
		incrementPassword();
	}
	incrementPassword();
	while (!evaluatePassword(password)) {
		incrementPassword();
	}
	for (int i = 0; i < 8; i++) {
		cout << (char)(password[i] + 'a');
	}
}
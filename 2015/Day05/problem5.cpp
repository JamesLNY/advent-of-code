#include <fstream>
#include <iostream>
#include <string>
#include <set>

using namespace std;

static bool isvowel(char ch) {
    for (char c : {'a', 'e', 'i', 'o', 'u'}) {
        if (ch == c) return true;
    }
    return false;
}

static void part1() {
    int output = 0, vowelcount;
    bool foundDouble, valid;
    ifstream input("input5.txt");
    string inputLine;
    if (input.is_open()) {
        while (getline(input, inputLine)) {
            vowelcount = 0;
            foundDouble = false;
            valid = true;
            for (int i = 0; i < inputLine.length(); i++) {
                if (isvowel(inputLine[i])) vowelcount++;
                if (i != inputLine.length() - 1) {
                    if (inputLine[i] == inputLine[i + 1]) foundDouble = true;
                    for (string s : {"ab", "cd", "pq", "xy"}) {
                        if (s == inputLine.substr(i, 2)) valid = false;
                    }
                }
            }
            if (foundDouble && vowelcount >= 3 && valid) output++;
        }
    }
    input.close();
    cout << output;
}

static void part2() {
    int output = 0;
    bool requirement1, requirement2;
    ifstream input("input5.txt");
    string inputLine;
    set<string> found;
    if (input.is_open()) {
        while (getline(input, inputLine)) {
            requirement1 = false;
            requirement2 = false;
            found.clear();
            for (int i = 0; i < inputLine.length(); i++) {
                if (i < inputLine.length() - 1) {
                    if (inputLine[i + 2] == inputLine[i]) requirement1 = true;
                }
                if (i > 1 && i < inputLine.length() - 1) {
                    found.insert(inputLine.substr(i - 2, 2));
                    if (found.count(inputLine.substr(i, 2))) {
                        requirement2 = true;
                    }
                }
            }
            if (requirement1 && requirement2) output++;
        }
    }
    input.close();
    cout << output;
}
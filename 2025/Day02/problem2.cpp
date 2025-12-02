#include <iostream>
#include <fstream>
#include <string>

using namespace std;

static void part1() {
    ifstream input("input2.txt");
    long long output = 0;
    string temp;
    while (getline(input, temp, ',')) {
        int length = find(temp.begin(), temp.end(), '-') - temp.begin();
        long long lower = stoll(temp.substr(0, length)), upper = stoll(temp.substr(length + 1));
        for (long long i = lower; i <= upper; i++) {
            string s = to_string(i);
            if (s.substr(0, s.size() / 2) == s.substr(s.size() / 2)) output += i;
        }
    }
    input.close();
    cout << output;
}

static bool checkRepeat(string s, string part) {
    for (int i = 0; i < s.size(); i += part.size()) {
        if (s.substr(i, part.size()) != part) return false;
    }
    return true;
}

static void part2() {
    ifstream input("input2.txt");
    long long output = 0;
    string temp;
    while (getline(input, temp, ',')) {
        int length = find(temp.begin(), temp.end(), '-') - temp.begin();
        long long lower = stoll(temp.substr(0, length)), upper = stoll(temp.substr(length + 1));
        for (long long i = lower; i <= upper; i++) {
            string s = to_string(i);
            for (int split = 1; split <= to_string(i).size() / 2; split++) {
                if (s.size() % split != 0) continue;
                string cut = s.substr(0, split);
                if (checkRepeat(s, cut)) {
                    output += i;
                    break;
                }
            }
        }
    }
    input.close();
    cout << output;
}
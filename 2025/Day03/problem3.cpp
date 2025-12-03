#include <iostream>
#include <fstream>
#include <string>

using namespace std;

static void part1() {
    ifstream input("input3.txt");
    string temp;
    int output = 0;
    while (input >> temp) {
        int firstDigit = temp[0] - '0', secondDigit = 0;
        for (int i = 1; i < temp.size(); i++) {
            int num = temp[i] - '0';
            if (i < temp.size() - 1 && num > firstDigit) {
                firstDigit = num;
                secondDigit = 0;
                continue;
            }
            else if (num > secondDigit) {
                secondDigit = num;
            }
        }
        output += firstDigit * 10 + secondDigit;
    }
    input.close();
    cout << output;
}

static void part2() {
    ifstream input("input3.txt");
    string temp;
    long long output = 0;
    while (input >> temp) {
        int digits[12] = { 0 };
        long long curr = 0;
        for (int i = 0; i < temp.size(); i++) {
            int num = temp[i] - '0';
            for (int n = 0; n < 12; n++) {
                if (temp.size() - i < 12 - n) continue;
                if (num > digits[n]) {
                    digits[n] = num;
                    for (int k = n + 1; k < 12; k++) digits[k] = 0;
                    break;
                }
            }
        }
        for (int i = 0; i < 12; i++) {
            curr += digits[i];
            curr *= 10;
        }
        curr /= 10;
        output += curr;
    }
    input.close();
    cout << output;
}
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

static void part1() {
    int output = 0;
    ifstream input("input1.txt");
    string sequence;
    input >> sequence;
    input.close();
    for (int i = 0; i < sequence.size(); i++) sequence[i] == ')' ? output-- : output++;
    cout << output;
}

static void part2() {
    int output = 0;
    ifstream input("input1.txt");
    string sequence;
    input >> sequence;
    input.close();
    for (int i = 0; i < sequence.size(); i++) {
        sequence[i] == ')' ? output-- : output++;
        if (output == -1) {
            cout << i + 1;
            break;
        }
    }
}
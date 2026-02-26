#include "md5.h"
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

static void part1() {
    ifstream input("input4.txt");
    string sequence, tempHash;
    input >> sequence;
    input.close();
    int index = 1;
    while (tempHash.substr(0, 5) != "00000") {
        index++;
        tempHash = sequence + to_string(index);
        tempHash = md5(tempHash);
    }
    cout << index;
}

static void part2() {
    ifstream input("input4.txt");
    string sequence, tempHash;
    input >> sequence;
    input.close();
    int index = 1;
    while (tempHash.substr(0, 6) != "000000") {
        index++;
        tempHash = sequence + to_string(index);
        tempHash = md5(tempHash);
    }
    cout << index;
}
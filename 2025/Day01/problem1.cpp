#include <iostream>
#include <fstream>
#include <string>

using namespace std;

static void part1() {
	ifstream input("input1.txt");
    int position = 50, output = 0;
    string temp;
    while (input >> temp) {
        char direction = temp[0];
        if (direction == 'L') {
            position -= stoi(temp.substr(1));
        }
        else {
            position += stoi(temp.substr(1));
        }
        position = (position % 100 + 100) % 100;
        if (position == 0) output++;
    }
    input.close();
    cout << output;
}

static void part2() {
    ifstream input("input1.txt");
    int position = 50, output = 0;
    string temp;
    while (input >> temp) {
        char direction = temp[0];
        int amount = stoi(temp.substr(1));
        if (direction == 'L') {
            if (position != 0 && position <= amount) output++;
            position -= amount;
        }
        else {
            position += amount;
        }
        output += abs(position) / 100;
        position = (position % 100 + 100) % 100;
    }
    input.close();
    cout << output;
}
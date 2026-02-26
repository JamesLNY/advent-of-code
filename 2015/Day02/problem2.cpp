#include <fstream>
#include <iostream>
#include <string>
#include <numeric>
#include <sstream>

using namespace std;

static void part1() {
    int output = 0;
    ifstream input("input2.txt");
    string dimension;
    stringstream temp;
    int dimensions[3];
    if (input.is_open()) {
        while (input.good()) {
            input >> dimension;
            temp.str(dimension);
            for (int i = 0; i < 3; i++) {
                getline(temp, dimension, 'x');
                dimensions[i] = stoi(dimension);
            }
            temp.clear();
            output += 2 * (dimensions[0] * dimensions[1] + dimensions[1] * dimensions[2] + dimensions[2] * dimensions[0]);
            output += min({ dimensions[0] * dimensions[1], dimensions[1] * dimensions[2], dimensions[2] * dimensions[0] });
        }
    }
    input.close();
    cout << output;
}

static void part2() {
    int output = 0;
    ifstream input("input2.txt");
    string dimension;
    stringstream temp;
    int dimensions[3];
    if (input.is_open()) {
        while (input.good()) {
            input >> dimension;
            temp.str(dimension);
            for (int i = 0; i < 3; i++) {
                getline(temp, dimension, 'x');
                dimensions[i] = stoi(dimension);
            }
            temp.clear();
            output += 2 * (accumulate(begin(dimensions), end(dimensions), 0) - *max_element(begin(dimensions), end(dimensions)));
            output += accumulate(begin(dimensions), end(dimensions), 1, multiplies<int>());
        }
    }
    input.close();
    cout << output;
}
#include <fstream>
#include <iostream>
#include <string>
#include <set>
#include <map>

using namespace std;

static void part1() {
    ifstream input("input3.txt");
    string sequence;
    set<pair<int, int>> houses;
    pair<int, int> coordinate = { 0, 0 };
    input >> sequence;
    input.close();
    houses.insert({ 0, 0 });
    map<char, pair<int, int>> directions = { { '^', {0, 1} }, { '>', {1, 0} }, { 'v', {0, -1} }, { '<', {-1, 0} } };
    for (int i = 0; i < sequence.size(); i++) {
        coordinate.first += directions[sequence[i]].first;
        coordinate.second += directions[sequence[i]].second;
        houses.insert(coordinate);
    }
    cout << houses.size();
}

static void part2() {
    ifstream input("input3.txt");
    string sequence;
    set<pair<int, int>> houses;
    pair<int, int> coordinate, coordinates[2];
    input >> sequence;
    input.close();
    houses.insert({ 0, 0 });
    map<char, pair<int, int>> directions = { { '^', {0, 1} }, { '>', {1, 0} }, { 'v', {0, -1} }, { '<', {-1, 0} } };
    for (int i = 0; i < sequence.size(); i++) {
        coordinate = coordinates[i % 2];
        coordinate.first += directions[sequence[i]].first;
        coordinate.second += directions[sequence[i]].second;
        coordinates[i % 2] = coordinate;
        houses.insert(coordinate);
    }
    cout << houses.size();
}
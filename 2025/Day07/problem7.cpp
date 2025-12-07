#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include <map>

using namespace std;

static void part1() {
    ifstream input("input7.txt");
    string temp;
    vector<set<int>> splitters;
    set<int> curr;
    long long output = 0;
    while (input >> temp) {
        set<int> row;
        for (int i = 0; i < temp.size(); i++) {
            if (temp[i] == 'S') curr.insert(i);
            if (temp[i] == '^') row.insert(i);
        }
        if (row.size() > 0) splitters.push_back(row);
    }
    for (set<int> row : splitters) {
        set<int> overlap;
        set_intersection(row.begin(), row.end(), curr.begin(), curr.end(), inserter(overlap, overlap.begin()));
        output += overlap.size();
        for (int i : overlap) {
            curr.erase(i);
            curr.insert({ i - 1, i + 1 });
        }
    }
    cout << output;
}

static void part2() {
    ifstream input("input7.txt");
    string temp;
    vector<set<int>> splitters;
    set<int> curr;
    long long output = 0;
    while (input >> temp) {
        set<int> row;
        for (int i = 0; i < temp.size(); i++) {
            if (temp[i] == 'S') curr.insert(i);
            if (temp[i] == '^') row.insert(i);
        }
        if (row.size() > 0) splitters.push_back(row);
    }
    vector<long long> paths(temp.size(), 0);
    paths[*curr.begin()] = 1;
    for (set<int> row : splitters) {
        set<int> overlap;
        set_intersection(row.begin(), row.end(), curr.begin(), curr.end(), inserter(overlap, overlap.begin()));
        output *= overlap.size();
        for (int i : overlap) {
            paths[i + 1] += paths[i];
            paths[i - 1] += paths[i];
            paths[i] = 0;
            curr.erase(i);
            curr.insert({ i - 1, i + 1 });
        }
    }
    for (int i : curr) output += paths[i];
    cout << output;
}
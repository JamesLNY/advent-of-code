#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <queue>
#include <set>
#include <array>

using namespace std;

static vector<int> parents, sizes;
static set<int> roots;
static vector<vector<long long>> coords;
static priority_queue<array<long long, 3>, vector<array<long long, 3>>, greater<array<long long, 3>>> minHeap;

static int findRoot(int i) {
    if (i == parents[i]) return i;
    return findRoot(parents[i]);
}

static void connect(int i, int j) {
    int iroot = findRoot(i);
    int jroot = findRoot(j);
    if (iroot == jroot) return;
    int isize = sizes[iroot];
    int jsize = sizes[jroot];
    if (isize < jsize) {
        roots.erase(iroot);
        parents[iroot] = jroot;
        sizes[jroot] += sizes[iroot];
    }
    else {
        roots.erase(jroot);
        parents[jroot] = iroot;
        sizes[iroot] += sizes[jroot];
    }
}

static void parseInput() {
    fstream input("input8.txt");
    string temp;
    while (input >> temp) {
        stringstream ss(temp);
        vector<long long> coord;
        while (getline(ss, temp, ',')) {
            coord.push_back(stoll(temp));
        }
        coords.push_back(coord);
    }
    parents.resize(coords.size());
    sizes.resize(coords.size());
    for (int i = 0; i < coords.size(); i++) {
        parents[i] = i;
        sizes[i] = 1;
        roots.insert(i);
    }
    for (int i = 0; i < coords.size(); i++) {
        for (int j = i + 1; j < coords.size(); j++) {
            long long dist = 0;
            for (int k = 0; k < 3; k++) {
                dist += (coords[i][k] - coords[j][k]) * (coords[i][k] - coords[j][k]);
            }
            minHeap.push({ dist, i, j });
        }
    }
}

static void part1() {
    parseInput();
    for (int i = 0; i < 1000; i++) {
        array<long long, 3> top = minHeap.top();
        minHeap.pop();
        connect(top[1], top[2]);
    }
    
    long long output = 1;
    for (int k = 0; k < 3; k++) {
        int currMax = 0, currIndex;
        for (int i : roots) {
            if (sizes[i] > currMax) {
                currMax = sizes[i];
                currIndex = i;
            }
        }
        output *= currMax;
        roots.erase(currIndex);
    }
    
    cout << output;
}

static void part2() {
    parseInput();
    while (!minHeap.empty()) {
        array<long long, 3> top = minHeap.top();
        minHeap.pop();
        connect(top[1], top[2]);
        if (roots.size() == 1) {
            cout << coords[top[1]][0] * coords[top[2]][0];
            break;
        }
    }
}
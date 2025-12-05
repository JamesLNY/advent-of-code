#include <iostream>
#include <fstream>
#include <string>
#include <vector>   
#include <queue>

using namespace std;

static void part1() {
    ifstream input("input4.txt");
    string temp;
    vector<vector<char>> map;
    int output = 0;
    vector<pair<int, int>> directions = { {1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1} };
    while (input >> temp) {
        map.push_back(vector<char>(temp.begin(), temp.end()));
    }
    input.close();
    for (int row = 0; row < map.size(); row++) {
        for (int col = 0; col < map[0].size(); col++) {
            if (map[row][col] == '@') {
                int numAdj = 0;
                for (pair<int, int> direction : directions) {
                    int newRow = row + direction.first, newCol = col + direction.second;
                    if (newRow < 0 || newRow >= map.size() || newCol < 0 || newCol >= map[0].size()) continue;
                    if (map[newRow][newCol] == '@') numAdj++;
                }
                if (numAdj < 4) output++;
            }
        }
    }
    cout << output;
}

static void part2() {
    ifstream input("input4.txt");
    string temp;
    vector<vector<char>> map;
    queue<pair<int, int>> toVisit;
    int output = 0;
    vector<pair<int, int>> directions = { {1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {1, -1}, {-1, -1} };
    while (input >> temp) {
        map.push_back(vector<char>(temp.begin(), temp.end()));
    }
    input.close();
    vector<vector<int>> adjacencies(map.size(), vector<int>(map[0].size(), -1));
    for (int row = 0; row < map.size(); row++) {
        for (int col = 0; col < map[0].size(); col++) {
            if (map[row][col] == '@') {
                int numAdj = 0;
                for (pair<int, int> direction : directions) {
                    int newRow = row + direction.first, newCol = col + direction.second;
                    if (newRow < 0 || newRow >= map.size() || newCol < 0 || newCol >= map[0].size()) continue;
                    if (map[newRow][newCol] == '@') numAdj++;
                }
                adjacencies[row][col] = numAdj;
                if (numAdj < 4) toVisit.push({ col, row });
            }
        }
    }
    while (!toVisit.empty()) {
        pair<int, int> next = toVisit.front();
        toVisit.pop();
        output++;
        for (pair<int, int> direction : directions) {
            int newRow = next.second + direction.first, newCol = next.first + direction.second;
            if (newRow < 0 || newRow >= map.size() || newCol < 0 || newCol >= map[0].size()) continue;
            adjacencies[newRow][newCol]--;
            if (adjacencies[newRow][newCol] == 3) toVisit.push({ newCol, newRow });
        }
    }
    cout << output;
}
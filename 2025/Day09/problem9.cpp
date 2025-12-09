#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <queue>

using namespace std;

void part1() {
    ifstream input("input9.txt");
    string temp;
    vector<pair<long long, long long>> points;
    long long output = 0;
    while (getline(input, temp) && temp.size() != 0) {
        int split = find(temp.begin(), temp.end(), ',') - temp.begin();
        points.push_back({ stoll(temp.substr(0, split)), stoll(temp.substr(split + 1)) });
    }
    for (int i = 0; i < points.size(); i++) {
        for (int j = i + 1; j < points.size(); j++) {
            output = (max(output, (abs(points[i].first - points[j].first) + 1) * (abs(points[i].second - points[j].second) + 1)));
        }
    }
    cout << output;
}

void part2() {
    ifstream input("input9.txt");
    string temp;
    vector<pair<long long, long long>> points;
    long long output = 0;
    while (getline(input, temp) && temp.size() != 0) {
        int split = find(temp.begin(), temp.end(), ',') - temp.begin();
        points.push_back({ stoll(temp.substr(0, split)), stoll(temp.substr(split + 1)) });
    }

    set<int> ix, iy;
    for (pair<long long, long long> point : points) {
        ix.insert(point.first);
        iy.insert(point.second);
    }
    map<int, int> convertX, convertY;
    int index = 1;
    for (int i : ix) {
        convertX[i] = index;
        index++;
    }
    index = 1;
    for (int i : iy) {
        convertY[i] = index;
        index++;
    }

    vector<vector<char>> grid(iy.size() + 2, vector<char>(ix.size() + 2, '.'));
    for (int i = 0; i < points.size(); i++) {
        pair<long long, long long> prev = points[i];
        pair<long long, long long> next = points[(i + 1) % points.size()];
        for (int x = min(convertX[next.first], convertX[prev.first]); x <= max(convertX[next.first], convertX[prev.first]); x++) {
            for (int y = min(convertY[prev.second], convertY[next.second]); y <= max(convertY[prev.second], convertY[next.second]); y++) {
                grid[y][x] = '#';
            }
        }
    }

    queue<pair<int, int>> bfs;
    bfs.push({ 0, 0 });
    vector<pair<int, int>> directions = { {1, 0}, {0, 1}, {-1, 0}, {0, -1} };
    while (!bfs.empty()) {
        pair<int, int> next = bfs.front();
        bfs.pop();
        if (next.first < 0 || next.first >= grid[0].size() || next.second < 0 || next.second >= grid.size()) continue;
        if (grid[next.second][next.first] == '#' || grid[next.second][next.first] == 'X') continue;
        grid[next.second][next.first] = 'X';
        for (pair<int, int> direction : directions) {
            bfs.push({ next.first + direction.first, next.second + direction.second });
        }
    }

    for (int i = 0; i < points.size(); i++) {
        for (int j = i + 1; j < points.size(); j++) {
            pair<long long, long long> prev = points[i];
            pair<long long, long long> next = points[j];
            bool viable = true;
            for (int x = min(convertX[next.first], convertX[prev.first]); x <= max(convertX[next.first], convertX[prev.first]); x++) {
                for (int y = min(convertY[prev.second], convertY[next.second]); y <= max(convertY[prev.second], convertY[next.second]); y++) {
                    if (grid[y][x] == 'X') {
                        viable = false;
                        break;
                    }
                }
                if (!viable) break;
            }
            if (viable) {
                output = max(output, (abs(prev.first - next.first) + 1) * (abs(prev.second - next.second) + 1));
            }
        }
    }
    cout << output;
}
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

static void part1() {
    ifstream input("input5.txt");
    string temp;
    vector<pair<long long, long long>> partialRanges;
    long long output = 0, prevHigh = 0;
    while (getline(input, temp) && temp.size() != 0) {
        int split = find(temp.begin(), temp.end(), '-') - temp.begin();
        partialRanges.push_back({ stoll(temp.substr(0, split)), stoll(temp.substr(split + 1)) });
    }
    sort(partialRanges.begin(), partialRanges.end());

    map<long long, long long> ranges;
    set<long long> lowers;
    for (pair<long long, long long> range : partialRanges) {
        if (range.second > prevHigh) {
            prevHigh = range.second;
            lowers.insert(range.first);
            ranges[range.first] = range.second;
        }
    }

    while (getline(input, temp)) {
        long long ingredient = stoll(temp);
        auto upper = upper_bound(lowers.begin(), lowers.end(), ingredient);
        if (upper == lowers.begin()) continue;
        if (ingredient <= ranges[*prev(upper)]) output++;
    }

    input.close();
    cout << output;
}

static void part2() {
    ifstream input("input5.txt");
    string temp;
    vector<pair<long long, long long>> ranges;
    long long output = 0, prevHigh = 0;
    while (getline(input, temp) && temp.size() != 0) {
        int split = find(temp.begin(), temp.end(), '-') - temp.begin();
        ranges.push_back({ stoll(temp.substr(0, split)), stoll(temp.substr(split + 1)) });
    }
    sort(ranges.begin(), ranges.end());

    for (pair<long long, long long> range : ranges) {
        if (range.second <= prevHigh) continue;
        output += range.second - range.first + 1 - max(0ll, prevHigh - range.first + 1);
        prevHigh = range.second;
    }

    input.close();
    cout << output;
}
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <numeric>

using namespace std;

static void part1() {
    ifstream input("input6.txt");
    string temp;
    stringstream ss;
    vector<vector<int>> numbers;
    long long output = 0, index = 0;
    while (getline(input, temp) && (isdigit(temp[0]) || temp[0] == ' ')) {
        ss.str(temp);
        index = 0;
        while (ss >> temp) {
            if (index >= numbers.size()) numbers.push_back({});
            numbers[index].push_back(stoi(temp));
            index++;
        }
        ss.clear();
    }
    input.close();
    ss.str(temp);
    index = 0;
    while (ss >> temp) {
        if (temp[0] == '*') {
            output += accumulate(numbers[index].begin(), numbers[index].end(), 1ll, multiplies<long long>());
        }
        else {
            output += accumulate(numbers[index].begin(), numbers[index].end(), 0ll);
        }
        index++;
    }
    cout << output;
}

static void part2() {
    ifstream input("input6.txt");
    string temp;
    vector<vector<char>> numbers;
    long long output = 0;
    while (getline(input, temp) && (isdigit(temp[0]) || temp[0] == ' ')) {
        for (int i = 0; i < temp.size(); i++) {
            if (i >= numbers.size()) numbers.push_back({});
            if (temp[i] != ' ') numbers[i].push_back(temp[i]);
        }
    }
    input.close();
    vector<int> curr;
    char operation = temp[0];
    for (int i = 0; i < temp.size(); i++) {
        if (numbers[i].size() > 0) curr.push_back(stoi(string(numbers[i].begin(), numbers[i].end())));
        if (i == temp.size() - 1 || temp[i + 1] != ' ') {
            if (operation == '*') {
                output += accumulate(curr.begin(), curr.end(), 1ll, multiplies<long long>());
            }
            else {
                output += accumulate(curr.begin(), curr.end(), 0ll);
            }
            curr.clear();
            operation = temp[i + 1];
        }
    }
    cout << output;
}
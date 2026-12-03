#include <bits/stdc++.h>
using namespace std;

using Lines = std::vector<std::string>;

void part1(const Lines &lines) {

    unordered_map<int, vector<int>> trees; 
    unordered_map<int, set<int>> trees_s; 


    int counter = 0;

    for (int i = 0; i < lines.size(); ++i) {
        for (int j = 0; j < lines[0].size(); ++j) if (lines[i][j] == '#') {
            trees[i].push_back(j);
            trees_s[i].insert(j);
        }
    }

    for (int i = 0; i < lines.size(); ++i) {
        for (int j = 0; j < trees[i].size(); ++j) {
            for (int k = j + 1; k < trees[i].size(); ++k) {
                counter += (trees_s[i + (trees[i][k] - trees[i][j])].find(trees[i][j]) != trees_s[i + (trees[i][k] - trees[i][j])].end() && trees_s[i + (trees[i][k] - trees[i][j])].find(trees[i][k]) != trees_s[i + (trees[i][k] - trees[i][j])].end());
            }
        }
    }

    cout << counter << '\n';
}

void part2(const Lines &lines) {
    vector<pair<int, int>> trees;

    int counter = 0;

    for (int i = 0; i < lines.size(); ++i) {
        for (int j = 0; j < lines[0].size(); ++j) if (lines[i][j] == '#') {
            trees.push_back({i, j});
        }
    }

    for (int i = 0; i < trees.size(); ++i) {
        for (int j = i + 1; j < trees.size(); ++j) {
            auto a = trees[i], b = trees[j];
            int x_1 = a.first + (a.second - b.second), y_1 = a.second + (b.first - a.first), x_2 = b.first + (a.second - b.second), y_2 = b.second + (b.first - a.first);
            if (x_1 >= 0 && x_1 < lines.size() && x_2 >= 0 && x_2 < lines.size() && y_1 >= 0 && y_1 < lines[0].size() && y_2 >= 0 && y_2 < lines[0].size())
                counter += (lines[x_1][y_1] == '#' && lines[x_2][y_2] == '#');
        }
    }

    counter /= 2;

    cout << counter << '\n';
}

int main() {
    Lines lines;
    for (std::string line; std::getline(std::cin, line);) {
        lines.push_back(line);
    }

    cout << "Part 1: "; part1(lines);
    cout << "Part 2: "; part2(lines);
}

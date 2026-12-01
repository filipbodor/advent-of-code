#include <bits/stdc++.h>
using namespace std;

using Lines = vector<int>;

void part1(vector<int> lines) {
    unordered_map<int, int> counter;
    vector<int> wo;
    for (auto line : lines) {
        if (counter[line] == 0) wo.push_back(line);
        counter[line]++;
    }


    sort(wo.begin(), wo.end(), [&](int a, int b) {
        return counter[a] >= counter[b];
    });


    printf("%ld\n", (long long)wo[0] * (long long)wo[1] * (long long)wo[2]);
}

void part2(vector<int> lines) {
    unordered_map<int, int> counter;
    vector<int> wo;
    for (auto line : lines) {
        if (counter[line] == 0) wo.push_back(line);
        counter[line]++;
    }


    sort(wo.begin(), wo.end(), [&](int a, int b) {
        return counter[a] < counter[b];
    });


    printf("%ld\n", (long long)wo[0] * (long long)wo[1] * (long long)wo[2]);
}

int main() {
    Lines lines;
    for (int line; cin >> line;) {
        lines.push_back(line);
    }

    cout << "Part 1: "; part1(lines);
    cout << "Part 2: "; part2(lines);
}

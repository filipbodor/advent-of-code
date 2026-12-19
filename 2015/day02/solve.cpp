#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> boxes;

void part1() {
    int counter = 0;
    for (int i = 0; i < boxes.size(); ++i) {
        counter += 2 * (boxes[i][0] * boxes[i][1] + boxes[i][0] * boxes[i][2] + boxes[i][2] * boxes[i][1]) + (boxes[i][0] * boxes[i][1]);
    }
    cout << counter << '\n';
}

void part2() {
    int counter = 0;
    for (int i = 0; i < boxes.size(); ++i) {
        counter += 2 * (boxes[i][0] + boxes[i][1]) + (boxes[i][0] * boxes[i][1] * boxes[i][2]);
    }
    cout << counter << '\n';
}

int main() {
    int x, y, z;
    while (scanf("%dx%dx%d", &x, &y, &z) == 3) {
        boxes.push_back({x, y, z});
        sort(boxes[boxes.size() - 1].begin(), boxes[boxes.size() - 1].end());
    }

    cout << "Part 1: "; part1();
    cout << "Part 2: "; part2();
}

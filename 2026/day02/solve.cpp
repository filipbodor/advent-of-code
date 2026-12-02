#include <bits/stdc++.h>
using namespace std;

unordered_map<char, int> chars {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};

void part1(string &input) {
    int res = 0;

    if (chars[input[0]] <= chars['r']) res += chars[input[0]] + 6 - chars['r'];
    else res += chars[input[0]] - chars['r'];


    for (int i = 0; i < input.size() - 1; ++i) {
        if (chars[input[i + 1]] <= chars[input[i]]) res += chars[input[i + 1]] + 6 - chars[input[i]];
        else res += chars[input[i + 1]] - chars[input[i]];
    }


    cout << res << '\n';
}

unordered_map<char, int> chars_c {
    {'r', 0},
    {'o', 0},
    {'y', 0},
    {'g', 0},
    {'b', 0},
    {'v', 0},
};
vector<char> chars_v {'r', 'v', 'b', 'g', 'y', 'o'};

void part2(string &input) {
    for (int i = 0; i < input.size(); ++i) {
        chars_c[input[i]]++;
    }

    vector<char> rem {};

    for (int i = 0; i < 6; ++i) if (chars_c[chars_v[i]] > 0) rem.push_back(chars_v[i]);

    int counter = 0;

    for (int i = 0; i < rem.size(); ++i) {
        counter += 6 * (chars_c[rem[i]] - 1);

        if (i != (int)rem.size() - 1) counter += chars[rem[i + 1]] + 6 - chars[rem[i]];
    }

    cout << counter << '\n';
}


int main() {
    string input;
    cin >> input;

    cout << "Part 1: "; part1(input);
    cout << "Part 2: "; part2(input);
}

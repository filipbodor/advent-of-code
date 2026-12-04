#include <bits/stdc++.h>
using namespace std;

using Lines = std::vector<std::string>;

void part1(const Lines &lines) {

    int counter = 0;

    for (string line : lines) {
        vector<char> curr;

        for (int i = 1; i <= line.size(); ++i) {
            curr.assign(i, '?');
            int flag = 1;
            for (int j = 0; j < line.size() && flag; j += i) {
                for (int k = 0; k < i && flag && j + k < line.size(); ++k) {
                    if (curr[k] == '?') {
                        curr[k] = line[j + k];
                    } else if (line[j + k] != '?' && curr[k] != line[j + k]) {
                        flag = 0;
                    }
                }
            }
            if (flag) {
                counter += i;
                break;
            }
        }
    }

    cout << counter << '\n';
}

void part2(const Lines &lines) {
    int ans;

    string input = "";

    for (string line : lines) input += line;

    vector<char> curr;

    for (int i = 1; i <= input.size(); ++i) {
        curr.assign(i, '?');
        int flag = 1;
        for (int j = 0; j < input.size() && flag; j += i) {
            for (int k = 0; k < i && flag && j + k < input.size(); ++k) {
                if (curr[k] == '?') {
                    curr[k] = input[j + k];
                } else if (input[j + k] != '?' && curr[k] != input[j + k]) {
                    flag = 0;
                }
            }
        }
        if (flag) {
            ans = i;
            break;
        }
    }

    cout << ans << '\n';
}

int main() {
    Lines lines;
    for (std::string line; std::getline(std::cin, line);) {
        lines.push_back(line);
    }

    cout << "Part 1: "; part1(lines);
    cout << "Part 2: "; part2(lines);
}

#include <bits/stdc++.h>
using namespace std;


void part1(string input) {
    int counter = 0;
    for (char c : input) {
        if (c == '(') counter++;
        else counter--;
    }

    cout << counter << '\n';
}

void part2(string input) {
    int counter = 0;
    int ans = 0;
    for (int i = 0; i < input.size(); ++i) {
        if (input[i] == '(') counter++;
        else counter--;
        
        if (counter < 0) {
            ans = i + 1;
            break;
        }
    }
    cout << ans << '\n';
}

int main() {
    string input;
    cin >> input;

    cout << "Part 1: "; part1(input);
    cout << "Part 2: "; part2(input);
}

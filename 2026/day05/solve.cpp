#include <bits/stdc++.h>
using namespace std;

string convert(int a) {
    string res = "";
    while (a) {
        res = (char)((a % 10) + '0') + res;
        a /= 10;
    }
    return res == "" ? "0" : res;
}

int c0(int a, int b) {
    return a * 10 + b;
}

int c1(int a, int b) {
    return a * b;
}

int c2(int a, int b) {
    return a / b;
}

int c3(int a, int b, int c) {
    string o = convert(a);
    for (int i = 0; i < o.size(); ++i) if (o[i] == b + '0') o[i] = c + '0';
    int res = 0;
    for (int i = 0; i < o.size(); ++i) {
        res = res * 10 + (o[i] - '0');
    }
    return res;
}

int c4(int a) {
    vector<int> bin {};
    while (a) {
        bin.push_back(a % 2);
        a /= 2;
    }
    int res = 0;
    for (int i = 0; i < bin.size(); i += 3) {
        int cur = 0;
        for (int j = 0; j < 3 && i + j < bin.size(); j++) {
            cur += bin[i + j] * pow(2, j);
        }
        res = cur * pow(10, i / 3) + res;
    }
    return res;
}

int c5(int a) {
    return a / 10;
}

int getRes(int cur, int i, vector<vector<int>> &coms) {
    if (coms[i][0] == 0) {
        return c0(cur, coms[i][1]);
    } else if (coms[i][0] == 1) {
        return c1(cur, coms[i][1]);
    } else if (coms[i][0] == 2) {
        return c2(cur, coms[i][1]);
    } else if (coms[i][0] == 3) {
        return c3(cur, coms[i][1], coms[i][2]);
    } else if (coms[i][0] == 4) {
        return c4(cur);
    } else {
        return c5(cur);
    }
}

void part1(vector<vector<int>> &coms) {
    set<int> reses {};
    int res = 0;
    for (int i = 0; i < coms.size(); ++i) {
        res = getRes(res, i, coms);
        reses.insert(res);
        for (int j = 0; j < coms.size(); ++j) {
            int last = res;
            res = getRes(res, j, coms);
            reses.insert(res);
            for (int k = 0; k < coms.size(); ++k) {
                int last2 = res;
                res = getRes(res, k, coms);
                reses.insert(res);
                res = last2;
            }
            res = last;
        }
        res = 0;
    } 

    int sum = 0;
    for (auto it = reses.begin(); it != reses.end(); ++it) {
        sum += *it;
    }
    

    cout << sum << '\n';
}

void rec(int cur, vector<vector<int>> &coms, set<int> &reses) {
    for (int k = 0; k < coms.size(); ++k) {
        int res = getRes(cur, k, coms);
        if (reses.find(res) == reses.end() && res < 10000) {
            reses.insert(res);
            rec(res, coms, reses);
        }
    }
}

void part2(vector<vector<int>> &coms) {
    set<int> reses {};
    rec(0, coms, reses);

    long long sum = 0;
    for (auto it = reses.begin(); it != reses.end(); ++it) {
        sum += *it;
    }

    cout << sum << '\n';
}

int main() {
    string input;
    vector<vector<int>> coms;
    while (cin >> input) {
        if (input.size() == 3) {
            coms.push_back({0, input[1] - '0'});
        } else if (input[1] == '*') {
            coms.push_back({1, input[2] - '0'});
        } else if (input[1] == '/') {
            coms.push_back({2, input[2] - '0'});
        } else if (input[2] == '-') {
            coms.push_back({3, input[1] - '0', input[4] - '0'});
        }  else if (input[1] == 'o') {
            coms.push_back({4});
        } else if (input[1] == 'b') {
            coms.push_back({5});
        }
    }

    cout << "Part 1: "; part1(coms);
    cout << "Part 2: "; part2(coms);
}

//7614
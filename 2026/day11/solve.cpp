#include <bits/stdc++.h>
using namespace std;

vector<vector<string>> ins;
vector<vector<long long>> ins_ll;

long long calc_range(string op, long long a, long long b) {
    if (op == "+") return a + b;
    return b - a;
}

vector<unordered_map<long long, unordered_map<long long, long long>>> memo_range;
long long dp_range(long long left, long long right, int ins_left) {
    // cout << x << ' ' << ins_left << '\n';
    if (left > right) swap(left, right);
    if (ins_left == ins.size()) return memo_range[ins_left][left][right] = (left <= 2026 && right >= 2026);

    if (memo_range[ins_left][left][right] != 0) return memo_range[ins_left][left][right];

    long long cal_left = calc_range(ins[ins_left][3], left, ins_ll[ins_left][0]);
    long long cal_right = calc_range(ins[ins_left][3], right, ins_ll[ins_left][0]);
    
    if (ins[ins_left].size() > 5) {
        long long sum = 0;
        if (ins[ins_left][7] == ">") {
            if (left <= ins_ll[ins_left][1]) sum += dp_range(left, min(ins_ll[ins_left][1], right), ins_left + 1);
            if (right > ins_ll[ins_left][1]) sum += dp_range(calc_range(ins[ins_left][3], max(ins_ll[ins_left][1] + 1, left), ins_ll[ins_left][0]), cal_right, ins_left + 1);
        } else {
            if (left < ins_ll[ins_left][1]) sum += dp_range(cal_left, calc_range(ins[ins_left][3], min(ins_ll[ins_left][1] - 1, right), ins_ll[ins_left][0]), ins_left + 1);
            if (right >= ins_ll[ins_left][1]) sum += dp_range(max(ins_ll[ins_left][1], left), right, ins_left + 1);
        }
        return memo_range[ins_left][left][right] = sum;
    }

    return memo_range[ins_left][left][right] = dp_range(cal_left, cal_right, ins_left + 1);
}


void part1() {

    long long ans = 2026;
    for (int i = 0; i < ins.size(); ++i) {
        if (ins[i].size() > 5) {
            if (ins[i][7] == ">") {
                if (!(ans > ins_ll[i][1])) continue;
            } else {
                if (!(ans < ins_ll[i][1])) continue;
            }
        }

        if (ins[i][3] == "+") {
            ans += ins_ll[i][0];
        } else {
            ans = ins_ll[i][0] - ans;
        }
    }

    cout << ans << '\n';
}

void part2() {
    memo_range.assign(ins.size() + 1, {});
    long long ans = dp_range(-1e18, 1e18, 0);

    cout << ans << '\n';
}

int main() {
    for (std::string line; std::getline(std::cin, line);) {
        line += ' ';
        string tmp = "";
        vector<string> line_vec;
        for (int i = 0; i < line.size(); ++i) {
            if (line[i] == ' ') {
                line_vec.push_back(tmp);
                tmp = "";
            } else {
                tmp += line[i];
            }
        }
        ins.push_back(line_vec);

        vector<long long> line_ll_vec;
        if (line_vec[3] == "+") {
            line_ll_vec.push_back(stoll(line_vec[4]));
        } else {
            line_ll_vec.push_back(stoll(line_vec[2]));
        }
        if (line_vec.size() > 5) {
            line_ll_vec.push_back(stoll(line_vec[8]));
        }
        ins_ll.push_back(line_ll_vec);
    }


    cout << "Part 1: "; part1();
    cout << "Part 2: "; part2();
}
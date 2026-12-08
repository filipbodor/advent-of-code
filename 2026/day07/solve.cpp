#include <bits/stdc++.h>
using namespace std;

unordered_map<string, pair<int, int>> crds; 
set<string> crds_names;
unordered_map<string, vector<pair<pair<int, int>, string>>> from; 
set<string> from_names;
unordered_map<string, vector<pair<string, string>>> bet; 
set<string> bet_names;

set<string> names;
vector<string> names_vec;
unordered_map<string, int> names_idxs;

vector<double> guas(int n, vector<vector<double>> &matrix) {
    vector<int> pivots;
    int idx = 0;
    int m = matrix.size();

    for (int i = 0; i < n && idx < m; ++i) {
        int l = idx;
        for (int j = idx + 1; j < m; ++j)
            if (fabs(matrix[j][i]) > fabs(matrix[l][i]))
                l = j;

        if (fabs(matrix[l][i]) < 1e-10) continue;

        swap(matrix[idx], matrix[l]);
        for (int j = idx + 1; j < m; ++j) {
            double mul = matrix[j][i] / matrix[idx][i];
            for (int k = n; k > i; --k)
                matrix[j][k] -= matrix[idx][k] * mul;
            matrix[j][i] = 0;
        }

        pivots.push_back(i);
        idx++;
    }

    vector<double> ans(n, 0);
    for (int j = idx - 1; j >= 0; --j) {
        int i = pivots[j];
        double t = 0.0;
        for (int k = i + 1; k < n; ++k)
            t += matrix[j][k] * ans[k];
        ans[i] = (matrix[j][n] - t) / matrix[j][i];
    }

    return ans;
}


void part1(vector<double> &ans1, vector<double> &ans2) {
    cout << ans1[names_idxs["SHOVEL"]] << ',' << ans2[names_idxs["SHOVEL"]] << '\n';
}

void part2(vector<double> &ans1, vector<double> &ans2) {
    cout << ans1[names_idxs["X"]] << ',' << ans2[names_idxs["X"]] << '\n';
}

int main() {
    char in[15], gar[15];
    int num1, num2;
    while (scanf("%s", &in) == 1) {
        string name = in;
        names.insert(name);

        scanf("%s %s", &gar, &in);
        string in_s = in;
        if (in_s == "between") {
            scanf("%s", &in);
            string left = in;
            scanf("%s %s", &gar, &in);
            string right = in;

            bet[name].push_back({left, right});
            names.insert(left);
            names.insert(right);
            bet_names.insert(name);
        } else if (in_s == "at") {
            scanf("%d,%d", &num1, &num2);
            crds[name] = {num1, num2};
            crds_names.insert(name);
        } else {
            num1 = 0, num2 = 0;
            int i = 1;
            for (; in[i] != ','; ++i) num1 = num1 * 10 + (in[i] - '0');
            num1 = (in[0] == '-' ? -num1 : num1);
            ++i;
            int mul = i;
            ++i;
            for (; in[i]; ++i) num2 = num2 * 10 + (in[i] - '0');
            num2 = (in[mul] == '-' ? -num2 : num2);

            scanf("%s %s", &gar, &in);
            string name2 = in;

            names.insert(name2);
            from_names.insert(name);

            from[name].push_back({{num1, num2}, name2});
        }
    }

    for (string s : names) {
        names_idxs[s] = names_vec.size();
        names_vec.push_back(s);
    }

    vector<vector<double>> matrix1(names.size(), vector<double>(names.size() + 1, 0));
    vector<vector<double>> matrix2(names.size(), vector<double>(names.size() + 1, 0));

    int idx = 0;
    for (string s : crds_names) {
        matrix1[idx][names_idxs[s]] = 1;
        matrix1[idx][names.size()] = crds[s].first;

        matrix2[idx][names_idxs[s]] = 1;
        matrix2[idx][names.size()] = crds[s].second;
        idx++;
    }
    for (string s : from_names) {
        for (auto p : from[s]) {
            matrix1[idx][names_idxs[s]] = -1;
            matrix1[idx][names_idxs[p.second]] = 1;
            matrix1[idx][names.size()] = -p.first.first;


            matrix2[idx][names_idxs[s]] = -1;
            matrix2[idx][names_idxs[p.second]] = 1;
            matrix2[idx][names.size()] = -p.first.second;
            idx++;
        }
    }
    for (string s : bet_names) {
        for (auto &p : bet[s]) {
            matrix1[idx][names_idxs[p.first]] = 1;
            matrix1[idx][names_idxs[p.second]] = 1;
            matrix1[idx][names_idxs[s]] = -2;


            matrix2[idx][names_idxs[p.first]] = 1;
            matrix2[idx][names_idxs[p.second]] = 1;
            matrix2[idx][names_idxs[s]] = -2;
            idx++;
        }
    }

    // for (int i = 0; i < matrix1.size(); ++i) {
    //     for (int j = 0; j < matrix1[0].size(); ++j) {
    //         cout << matrix1[i][j] << ' ';
    //     }
    //     cout << '\n';
    // }

    auto ans1 = guas(names.size(), matrix1);
    auto ans2 = guas(names.size(), matrix2);

    // for (int i = 0; i < ans1.size(); ++i) {
    //     cout << ans1[i] << '\n';
    // }

    cout << "Part 1: "; part1(ans1, ans2);
    cout << "Part 2: "; part2(ans1, ans2);
}

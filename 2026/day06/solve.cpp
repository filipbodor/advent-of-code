#include <bits/stdc++.h>
using namespace std;

using Lines = std::vector<std::string>;
unordered_map<int, vector<int>> AL {};
vector<int> ls {};

void part1() {
    int cur;
    for (int i = 0; i < ls.size(); ++i) if (AL[ls[i]].size() == 2) {
        cur = ls[i];
        break;
    }

    int last1 = -1, last2 = -1;
    vector<int> dg {cur};
    while (1) {
        vector<int> cur2 {};
        for (int i : AL[cur]) if (i != last1 && i != last2) cur2.push_back(i);
        
        int flag = 1;
        for (int i : AL[cur2[0]]) if (flag) {
            for (int j : AL[cur2[1]]) if (i == j && i != cur) {
                dg.push_back(i);
                cur = i;
                flag = 0;
                break;
            }
        }

        last1 = cur2[0];
        last2 = cur2[1];

        if (AL[cur].size() == 2) break;
    }

    int ans = dg[dg.size() / 2];

    cout << ans << '\n';
}

void part2() {
    int sz = sqrt(ls.size());

    int cur;
    for (int i = 0; i < ls.size(); ++i) if (AL[ls[i]].size() == 2) {
        cur = ls[i];
        break;
    }

    vector<vector<int>> grid(sz, vector<int>(sz, -1));
    grid[0][0] = cur;
    grid[0][1] = AL[cur][0];
    grid[1][0] = AL[cur][1];

    for (int i = 2; i < sz; ++i) {
        for (int j = 1; j < i; ++j) {
            int flag = 1;
            for (int k : AL[grid[j - 1][i - j]]) if (flag) {
                for (int o : AL[grid[j][i - j - 1]]) if (k == o && k != grid[j - 1][i - j - 1]) {
                    grid[j][i - j] = k;
                    flag = 0;
                    break;
                }
            }
        }
        for (int j : AL[grid[0][i - 1]]) if (j != grid[0][i - 2] && j != grid[1][i - 1]) grid[0][i] = j;
        for (int j : AL[grid[i - 1][0]]) if (j != grid[i - 2][0] && j != grid[i - 1][1]) grid[i][0] = j;
    }


    for (int i = 1; i < sz; ++i) {
        for (int j = 0; j < sz - i; ++j) {
            int flag = 1;
            for (int k : AL[grid[i + j - 1][sz - j - 1]]) if (flag) {
                for (int o : AL[grid[i + j][sz - j - 2]]) if (k == o && k != grid[i + j - 1][sz - j - 2]) {
                    grid[i + j][sz - j - 1] = k;
                    flag = 0;
                    break;
                }
            }
        }
    }

    // vector<pair<int, int>> coords {{-1, -1}, {11, 20}, {10, 22}, {12, 20}}; int id = 7;
    vector<pair<int, int>> coords {{-1, -1}, {47, 30}, {29, 59}, {56, 35}}; int id = 2026;

    vector<pair<int, int>> poses(4);
    pair<int, int> id_pos;
    for (int i = 0; i < sz; ++i) {
        for (int j = 0; j < sz; ++j) {
            if (grid[i][j] <= 3 && grid[i][j] >= 1) {
                poses[grid[i][j]] = {i, j};
            } else if (grid[i][j] == id) {
                id_pos = {i, j};
            }
        }
    }

    pair<int, int> ans;

    if (poses[1].first - poses[2].first == coords[1].first - coords[2].first &&
        poses[1].second - poses[2].second == coords[1].second - coords[2].second &&
        poses[1].first - poses[3].first == coords[1].first - coords[3].first &&
        poses[1].second - poses[3].second == coords[1].second - coords[3].second
    ) {
        ans = {(coords[1].first - poses[1].first) + id_pos.first, (coords[1].second - poses[1].second) + id_pos.second};
    } else if (poses[1].second - poses[2].second == coords[1].first - coords[2].first &&
        poses[1].first - poses[2].first == coords[1].second - coords[2].second &&
        poses[1].second - poses[3].second == coords[1].first - coords[3].first &&
        poses[1].first - poses[3].first == coords[1].second - coords[3].second
    ) {
        ans = {(coords[1].first - poses[1].second) + id_pos.second, (coords[1].second - poses[1].first) + id_pos.first};
    } else if (poses[1].second - poses[2].second == coords[1].first - coords[2].first &&
        (sz - 1 - poses[1].first) - (sz - 1 - poses[2].first) == coords[1].second - coords[2].second &&
        poses[1].second - poses[3].second == coords[1].first - coords[3].first &&
        (sz - 1 - poses[1].first) - (sz - 1 - poses[3].first) == coords[1].second - coords[3].second
    ) {
        ans = {(coords[1].first - poses[1].second) + id_pos.second, (coords[1].second - (sz - 1 - poses[1].first)) + sz - 1 - id_pos.first};
    } else if ((sz - 1 - poses[1].first) - (sz - 1 - poses[2].first) == coords[1].first - coords[2].first &&
        (sz - 1 - poses[1].second) - (sz - 1 - poses[2].second) == coords[1].second - coords[2].second &&
        (sz - 1 - poses[1].first) - (sz - 1 - poses[3].first) == coords[1].first - coords[3].first &&
        (sz - 1 - poses[1].second) - (sz - 1 - poses[3].second) == coords[1].second - coords[3].second
    ) {
        ans = {(coords[1].first - (sz - 1 - poses[1].first)) + sz - 1 - id_pos.first, (coords[1].second - (sz - 1 - poses[1].second)) + sz - 1 - id_pos.second};
    } else if ((sz - 1 - poses[1].first) - (sz - 1 - poses[2].first) == coords[1].first - coords[2].first &&
        poses[1].second - poses[2].second == coords[1].second - coords[2].second &&
        (sz - 1 - poses[1].first) - (sz - 1 - poses[3].first) == coords[1].first - coords[3].first &&
        poses[1].second - poses[3].second == coords[1].second - coords[3].second
    ) {
        ans = {(coords[1].first - (sz - 1 - poses[1].first)) + sz - 1 - id_pos.first, (coords[1].second - poses[1].second) + id_pos.second};
    } else if (poses[1].second - poses[2].second == coords[1].first - coords[2].first &&
        (sz - 1 - poses[1].first) - (sz - 1 - poses[2].first) == coords[1].second - coords[2].second &&
        poses[1].second - poses[3].second == coords[1].first - coords[3].first &&
        (sz - 1 - poses[1].first) - (sz - 1 - poses[3].first) == coords[1].second - coords[3].second
    ) {
        ans = {(coords[1].first - poses[1].second) + id_pos.second, (coords[1].second - (sz - 1 - poses[1].first)) + id_pos.first};
    } else if (poses[1].first - poses[2].first == coords[1].first - coords[2].first &&
        (sz - 1 - poses[1].second) - (sz - 1 - poses[2].second) == coords[1].second - coords[2].second &&
        poses[1].first - poses[3].first == coords[1].first - coords[3].first &&
        (sz - 1 - poses[1].second) - (sz - 1 - poses[3].second) == coords[1].second - coords[3].second
    ) {
        ans = {(coords[1].first - poses[1].first) + id_pos.first, (coords[1].second - (sz - 1 - poses[1].second)) + id_pos.second};
    } else if ((sz - 1 - poses[1].second) - (sz - 1 - poses[2].second) == coords[1].first - coords[2].first &&
        poses[1].first - poses[2].first == coords[1].second - coords[2].second &&
        (sz - 1 - poses[1].second) - (sz - 1 - poses[3].second) == coords[1].first - coords[3].first &&
        poses[1].first - poses[3].first == coords[1].second - coords[3].second
    ) {
        ans = {(coords[1].first - (sz - 1 - poses[1].second)) + sz - 1 - id_pos.second, (coords[1].second - poses[1].first) + id_pos.first};
    } 

    cout << ans.first << ',' << ans.second << '\n';
}

int main() {
    set<int> ls_tmp;
    Lines lines;
    for (std::string line; std::getline(std::cin, line);) {
        lines.push_back(line);

        int num = 0, i = 0;
        for (; line[i] != '-'; ++i) {
            num = num * 10 + (line[i] - '0');
        }
        ++i;

        ls_tmp.insert(num);
        int ot = 0;
        for (; line[i]; ++i) {
            if (line[i] == ',')  {
                AL[num].push_back(ot);
                AL[ot].push_back(num);
                ls_tmp.insert(ot);
                ot = 0;
            } else {
                ot = ot * 10 + (line[i] - '0');
            }
        }
        if (ot != 0) {
            AL[num].push_back(ot);
            AL[ot].push_back(num);
            ls_tmp.insert(ot);
        }
    }

    for (auto it = ls_tmp.begin(); it != ls_tmp.end(); ++it) ls.push_back(*it);

    cout << "Part 1: "; part1();
    cout << "Part 2: "; part2();
}

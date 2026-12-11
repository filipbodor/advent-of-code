#include <bits/stdc++.h>
using namespace std;

vector<vector<char>> grid {};

vector<pair<int, int>> axes {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
vector<pair<pair<int, int>, pair<int, int>>> axes_next {{{-1, 0}, {0, -1}}, {{0, -1}, {1, 0}}, {{1, 0}, {0, 1}}, {{0, 1}, {-1, 0}}, {{-1, 0}, {1, 0}}, {{0, -1}, {0, 1}}};
map<pair<int, int>, unordered_map<char, int>> resolve {
    {{-1, 0}, {{'.', 0}, {'#', -1}, {'F', 1}, {'7', 1}, {'|', 1}, {'L', -1}, {'J', -1}, {'-', -1}}},
    {{1, 0}, {{'.', 0}, {'#', -1}, {'F', -1}, {'7', -1}, {'|', 1}, {'L', 1}, {'J', 1}, {'-', -1}}},
    {{0, -1}, {{'.', 0}, {'#', -1}, {'F', 1}, {'7', -1}, {'|', -1}, {'L', 1}, {'J', -1}, {'-', 1}}},
    {{0, 1}, {{'.', 0}, {'#', -1}, {'F', -1}, {'7', 1}, {'|', -1}, {'L', -1}, {'J', 1}, {'-', 1}}},
};
map<pair<pair<int, int>, pair<int, int>>, unordered_map<int, char>> wr {
    {{{-1, 0}, {0, -1}}, {{-1, 'F'}, {1, 'J'}}},
    {{{0, -1}, {1, 0}}, {{-1, 'L'}, {1, '7'}}},
    {{{1, 0}, {0, 1}}, {{-1, 'J'}, {1, 'F'}}},
    {{{0, 1}, {-1, 0}}, {{-1, '7'}, {1, 'L'}}},
    {{{-1, 0}, {1, 0}}, {{-1, '-'}, {1, '|'}}},
    {{{0, -1}, {0, 1}}, {{-1, '|'}, {1, '-'}}},
};
unordered_map<char, int> vals {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}, {'.', 0}, {'#', 0}};
unordered_map<char, map<pair<int, int>, pair<int, int>>> wh {
    {'7', {{{-1, 0}, {0, -1}}, {{0, 1}, {1, 0}}}},
    {'F', {{{0, -1}, {1, 0}}, {{-1, 0}, {0, 1}}}},
    {'L', {{{1, 0}, {0, 1}}, {{0, -1}, {-1, 0}}}},
    {'J', {{{1, 0}, {0, -1}}, {{0, 1}, {-1, 0}}}},
    {'|', {{{-1, 0}, {-1, 0}}, {{1, 0}, {1, 0}}}},
    {'-', {{{0, -1}, {0, -1}}, {{0, 1}, {0, 1}}}},
};
unordered_map<char, pair<pair<int, int>, pair<int, int>>> wc {
    {'7', {{1, 0}, {0, -1}}},
    {'F', {{1, 0}, {0, 1}}},
    {'L', {{-1, 0}, {0, 1}}},
    {'J', {{-1, 0}, {0, -1}}},
    {'|', {{-1, 0}, {1, 0}}},
    {'-', {{0, -1}, {0, 1}}},
};
unordered_map<char, char> opos {{'7', 'L'}, {'L', '7'}, {'F', 'J'}, {'J', 'F'}, {'-', '|'}, {'|', '-'}};
vector<char> op {'7', 'F', 'L', 'J', '|', '-'};
vector<pair<int, int>> ava {};
int szch;


bool blocks(int a, int b) {
    return (a >= 0 && a < grid.size() && b >= 0 && b < grid[0].size());
}

void rec(int f, int s, vector<pair<int, int>> &changed);

void go(int f, int s, vector<pair<int, int>> &changed) {
    for (auto &[p, q] : axes) {
        int fp = f + p, sq = s + q;
        if (fp >= 0 && fp < grid.size() && sq >= 0 && sq < grid[0].size() && grid[fp][sq] == '.') {
            rec(fp, sq, changed);
        }
    }
}

void rec(int f, int s, vector<pair<int, int>> &changed) {
    for (auto axe : axes_next) {
        int fp1 = f + axe.first.first, sq1 = s + axe.first.second;
        int fp2 = f + axe.second.first, sq2 = s + axe.second.second;

        if ((!blocks(fp1, sq1) || resolve[axe.first][grid[fp1][sq1]] == -1) && (!blocks(fp2, sq2) || resolve[axe.second][grid[fp2][sq2]] == -1)) {
            grid[f][s] = wr[axe][-1];
            changed.push_back({f, s});
            return go(f, s, changed);
        } else if ((blocks(fp1, sq1) && resolve[axe.first][grid[fp1][sq1]] == 1) && (blocks(fp2, sq2) && resolve[axe.second][grid[fp2][sq2]] == 1)) {
            grid[f][s] = wr[axe][1];
            changed.push_back({f, s});
            return go(f, s, changed);
        }
    }
}

vector<vector<int>> visited;

int circuit(int f, int s, pair<int, int> pr, vector<vector<int>> &vis, pair<int, int> start, bool first = false, int depth = 0) {
    if (!first && start.first == f && start.second == s) return depth;
    if (vis[f][s] == 1) return false;
    vis[f][s] = 1;

    auto npr = wh[grid[f][s]][pr];
    int fnpr = f + npr.first, snpr = s + npr.second;

    if (grid[fnpr][snpr] != '.') 
        return circuit(fnpr, snpr, npr, vis, start, false, depth + 1);
    
    return false;
}

bool bt(int ava_left) {
    if (ava_left >= ava.size()) {
        vector<vector<int>> vis(grid.size(), vector<int>(grid.size(), -1));
        return circuit(0, 0, {-1, 0}, vis, {0, 0}, true) == szch;
    }

    if (grid[ava[ava_left].first][ava[ava_left].second] != '.') {
        return bt(ava_left + 1);
    }


    for (int i = 0; i < op.size(); ++i) {
        int c = op[i];
        int f = ava[ava_left].first, s = ava[ava_left].second;
        if (!((blocks(f + wc[c].first.first, s + wc[c].first.second) && resolve[wc[c].first][grid[f + wc[c].first.first][s + wc[c].first.second]] != -1) &&
            (blocks(f + wc[c].second.first, s + wc[c].second.second) && resolve[wc[c].second][grid[f + wc[c].second.first][s + wc[c].second.second]] != -1) &&
            (!blocks(f + wc[opos[c]].first.first, s + wc[opos[c]].first.second) || resolve[wc[opos[c]].first][grid[f + wc[opos[c]].first.first][s + wc[opos[c]].first.second]] != 1) &&
            (!blocks(f + wc[opos[c]].second.first, s + wc[opos[c]].second.second) || resolve[wc[opos[c]].second][grid[f + wc[opos[c]].second.first][s + wc[opos[c]].second.second]] != 1))) continue;

        vector<pair<int, int>> changed = {{f, s}};
        grid[f][s] = c;
        go(f, s, changed);

        vector<vector<int>> vis(grid.size(), vector<int>(grid[0].size(), -1));
        int flag = 1;
        for (auto &[p, q] : changed) {
            int dth = circuit(p, q, {-wc[grid[p][q]].first.first, -wc[grid[p][q]].first.second}, vis, {p, q}, true);
            if (dth > 0 && dth < szch) {
                flag = 0;
                break;
            }
        }

        if (!flag) {
            for (auto &[p, q] : changed) {
                grid[p][q] = '.';
            }
            continue;
        }

        if (bt(ava_left + 1)) return true;

        for (auto &[p, q] : changed) {
            grid[p][q] = '.';
        }
    }

    return false;
}

void part1() {
    vector<pair<int, int>> changed;
    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) if (grid[i][j] == '.') {
            rec(i, j, changed);
        }
    }

    long long sum = 0;
    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) {
            sum += vals[grid[i][j]] * (1 + i + j * 1000);
        }
    }

    cout << sum << '\n';
}


void part2() {
    szch = (int)grid.size() * (int)grid[0].size();
    for (int i = 0; i < grid.size(); ++i) for (int j = 0; j < grid[0].size(); ++j) szch -= (grid[i][j] == '#');

    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) if (grid[i][j] == '.') {
            ava.push_back({i, j});
        } 
    }

    bt(0);
    
    long long sum = 0;
    
    for (int i = 0; i < grid.size(); ++i) {
        for (int j = 0; j < grid[0].size(); ++j) {
            sum += vals[grid[i][j]] * (1 + i + j * 1000);
        }
    }

    cout << sum << '\n';
}

int main() {
    string line;
    while (cin >> line) {
        grid.push_back({});
        for (int i = 0; i < line.size(); ++i) grid[grid.size() - 1].push_back(line[i]);
    }

    cout << "Part 1: "; part1();
    cout << "Part 2: "; part2();
}
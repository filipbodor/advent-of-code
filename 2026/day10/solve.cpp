#include <bits/stdc++.h>
using namespace std;

vector<vector<vector<char>>> grids {};
vector<pair<int, int>> axes {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};

bool blocks(int a, int b, int grid_i) {
    return (a >= 0 && a < grids[grid_i].size() && b >= 0 && b < grids[grid_i][0].size());
}

int dj1(pair<int, int> start, int grid_i) {
    map<pair<int, int>, int> dist;
    queue<pair<int, pair<int, int>>> q;
    dist[start] = 0;
    q.push({0, start});

    while (!q.empty()) {
        auto a = q.front(); q.pop();
        for (auto &[p, o] : axes) {
            int qp = a.second.first + p, qo = a.second.second + o;
            if (blocks(qp, qo, grid_i) && grids[grid_i][qp][qo] == 'S') return dist[a.second] + 1;
            if (blocks(qp, qo, grid_i) && grids[grid_i][qp][qo] != '#' && dist.find({qp, qo}) == dist.end()) {
                dist[{qp, qo}] = dist[a.second] + 1;
                q.push({dist[{qp, qo}], {qp, qo}});
            }
        }

    }

    return -1;
}

map<vector<pair<int, int>>, int> dist_from_first_pass;

int dj2(vector<pair<int, int>> start, char target, int grid_i, int pass) {
    map<vector<pair<int, int>>, int> dist;
    queue<vector<pair<int, int>>> q;
    dist[start] = 0;
    q.push(start);


    while (!q.empty()) {
        auto a = q.front(); q.pop();

        for (auto &[p, o] : axes) {
            int flag = 1;
            vector<pair<int, int>> s(a.size());
            for (int i = 0; i < a.size(); ++i) {
                int qp = a[i].first + p, qo = a[i].second + o;
                if (blocks(qp, qo, grid_i) && grids[grid_i][qp][qo] != '#') {
                    s[i] = {qp, qo};
                } else {
                    s[i] = {a[i].first, a[i].second};
                }

                flag &= (grids[grid_i][s[i].first][s[i].second] == target);
            }
            if (flag) {
                return dist[a] + 1;
            } else if (dist.find(s) == dist.end()) {
                dist[s] = dist[a] + 1;
                q.push(s);
                
                if (pass == 2 && dist_from_first_pass.find(s) != dist_from_first_pass.end()) {
                    cout <<  dist[s] << ' ' << dist_from_first_pass[s] << "a\n";
                    return dist_from_first_pass[s] + dist[s];
                }
            }
        }

    }

    dist_from_first_pass = dist;

    return -1;
}

void part1() {

    long long prod = 1;
    for (int i = 0; i < grids.size(); ++i) {
        vector<pair<int, int>> starts;
        for (int j = 0; j < grids[i].size(); ++j) {
            for (int k = 0; k < grids[i][j].size(); ++k) if (grids[i][j][k] == '@') {
                starts.push_back({j, k});
            }
        }
        int sum = 0;
        for (int j = 0; j < starts.size(); ++j) {
            sum += dj1(starts[j], i);
        }
        prod *= sum;
    }
    

    cout << prod << '\n';
}


void part2() {

    long long prod = 1;
    for (int i = 0; i < grids.size(); ++i) {
        vector<pair<int, int>> starts;
        vector<pair<int, int>> ends;
        for (int j = 0; j < grids[i].size(); ++j) {
            for (int k = 0; k < grids[i][j].size(); ++k) {
                if (grids[i][j][k] == '@') {
                    starts.push_back({j, k});
                } else if (grids[i][j][k] == 'S') {
                    ends.push_back({j, k});
                }
            }
        }

        int d = dj2(starts, 'S', i, 1);

        prod *= d;
    }
    

    cout << prod << '\n';
}

int main() {
    string line;
    int i = 0, j = 0;
    grids = {};
    while(cin >> line) {

        vector<char> l(line.size());
        int flag = 1;
        for (int k = 0; k < line.size(); ++k) {
            flag &=( line[k] == '#');
            l[k] = line[k];
        }

        if (flag) {
            if (grids.size() == i) {
                grids.push_back({l});
            } else {
                grids[i].push_back(l);
                i++;
            }
        } else {
            grids[i].push_back(l);
        }
    }

    cout << "Part 1: "; part1();
    cout << "Part 2: "; part2();
}
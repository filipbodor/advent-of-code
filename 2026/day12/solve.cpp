#include <bits/stdc++.h>
using namespace std;

int n, n2;
unordered_map<char, int> room_idxs {};
vector<vector<string>> r_mode {};
vector<vector<string>> m_mode {};
vector<vector<vector<long long>>> dists {};
vector<vector<vector<vector<long long>>>> cache {};
vector<pair<int, int>> starts {};
unordered_map<int, unordered_map<int, int>> starts_p {};
vector<pair<int, int>> axes {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

bool blocks(int a, int b) {
    return (a >= 0 && a < n && b >= 0 && b < n);
}

vector<vector<long long>> bfs(int f, int s, int idx) {
    vector<vector<long long>> dist(n, vector<long long>(n, -1));
    queue<pair<int, int>> qu {};
    qu.push({f, s});
    dist[f][s] = 0L;
    
    while (!qu.empty()) {
        auto a = qu.front(); qu.pop();

        for (auto &[p, q] : axes) {
            int pa = a.first + p, qa = a.second + q;
            if (blocks(pa, qa) && dist[pa][qa] == -1L && m_mode[idx][pa][qa] == '.') {
                dist[pa][qa] = dist[a.first][a.second] + 1L;
                qu.push({pa, qa});
            }
        }
    }

    return dist;
}

vector<long long> dj(int f, int s, int x, int idx, int depth);

void dj_wrapper(int idx, int depth) {
    if (depth == 9) {
        cache[depth][idx] = dists[idx];
        return;
    }
    for (int j = 0; j < 4; ++j) {
        auto dist = dj(starts[j].first, starts[j].second, j, idx, depth);
        for (int k = j; k < 4; ++k) {
            cache[depth][idx][j][k] = dist[k];
            cache[depth][idx][k][j] = dist[k];
        }
    }
}

vector<long long> dj(int f, int s, int x, int idx, int depth) {
    vector<vector<long long>> dist(n, vector<long long>(n, 1e18L));
    vector<long long> dist_final(4, 1e18L);
    priority_queue<pair<pair<long long, int>, pair<int, int>>, vector<pair<pair<long long, int>, pair<int, int>>>, greater<pair<pair<long long, int>, pair<int, int>>>> pq {};
    pq.push({{0L, x}, {f, s}});
    dist[f][s] = 0L;

    
    while (!pq.empty()) {
        auto a = pq.top(); pq.pop();
        int ax = a.first.second;

        int idx_c = room_idxs[r_mode[idx][a.second.first][a.second.second]];
        if (cache[depth + 1][idx_c][0][0] == -2L) {
            dj_wrapper(idx_c, depth + 1);
        }

        for (int i = 0; i < 4; ++i) {
            if (i != ax && cache[depth + 1][idx_c][ax][i] != -1L) {
                int af = a.second.first + axes[i].first, as = a.second.second + axes[i].second;
                if (blocks(af, as) && dist[af][as] > a.first.first + cache[depth + 1][idx_c][ax][i] + 1L) {
                    dist[af][as] = a.first.first + cache[depth + 1][idx_c][ax][i] + 1L;
                    pq.push({{dist[af][as], (i + 2) % 4}, {af, as}});
                }

                if (((af == -1 || af == n) && as == n2) || ((as == -1 || as == n) && af == n2)) {
                    dist_final[starts_p[af][as]] = min(dist_final[starts_p[af][as]], a.first.first + cache[depth + 1][idx_c][ax][i]);
                }
            }
        }
    }

    for (int i = 0; i < 4; ++i) {
        if (dist_final[i] == 1e18L) {
            dist_final[i] = -1L;
        }
    }

    return dist_final;
}


void part1() {
    dists.assign(r_mode.size(), vector<vector<long long>>(4, vector<long long>(4, -1L)));

    for (int i = 0; i < r_mode.size(); ++i) {
        for (int j = 0; j < 4; ++j) {
            auto dist = bfs(starts[j].first, starts[j].second, i);
            for (int k = 0; k < 4; ++k) {
                dists[i][j][k] = dist[starts[k].first][starts[k].second];
            }
        }
    }

    cache.assign(10, vector<vector<vector<long long>>>(r_mode.size(), vector<vector<long long>>(4, vector<long long>(4, -2L))));

    dj_wrapper(room_idxs['T'], 0);


    // for (int i = 0; i < r_mode.size(); ++i) {
    //     cout << i << ":\n";
    //     for (int j = 0; j < 4; ++j) {
    //         cout << j << ": ";
    //         for (int k = 0; k < 4; ++k) {
    //             cout << dists[i][j][k] << ' ';
    //         }
    //         cout << '\n';
    //     }
    //     cout << '\n';
    // }

    // for (int i = 0; i < n; ++i) {
    //     for (int j = 0; j < n; ++j) {
    //         cout << "  .  ";
    //     }
    //     cout << '\n';
    //     for (int j = 0; j < n; ++j) {
    //         auto &dist = dists[room_idxs[r_mode[35][i][j]]];
    //         cout << ' ' << (dist[0][3] != -1 ? '/' : ' ') << (dist[0][2] != -1 ? '|' : ' ') << (dist[0][1] != -1 ? '\\' : ' ') << ' ';
    //     }
    //     cout << '\n';
    //     for (int j = 0; j < n; ++j) {
    //         auto &dist = dists[room_idxs[r_mode[35][i][j]]];
    //         cout << '.' << (dist[3][1] != -1 ? '-' : ' ') << (dist[3][1] != -1 && dist[0][2] != -1 ? '+' : (dist[3][1] != -1 ? '-' : (dist[2][0] != -1 ? '|' : ' '))) << (dist[3][1] != -1 ? '-' : ' ') << '.';
    //     }
    //     cout << '\n';
    //     for (int j = 0; j < n; ++j) {
    //         auto &dist = dists[room_idxs[r_mode[35][i][j]]];
    //         cout << ' ' << (dist[2][3] != -1 ? '\\' : ' ') << (dist[0][2] != -1 ? '|' : ' ') << (dist[2][1] != -1 ? '/' : ' ') << ' ';
    //     }
    //     cout << '\n';
    //     for (int j = 0; j < n; ++j) {
    //         cout << "  .  ";
    //     }
    //     cout << '\n';
    // }



    cout << cache[0][room_idxs['T']][3][1] << '\n';
}

int main() {
    for (std::string line; cin >> line && cin >> line;) {
        int m = r_mode.size();
        char room = line[1];
        room_idxs[room] = m;
        
        cin >> line;
        r_mode.push_back({});
        r_mode[m].assign(line.size(), "");
        r_mode[m][0] = line;
        for (int i = 1; i < line.size(); ++i) {
            cin >> r_mode[m][i];
        }
        m_mode.push_back({});
        m_mode[m].assign(line.size(), "");
        for (int i = 0; i < line.size(); ++i) {
            cin >> m_mode[m][i];
        }
    }
    n = r_mode[0].size();
    n2 = n / 2;
    starts = {{0, n2}, {n2, n - 1}, {n - 1, n2}, {n2, 0}};
    starts_p[-1][n2] = 0;
    starts_p[n2][n] = 1;
    starts_p[n][n2] = 2;
    starts_p[n2][-1] = 3;

    cout << "Part 1: "; part1();
}

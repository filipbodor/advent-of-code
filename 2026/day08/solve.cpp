#include <bits/stdc++.h>
using namespace std;


void part1(string seed, int start, int length) {
    int tdx = 0;
    while (seed.size() < start + length - 1) {
        for (int i = tdx * 2; i  >= tdx; --i) {
            seed += seed[i];
        }
        tdx++;
        // cout << seed << '\n';
    }

    string ans = "";
    for (int i = start - 1; i < start + length - 1; ++i) {
        ans += seed[i];
    }
    cout << ans << '\n';
}

void part2(string seed, int start, int length) {
    int s_sz = seed.size();
    long long start_l = (long long)start + 1e14L;
    long long start_ll = start_l + length;
    
    int tdx = 0;
    while (seed.size() < 30000000) {
        for (int i = tdx * 2; i  >= tdx; --i) {
            seed += seed[i];
        }
        tdx++;
    }

    long long sz = seed.size();

    while (sz < start_ll) {
        sz += tdx + 1;
        tdx++;
    }

    string be = "";
    for (int i = (tdx - 1) * 2; i >= (tdx - 1); --i) be += seed[i];
    for (int i = tdx * 2; i >= tdx; --i) be += seed[i];
    
    int off = start_l - ((long long)s_sz + (tdx * (tdx - 1L)) / 2L) - 1;

    string ans = "";
    for (long long i = off; i < off + length; ++i) {
        ans += be[i];
    }
    cout << ans << '\n';
}

int main() {
    string seed, gar;
    int start, length;
    cin >> gar >> seed >> gar >> gar >> start >> gar >> gar >> length;


    cout << "Part 1: "; part1(seed, start, length);
    cout << "Part 2: "; part2(seed, start, length);
}
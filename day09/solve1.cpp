#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P {
    int x, y;
    P operator+(P r) { return {x + r.x, y + r.y}; }
};

int main() {
    ifstream fin("input.txt");

    vector<string> tiles;
    for (string s; fin >> s;) {
        tiles.push_back(s);
    }

    vector<P> ds = {
        { -1, 0 },
        { 1, 0 },
        { 0, -1 },
        { 0, 1 },
    };

    vector<int> inv = {
        1, 0, 3, 2,
    };

    unordered_map<char, vector<int>> cons;
    cons['#'] = { 0, 0, 0, 0 };
    cons['|'] = { 0, 0, 1, 1 };
    cons['-'] = { 1, 1, 0, 0 };
    cons['F'] = { 0, 1, 0, 1 };
    cons['L'] = { 0, 1, 1, 0 };
    cons['7'] = { 1, 0, 0, 1 };
    cons['J'] = { 1, 0, 1, 0 };

    int n = tiles.size(), m = tiles[0].size();

    bool dirty = true;
    while (dirty) {
        dirty = false;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (tiles[i][j] != '.') continue;

                vector<char> cands;
                for (const auto &[c1, v] : cons) {
                    if (c1 == '#') continue;

                    bool valid = true;
                    for (int k = 0; k < 4; k++) {
                        auto d = ds[k];
                        int y = i + d.y, x = j + d.x;
                        char c2 = (y < 0 || x < 0 || y >= n || x >= m) ? '#' : tiles[y][x];
                        if (c2 == '.') continue;
                        if (cons[c2][inv[k]] != cons[c1][k]) {
                            valid = false;
                        }
                    }

                    if (valid) cands.push_back(c1);
                }

                if (cands.size() == 1) {
                    tiles[i][j] = cands[0];
                    dirty = true;
                }
            }
        }
    }

    // for (int i = 0; i < n; i++) {
    //     for (int j = 0; j < m; j++) {
    //         cout << tiles[i][j];
    //     }
    //     cout << '\n';
    // }

    unordered_map<char, ll> costs;
    costs['|'] = 2;
    costs['-'] = 3;
    costs['F'] = 5;
    costs['7'] = 7;
    costs['L'] = 11;
    costs['J'] = 13;

    ll ans = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            ll base = 1 + i + j * 1000;
            if (costs.count(tiles[i][j])) {
                ans += base * costs[tiles[i][j]];
            }
        }
    }

    cout << ans << '\n';
}
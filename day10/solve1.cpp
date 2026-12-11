#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P {
    int x, y;
    P operator+(P r) { return {x + r.x, y + r.y}; }
};

vector<P> ds = {
    { -1, 0 },
    { 1, 0 },
    { 0, -1 },
    { 0, 1 },
};

int n, m;
vector<string> tiles;
vector<vector<bool>> vis;

constexpr int INF = 1e9;

int dfs(int i, int j) {
    if (vis[i][j] || tiles[i][j] == '#') return INF;
    if (tiles[i][j] == 'S') return 0;

    vis[i][j] = true;
    int res = INF;
    for (int k = 0; k < 4; k++) {
        res = min(res, dfs(i + ds[k].y, j + ds[k].x));
    }
    vis[i][j] = false;
    return res + 1;
}

ll solve() {
    n = tiles.size(), m = tiles[0].size();

    vis.resize(n);
    for (int i = 0; i < n; i++) vis[i].resize(m);

    ll sum = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (tiles[i][j] == '@') {
                sum += dfs(i, j);
            }
        }
    }

    tiles.clear();

    return sum;
}

int main() {
    ifstream fin("input.txt");

    ll ans = 1;
    for (string s; getline(fin, s);) {
        if (s.size() == 0) {
            ans *= solve();
        } else {
            tiles.push_back(s);
        }
    }
    ans *= solve();

    cout << ans << '\n';
}
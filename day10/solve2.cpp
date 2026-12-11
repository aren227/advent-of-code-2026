#include <bits/stdc++.h>
using namespace std;
typedef pair<int, int> pii;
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

ll solve() {
    n = tiles.size(), m = tiles[0].size();

    priority_queue<tuple<int, int, vector<pii>>> pq;

    vector<pii> start;
    vector<pii> end;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (tiles[i][j] == '@') {
                start.push_back({i, j});

                queue<pii> q;
                q.push({i, j});

                pii res;

                vector<vector<bool>> vis(n);
                for (int i = 0; i < n; i++) vis[i].resize(m);

                while (q.size()) {
                    auto [y, x] = q.front(); q.pop();
                    if (vis[y][x] || tiles[y][x] == '#') continue;
                    if (tiles[y][x] == 'S') res = {y, x};
                    vis[y][x] = true;
                    for (int k = 0; k < 4; k++) {
                        q.push({y + ds[k].y, x + ds[k].x});
                    }
                }

                end.push_back(res);
            }
        }
    }

    // for (const auto &it : start) {
    //     cout << it.first << ',' << it.second << ' ';
    // }
    // cout << endl;
    // for (const auto &it : end) {
    //     cout << it.first << ',' << it.second << ' ';
    // }
    // cout << endl;

    int counter = 0;

    set<vector<pii>> vis;
    pq.push({0, 0, start});
    int ans = 0;
    while (pq.size() && ans == 0) {
        auto [h, depth, state] = pq.top(); pq.pop();
        if (state == end) ans = depth;
        if (vis.count(state)) continue;
        vis.insert(state);

        for (int k = 0; k < 4; k++) {
            auto next = state;
            for (auto &[y, x] : next) {
                if (tiles[y + ds[k].y][x + ds[k].x] != '#') {
                    y += ds[k].y;
                    x += ds[k].x;
                }
            }
            int h = 0;
            for (int l = 0; l < next.size(); l++) {
                h = max(h, abs(next[l].first - end[l].first) + abs(next[l].second - end[l].second));
            }

            pq.push({-(depth + 1 + h), (depth + 1), next});
        }

        if (counter++ % 100000 == 0) cout << h << ',' << depth << endl;
    }

    tiles.clear();

    return ans;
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
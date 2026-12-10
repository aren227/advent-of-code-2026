#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P {
    int x, y;
    P operator+(P r) { return {x + r.x, y + r.y}; }
};

int n, m;
int targets;
vector<string> tiles;

vector<P> ds = {
    { -1, 0 },
    { 1, 0 },
    { 0, -1 },
    { 0, 1 },
};

vector<int> inv = {
    1, 0, 3, 2,
};

vector<vector<int>> cons;

vector<char> syms;
vector<int> syms_inv;

vector<char> precalc_cands[8][8][8][8];

const vector<char> &calc_cands(int i, int j) {

    char cs[4];
    for (int k = 0; k < 4; k++) {
        auto d = ds[k];
        int y = i + d.y, x = j + d.x;
        cs[k] = (y < 0 || x < 0 || y >= n || x >= m) ? '#' : tiles[y][x];
    }

    int is[4];
    for (int i = 0; i < 4; i++) {
        is[i] = syms_inv[cs[i]];
    }

    return precalc_cands[is[0]][is[1]][is[2]][is[3]];
}

static int mm = 0;
static int ticks = 0;

bool dfs(int si, int sj, int i, int j, int last, int depth, int maxdepth) {
    if (depth >= maxdepth) return true;

    if (i == si && j == sj && depth > 0) {
        return depth == targets;
    }

    mm = max(mm, depth);
    if (ticks++ % 1000000000 == 0) {
        cout << ticks << '@' << mm << '/' << targets << endl;
        cout << "dfs " << i << ' ' << j << ' ' << last << ' ' << depth << endl;
            for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cout << tiles[i][j];
            }
            cout << '\n';
        }
        cout << "--\n";
    }

    if (tiles[i][j] == '.') {
        const auto &cands = calc_cands(i, j);

        for (auto c : cands) {
            char prev = tiles[i][j];
            tiles[i][j] = c;

            bool promising = true;
            for (int k = 0; k < 4 && promising && maxdepth == int(1e9); k++) {
                if (k == last) continue;
                auto d = ds[k];
                int y = i + d.y, x = j + d.x;
                if (y < 0 || x < 0 || y >= n || x >= m) continue;
                if (tiles[y][x] == '#') continue;
                // SUPER IMPORTANT CONSTANT
                if (dfs(y, x, y, x, 0, 0, 100) == false) {
                    promising = false;
                }
            }

            for (int k = 0; k < 4 && promising; k++) {
                if (k == last) continue;
                if (cons[c][k] == 0) continue;
                auto d = ds[k];
                int y = i + d.y, x = j + d.x;
                if (dfs(si, sj, y, x, inv[k], depth + 1, maxdepth)) {
                    if (maxdepth < int(1e9)) {
                        tiles[i][j] = prev;
                    }
                    return true;
                }
            }
            tiles[i][j] = prev;
        }
    } else {
        char c = tiles[i][j];
        for (int k = 0; k < 4; k++) {
            if (k == last || cons[c][k] == 0) continue;
            auto d = ds[k];
            int y = i + d.y, x = j + d.x;
            return dfs(si, sj, y, x, inv[k], depth + 1, maxdepth);
        }
    }

    return false;
}

int main() {
    ifstream fin("input.txt");

    for (string s; fin >> s;) {
        tiles.push_back(s);
    }

    cons.resize(256);
    cons['#'] = { 0, 0, 0, 0 };
    cons['|'] = { 0, 0, 1, 1 };
    cons['-'] = { 1, 1, 0, 0 };
    cons['F'] = { 0, 1, 0, 1 };
    cons['L'] = { 0, 1, 1, 0 };
    cons['7'] = { 1, 0, 0, 1 };
    cons['J'] = { 1, 0, 1, 0 };

    syms = { '.', '#', 'F', 'L', '7', 'J', '|', '-' };

    syms_inv.resize(256);
    for (int i = 0; i < syms.size(); i++) syms_inv[syms[i]] = i;

    for (int i = 0; i < 8; i++)
    for (int j = 0; j < 8; j++)
    for (int k = 0; k < 8; k++)
    for (int l = 0; l < 8; l++) {
        char cs[4] = { syms[i], syms[j], syms[k], syms[l] };

        for (char c1 : syms) {
            if (c1 == '#' || c1 == '.') continue;

            bool valid = true;
            for (int p = 0; p < 4; p++) {
                char c2 = cs[p];
                if (c2 == '.') continue;
                if (cons[c2][inv[p]] != cons[c1][p]) {
                    valid = false;
                }
            }

            if (valid) {
                precalc_cands[i][j][k][l].push_back(c1);
            }
        }
    }

    n = tiles.size(), m = tiles[0].size();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j< m; j++) {
            if (tiles[i][j] != '#') targets++;
        }
    }

    bool dirty = true;
    while (dirty) {
        dirty = false;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (tiles[i][j] != '.') continue;

                const auto &cands = calc_cands(i, j);

                if (cands.size() == 1) {
                    tiles[i][j] = cands[0];
                    dirty = true;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << tiles[i][j];
        }
        cout << '\n';
    }

    dfs(0, 0, 0, 0, 0, 0, 1e9);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << tiles[i][j];
        }
        cout << '\n';
    }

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
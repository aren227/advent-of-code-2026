#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

struct P {
    float x, y;

    P operator-() { return {-x, -y}; }
    P operator+(P r) { return {x + r.x, y + r.y}; }
    P operator-(P r) { return {x - r.x, y - r.y}; }
    P operator*(float s) { return {x * s, y * s}; }
};

struct M {
    float a, b, c, d;

    float det() { return a*d-b*c; }
    M inv() {
        float dt = 1/det();
        return { dt*d, -dt*b, -dt*c, dt*a };
    }
    P operator*(P r) { return { a*r.x + b*r.y, c*r.x + d*r.y }; }
};

unordered_map<int, vector<int>> adjs;
unordered_set<int> vis;
vector<vector<int>> arr;

int find_any(int adj_cnt, int a, int b) {
    // intersection of sets
    unordered_map<int, int> m;
    for (const auto &[k, v] : adjs) {
        if (v.size() == adj_cnt && vis.count(k) == 0) {
            m[k]++;
        }
    }
    int target = 1;
    if (a >= 0) {
        for (int i : adjs[a]) m[i]++;
        target++;
    }
    if (b >= 0) {
        for (int i : adjs[b]) m[i]++;
        target++;
    }

    for (auto [k, v] : m) {
        if (v == target) return k;
    }
    return 0;
}

int main() {
    ifstream fin("input.txt");

    for (string s; fin >> s;) {
        auto idx = s.find('-');
        int i = stoi(s.substr(0, idx));
        s = s.substr(idx+1);
        if (i == 411 || i == 653) {
            int k = 1;
        }
        do {
            idx = s.find(',');
            int j = stoi(s.substr(0, idx));
            s = s.substr(idx+1);

            adjs[i].push_back(j);
            adjs[j].push_back(i);
        } while (idx != string::npos);
    }

    int n = int(sqrt(adjs.size()));

    arr.resize(n);
    for (int i = 0; i < n; i++) arr[i].resize(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int adj_cnt = (i > 0) + (j > 0) + (i < n-1) + (j < n-1);
            int a = (i > 0) ? arr[i-1][j] : -1;
            int b = (j > 0) ? arr[i][j-1] : -1;
            arr[i][j] = find_any(adj_cnt, a, b);
            vis.insert(arr[i][j]);
        }
    }

    P a_s, b_s, c_s, d_s;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (arr[i][j] == 1) a_s = { i, j };
            if (arr[i][j] == 2) b_s = { i, j };
            if (arr[i][j] == 3) c_s = { i, j };
            if (arr[i][j] == 2026) d_s = { i, j };
        }
    }

    P a_d = {47,30};
    P b_d = {29,59};
    P c_d = {56,35};

    // linear algebra time!
    P ab_s = b_s-a_s;
    P ac_s = c_s-a_s;
    P ad_s = d_s-a_s;

    M m_s = { ab_s.x, ac_s.x, ab_s.y, ac_s.y };
    P basis = m_s.inv() * ad_s;

    P ab_d = b_d-a_d;
    P ac_d = c_d-a_d;

    M m_d = { ab_d.x, ac_d.x, ab_d.y, ac_d.y };
    P ad_d = m_d * basis;
    P d_d = ad_d + a_d;

    cout << d_d.x << "," << d_d.y << '\n';
}
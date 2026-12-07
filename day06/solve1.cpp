#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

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

    cout << arr[n/2][n/2] << '\n';
}
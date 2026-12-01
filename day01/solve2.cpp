#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ifstream fin("input.txt");
    map<int, int> m;
    int i;
    while (fin >> i) {
        m[i]++;
    }
    vector<pii> v;
    for (const auto &it : m) v.push_back({it.second, it.first});
    sort(v.begin(), v.end());
    // reverse(v.begin(), v.end());

    ll ans = 1LL * v[0].second * v[1].second * v[2].second;
    cout << ans << '\n';
    return 0;
}
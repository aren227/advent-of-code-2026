#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ifstream fin("input.txt");
    vector<string> arr;
    for (string s; fin >> s;) arr.push_back(s);
    int n = arr.size(), m = arr[0].size();
    ll ans = 0;
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < m; j++) {
            for (int k = 1; k < min(n-i, m-j); k++) {
                if (arr[i][j] == '#' && arr[i+k][j] == '#' && arr[i][j+k] == '#' && arr[i+k][j+k] == '#') ans++;
            }
        }
    }
    cout << ans << '\n';
}
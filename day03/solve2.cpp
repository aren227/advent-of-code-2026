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
                for (int l = 0; l < k; l++) {
                    if (arr[i][j+l] == '#' && arr[i+l][j+k] == '#' && arr[i+k][j+k-l] == '#' && arr[i+k-l][j] == '#') ans++;
                }
            }
        }
    }
    cout << ans << '\n';
}
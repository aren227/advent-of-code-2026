#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ifstream fin("input.txt");
    const char *arr = "roygbv";
    map<char, int> m;
    for (int i = 0; i < 6; i++) m[arr[i]] = i;
    const char *lng = "rvbgyo";
    map<char, int> cnt;
    for (char c; fin >> c;) cnt[c]++;
    int ans = 0;
    for (int i = 0; i < 6; i++) {
        char c = lng[i];
        if (cnt[c] == 0) continue;

        int curr = ans%6;
        int next = m[c];

        if (curr >= next) ans += (next + 6 - curr);
        else ans += (next - curr);

        ans += 6 * (cnt[c] - 1);
    }
    cout << ans << '\n';
}
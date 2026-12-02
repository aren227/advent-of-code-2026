#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ifstream fin("input.txt");
    const char *arr = "roygbv";
    map<char, int> m;
    for (int i = 0; i < 6; i++) m[arr[i]] = i;
    int ans = 0;
    for (char c; fin >> c;) {
        int curr = ans%6;
        int next = m[c];

        if (curr >= next) ans += (next + 6 - curr);
        else ans += (next - curr);
    }
    cout << ans << '\n';
}
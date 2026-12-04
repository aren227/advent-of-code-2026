#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ifstream fin("input.txt");
    ll ans = 0;
    for (string str; fin >> str;) {
        for (int i = 1; i <= str.size(); i++) {
            vector<char> inst;
            bool ok = true;
            for (int j = 0; j < i; j++) inst.push_back('?');
            for (int j = 0; j < str.size(); j++) {
                if (str[j] != '?') {
                    char &k = inst[j % inst.size()];
                    if (k == '?') k = str[j];
                    else if (k != str[j]) ok = false;
                }
            }

            if (ok) {
                ans += i;
                break;
            }
        }
    }
    cout << ans << '\n';
}
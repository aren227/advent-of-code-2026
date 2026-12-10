#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int main() {
    ifstream fin("input.txt");

    string s;
    fin >> s;
    string seed;
    fin >> seed;
    fin >> s >> s;
    int start;
    fin >> start;
    fin >> s >> s;
    int length;
    fin >> length;

    for (int i = 0; seed.size() <= start+length; i++) {
        for (int j = 0; j <= i; j++) {
            seed.push_back(seed[i+i-j]);
        }
    }

    string ans = seed.substr(start-1, length);
    cout << ans << '\n';
}
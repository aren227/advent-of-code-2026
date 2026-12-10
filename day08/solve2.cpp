#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

string seed;
int start, length;

ll calc(ll cursor) {
    while (cursor >= seed.length()) {
        ll i = 1;
        ll j = seed.length();
        while (j + i <= cursor) j += i++;

        cursor = i * 2 - 2 - (cursor - j);
    }
    return cursor;
}

int main() {
    ifstream fin("input.txt");

    string s;
    fin >> s >> seed;
    fin >> s >> s >> start;
    fin >> s >> s >> length;

    ll cursor = start - 1 + 100000000000000LL;
    for (ll i = 0; i < length; i++) {
        cout << seed[calc(cursor + i)];
    }
    cout << '\n';
}
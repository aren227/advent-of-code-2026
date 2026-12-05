#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

enum class Op {
    Number,
    Multiply,
    Divide,
    Replace,
    Oct,
    Bksp,
};

struct Btn {
    Op op;
    int a = 0, b = 0;
};

vector<Btn> btns;
unordered_set<int> nums;

void func(int i, int n) {
    if (n >= 10000) return;
    if (nums.count(n)) return;
    nums.insert(n);

    for (const auto &b : btns) {
        int m = 0;
        switch (b.op) {
            case Op::Number: {
                m = n * 10 + b.a;
                break;
            }
            case Op::Multiply: {
                m = n * b.a;
                break;
            }
            case Op::Divide: {
                m = n / b.a;
                break;
            }
            case Op::Replace: {
                string s = to_string(n);
                replace(s.begin(), s.end(), b.a+'0', b.b+'0');
                m = stoi(s);
                break;
            }
            case Op::Oct: {
                int base = 1;
                for (int k = n; k > 0; k /= 8) {
                    m += (k % 8) * base;
                    base *= 10;
                }
                break;
            }
            case Op::Bksp: {
                m = n / 10;
                break;
            }
        }
        func(i + 1, m);
    }
}

int main() {
    ifstream fin("input.txt");
    for (string s; fin >> s;) {
        if (s[1] == '*') {
            btns.push_back({ Op::Multiply, s[2]-'0' });
        } else if (s[1] == '/') {
            btns.push_back({ Op::Divide, s[2]-'0' });
        } else if (s[1] == 'o') {
            btns.push_back({ Op::Oct });
        } else if (s[1] == 'b') {
            btns.push_back({ Op::Bksp });
        } else if (s[2] == '-') {
            btns.push_back({ Op::Replace, s[1]-'0', s[4]-'0' });
        } else {
            btns.push_back({ Op::Number, s[1]-'0' });
        }
    }
    func(0, 0);

    ll ans = 0;
    for (int i : nums) ans += i;
    cout << ans << '\n';
}
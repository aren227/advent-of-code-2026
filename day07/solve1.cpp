#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

enum class Type {
    Absolute,
    Relative,
    Midpoint,
};

struct P {
    int x, y;

    P operator+(P r) { return {x + r.x, y + r.y}; }
    P operator/(int s) { return {x / s, y / s}; }
};

struct Node {
    Type type;
    P p;
    string a, b;
};

unordered_map<string, Node> nodes;

P calc(const string &name) {
    const auto &node = nodes[name];
    if (node.type == Type::Absolute) {
        return node.p;
    } else if (node.type == Type::Relative) {
        return calc(node.a) + node.p;
    } else {
        return (calc(node.a) + calc(node.b)) / 2;
    }
}

int main() {
    ifstream fin("input.txt");

    for (string s; getline(fin, s);) {
        vector<string> spl;
        for (size_t idx = 0; idx != string::npos;) {
            idx = s.find(' ');
            spl.push_back(s.substr(0, idx));
            s = s.substr(idx+1);
        }

        const auto parse_p = [](const string &str) -> P {
            auto idx = str.find(',');
            return { stoi(str.substr(0, idx)), stoi(str.substr((idx+1))) };
        };

        if (spl.size() == 4) {
            nodes[spl[0]] = {
                Type::Absolute,
                parse_p(spl[3]),
            };
        } else if (spl.size() == 5) {
            nodes[spl[0]] = {
                Type::Relative,
                parse_p(spl[2]),
                spl[4],
            };
        } else {
            nodes[spl[0]] = {
                Type::Midpoint,
                {},
                spl[3], spl[5],
            };
        }
    }

    P ans = calc("SHOVEL");
    cout << ans.x << ',' << ans.y << '\n';
}
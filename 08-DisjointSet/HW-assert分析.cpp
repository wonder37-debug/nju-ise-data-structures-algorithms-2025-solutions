/*
 * assert 分析：给定一组相等和不等约束，使用并查集判断约束集合是否存在矛盾
 */
#include <bits/stdc++.h>
using namespace std;

struct DJS {
    unordered_map<int, int> parents;

    int find(int x) {
        if (!parents.contains(x)) {
            parents[x] = x;
            return x;
        }

        if (x != parents[x]) {
            parents[x] = find(parents[x]);
        }
        return parents[x];
    }

    void merge(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            parents[rootX] = rootY;
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        DJS djs;
        bool flag = true;
        int n;
        cin >> n;

        vector<pair<int, int>> equalities;
        vector<pair<int, int>> inequalities;

        for (int k = 0; k < n; k++) {
            int i, j, e;
            cin >> i >> j >> e;
            if (e) {
                equalities.emplace_back(i, j);
            } else {
                inequalities.emplace_back(i, j);
            }
        }

        for ( auto p : equalities) {
            djs.merge(p.first, p.second);
        }

        for ( auto p : inequalities) {
            if (djs.find(p.first) == djs.find(p.second)) {
                flag = false;
                break;
            }
        }

        if (flag) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
        }
    }
}
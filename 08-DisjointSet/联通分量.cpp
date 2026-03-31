/*
 * 连通分量计数：使用并查集统计无向图中的连通分量数量
 */
#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent;
    int count;

    DSU(int n) {
        count = n;
        parent.resize(n + 1);
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }
    }

    int find(int i) {
        if (parent[i] == i) {
            return i;
        }
        parent[i] = find(parent[i]);
        return parent[i];
    }

    void unite(int i, int j) {
        int rootI = find(i);
        int rootJ = find(j);
        if (rootI != rootJ) {
            parent[rootI] = rootJ;
            count--;
        }
    }
};

int main() {
    int n, m;
    cin >> n >> m;
    DSU dsu(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        dsu.unite(u, v);
    }
    vector<vector<int>> un(n + 1);
    for (int i = 1; i <= n; i++) {
        un[dsu.find(i)].push_back(i);
    }
    for (const vector<int>& a : un) {
        if (!a.empty()) {
            cout << "{";
            for (int i : a) {
                cout << i << " ";
            }
            cout << "}" << endl;
        }
    }
    return 0;
}

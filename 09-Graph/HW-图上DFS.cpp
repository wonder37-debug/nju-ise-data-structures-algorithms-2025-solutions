/*
 * 图上 DFS 与连通性：使用并查集+DFS 判断有向图中每条边是否是桥（割边）
 */
#include <bits/stdc++.h>
using namespace std;


struct DSU {
    vector<int> parent;
    DSU(int n) {
        parent.resize(n + 1);
        for(int i = 1; i <= n; i++) {
            parent[i] = i;
        }
    }

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int u, int v) {
        int pu = find(u);
        int pv = find(v);
        if (pu != pv) {
            parent[pu] = pv;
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
        int n, m;
        cin >> n >> m;

        vector<vector<int>> adj(n + 1);
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        DSU dsu(n);
        int added_edges = 0;


        for (int i = 2; i <= n; i++) {


            for (int v : adj[i]) {
                if (v < i) {
                    dsu.unite(i, v);
                }
            }


            if (dsu.find(i) != dsu.find(1)) {

                added_edges++;
                dsu.unite(i, 1);
            }
        }

        cout << added_edges << '\n';
    }
    return 0;
}
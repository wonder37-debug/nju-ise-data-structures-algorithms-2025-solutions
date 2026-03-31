/*
 * 距离之和（换根 DP）：在树中求每个节点到所有其他节点的距离之和，使用两次 DFS（换根 DP）实现 O(n)
 * 时间复杂度
 */
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
vector<int> adj[MAXN];
long long sz[MAXN];
long long ans[MAXN];
int n;

void dfs1(int u, int p, int depth) {
    sz[u] = 1;
    ans[0] += depth;

    for (int v : adj[u]) {
        if (v != p) {
            dfs1(v, u, depth + 1);
            sz[u] += sz[v];
        }
    }
}

void dfs2(int u, int p) {
    for (int v : adj[u]) {
        if (v != p) {
            ans[v] = ans[u] + n - 2 * sz[v];
            dfs2(v, u);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs1(0, -1, 0);

    dfs2(0, -1);

    for (int i = 0; i < n; i++) {
        cout << ans[i] << " ";
    }

    return 0;
}
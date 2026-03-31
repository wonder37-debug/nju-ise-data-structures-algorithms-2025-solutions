/*
 * 阈值距离内邻居最少的城市：使用 Floyd-Warshall
 * 算法求全源最短路，再统计每个节点在阈值距离内的邻居数
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector adj(n, vector(n, INT_MAX));
    for (int i = 0; i < n; ++i) {
        adj[i][i] = 0;
    }
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        adj[a][b] = c;
        adj[b][a] = c;
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (adj[i][k] == INT_MAX)
                continue;
            for (int j = 0; j < n; j++) {
                if (adj[k][j] == INT_MAX)
                    continue;
                adj[i][j] = min(adj[i][j], adj[i][k] + adj[k][j]);
            }
        }
    }
}
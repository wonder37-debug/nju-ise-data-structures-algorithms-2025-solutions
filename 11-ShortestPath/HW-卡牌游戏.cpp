/*
 * 卡牌游戏：使用 Floyd-Warshall 算法求全源最短路，统计距离恰好为 d 的节点对数量
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    long long dist[505][505];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (i == j)
                dist[i][j] = 0;
            else
                dist[i][j] = LLONG_MAX;
        }
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        dist[u][v] = w;
    }

    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            if (dist[i][k] != LLONG_MAX) {
                for (int j = 1; j <= n; j++) {
                    if (dist[k][j] != LLONG_MAX) {
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                    }
                }
            }
        }
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        for (int k = 1; k <= n; k++) {
            if (dist[k][k] < 0 && dist[i][k] != LLONG_MAX) {
                ans++;
                break;
            }
        }
    }

    cout << ans << endl;

    return 0;
}
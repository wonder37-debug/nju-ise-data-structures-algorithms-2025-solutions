/*
 * 开关问题：4 个开关分别控制 4 盏灯，使用 Dijkstra + 状态压缩 DP 求从初始状态到目标状态的最小花费
 */
#include <bits/stdc++.h>
using namespace std;

int dist[16];
int dp[65536][16];
int p2[17];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    p2[0] = 1;
    for (int i = 1; i <= 16; i++) {
        p2[i] = p2[i - 1] * 2;
    }

    int T, a0, a1, a2, a3;
    cin >> T >> a0 >> a1 >> a2 >> a3;

    for (int i = 0; i < 16; i++)
        dist[i] = INT_MAX;
    dist[0] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, 0});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u])
            continue;

        int ops1[] = {1, 2, 4, 8};
        for (int op : ops1) {
            int v = u ^ op;
            if (dist[u] != INT_MAX && dist[u] + a0 < dist[v]) {
                dist[v] = dist[u] + a0;
                pq.push({dist[v], v});
            }
        }

        int ops2[] = {12, 3};
        for (int op : ops2) {
            int v = u ^ op;
            if (dist[u] != INT_MAX && dist[u] + a1 < dist[v]) {
                dist[v] = dist[u] + a1;
                pq.push({dist[v], v});
            }
        }

        int ops3[] = {10, 5};
        for (int op : ops3) {
            int v = u ^ op;
            if (dist[u] != INT_MAX && dist[u] + a2 < dist[v]) {
                dist[v] = dist[u] + a2;
                pq.push({dist[v], v});
            }
        }

        int v = u ^ 15;
        if (dist[u] != INT_MAX && dist[u] + a3 < dist[v]) {
            dist[v] = dist[u] + a3;
            pq.push({dist[v], v});
        }
    }

    for (int i = 0; i < 65536; i++) {
        for (int j = 0; j < 16; j++) {
            dp[i][j] = INT_MAX;
        }
    }

    dp[1][0] = 0;

    for (int mask = 1; mask < 65536; mask++) {
        for (int u = 0; u < 16; u++) {
            if (dp[mask][u] == INT_MAX)
                continue;

            for (int v = 0; v < 16; v++) {
                if ((mask / p2[v]) % 2 == 0) {
                    int next_mask = mask + p2[v];
                    int cost = dist[u ^ v];
                    if (dp[mask][u] + cost < dp[next_mask][v]) {
                        dp[next_mask][v] = dp[mask][u] + cost;
                    }
                }
            }
        }
    }

    while (T--) {
        int m;
        cin >> m;
        int req_mask = 0;

        for (int k = 0; k < m; k++) {
            string s1, s2;
            cin >> s1 >> s2;
            int val = 0;
            if (s1[0] == '1')
                val += 8;
            if (s1[1] == '1')
                val += 4;
            if (s2[0] == '1')
                val += 2;
            if (s2[1] == '1')
                val += 1;

            int target = 15 - val;

            if ((req_mask / p2[target]) % 2 == 0) {
                req_mask += p2[target];
            }
        }

        if ((req_mask / p2[0]) % 2 == 0) {
            req_mask += p2[0];
        }

        int ans = INT_MAX;
        for (int i = 0; i < 16; i++) {
            ans = min(ans, dp[req_mask][i]);
        }
        cout << ans << "\n";
    }

    return 0;
}
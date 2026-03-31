/*
 * 小游戏：给定 n×m 的颜色矩阵，判断是否可以通过消除行/列操作清空矩阵，使用拓扑排序判断
 */
#include <bits/stdc++.h>
using namespace std;


bool test() {
    int n, m;
    cin >> n >> m;
    int total_nodes = n + m;

    vector<vector<int>> adj(total_nodes + 1);
    vector<int> in_degree(total_nodes + 1, 0);

    bool possible = true;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            int color;
            cin >> color;
            if (!possible) continue;

            int row = i;
            int col = n + j;
            if (color == row) {
                adj[col].push_back(row);
                in_degree[row]++;
            }
            else if (color == col) {
                adj[row].push_back(col);
                in_degree[col]++;
            }
            else {
                possible = false;
            }
        }
    }
    if (!possible) return false;

    queue<int> q;
    for (int i = 1; i <= total_nodes; i++) {
        if (in_degree[i] == 0) {
            q.push(i);
        }
    }
    long long count = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        count++;
        for (int v : adj[u]) {
            in_degree[v]--;
            if (in_degree[v] == 0) {
                q.push(v);
            }
        }
    }
    return count == total_nodes;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    long long ans = 0;
    for (int i = 1; i <= T; i++) {
        if (test()) {
            ans += i;
        }
    }
    cout << ans << '\n';
    return 0;
}
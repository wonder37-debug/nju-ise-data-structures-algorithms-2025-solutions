/*
 * 奇怪的排序（二）：使用优先队列优化的拓扑排序（字典序最小），对有向无环图进行排序
 */
#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1000005;

vector<int> adj[MAXN];
int in_degree[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        for (int i = 1; i <= n; i++) {
            adj[i].clear();
            in_degree[i] = 0;
        }
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            in_degree[v]++;
        }
        priority_queue<int, vector<int>, greater<int>> pq;

        for (int i = 1; i <= n; i++) {
            if (in_degree[i] == 0) {
                pq.push(i);
            }
        }
        vector<int> result;

        while (!pq.empty()) {
            int u = pq.top();
            pq.pop();
            result.push_back(u);

            for (int v : adj[u]) {
                in_degree[v]--;
                if (in_degree[v] == 0) {
                    pq.push(v);
                }
            }
        }

        for (int i : result) {
            cout << i << " ";
        }
        cout << "\n";
    }
    return 0;
}
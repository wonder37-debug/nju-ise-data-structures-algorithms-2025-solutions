/*
 * DFS 和 BFS 的实现：在邻接表表示的图上实现递归 DFS、迭代栈 DFS 和队列 BFS 三种遍历方式
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> adj[1000];
vector<bool> visited(1000, false);

void bfs(int start) {
    queue<int> q;
    visited[start] = true;
    q.push(start);
    while (!q.empty()) {
        int u = q.front();
        cout << u << " ";
        q.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

void dfs(int start) {
    visited[start] = true;
    cout << start << " ";
    for (int v : adj[start]) {
        if (!visited[v]) {
            dfs(v);
        }
    }
}

void dfsWithStack(int start) {
    stack<int> s;
    visited[start] = true;
    s.push(start);
    while (!s.empty()) {
        int u = s.top();
        cout << u << " ";
        s.pop();
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                s.push(v);
            }
        }
    }
}
int main() {
    int m;
    cin >> m;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    bfs(0);
    cout << endl;
    dfs(0);
    cout << endl;
    dfsWithStack(0);
    return 0;
}
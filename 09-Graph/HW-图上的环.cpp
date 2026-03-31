/*
 * 图上的环检测：使用并查集（Union-Find）检测无向图中是否存在环，并统计所有环的边
 */
#include <bits/stdc++.h>  // 引入所有标准库
using namespace std;

// 1. DSU (并查集) 结构体
struct DSU {
    vector<int> parent;  // 存储每个节点的父节点
    DSU(int n) {
        parent.resize(n + 1);
        // 初始化，每个节点都是自己的父节点
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }
    }

    // find: 查找根节点（带路径压缩）
    int find(int i) {
        if (parent[i] == i)
            return i;
        // 路径压缩：在查找时，顺便把路径上的节点直接连到根上
        parent[i] = find(parent[i]);
        return parent[i];
    }

    // unite: 合并两个集合
    bool unite(int u, int v) {
        int pu = find(u);  // u的根
        int pv = find(v);  // v的根
        if (pu == pv)
            return false;  // 根相同，说明已连通，返回 false (表示会成环)
        parent[pu] = pv;   // 合并：u 的根指向 v 的根
        return true;       // 合并成功，返回 true (表示未成环)
    }
};

int main() {
    // 2. IO 优化
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int T;
    cin >> T;  // 读取测试数据组数
    while (T--) {
        int n, m;
        cin >> n >> m;

        // 3. 核心数据结构初始化
        DSU dsu(n);  // 并查集，只用于检查连通性
        // 邻接表，用于存储 "森林" 的结构，{v, edge_id}
        vector<vector<pair<int, int>>> forest_adj(n + 1);
        bool found_cycle = false;  // 标记是否已找到答案

        // 4. 模拟 Kruskal 过程
        for (int edge_id = 1; edge_id <= m; edge_id++) {
            int u, v;
            cin >> u >> v;  // 边读边处理

            // 如果已经找到答案，只需读完剩余输入，不再处理
            if (found_cycle) {
                continue;
            }

            // 5. 检查是否成环
            if (dsu.unite(u, v)) {
                // (情况 A: 未成环)
                // 合并成功，将边加入森林
                forest_adj[u].emplace_back(v, edge_id);
                forest_adj[v].emplace_back(u, edge_id);
            } else {
                // (情况 B: 成环！)
                found_cycle = true;  // 标记已找到
                vector<int> cycle_edges;
                cycle_edges.push_back(edge_id);  // a. 环包含当前这条边

                // 6. BFS 查找森林中 u 到 v 的路径
                queue<int> q;
                q.push(u);
                vector<int> parent(n + 1, 0);            // 记录 BFS 路径的父节点
                vector<int> edge_from_parent(n + 1, 0);  // 记录从父节点来的边
                vector<bool> visited(n + 1, false);
                visited[u] = true;

                while (!q.empty()) {
                    int curr = q.front();
                    q.pop();

                    if (curr == v)
                        break;  // 找到了 v，BFS 结束

                    // 遍历森林中的邻居
                    for (auto& neighbor : forest_adj[curr]) {
                        int next_node = neighbor.first;
                        int edge = neighbor.second;
                        if (!visited[next_node]) {
                            visited[next_node] = true;
                            parent[next_node] = curr;            // 记录路径
                            edge_from_parent[next_node] = edge;  // 记录边
                            q.push(next_node);
                        }
                    }
                }

                // 7. 回溯路径，收集边
                int curr = v;
                while (curr != u) {
                    cycle_edges.push_back(edge_from_parent[curr]);
                    curr = parent[curr];
                }

                // 8. 排序并输出 (题目要求)
                ranges::sort(cycle_edges);
                for (int cycle_edge : cycle_edges) {
                    cout << cycle_edge << " ";
                }
                cout << '\n';
            }
        }

        // 9. 处理无环图
        if (!found_cycle) {
            cout << "-1" << '\n';
        }
    }
    return 0;
}
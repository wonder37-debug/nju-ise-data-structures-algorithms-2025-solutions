/*
 * 最小公倍数与最小生成树：在 [l, r] 范围内的整数构成的完全图中，边权为
 * lcm(u,v)，求最小生成树的总权值（Kruskal 算法）
 */
#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    long long w;

    bool operator<(const Edge& other) const { return w < other.w; }
};

int parent[1000005];

int find(int x) {
    if (parent[x] == x)
        return x;
    return parent[x] = find(parent[x]);
}

bool unite(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);
    if (rootX != rootY) {
        parent[rootX] = rootY;
        return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int l, r;
    cin >> l >> r;

    for (int i = l; i <= r; i++) {
        parent[i] = i;
    }

    vector<Edge> edges;

    for (int k = 1; k <= r - l; k++) {
        long long leader = l;
        if (leader % k != 0) {
            leader = leader - leader % k + k;  // 减掉余数再加上 k就得到k的倍数
        }

        for (long long i = leader + k; i <= r; i += k) {
            edges.push_back({(int)leader, (int)i, lcm(leader, i)});
        }
    }

    sort(edges.begin(), edges.end());

    long long ans = 0;
    int edges_count = 0;
    int num_nodes = r - l + 1;

    for (auto& e : edges) {
        if (unite(e.u, e.v)) {
            ans += e.w;
            edges_count++;
            if (edges_count == num_nodes - 1)
                break;
        }
    }

    cout << ans << endl;

    return 0;
}

/*
 * 平面最小生成树：给定 x 轴上的点和 y 轴上的点，构造完全图并求最小生成树（Kruskal 算法）
 */
#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v;
    double w;
    bool operator<(const Edge& other) const { return w < other.w; }
};

struct DSU {
    vector<int> parent;

    DSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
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
};

double get_dist(double val_l1, double val_l2) {
    return sqrt(pow(val_l1 - val_l2, 2) + pow(val_l2, 2));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<double> points_on_l1(n);
    vector<double> points_on_l2(m);

    for (int i = 0; i < n; i++)
        cin >> points_on_l1[i];
    for (int i = 0; i < m; i++)
        cin >> points_on_l2[i];

    sort(points_on_l1.begin(), points_on_l1.end());
    sort(points_on_l2.begin(), points_on_l2.end());

    vector<Edge> edges;

    for (int i = 0; i < n - 1; i++) {
        double cost = points_on_l1[i + 1] - points_on_l1[i];
        edges.push_back({i, i + 1, cost});
    }

    for (int i = 0; i < m - 1; i++) {
        double cost = sqrt(2.0) * (points_on_l2[i + 1] - points_on_l2[i]);
        edges.push_back({n + i, n + i + 1, cost});
    }

    for (int i = 0; i < n; i++) {
        double target = points_on_l1[i] / 2.0;
        auto it = lower_bound(points_on_l2.begin(), points_on_l2.end(), target);

        if (it != points_on_l2.end()) {
            int l2_idx = it - points_on_l2.begin();
            edges.push_back({i, n + l2_idx, get_dist(points_on_l1[i], *it)});
        }
        if (it != points_on_l2.begin()) {
            int l2_idx = (it - 1) - points_on_l2.begin();
            edges.push_back({i, n + l2_idx, get_dist(points_on_l1[i], points_on_l2[l2_idx])});
        }
    }

    for (int i = 0; i < m; i++) {
        double target = points_on_l2[i];
        auto it = lower_bound(points_on_l1.begin(), points_on_l1.end(), target);

        if (it != points_on_l1.end()) {
            int l1_idx = it - points_on_l1.begin();
            edges.push_back({n + i, l1_idx, get_dist(*it, points_on_l2[i])});
        }
        if (it != points_on_l1.begin()) {
            int l1_idx = (it - 1) - points_on_l1.begin();
            edges.push_back({n + i, l1_idx, get_dist(points_on_l1[l1_idx], points_on_l2[i])});
        }
    }

    sort(edges.begin(), edges.end());

    DSU dsu(n + m);
    double total_cost = 0;
    int edges_count = 0;

    for (const auto& edge : edges) {
        if (dsu.unite(edge.u, edge.v)) {
            total_cost += edge.w;
            edges_count++;
            if (edges_count == n + m - 1)
                break;
        }
    }

    cout << fixed << setprecision(10) << total_cost << endl;

    return 0;
}
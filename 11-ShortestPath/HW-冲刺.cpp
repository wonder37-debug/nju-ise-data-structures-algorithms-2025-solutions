/*
 * 冲刺：在二维平面上有 n 个检查点和起点终点，有两个不同速度，求从起点到终点的最短时间（Dijkstra
 * 算法）
 */
#include <bits/stdc++.h>
using namespace std;

struct Point {
    double x, y;
};

double get_dist(Point a, Point b) { return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2)); }

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point> p(n + 2);
    for (int i = 1; i <= n; i++) {
        cin >> p[i].x >> p[i].y;
    }

    cin >> p[0].x >> p[0].y >> p[n + 1].x >> p[n + 1].y;

    double v1, v2;
    cin >> v1 >> v2;

    int total_nodes = n + 2;
    vector<double> dist_time(total_nodes, DBL_MAX);
    vector<bool> visited(total_nodes, false);

    dist_time[0] = 0;

    for (int i = 0; i < total_nodes; i++) {
        int u = -1;
        for (int j = 0; j < total_nodes; j++) {
            if (!visited[j] && (u == -1 || dist_time[j] < dist_time[u])) {
                u = j;
            }
        }
        visited[u] = true;

        for (int v = 0; v < total_nodes; v++) {
            if (visited[v])
                continue;

            double d = get_dist(p[u], p[v]);
            double cost = 0;

            if (u == 0) {
                cost = d / v1;
            } else {
                double max_dash_dist = v2 * 3.0;
                if (d <= max_dash_dist) {
                    cost = d / v2;
                } else {
                    cost = 3.0 + (d - max_dash_dist) / v1;
                }
            }

            dist_time[v] = min(dist_time[v], dist_time[u] + cost);
        }
    }

    cout << fixed << setprecision(8) << dist_time[n + 1] << endl;

    return 0;
}
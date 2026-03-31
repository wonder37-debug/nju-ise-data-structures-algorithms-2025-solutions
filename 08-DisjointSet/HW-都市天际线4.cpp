/*
 * 都市天际线（四）：在 M×N 的网格上选择信号基站位置，使得任意两个基站之间的高度差不小于
 * D，使用并查集+二分答案
 */
#include <bits/stdc++.h>

using namespace std;

int M, N;
vector<vector<long long>> altitude;
vector<pair<int, int>> spots;

struct DSU {
    vector<int> parent;

    DSU(int n) {
        parent.resize(n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int find(int i) {
        if (parent[i] == i)
            return i;
        parent[i] = find(parent[i]);
        return parent[i];
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
        }
    }
};

int getID(int r, int c) { return r * N + c; }

bool check(int D) {
    int total_cells = M * N;
    DSU dsu(total_cells);

    for (int r = 0; r < M; ++r) {
        for (int c = 0; c < N; ++c) {
            // 检查下方邻居
            if (r + 1 < M) {
                if (abs(altitude[r][c] - altitude[r + 1][c]) <= D) {
                    dsu.unite(getID(r, c), getID(r + 1, c));
                }
            }
            // 检查右侧邻居
            if (c + 1 < N) {
                if (abs(altitude[r][c] - altitude[r][c + 1]) <= D) {
                    dsu.unite(getID(r, c), getID(r, c + 1));
                }
            }
        }
    }

    int first_spot_id = getID(spots[0].first, spots[0].second);
    int root = dsu.find(first_spot_id);

    for (int i = 1; i < spots.size(); ++i) {
        int current_spot_id = getID(spots[i].first, spots[i].second);
        if (dsu.find(current_spot_id) != root) {
            return false;
        }
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> M >> N;
    altitude.resize(M, vector<long long>(N));

    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> altitude[i][j];
        }
    }

    for (int i = 0; i < M; ++i) {
        for (int j = 0; j < N; ++j) {
            int is_spot;
            cin >> is_spot;
            if (is_spot == 1) {
                spots.emplace_back(i, j);
            }
        }
    }

    int left = 0;
    int right = 1000000000;
    int ans = right;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (check(mid)) {
            ans = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    cout << ans << endl;

    return 0;
}
/*
 * 二分二叉树（交互式二叉搜索树）：在二叉搜索树中通过交互式查询找到树中的最大值，使用 DFS
 * 策略遍历所有可能路径
 */
#include <bits/stdc++.h>
using namespace std;

vector<int> left_child;
vector<int> right_child;
int current_best;

int query(int u, int v) {
    cout << "? " << u << " " << v << '\n';
    cout.flush();
    int res;
    cin >> res;
    return res;
}

void dfs(int u) {
    if (u == 0) {
        return;
    }

    int res = query(u, current_best);

    if (res == 0) {
        current_best = u;
        dfs(left_child[u]);
        dfs(right_child[u]);
    } else if (res == 2) {
        return;
    } else {
        dfs(left_child[u]);
        dfs(right_child[u]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        left_child.assign(n + 1, 0);
        right_child.assign(n + 1, 0);
        vector<int> is_child(n + 1, false);
        for (int i = 1; i <= n; i++) {
            int l, r;
            cin >> l >> r;
            left_child[i] = l;
            if (l != 0) {
                is_child[l] = true;
            }
            right_child[i] = r;
            if (r != 0) {
                is_child[r] = true;
            }
        }
        int root = -1;
        for (int i = 1; i <= n; i++) {
            if (!is_child[i]) {
                root = i;
                break;
            }
        }

        current_best = root;

        dfs(left_child[root]);
        dfs(right_child[root]);

        cout << "! " << current_best << '\n';
        cout.flush();
    }
}
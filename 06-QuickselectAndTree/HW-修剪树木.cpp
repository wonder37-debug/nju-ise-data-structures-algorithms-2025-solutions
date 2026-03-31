/*
 * 修剪树木：给定一棵二叉树，每棵子树有权值，找到并剪除权值之和等于 k 的所有子树
 */
#include <bits/stdc++.h>
#define ll long long
using namespace std;

int n, k;
vector<int> left_child;
vector<int> right_child;
vector<ll> weight;

ll dfs(int u) {
    if (u == 0) {
        return 0;
    }
    ll left_sum = dfs(left_child[u]);
    ll right_sum = dfs(right_child[u]);
    ll cur = weight[u] + left_sum + right_sum;
    if (cur == k)
        return 0;
    return cur;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        cin >> n >> k;
        left_child.resize(n + 1);
        right_child.resize(n + 1);
        weight.resize(n + 1);

        vector is_child(n + 1, false);
        for (int i = 1; i <= n; i++) {
            cin >> left_child[i] >> right_child[i];
            if (left_child[i] != 0) {
                is_child[left_child[i]] = true;
            }
            if (right_child[i] != 0) {
                is_child[right_child[i]] = true;
            }
        }
        for (int i = 1; i <= n; i++) {
            cin >> weight[i];
        }

        int root = -1;
        for (int i = 1; i <= n; i++) {
            if (!is_child[i]) {
                root = i;
                break;
            }
        }

        ll total = 0;
        for (int i = 1; i <= n; ++i) {
            total += weight[i];
        }

        if (total % k != 0) {
            cout << "NO" << '\n';
            continue;
        }

        if (dfs(root) == 0) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
        }
    }

    return 0;
}

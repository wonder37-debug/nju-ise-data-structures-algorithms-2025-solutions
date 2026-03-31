/*
 * 构造无向图：给定每个节点的度数序列，构造一个满足该度数序列的无向图（多重边+自环），无解输出 -1
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n);
    int sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
    }
    if (sum % 2 == 1) {
        cout << "-1" << '\n';
        return 0;
    }
    int cnt = 0;
    vector<pair<int, int>> ans;
    for (int i = 0; i < n; i++) {
        if (a[i] % 2 == 0) {
            cnt += a[i] / 2;
            for (int j = 0; j < a[i] / 2; j++) {
                ans.emplace_back(i + 1, i + 1);
            }
        } else {
            cnt += (a[i] - 1) / 2;
            for (int j = 0; j < (a[i] - 1) / 2; j++) {
                ans.emplace_back(i + 1, i + 1);
            }
            for (int j = i + 1; j < n; j++) {
                if (a[j] > 0) {
                    cnt++;
                    ans.emplace_back(i + 1, j + 1);
                    a[j]--;
                    break;
                }
            }
        }
    }
    cout << cnt << '\n';
    for (const auto& i : ans) {
        cout << i.first << ' ' << i.second << '\n';
    }
}

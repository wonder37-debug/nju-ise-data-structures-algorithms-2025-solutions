/*
 * 相遇问题：给定两组点的坐标，使用哈希表统计两组中坐标乘积相同的点对数量
 */
#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    unordered_map<ll,int> freq;
    vector<pair<ll,ll>> x(n), y(m);

    for (int i = 0; i < n; i++) {
        cin >> x[i].first >> x[i].second;
        ll key = x[i].first * x[i].second;
        freq[key]++;  // 出现次数加一
    }

    long long cnt = 0;
    for (int j = 0; j < m; j++) {
        cin >> y[j].first >> y[j].second;
        ll key = y[j].first * y[j].second;
        if (freq.contains(key)) {
            cnt += freq[key];
            }

    }

    cout << cnt << '\n';
}

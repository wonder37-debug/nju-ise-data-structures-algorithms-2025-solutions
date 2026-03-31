/*
 * 宇宙飞船：每艘飞船有编号和载客量，找到编号最小的飞船使得前后载客量之差最小（接近总载客量的一半）
 */
#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    ll sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> a[i].first >> a[i].second;
        sum += a[i].second;
    }
    ll left = floor(sum / 2.0);
    ll right = ceil(sum / 2.0);
    sort(a.begin(), a.end());
    ll pre = 0;
    for (int i = 0; i < n; ++i) {
        if (pre < left && sum - pre - a[i].second <= right) {
            cout << a[i].first << '\n';
            break;
        }
        pre += a[i].second;
    }
    return 0;
}
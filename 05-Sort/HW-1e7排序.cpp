/*
 * 千万级数据排序：对 n 个 [0, 100000) 范围的随机数进行计数排序，并计算排序后的特征值（模
 * 998244353）
 */
#include <bits/stdc++.h>
#include <random>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    unsigned int seed;
    cin >> n >> seed;

    vector<int> cnt(100000, 0);
    mt19937 mt(seed);
    for (int i = 0; i < n; i++) {
        cnt[mt() % 100000]++;  // 统计每个数出现的次数
    }

    long long ans = 0;
    long long powBase = 100000;
    for (long long v = 0; v < 100000; v++) {  // 枚举每个数
        while (cnt[v]--) {
            ans = (ans + v * powBase) % 998244353;
            powBase = (powBase * 100000) % 998244353;
        }
    }

    cout << ans << "\n";
    return 0;
}

/*
 * 硬币组合（Coin Change）：给定目标和多种面额硬币，计算凑出目标金额的组合数（完全背包 DP）
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int a;
    cin >> a;
    vector<int> coins;
    int coin;
    while (cin >> coin) {
        coins.push_back(coin);
    }

    vector<int> dp(a + 1, 0);
    dp[0] = 1;
    for (int c : coins) {
        for (int i = c; i <= a; i++) {
            dp[i] += dp[i - c];
        }
    }
    cout << dp[a] << '\n';
    return 0;
}

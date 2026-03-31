/*
 * 数组分割（Partition Equal Subset Sum）：判断数组能否分割成两个和相等的子集，使用 0-1 背包 DP
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    vector<int> arr;
    int a;
    int sum = 0;
    while (cin >> a) {
        arr.push_back(a);
        sum += a;
    }

    if (sum % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }
    int target = sum / 2;
    vector<int> dp(target + 1, 0);
    dp[0] = 1;

    for (int num : arr) {
        for (int j = target; j >= num; j--) {
            if (dp[j - num] == 1) {
                dp[j] = 1;
            }
        }
    }
    cout << dp[target] << endl;

    return 0;
}
/*
 * 度假村：安排独居和合住旅客使得收益最大，贪心枚举独居人数并排序差值
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        long long m;
        cin >> n >> m;

        long long current_sum = 0;
        vector<long long> diffs;

        for (int i = 0; i < n; i++) {
            long long a, b;
            cin >> a >> b;
            current_sum += a;
            diffs.push_back(b - a);
        }
        ranges::sort(diffs, greater());

        long long max_ans = 0;
        for (int k = 0; k <= n; k++) {
            // 枚举独居人数
            if (k > 0) {
                current_sum += diffs[k - 1];
            }
            bool possible = false;
            if (k == n) {
                possible = (2 * n - 1 <= m);
            } else if (k < n - 1 && n + k <= m) {
                // 一个人不能邻居
                possible = true;
            }
            if (possible) {
                max_ans = max(max_ans, current_sum);
            }
        }

        cout << max_ans << '\n';
    }
    return 0;
}

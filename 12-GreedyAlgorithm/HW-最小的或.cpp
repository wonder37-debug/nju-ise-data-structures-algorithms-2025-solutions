/*
 * 最小的或：给定 n 个非负整数，计算不能由这些数的任意子集按位或得到的非负整数之和，逐位贪心判断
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
        cin >> n;
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            long long x;
            cin >> x;
            sum += x;
        }

        long long ans = 0;
        long long p = 1;

        for (int i = 0; i < 60; i++)
            p *= 2;

        while (p > 0) {
            long long l = 0;
            long long r = 0;
            bool possible = true;
            long long checker = 1;

            for (int i = 0; i <= 61; i++) {
                long long d = (sum / checker) % 2;
                long long k = 0;

                if (checker < p) {
                    k = n;
                } else if (checker == p) {
                    k = 0;
                } else {
                    if ((ans / checker) % 2 != 0) {
                        k = n;
                    } else {
                        k = 0;
                    }
                }

                long long nl = (l - d + 1) / 2;

                long long num_r = r - d + k;
                long long nr;
                if (num_r < 0) {
                    possible = false;
                    break;
                } else {
                    nr = num_r / 2;
                }

                if (nl < 0)
                    nl = 0;

                if (nl > nr) {
                    possible = false;
                    break;
                }

                l = nl;
                r = nr;

                if (sum < checker && l == 0)
                    break;

                if (i < 61)
                    checker *= 2;
            }

            if (possible && l > 0)
                possible = false;

            if (!possible) {
                ans += p;
            }
            p /= 2;
        }
        cout << ans << "\n";
    }

    return 0;
}
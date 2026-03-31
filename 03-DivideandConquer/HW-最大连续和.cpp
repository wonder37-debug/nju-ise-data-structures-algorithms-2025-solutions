/*
 * 最大连续子数组和：分治法求解，分别计算左半、右半和跨越中点的最大和，取三者最大值
 */
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

long long crossSum(vector<long long>& a, int l, int mid, int r) {
    long long sum = 0, leftMax = LLONG_MIN, rightMax = LLONG_MIN;
    for (int i = mid; i >= l; i--) {
        sum += a[i];
        leftMax = max(leftMax, sum);
    }
    sum = 0;
    for (int i = mid + 1; i <= r; i++) {
        sum += a[i];
        rightMax = max(rightMax, sum);
    }
    return leftMax + rightMax;
}

long long maxSubArray(vector<long long>& a, int l, int r) {
    if (l == r)
        return a[l];
    int mid = (l + r) / 2;
    long long leftAns = maxSubArray(a, l, mid);
    long long rightAns = maxSubArray(a, mid + 1, r);
    long long crossAns = crossSum(a, l, mid, r);
    return max({leftAns, rightAns, crossAns});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n);
        for (int i = 0; i < n; i++)
            cin >> a[i];
        cout << maxSubArray(a, 0, n - 1) << "\n";
    }
    return 0;
}

/*
 * 切线圆问题：给定 n 个点的坐标（均在 x 轴上方），用二分法求能覆盖所有点的最小圆的半径
 */
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;
typedef long double ld;

bool canCover(const vector<pair<int, int> >& points, ld r) {
    ld left = -1e10, right = 1e10;

    for (const auto& p : points) {
        ld x = p.first, y = p.second;
        ld D = 2 * r * y - y * y;
        if (D < 0)
            return false;

        ld dx = sqrt(D);
        ld L = x - dx;
        ld R = x + dx;

        left = max(left, L);
        right = min(right, R);

        if (left > right)
            return false;
    }

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, int> > points;
    bool hasPositive = false, hasNegative = false;

    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        points.emplace_back(x, y);
        if (y > 0)
            hasPositive = true;
        if (y < 0)
            hasNegative = true;
    }

    if (hasPositive && hasNegative) {
        cout << -1 << '\n';
        return 0;
    }

    if (hasNegative) {
        for (auto& p : points) {
            p.second = -p.second;
        }
    }

    ld low = 0;
    for (const auto& p : points) {
        low = max(low, p.second / 2.0L);
    }
    ld high = 1e15;

    for (int i = 0; i < 100; i++) {
        ld mid = (low + high) / 2.0L;
        if (canCover(points, mid)) {
            high = mid;
        } else {
            low = mid;
        }
    }

    cout << fixed << setprecision(10) << high << '\n';
    return 0;
}

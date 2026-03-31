/*
 * 都市天际线（一）：给定一排建筑物高度，从每栋楼向右看，统计能看到多少栋楼（只计算比自己矮或等高的）
 */
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> buildings(n);
        for (int i = 0; i < n; ++i) {
            cin >> buildings[i];
        }

        long long ans = 0;

        for (int i = 0; i < n; ++i) {
            long long max_height = 0;
            for (int j = i + 1; j < n; ++j) {
                if (max_height <= min(buildings[i], buildings[j])) {
                    ans++;
                }
                if (buildings[j] > max_height) {
                    max_height = buildings[j];
                }
                if (buildings[j] > buildings[i]) {
                    break;
                }
            }
        }

        cout << ans << '\n';
    }
    return 0;
}
/*
 * 灯带：对排序后的灯带从左到右贪心扫描，每个未覆盖的灯作为新段起点，统计最少需要的段数
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie( nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<int,bool>> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i].first;
            a[i].second = false;
        }
        int ans = 0;
        for(int i = 0; i < n; i++) {
            if(a[i].second == false) {
                a[i].second = true;
                ans++;
                for(int j = i + 1; j < n; j++) {
                    if(a[j].first == a[i].first) {
                        a[j].second = true;
                    }
                    else if(a[j].first < a[i].first) {
                        break;
                    }
                }
            }
        }
        cout << ans << '\n';
    }
}
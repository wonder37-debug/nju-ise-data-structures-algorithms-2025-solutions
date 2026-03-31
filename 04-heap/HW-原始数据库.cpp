/*
 * 原始数据库：使用双堆（大根堆+小根堆）维护动态中位数，支持在线查询第 x 小的元素
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;
    vector<int> arr(m + 1);
    for (int i = 1; i <= m; i++) {
        cin >> arr[i];
    }
    vector<int> query(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> query[i];
    }

    priority_queue<int> L;                           // 大根堆，存前x小
    priority_queue<int, vector<int>, greater<> > R;  // 小根堆，存剩余
    int cur = 0;                                     // 已经插入的元素个数
    int x = 0;

    for (int i = 1; i <= n; i++) {
        // 插入新元素
        while (cur < query[i]) {
            cur++;
            if (L.empty() || arr[cur] <= L.top())
                L.push(arr[cur]);
            else
                R.push(arr[cur]);
        }
        x++;

        while (L.size() > x) {
            R.push(L.top());
            L.pop();
        }
        while (L.size() < x) {
            L.push(R.top());
            R.pop();
        }
        cout << L.top() << "\n";
    }
}

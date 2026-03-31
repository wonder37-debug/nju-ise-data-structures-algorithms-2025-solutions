/*
 * 双队列排序（基数排序模拟）：仅使用两个队列和旋转操作，模拟基数排序实现升序排序
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // (值, 原始下标)
    vector<pair<int, int> > tmp;
    for (int i = 0; i < n; ++i)
        tmp.emplace_back(a[i], i);
    sort(tmp.begin(), tmp.end());  // 排序

    // 为每个原始数字分配排名（0到n-1）
    vector<int> rank(n);
    for (int i = 0; i < n; ++i)
        rank[tmp[i].second] = i;

    // 队列A存储(原始值, 排名)
    queue<pair<int, int> > A, B;
    for (int i = 0; i < n; ++i)
        A.emplace(a[i], rank[i]);

    vector<pair<char, char> > ops;
    int bits = ceil(log2(n));  // 最多需要⌈log₂n⌉位

    // 按排名的二进制位进行基数排序
    for (int bit = 0; bit < bits; ++bit) {
        // 第一步：A → A或B
        int sz = A.size();
        while (sz--) {
            int val = A.front().first;
            int r = A.front().second;
            A.pop();
            if ((r >> bit) & 1) {
                // 第bit位是1，放入B
                B.emplace(val, r);
                ops.emplace_back('A', 'B');
            } else {
                // 第bit位是0，放入A
                A.emplace(val, r);
                ops.emplace_back('A', 'A');
            }
        }

        // 第二步：B → A
        while (!B.empty()) {
            A.push(B.front());
            B.pop();
            ops.emplace_back('B', 'A');
        }
    }

    cout << ops.size() << '\n';
    for (auto [from, to] : ops) {
        cout << from << ' ' << to << '\n';
    }

    return 0;
}

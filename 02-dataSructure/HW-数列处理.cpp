/*
 * 数列处理：对链表执行 q 轮操作，每轮遍历前 k 个元素，奇数位置删除，偶数位置移到链表头部
 */
#include <iostream>
#include <list>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        list<int> l;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            l.push_back(x);
        }
        while (q--) {
            int k;
            cin >> k;
            auto it = l.begin();
            for (int i = 1; i <= k; i++) {
                auto cur = it++;
                if (i % 2 == 1) {
                    // 奇数位置，删除节点
                    l.erase(cur);
                } else {
                    // 偶数位置，将节点移到链表头部
                    // l.splice(l.begin(), l, cur);
                    l.push_front(*cur);
                    l.erase(cur);
                }
            }
        }
        for (int x : l) {
            cout << x << " ";
        }
        cout << '\n';
    }
    return 0;
}

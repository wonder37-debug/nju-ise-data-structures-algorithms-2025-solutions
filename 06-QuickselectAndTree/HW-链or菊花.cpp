/*
 * 链 or 菊花（交互式图结构判断）：通过交互式查询 '?'
 * 判断图是链（线性结构）还是菊花图（星形结构），最多查询 n+1 次
 */
#include <bits/stdc++.h>
using namespace std;

int query(int u, int v) {
    cout << "? " << u << " " << v << '\n';
    cout.flush();
    int res;
    cin >> res;
    return res;
}

void test(int n) {
    int k = 0;  // 统计边数
    int a = 0, b = 0;
    for (int i = 1; i <= n; i += 2) {  // 每两个节点分组查询
        int u = 0, v = 0;
        if (i + 1 <= n) {
            u = i;
            v = i + 1;
        }
        if (query(u, v)) {
            a = u;  // 记录第一个边
            b = v;
            k++;
        }

        if (k >= 2) {  // 采样的边数大于2
            cout << "! 1" << '\n';
            cout.flush();
            return;
        }
    }

    // 没有采样到边
    if (k == 0) {
        // 如果节点个数是偶数，那么一定是链
        if (n % 2 == 0) {
            cout << "! 1\n";
            cout.flush();
            return;
        }
        // 如果节点个数是奇数，那么可能是菊花或者链
        int center = n;  // 没有采样到的点是中心
        int x = 1, y = 2, z = 3;
        int r1 = query(center, x);
        int r2 = query(center, y);
        int r3 = query(center, z);

        if (r1 && r2 && r3) {
            cout << "! 2\n";
        } else {
            cout << "! 1\n";
        }
        cout.flush();
        return;
    }

    // 采样到一个边
    int c = 1;
    while (c == a || c == b) {  // 找到第三个点
        c++;
    }
    int ra = query(a, c);
    int rb = query(b, c);

    int potential_center;
    if (ra == 1 && rb == 0) {
        potential_center = a;
    } else if (ra == 0 && rb == 1) {
        potential_center = b;
    } else {
        // 都没有成为边, it's a chain
        cout << "! 1\n";
        cout.flush();
        return;
    }

    // 找到第四个点与potential_center测试
    int d = 1;
    while (d == a || d == b || d == c) {
        d++;
    }
    // Check if potential_center is connected to d
    int r = query(potential_center, d);
    if (r == 1) {
        cout << "! 2\n";
    } else {
        cout << "! 1\n";
    }
    cout.flush();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        test(n);
    }
    return 0;
}
/*
 * IO 优化练习：使用 ios::sync_with_stdio(false) 加速输入输出，累加并输出前缀和
 */
//
// Created by 29368 on 25-9-6.

#include <iostream>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n;
    cin >> n;
    int num = 0;
    while (n--) {
        int m;
        cin >> m;
        num += m;
        cout << num << '\n';
    }

    return 0;
}

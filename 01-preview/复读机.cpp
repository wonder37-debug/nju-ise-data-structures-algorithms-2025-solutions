/*
 * 复读机：输入 n 个整数，依次输出每个数
 */
#include <iostream>
using namespace std;

int main() {
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int a;
        cin >> a;
        cout << a << endl;
    }
    return 0;
}
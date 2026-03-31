/*
 * L 型骨牌覆盖：用分治法将 2^k × 2^k 的棋盘（去掉一个特殊格）用 L 型骨牌完全覆盖，输出覆盖方案
 */
#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

vector<vector<int>> map;
int card = 0;

void test(int tr, int tc, int mr, int mc, int size) {
    if (size == 1) {
        return;
    }
    int s = size / 2;
    int c = ++card;
    if (mr < tr + s && mc < tc + s) {
        test(tr, tc, mr, mc, s);
    } else {
        map[tr + s - 1][tc + s - 1] = c;
        test(tr, tc, tr + s - 1, tc + s - 1, s);
    }
    if (mr < tr + s && mc >= tc + s) {
        test(tr, tc + s, mr, mc, s);
    } else {
        map[tr + s - 1][tc + s] = c;
        test(tr, tc + s, tr + s - 1, tc + s, s);
    }
    if (mr >= tr + s && mc < tc + s) {
        test(tr + s, tc, mr, mc, s);
    } else {
        map[tr + s][tc + s - 1] = c;
        test(tr + s, tc, tr + s, tc + s - 1, s);
    }
    if (mr >= tr + s && mc >= tc + s) {
        test(tr + s, tc + s, mr, mc, s);
    } else {
        map[tr + s][tc + s] = c;
        test(tr + s, tc + s, tr + s, tc + s, s);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int k, x, y;
        cin >> k >> x >> y;
        int size = 1 << k;
        map = vector<vector<int>>(size, vector<int>(size, 0));
        card = 0;
        test(0, 0, x - 1, y - 1, size);
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                cout << map[i][j] << (j == size - 1 ? "" : " ");
            }
            cout << "\n";
        }
    }
    return 0;
}
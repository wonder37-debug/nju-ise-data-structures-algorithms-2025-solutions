/*
 * 传递闭包：使用 bitset 优化的 Floyd 算法计算有向图的传递闭包矩阵，输出可达节点对的奇偶性
 */
#include <bits/stdc++.h>  // 包含了 <bitset>
#include <random>
using namespace std;

// 1. 定义最大常数：bitset 的大小必须在编译时确定
constexpr int MAXN = 2005;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, seed, p;
    cin >> n >> seed >> p;
    mt19937 mt(seed);

    // bitset<MAXN> 可以看作一个压缩的、只有 0/1 的数组，但支持整行位运算
    vector<bitset<MAXN>> matrix(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                matrix[i][j] = true;
            } else {
                const int r = static_cast<int>(mt() % p);
                matrix[i][j] = (r == 0);
            }
        }
    }

    // 3. 核心优化：Floyd 算法
    // 循环顺序 j -> i -> k （j 是中转点，放最外层）
    for (int j = 0; j < n; j++) {      // j 代表中转点 (Pivot)
        for (int i = 0; i < n; i++) {  // i 代表起点 (Source)

            // 如果 i 能到达中转点 j
            if (matrix[i][j]) {
                // 4. 使用位运算替代内层循环
                // matrix[i] |= matrix[j] 等价于：对于所有 k，matrix[i][k] = matrix[i][k] |
                // matrix[j][k]
                matrix[i] |= matrix[j];
            }
        }
    }

    // 5. 统计答案
    unsigned long long ans = 0;
    for (int i = 0; i < n; i++) {
        ans += matrix[i].count();
    }
    cout << ans << endl;

    return 0;
}
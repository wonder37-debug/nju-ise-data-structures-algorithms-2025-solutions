/*
 * 都市天际线（三）：维护建筑物收益和消耗，使用最小堆支持单点修改收益和查询最小收益与总消耗之差
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> A(n + 1);
    vector<int> M(n + 1);

    // 使用小根堆存储消耗值
    priority_queue<int, vector<int>, greater<>> pq;

    long long sumA = 0, sumM = 0;

    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        sumA += A[i];
    }

    for (int i = 1; i <= n; i++) {
        cin >> M[i];
        sumM += M[i];
        pq.emplace(M[i]);  // 存入消耗值
    }

    for (int i = 0; i < q; i++) {
        int op;
        cin >> op;

        if (op == 1) {
            int idx;
            long long val;
            cin >> idx >> val;
            sumA -= A[idx];
            sumA += val;
            A[idx] = val;
        } else if (op == 2) {
            int idx, val;
            cin >> idx >> val;
            sumM -= M[idx];
            M[idx] = val;
            sumM += val;
            // 将新的消耗值添加到堆中
            pq.emplace(M[idx]);
        } else {
            int minM = pq.top();  // 堆顶获取最小消耗值
            long long cur = sumA;

            if (cur < sumM) {
                cout << "0\n";
                continue;
            }

            if (minM >= 2) {
                long long days = 0;
                while (cur >= sumM) {
                    cur = n + (cur - sumM) / minM;  // 总水量递推式：第二天的水量 = 水塔数 + (总水量
                                                    // - 总消耗量) / 最小消耗值
                    days++;
                }
                cout << days << "\n";
            } else {
                if (sumM == n) {  // 所有的水塔都只消耗1，那么永远用不完
                    cout << "-1\n";
                } else {  // 最小消耗值为1
                    long long delta = sumM - n;
                    long long extra = cur - sumM;
                    long long add = extra / delta;
                    cout << add + 1 << "\n";
                }
            }
        }
    }

    return 0;
}

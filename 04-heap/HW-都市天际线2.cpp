/*
 * 都市天际线（二）：给定建筑物数组和 k
 * 次操作，每次拆除当前最矮建筑并将左右邻居高度合并，使用最小堆+双向链表优化
 */
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> value(n + 2);
    vector<int> prev(n + 2);
    vector<int> next(n + 2);
    vector<bool> removed(n + 2, false);

    // 初始化链表
    for (int i = 0; i <= n + 1; i++) {
        prev[i] = i - 1;
        next[i] = i + 1;
    }

    // 最小堆
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> heap;

    // 读入
    for (int i = 1; i <= n; i++) {
        cin >> value[i];
        heap.emplace(value[i], i);
    }

    for (int i = 0; i < k; i++) {
        int id;
        long long current_value;

        // 找到有效的最小元素
        while (true) {
            auto top = heap.top();
            heap.pop();
            id = top.second;
            current_value = top.first;

            if (!removed[id] && value[id] == current_value) {
                break;
            }
        }

        // 标记为已移除
        removed[id] = true;

        // 更新相邻节点的值
        int prev_id = prev[id];
        int next_id = next[id];

        if (prev_id >= 1) {
            value[prev_id] += current_value;
            heap.emplace(value[prev_id], prev_id);
        }

        if (next_id <= n) {
            value[next_id] += current_value;
            heap.emplace(value[next_id], next_id);
        }

        // 更新链表连接关系
        next[prev_id] = next_id;
        prev[next_id] = prev_id;
    }

    // 输出结果
    int current = next[0];  // 从第一个有效节点开始
    while (current <= n) {
        cout << value[current] << " ";
        current = next[current];
    }

    return 0;
}

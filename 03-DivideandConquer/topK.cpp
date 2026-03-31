/*
 * 快速选择求 TopK：基于随机化 partition 的快速选择算法，找出数组中第 k 大的元素
 */
#include <algorithm>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

int partition(vector<int>& vec, int i, int j) {  // 快排划分函数，调整基准数
    // 1. 在 [i, j] 范围内随机选择一个基准点索引
    int pivot_index = i + rand() % (j - i + 1);
    // 2. 将其与第一个元素交换
    swap(vec[i], vec[pivot_index]);

    int val = vec[i];  // 现在 val 是一个随机选择的值
    int left = i;
    int right = j;
    while (left < right) {
        while (left < right && vec[right] >= val) {  // 从右往左找到第一个比val小的数
            right--;
        }
        if (left < right) {
            vec[left++] = vec[right];
        }
        while (left < right && vec[left] < val) {  // 从左往右找到第一个比val大的数
            left++;
        }
        if (left < right) {
            vec[right--] = vec[left];
        }
    }
    vec[left] = val;  // 放置基准数
    return left;      // 返回基准数位置
}

// 找出第k大的数，size- k小的下标
int max_select_top(vector<int>& vec, int i, int j, int k) {
    int pos = partition(vec, i, j);  // pos表示基准数位置
    if (pos == vec.size() - k) {     // 找到第k大的数
        return vec[pos];
    }
    if (pos > vec.size() - k) {  // 基准数位置在vec.size()-k的右边,topk应该在基准数的左边
        return max_select_top(vec, i, pos - 1, k);
    } else {  // 基准数位置在vec.size()-k的左边,topk应该在基准数的右边
        return max_select_top(vec, pos + 1, j, k);
    }
}

int main() {
    srand(time(nullptr));
    vector<int> vec;
    for (int i = 0; i < 100; i++) {
        vec.push_back(rand() % 1000);
    }
    for (int i : vec) {
        cout << i << " ";
    }
    cout << endl;

    // 求第k大的数
    int k = 10;
    cout << "第k大的数是：";
    cout << max_select_top(vec, 0, vec.size() - 1, k) << endl;

    sort(vec.begin(), vec.end(), greater<int>());  // 降序
    for (int i : vec) {
        cout << i << " ";
    }

    return 0;
}
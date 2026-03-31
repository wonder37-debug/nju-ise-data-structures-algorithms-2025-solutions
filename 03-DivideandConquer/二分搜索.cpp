/*
 * 二分搜索（Binary Search）：递归实现在有序数组中查找目标值，返回其下标
 */
#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int binarySearch(vector<int>& vec, int i, int j, int target) {
    if (i > j) {  // 递归结束条件
        return -1;
    }
    int mid = (i + j) / 2;
    if (vec[mid] == target) {
        return mid;
    } else if (vec[mid] > target) {
        // 在左边规模的子问题中
        return binarySearch(vec, i, mid - 1, target);
    } else {
        // 在右边规模的子问题中
        return binarySearch(vec, mid + 1, j, target);
    }
}

int main() {
    vector<int> vec;
    for (int i = 0; i < 10; i++) {
        vec.push_back(rand() % 100);
    }
    sort(vec.begin(), vec.end());
    for (int i : vec) {
        cout << i << " ";
    }
    cout << endl;

    int target = 67;
    cout << "target:" << target << endl;
    int index = binarySearch(vec, 0, vec.size() - 1, target);
    if (index == -1) {
        cout << "not found" << endl;
    } else {
        cout << "index:" << index << endl;
    }
}

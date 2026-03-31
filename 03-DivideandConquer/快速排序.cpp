/*
 * 快速排序（Quick Sort）：使用左右指针交换法实现 Hoare 分区方案的快速排序
 */
#include <iostream>
#include <vector>
using namespace std;

int partition(vector<int>& vec, int i, int j) {
    // 快排划分函数，调整基准数
    int val = vec[i];
    int left = i;
    int right = j;
    while (left < right) {
        while (left < right && vec[right] >= val) {
            // 从右往左找到第一个比val小的数
            right--;
        }
        if (left < right) {
            vec[left++] = vec[right];
        }
        while (left < right && vec[left] < val) {
            // 从左往右找到第一个比val大的数
            left++;
        }
        if (left < right) {
            vec[right--] = vec[left];
        }
    }
    vec[left] = val;  // 放置基准数
    return left;      // 返回基准数位置
}

void quickSort(vector<int>& vec, int i, int j) {
    if (i >= j) {
        return;
    }
    int pos = partition(vec, i, j);
    quickSort(vec, i, pos - 1);
    quickSort(vec, pos + 1, j);
}

int main() {
    srand(time(nullptr));
    vector<int> vec;
    for (int i = 0; i < 10; i++) {
        vec.push_back(rand() % 100);
    }
    for (int i : vec) {
        cout << i << " ";
    }
    cout << endl;

    quickSort(vec, 0, vec.size() - 1);
    for (int i : vec) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}

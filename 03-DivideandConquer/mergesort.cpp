/*
 * 归并排序（Merge Sort）：分治法经典实现，递归拆分后合并有序子数组
 */
#include <iostream>
#include <vector>
using namespace std;

void merge(vector<int>& vec, int left, int mid, int right) {
    // 定义额外的辅助空间，用于存储排序后的结果
    vector<int> temp(right - left + 1);  // 创建一个和vec[left, right]长度相同的数组
    int i = left, j = mid + 1;
    int k = 0;  // temp数组的索引
    while (i <= mid && j <= right) {
        if (vec[i] <= vec[j]) {
            temp[k++] = vec[i++];
        } else {
            temp[k++] = vec[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = vec[i++];
    }
    while (j <= right) {
        temp[k++] = vec[j++];
    }
    // 将排序后的结果复制回vec[left, right]
    for (int i = 0; i < k; i++) {
        vec[left + i] = temp[i];
    }
}

void mergeSort(vector<int>& vec, int left, int right) {
    if (left >= right) {  // 子问题划分到一个元素
        return;
    }
    int mid = (left + right) / 2;
    // 划分子问题
    mergeSort(vec, left, mid);
    mergeSort(vec, mid + 1, right);

    // 回溯合并子问题的结果
    merge(vec, left, mid, right);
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

    mergeSort(vec, 0, vec.size() - 1);
    for (int i : vec) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}
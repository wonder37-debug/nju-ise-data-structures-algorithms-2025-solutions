/*
 * 堆排序（Heap Sort）：先建最大堆，再反复取堆顶放到末尾，实现原地升序排序
 */
#include <iostream>
#include <vector>
using namespace std;

void siftDown(vector<int>& arr, int i, int size) {
    int val = arr[i];
    while (i * 2 + 1 < size) {
        int child = i * 2 + 1;
        if (child + 1 < size && arr[child + 1] > arr[child]) {
            child++;
        }
        if (arr[child] > val) {
            arr[i] = arr[child];
            i = child;
        } else {
            break;
        }
    }
    arr[i] = val;
}

void heapSort(vector<int>& arr) {
    int n = arr.size();
    // 构建最大堆
    for (int i = (n - 1) / 2; i >= 0; i--) {  // 从第一个非叶子节点开始调整
        siftDown(arr, i, n);
    }
    // 排序过程
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);  // 堆顶元素和最后一个元素交换位置
        siftDown(arr, 0, i);   // 注意数组的大小已缩小
    }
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

    heapSort(vec);
    for (int i : vec) {
        cout << i << " ";
    }
    cout << endl;

    return 0;
}

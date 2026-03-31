/*
 * 最小堆操作：实现支持 push、pop、top 操作的最小堆，并维护已删除元素的记录
 */
#include <bits/stdc++.h>
using namespace std;

const int MAX = 1000005;
int heap[MAX];    // 堆数组
int record[MAX];  // 记录每次 push 的值
int heapSize = 0, cnt = 0;

// 上滤操作
void siftUP(int i, int val) {
    while (i > 0) {  // 最多计算到根节点
        int father = (i - 1) / 2;
        if (val < heap[father]) {
            heap[i] = heap[father];
            i = father;
        } else {
            break;
        }
    }
    // 循环结束，i为插入位置
    heap[i] = val;
}

// 下滤操作
void siftDown(int i, int val) {
    while (i * 2 + 1 < heapSize) {  // 确保有叶节点
        int child = i * 2 + 1;
        if (child + 1 < heapSize && heap[child + 1] < heap[child]) {
            child++;
        }
        if (heap[child] < val) {
            heap[i] = heap[child];
            i = child;
        } else {
            break;
        }
    }
    heap[i] = val;
}

// 入堆操作
void push(int val) {
    record[++cnt] = val;  // 记录每次 push 的值
    if (heapSize == 0) {
        heap[heapSize] = val;  // 只有一个元素时，直接插入
    } else {
        siftUP(heapSize, val);
    }
    heapSize++;
}

// 出堆操作
void pop() {
    if (heapSize == 0) {
        throw "heap is empty";
    }
    heapSize--;  // 先让堆元素个数减1
    if (heapSize > 0) {
        siftDown(0, heap[heapSize]);  // 用最后一个元素覆盖堆顶元素，然后下滤
    }
}

int top() {
    if (heapSize == 0) {
        throw "heap is empty";
    }
    return heap[0];
}

bool empty() { return heapSize == 0; }

void decrease(int idx, int k) {
    int old = record[idx];
    for (int i = 0; i < heapSize; i++) {
        if (heap[i] == old) {
            heap[i] = k;
            record[idx] = k;
            siftUP(i, k);
            break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string cmd;
    while (cin >> cmd) {
        if (cmd == "push") {
            int x;
            cin >> x;
            push(x);
        } else if (cmd == "pop") {
            pop();
        } else if (cmd == "top") {
            cout << top() << "\n";
        } else if (cmd == "size") {
            cout << heapSize << "\n";
        } else if (cmd == "decrease") {
            int i, k;
            cin >> i >> k;
            decrease(i, k);
        }
    }
    return 0;
}

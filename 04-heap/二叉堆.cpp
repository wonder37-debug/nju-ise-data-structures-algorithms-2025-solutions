/*
 * 二叉堆（最小堆）的简化实现：包含 sift_up、sift_down、push、pop、top、empty、size 等操作
 */

// 简化代码
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
int heapArr[MAXN];
int n = 0;

void sift_up(int i) {
    while (i > 1 && heapArr[i] < heapArr[i / 2]) {
        swap(heapArr[i], heapArr[i / 2]);
        i /= 2;
    }
}

void sift_down(int i) {
    while (true) {
        int l = i * 2, r = i * 2 + 1, sm = i;
        if (l <= n && heapArr[l] < heapArr[sm])
            sm = l;
        if (r <= n && heapArr[r] < heapArr[sm])
            sm = r;
        if (sm == i)
            break;
        swap(heapArr[i], heapArr[sm]);
        i = sm;
    }
}

void push(int x) {
    heapArr[++n] = x;
    sift_up(n);
}

int top() { return heapArr[1]; }

void pop() {
    heapArr[1] = heapArr[n--];
    sift_down(1);
}

bool empty() { return n == 0; }

int size() { return n; }

int main() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        int val = rand() % 100;
        push(val);
    }
    while (!empty()) {
        cout << top() << " ";
        pop();
    }
    return 0;
}

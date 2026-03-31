/*
 * 二叉堆（最小堆）的简化实现：包含 sift_up、sift_down、push、pop、top、empty、size 等操作
 */
#include <iostream>
#include <functional>
using namespace std;
//大根堆实现
// class Heap {
// public:
//     using Comp = function<bool(int,int)>;
//     Heap(int capacity=20,Comp comp=greater<int>())
//         : size(0)
//         , capacity( capacity)
//         , comp( comp)
//     {
//         heap = new int[capacity];
//     }
//     ~Heap() {
//         delete[] heap;
//         heap = nullptr;
//     }
//
//     //入堆操作
//     void push(int val) {
//         if(size == capacity) {//扩容
//             int *tmp = new int[capacity * 2];
//             for(int i = 0; i < size; i++) {
//                 tmp[i] = heap[i];
//             }
//             delete[] heap;
//             heap = tmp;
//             capacity *= 2;
//         }
//         if(size == 0) {
//             heap[size] = val;//只有一个元素时，直接插入
//         }
//         else {
//             siftUP( size, val);
//         }
//         size++;
//     }
//
//     //出堆操作
//     int pop() {
//         if(size == 0) {
//             throw "heap is empty";
//         }
//         int ret = heap[0];  // 保存要返回的值
//         size--;
//         if(size>0) {
//             siftDown(0, heap[size]);
//         }
//         return ret;  // 返回堆顶元素
//     }
//
//     bool empty() {
//         return size == 0;
//     }
//
//     int top() {
//         if(size == 0) {
//             throw "heap is empty";
//         }
//         return heap[0];
//     }
//
// private:
//     int *heap;//指向动态扩容的数组
//     int size;//数组元素个数
//     int capacity;//数组容量
//     Comp comp;//比较函数
//
//     //上滤操作
//     void siftUP(int i, int val) {
//         while(i>0) {//最多计算到根节点
//             int father = (i-1)/2;
//             if(comp(val, heap[father])) {
//                 heap[i] = heap[father];
//                 i = father;
//             }
//             else {
//                 break;
//             }
//         }
//         //循环结束，i为插入位置
//         heap[i] = val;
//     }
//     //下滤操作
//     void siftDown(int i,int val) {
//         //i下沉不能超过非叶子节点
//         while(i*2+1 < size) {  // 确保有左子节点
//             int child = i*2+1;
//             if(child+1<size && comp(heap[child+1], heap[child])) {
//                 //存在右孩子，且右孩子比左孩子更大
//                 child++;
//             }
//             if(comp(heap[child], val)) {
//                 //孩子比val更符合堆序，交换
//                 heap[i] = heap[child];
//                 i = child;
//             }
//             else {
//                 break;//循环结束，i为插入位置
//             }
//         }
//         heap[i] = val;
//     }
// } ;
//
// int main(){
//     Heap heap;
//    srand(time(NULL));
//     for(int i = 0; i < 10; i++) {
//         int val = rand()%100;
//         heap.push(val);
//     }
//     while(!heap.empty()) {
//         cout << heap.top() << " ";
//         heap.pop();
//     }
//
//     return 0;
// }
//简化代码
 #include <bits/stdc++.h>
 using namespace std;

 const int MAXN = 1000005;
 int heapArr[MAXN];
 int n = 0;

 void sift_up(int i) {
     while(i > 1 && heapArr[i] < heapArr[i/2]) {
         swap(heapArr[i], heapArr[i/2]);
         i /= 2;
     }
 }

 void sift_down(int i) {
     while(true) {
         int l = i*2, r = i*2+1, sm = i;
         if(l <= n && heapArr[l] < heapArr[sm]) sm = l;
         if(r <= n && heapArr[r] < heapArr[sm]) sm = r;
         if(sm == i) break;
         swap(heapArr[i], heapArr[sm]);
         i = sm;
     }
 }

 void push(int x) {
     heapArr[++n] = x;
     sift_up(n);
 }

 int top() {
     return heapArr[1];
 }

 void pop() {
     heapArr[1] = heapArr[n--];
     sift_down(1);
 }

 bool empty() {
     return n == 0;
 }

 int size() {
     return n;
 }

 int main() {
     srand(time(NULL));
     for(int i = 0; i < 10; i++) {
         int val = rand()%100;
         push(val);
     }
     while(!empty()) {
         cout << top() << " ";
         pop();
     }
     return 0;
 }

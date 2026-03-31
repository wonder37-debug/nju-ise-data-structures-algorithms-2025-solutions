/*
 * 计数排序（Counting Sort）：对 0~1000 范围内的整数进行线性时间排序
 */
#include <bits/stdc++.h>
using namespace std;

void countingSort(int n, vector<int> vec, vector<int>& order) {
    vector<int> count(1001);
    for (int i : vec) {
        count[i]++;
    }
    int index = 0;
    for (int i = 0; i <= 1000; i++) {
        while (count[i]) {
            order[index++] = i;
            count[i]--;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    srand(time(nullptr));
    vector<int> vec(n);
    for (int i = 0; i < n; i++) {
        vec[i] = rand() % 1000;
    }
    vector<int> order(n);
    countingSort(n, vec, order);
    for (int i : order) {
        cout << i << " ";
    }
}

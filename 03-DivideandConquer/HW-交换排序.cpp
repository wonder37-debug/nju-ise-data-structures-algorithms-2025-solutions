/*
 * 交换排序：通过归并排序统计逆序对数量（即最少交换次数），使数组变为非递减序
 */
#include <iostream>
#include <vector>
#define MAX 200001

using namespace std;

long long merge(vector<int>& vec, int left, int mid, int right) {
    long long cnt = 0;
    vector<int> temp(right - left + 1);
    int i = left, j = mid + 1;
    int k = 0;
    while (i <= mid && j <= right) {
        if (vec[i] <= vec[j]) {
            temp[k++] = vec[i++];
        } else {
            cnt += (mid - i + 1);
            temp[k++] = vec[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = vec[i++];
    }
    while (j <= right) {
        temp[k++] = vec[j++];
    }
    for (int i = 0; i < k; i++) {
        vec[left + i] = temp[i];
    }
    return cnt;
}

long long mergeSort(vector<int>& vec, int left, int right) {
    long long cnt = 0;
    if (left >= right) {
        return 0;
    }
    int mid = (left + right) / 2;
    cnt += mergeSort(vec, left, mid);
    cnt += mergeSort(vec, mid + 1, right);

    cnt += merge(vec, left, mid, right);
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> vec(n);
        for (int i = 0; i < n; i++) {
            cin >> vec[i];
        }
        long long cnt = mergeSort(vec, 0, n - 1);
        cout << cnt << '\n';
    }
    return 0;
}
/*
 * 奇怪的排序（交互式归并排序）：通过向评测器发送比较请求 '?' 来排序，不能直接比较两个数的大小，需
 * O(n log n) 次比较完成排序
 */
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ll;

bool cmp(ll a, ll b) {
    cout << "?" << '\n';
    cout << a << " " << b << '\n';
    cout.flush();
    char c;
    cin >> c;
    return c == '<';
}

void merge(vector<ll>& vec, int left, int mid, int right) {
    vector<ll> temp(right - left + 1);
    int i = left, j = mid + 1, k = 0;
    while (i <= mid && j <= right) {
        if (cmp(vec[i], vec[j]))
            temp[k++] = vec[i++];
        else
            temp[k++] = vec[j++];
    }
    while (i <= mid)
        temp[k++] = vec[i++];
    while (j <= right)
        temp[k++] = vec[j++];
    for (int t = 0; t < k; t++)
        vec[left + t] = temp[t];
}

void mergeSort(vector<ll>& vec, int left, int right) {
    if (left >= right)
        return;
    int mid = (left + right) / 2;
    mergeSort(vec, left, mid);
    mergeSort(vec, mid + 1, right);
    merge(vec, left, mid, right);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<ll> arr(n);
        for (int i = 0; i < n; i++)
            cin >> arr[i];

        mergeSort(arr, 0, n - 1);

        cout << "!" << '\n';
        for (int i = 0; i < n; i++) {
            cout << arr[i] << " ";
        }
        cout.flush();
    }
    return 0;
}

/*
 * 两个有序数组的中位数：在 O(log(min(m,n))) 时间内找到两个有序数组的中位数，使用二分搜索法
 */
#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

// 对数时间获取中位数
double getMedian(vector<int>& vec1, int len1, vector<int>& vec2, int len2) {
    if (len1 > len2) {  // 确保vec1比vec2短
        return getMedian(vec2, len2, vec1, len1);
    }
    int begin = 0;
    int end = len1;
    int k = (len1 + len2 + 1) / 2;  // 中位数的索引
    while (begin <= end) {
        int i = begin + (end - begin) / 2;
        int j = k - i;
        if (i > 0 && j < len2 && vec1[i - 1] > vec2[j]) {
            end = i - 1;
        } else if (i < len1 && j > 0 && vec1[i] < vec2[j - 1]) {
            begin = i + 1;
        } else {
            // 找到正确的分割点
            int leftMax = 0;
            if (i == 0) {
                leftMax = vec2[j - 1];
            } else if (j == 0) {
                leftMax = vec1[i - 1];
            } else {
                leftMax = max(vec1[i - 1], vec2[j - 1]);
            }

            if ((len1 + len2) % 2 == 1) {
                return leftMax;
            }

            int rightMin = 0;
            if (i == len1) {
                rightMin = vec2[j];
            } else if (j == len2) {
                rightMin = vec1[i];
            } else {
                rightMin = min(vec1[i], vec2[j]);
            }

            return (leftMax + rightMin) / 2.0;
        }
    }
    return 0;
}

int main() {
    srand(time(nullptr));
    vector<int> vec1;
    vector<int> vec2;
    for (int i = 0; i < 10; i++) {
        vec1.push_back(rand() % 100);
    }
    for (int i = 0; i < 7; i++) {
        vec2.push_back(rand() % 100);
    }
    sort(vec1.begin(), vec1.end());
    sort(vec2.begin(), vec2.end());
    cout << "数组1: ";
    for (int i = 0; i < vec1.size(); i++) {
        cout << vec1[i] << " ";
    }
    cout << endl;
    cout << "数组2: ";
    for (int i = 0; i < vec2.size(); i++) {
        cout << vec2[i] << " ";
    }
    cout << endl;

    cout << "中位数: " << getMedian(vec1, vec1.size(), vec2, vec2.size()) << endl;
}
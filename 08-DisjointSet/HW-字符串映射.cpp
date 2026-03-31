/*
 * 字符串映射：给定三个字符串 s1, s2, s3，使用并查集判断 s3 是否可以由 s1 映射得到
 */
#include <bits/stdc++.h>
using namespace std;

struct DJS {
    int parents[26]{};
    DJS() {
        for (int i = 0; i < 26; i++) {
            parents[i] = i;
        }
    }
    int find(int x) {
        if (x != parents[x]) {
            parents[x] = find(parents[x]);
        }
        return parents[x];
    }
    void merge(int x, int y) { parents[find(x)] = find(y); }
};

int main() {
    int T;
    cin >> T;
    while (T--) {
        string s1, s2, s3;
        cin >> s1 >> s2 >> s3;
        DJS djs;
        for (int i = 0; i < s1.size(); i++) {
            djs.merge(s1[i] - 'a', s2[i] - 'a');
        }
        bool flag = true;
        for (int i = 0; i < s3.size(); i++) {
            if (djs.find(s3[i] - 'a') != djs.find(s1[i] - 'a')) {
                flag = false;
                cout << "YES" << endl;
                break;
            }
        }
        if (flag) {
            cout << "NO" << endl;
        }
    }
    return 0;
}
/*
 * 集合的实现：手写开放寻址法哈希表，支持 insert、find、erase、size 操作
 */
#include <bits/stdc++.h>
using namespace std;

struct HashTable {
    static const int SIZE = 2000003;
    long long table[SIZE]{};
    bool used[SIZE]{};
    int cnt = 0;

    // 哈希函数
    int hashFunc(long long x) { return (x % SIZE + SIZE) % SIZE; }

    void insert(long long x) {
        int h = hashFunc(x);
        while (used[h]) {
            if (table[h] == x)
                return;  // 集合中已有
            h++;
            if (h == SIZE)
                h = 0;  // 环绕
        }
        used[h] = true;
        table[h] = x;
        cnt++;
    }

    bool find(long long x) {
        int h = hashFunc(x);
        while (used[h]) {
            if (table[h] == x)
                return true;
            h++;
            if (h == SIZE)
                h = 0;
        }
        return false;
    }

    int size() { return cnt; }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int Q;
        cin >> Q;
        HashTable s;
        long long findCount = 0;

        while (Q--) {
            string op;
            long long x;
            cin >> op >> x;
            if (op == "insert") {
                for (int i = 1; i <= 1000; i++) {
                    s.insert(x * i);
                }
            } else if (op == "find") {
                if (s.find(x))
                    findCount++;
            }
        }
        cout << s.size() << " " << findCount << "\n";
    }
    return 0;
}

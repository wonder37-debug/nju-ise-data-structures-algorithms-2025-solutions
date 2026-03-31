/*
 * 线段维护：使用 std::set
 * 维护互不相交的线段集合，支持添加线段（自动合并重叠部分）和查询区间内线段数量
 */
#include <bits/stdc++.h>
using namespace std;

struct Segment {
    int l, r;

    bool operator<(const Segment& other) const {
        if (r != other.r) {
            return r < other.r;
        }
        return l < other.l;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    set<Segment> segments;

    for (int i = 0; i < n; ++i) {
        char op;
        cin >> op;

        if (op == 'A') {
            int l, r;
            cin >> l >> r;

            auto it_start = segments.lower_bound({0, l});

            auto it_end = it_start;
            int deleted_count = 0;

            while (it_end != segments.end() && it_end->l <= r) {
                ++it_end;
                ++deleted_count;
            }

            if (deleted_count > 0) {
                segments.erase(it_start, it_end);
            }

            segments.insert({l, r});

            cout << deleted_count << "\n";

        } else if (op == 'B') {
            cout << segments.size() << "\n";
        }
    }

    return 0;
}
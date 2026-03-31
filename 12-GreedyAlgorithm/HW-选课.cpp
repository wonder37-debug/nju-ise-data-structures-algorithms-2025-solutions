/*
 * 选课问题：在时间轴上安排 k 时长的课程，需覆盖所有必选时间点并避开禁选点，贪心放置+倒序修正
 */
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        long long k, w;
        cin >> n >> m >> k >> w;

        vector<long long> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        vector<long long> b(m);
        for (int i = 0; i < m; i++) {
            cin >> b[i];
        }

        // 排序，因为我们需要按顺序处理时间段
        ranges::sort(a);
        ranges::sort(b);

        bool flag = true;
        long long total_time = 0;

        // 在 b 数组末尾加一个虚拟的墙，位置在 w+1，方便处理最后一段
        b.push_back(w + 1);

        int a_idx = 0;
        long long prev_bad = 0;  // 上一个没课的位置，初始相当于 0

        // 遍历每一个“墙”（必须没课的点）
        // 利用这些墙把时间轴切分成若干个安全的段 [L, R]
        for (long long bad_pt : b) {
            long long L = prev_bad + 1;
            long long R = bad_pt - 1;

            // 收集当前段 [L, R] 内的必须上课点
            vector<long long> current_segment_a;
            while (a_idx < n && a[a_idx] <= R) {
                if (a[a_idx] >= L) {
                    current_segment_a.push_back(a[a_idx]);
                }
                a_idx++;
            }

            // 如果这一段没有必须上课的点，直接跳过处理下一段
            if (current_segment_a.empty()) {
                prev_bad = bad_pt;
                continue;
            }

            // --- 核心逻辑开始 ---

            // 1. 贪心放置：存储每个课程的 [start, end] 以及它原本要覆盖的点
            vector<long long> interval_starts;
            vector<long long> interval_ends;
            vector<long long> original_points;  // 记录这节课是为了覆盖哪个点开的

            for (long long p : current_segment_a) {
                // 如果当前点 p 还没被上一节课覆盖
                // (interval_ends.empty() 表示这是第一节课)
                // (p > interval_ends.back() 表示点 p 在上一节课结束之后)
                if (interval_ends.empty() || p > interval_ends.back()) {
                    long long start = p;
                    long long end = p + k - 1;
                    interval_starts.push_back(start);
                    interval_ends.push_back(end);
                    original_points.push_back(p);
                }
            }

            // 2. 倒序修正：检查是否撞墙，如果撞墙就整体左移
            long long current_limit = R;

            // 从最后一节课往前遍历
            for (int i = interval_starts.size() - 1; i >= 0; i--) {
                // 如果课程超出了右边界，或者超出了下一节课留下的空间
                if (interval_ends[i] > current_limit) {
                    interval_ends[i] = current_limit;
                    interval_starts[i] = current_limit - k + 1;
                }

                // 检查1: 是否越过了左边界 L
                if (interval_starts[i] < L) {
                    flag = false;
                    break;
                }
                // 检查2: 左移后，是否盖不住原本那个必须上课的点 p 了？
                // 因为是左移，start变小没关系，关键是 end 不能比 p 小
                if (interval_ends[i] < original_points[i]) {
                    flag = false;
                    break;
                }

                // 更新限制，前一节课不能跟这节课重叠
                current_limit = interval_starts[i] - 1;
            }

            if (!flag)
                break;  // 如果某一段出问题，直接退出

            if (flag) {
                total_time += (long long)interval_starts.size() * k;
            }

            prev_bad = bad_pt;
        }

        if (flag) {
            cout << total_time << "\n";
        } else {
            cout << "-1\n";
        }
    }
    return 0;
}
/*
 * 沙漠绿化：给定一张无向图和每条边的绿化费用，计算所有合法绿化方案的费用之积（模 998244353）
 */
#include <bits/stdc++.h>  // 引入所有标准库
using namespace std;

// 我们的模数，所有答案都要和它取余
#define MOD 998244353

/**
 * @brief 快速幂函数 (power)
 * 目的：高效、安全地计算 (base^exp) % MOD
 * * 为什么不用 simple_power_SLOW?
 * 因为 m 最大有 500,000，for 循环 50 万次会“超时”(TLE)。
 * 这个版本利用数学技巧，只需要循环 log(exp) 次（比如 19 次），非常快。
 */
long long power(long long base, long long exp) {
    long long res = 1;  // 结果，从 1 开始
    base %= MOD;        // 确保 base 不会一开始就溢出

    while (exp > 0) {  // 只要指数还没用完
        // 检查 exp 的二进制最后一位是不是 1
        if (exp % 2 == 1) {
            // 如果是 1，说明这一"位"的 base 是我们需要的，乘到结果上
            res = (res * base) % MOD;
        }
        // base 自我平方，为下一“位”做准备 (base -> base^2 -> base^4 ...)
        base = (base * base) % MOD;
        // exp 除以 2 (相当于二进制右移一位)
        exp /= 2;
    }
    return res;
}

// --- 全局变量（让所有函数都能访问） ---

// 1. 邻接表，存储图的结构
//    adj[1] = {2, 3} 表示 1 和 2、3 相连
vector<vector<int>> adj;

// 2. 访问数组，DFS 时用来标记"这个点我来过了"
vector<bool> visited;

// 3. 深度数组
//    depth[u] = 5 表示 u 是在 DFS 中第 5 层被访问的
vector<int> depth;

// --- 连通块的计数器 ---

// 4. 当前连通块的总边数 (乘以2)
//    我们用“总度数”来算，更简单。
long long total_edges_in_component_times_2;

// 5. 存储这个连通块里所有环的长度
//    比如 {3, 3} 表示有两个长度为 3 的环
vector<int> cycle_lengths;

/**
 * @brief 深度优先搜索 (DFS) - 我们的核心！
 * * 目的：
 * 1. 遍历完一个连通块的所有点。
 * 2. 找到这个连通块里所有的“环”。
 * 3. 顺便数一数总边数。
 *
 * @param u 当前在哪个节点
 * @param p 我们是从哪个节点(父节点)来的 (防止掉头走回路)
 * @param d 当前的深度 (depth)
 */
void dfs(int u, int p, int d) {
    // 1. 标记：我(u)来过了！
    visited[u] = true;

    // 2. 记录：我的深度是 d
    depth[u] = d;

    // 3. 计数：把我的所有邻居边都加到计数器上
    //    (这会导致每条边被 u 和 v 各数一次，所以最后要除以 2)
    total_edges_in_component_times_2 += adj[u].size();

    // 4. 遍历我的所有邻居 v
    for (int v : adj[u]) {
        // 4a. 如果邻居 v 是我的父节点 p，说明这是我刚来的路，跳过
        if (v == p)
            continue;

        // 4b. 如果邻居 v 已经被访问过了
        if (visited[v]) {
            // 这很关键！我们可能找到了一个环
            // 检查 v 是不是 u 的“祖先”
            // "depth[v] < depth[u]" 意味着 v 是在 u 之前被访问的 (v 是 u 的祖先)
            if (depth[v] < depth[u]) {
                // 找到了！(u, v) 是一条“回边”
                // 环的长度 = (u的深度) - (v的深度) + 1
                int k = depth[u] - depth[v] + 1;
                cycle_lengths.push_back(k);  // 记录下这个环的长度
            }
        }
        // 4c. 如果邻居 v 是个新地方
        else {
            // 继续前进！从 v 开始新的 DFS
            // (v 的父节点是 u，深度是 d+1)
            dfs(v, u, d + 1);
        }
    }
}

int main() {
    // 加速 C++ 的输入输出，不用管
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int n, m;  // n 个点, m 条边
    cin >> n >> m;

    // --- 1. 准备工作 ---
    // 初始化邻接表和数组的大小
    adj.resize(n + 1);
    visited.resize(n + 1, false);
    depth.resize(n + 1, 0);

    // 读入 m 条边，建立邻接表
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);  // u 的邻居列表里加上 v
        adj[v].push_back(u);  // v 的邻居列表里加上 u
    }

    // --- 2. 核心逻辑 ---

    // 最终的总答案，从 1 开始 (因为我们要用乘法)
    long long total_ans = 1;

    // 遍历 1 到 n 的所有节点
    for (int i = 1; i <= n; ++i) {
        // 如果 i 节点还没被访问过，说明我们发现了一个“新大陆”
        // 这个“新大陆”就是一个独立的连通块
        if (!visited[i]) {
            // --- 2a. 分析这个新连通块 ---

            // 重置计数器
            total_edges_in_component_times_2 = 0;
            cycle_lengths.clear();  // 清空上一轮的环

            // 从 i 节点开始 DFS，(父节点设为0，深度从1开始)
            // 运行完后，total_edges... 和 cycle_lengths 会被填满
            dfs(i, 0, 1);

            // --- 2b. 计算这个连通块的答案 ---

            // 真实的边数 = 总度数 / 2
            int m_i = total_edges_in_component_times_2 / 2;

            // 计算所有“环边”的总数
            long long total_cycle_edges = 0;
            for (int k : cycle_lengths) {
                total_cycle_edges += k;
            }

            // “非环边”(桥)的数量 = 总边数 - 环边数
            long long bridge_count = m_i - total_cycle_edges;

            // 方案数 = (桥的方案) * (环1的方案) * (环2的方案) ...

            // 1. 先算所有桥的方案：每条桥都有 2 种选择 (删/不删)
            long long component_ans = power(2, bridge_count);

            // 2. 再依次乘上每个环的方案
            for (int k : cycle_lengths) {
                // 每个环的方案 = (2^k - 1)
                // (+ MOD 是为了防止 2^k - 1 变成负数)
                long long cycle_ways = (power(2, k) - 1 + MOD) % MOD;
                component_ans = (component_ans * cycle_ways) % MOD;
            }

            // --- 2c. 滚雪球 ---

            // 把这个连通块的答案，乘到最终的总答案上
            total_ans = (total_ans * component_ans) % MOD;
        }
    }

    // --- 3. 输出答案 ---
    cout << total_ans << '\n';
    return 0;
}
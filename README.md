# 2026 Fall Algorithm

> 2026 年秋季学期算法课程代码合集，使用 C++20 实现，涵盖数据结构、排序、图论、动态规划等核心算法。

## 项目结构

| 章节 | 主题 | 内容 |
|------|------|------|
| [01-preview](./01-preview/) | 预备知识 | 输入输出优化、基础练习 |
| [02-dataSructure](./02-dataSructure/) | 数据结构 | 顺序表、链表，及民航塔台、天际线等应用题 |
| [03-DivideandConquer](./03-DivideandConquer/) | 分治算法 | 归并排序、快速排序、二分搜索、TopK、中位数、最大连续和 |
| [04-heap](./04-heap/) | 堆 | 二叉堆、堆排序、最小堆，及天际线系列进阶题 |
| [05-Sort](./05-Sort/) | 排序算法 | 计数排序、十六进制排序、双队列排序等 |
| [06-QuickselectAndTree](./06-QuickselectAndTree/) | 快速选择与树 | 树的修剪、链式结构、二分二叉树、宇宙飞船 |
| [07-SearchTreesAndHashTables](./07-SearchTreesAndHashTables/) | 搜索树与哈希表 | 集合实现、相遇问题、线段维护 |
| [08-DisjointSet](./08-DisjointSet/) | 并查集 | 并查集基础及应用 |
| [09-Graph](./09-Graph/) | 图论基础 | 图的表示与遍历（DFS/BFS） |
| [10-GraphApplicationsAndSpanningTrees](./10-GraphApplicationsAndSpanningTrees/) | 图的应用与生成树 | Prim、Kruskal 最小生成树算法 |
| [11-ShortestPath](./11-ShortestPath/) | 最短路径 | Dijkstra、Bellman-Ford、Floyd-Warshall 等算法 |
| [12-GreedyAlgorithm](./12-GreedyAlgorithm/) | 贪心算法 | 贪心策略与典型问题 |
| [13-DynamicProgramming](./13-DynamicProgramming/) | 动态规划 | DP 基础与经典问题 |

## 构建方式

本项目使用 **CMake + C++20** 构建（推荐使用 CLion）。

```bash
# 创建构建目录
mkdir cmake-build-debug && cd cmake-build-debug

# 配置
cmake .. -DCMAKE_BUILD_TYPE=Debug

# 编译全部
cmake --build .

# 编译某个目标（例如归并排序）
cmake --build . --target 03mergesort
```

## 环境要求

- CMake ≥ 3.29
- C++20 兼容编译器（GCC 10+ / Clang 12+ / MSVC 2019+）

## License

MIT

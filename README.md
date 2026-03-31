# NJU ISE 数据结构与算法 2025

> 南京大学智能软件与工程学院 2025 秋季学期《数据结构与算法》课程习题解答，C++20 实现。

## 目录

### 01 预备知识
| 文件 | 题目 |
|------|------|
| [复读机.cpp](./01-preview/复读机.cpp) | 输入 n 个整数，依次输出每个数 |
| [更好的输入与输出练习.cpp](./01-preview/更好的输入与输出练习.cpp) | IO 优化练习，累加并输出前缀和 |

### 02 数据结构
| 文件 | 题目 |
|------|------|
| [顺序表.cpp](./02-dataSructure/顺序表.cpp) | 顺序表实现：初始化、尾插、插入、查找、删除、打印 |
| [链表.cpp](./02-dataSructure/链表.cpp) | 链表实现：头插、尾插、插入、查找、删除、反转 |
| [HW-民航塔台.cpp](./02-dataSructure/HW-民航塔台.cpp) | 模拟机场航班队列，支持入队和起飞操作 |
| [HW-奇怪的计算机.cpp](./02-dataSructure/HW-奇怪的计算机.cpp) | 模拟只支持 echo 和 cp 指令的计算机 |
| [HW-数列处理.cpp](./02-dataSructure/HW-数列处理.cpp) | 链表操作：奇数位置删除，偶数位置移到头部 |
| [HW-都市天际线1.cpp](./02-dataSructure/HW-都市天际线1.cpp) | 从每栋楼向右看，统计能看到多少栋楼 |

### 03 分治算法
| 文件 | 题目 |
|------|------|
| [mergesort.cpp](./03-DivideandConquer/mergesort.cpp) | 归并排序（Merge Sort） |
| [快速排序.cpp](./03-DivideandConquer/快速排序.cpp) | 快速排序（Quick Sort） |
| [二分搜索.cpp](./03-DivideandConquer/二分搜索.cpp) | 二分搜索（Binary Search） |
| [topK.cpp](./03-DivideandConquer/topK.cpp) | 快速选择求第 k 大元素 |
| [中位数.cpp](./03-DivideandConquer/中位数.cpp) | 两个有序数组的中位数（O(log min(m,n))） |
| [HW-交换排序.cpp](./03-DivideandConquer/HW-交换排序.cpp) | 通过归并排序统计逆序对数量 |
| [HW-最大连续和.cpp](./03-DivideandConquer/HW-最大连续和.cpp) | 分治法求最大连续子数组和 |
| [HW-Lshaped.cpp](./03-DivideandConquer/HW-Lshaped.cpp) | L 型骨牌覆盖 2^k × 2^k 棋盘 |
| [HW-TangentCircles.cpp](./03-DivideandConquer/HW-TangentCircles.cpp) | 二分法求覆盖所有点的最小圆半径 |

### 04 堆
| 文件 | 题目 |
|------|------|
| [二叉堆.cpp](./04-heap/二叉堆.cpp) | 最小堆实现：push、pop、top 等操作 |
| [堆排序.cpp](./04-heap/堆排序.cpp) | 堆排序（Heap Sort） |
| [HW-MinHeap.cpp](./04-heap/HW-MinHeap.cpp) | 最小堆操作，维护已删除元素记录 |
| [HW-原始数据库.cpp](./04-heap/HW-原始数据库.cpp) | 双堆维护动态中位数 |
| [HW-都市天际线2.cpp](./04-heap/HW-都市天际线2.cpp) | 最小堆+双向链表优化建筑拆除模拟 |
| [HW-都市天际线3.cpp](./04-heap/HW-都市天际线3.cpp) | 最小堆维护建筑物收益和消耗 |

### 05 排序算法
| 文件 | 题目 |
|------|------|
| [计数排序.cpp](./05-Sort/计数排序.cpp) | 计数排序（Counting Sort） |
| [HW-1e7排序.cpp](./05-Sort/HW-1e7排序.cpp) | 千万级数据计数排序+特征值计算 |
| [HW-奇怪的排序.cpp](./05-Sort/HW-奇怪的排序.cpp) | 交互式归并排序（通过比较请求排序） |
| [HW-双队列排序.cpp](./05-Sort/HW-双队列排序.cpp) | 仅用两个队列模拟基数排序 |
| [HW-十六进制排序与数组之F.c](./05-Sort/HW-十六进制排序与数组之F.c) | 基数排序（LSD）排序十六进制字符串 |

### 06 快速选择与树
| 文件 | 题目 |
|------|------|
| [HW-修剪树木.cpp](./06-QuickselectAndTree/HW-修剪树木.cpp) | 剪除权值之和等于 k 的子树 |
| [HW-宇宙飞船.cpp](./06-QuickselectAndTree/HW-宇宙飞船.cpp) | 找到编号最小的平衡分割飞船 |
| [HW-链or菊花.cpp](./06-QuickselectAndTree/HW-链or菊花.cpp) | 交互式判断图是链还是菊花图 |
| [HW-二分二叉树.cpp](./06-QuickselectAndTree/HW-二分二叉树.cpp) | 交互式在二叉搜索树中找最大值 |

### 07 搜索树与哈希表
| 文件 | 题目 |
|------|------|
| [HW-集合.cpp](./07-SearchTreesAndHashTables/HW-集合.cpp) | 手写开放寻址法哈希表 |
| [HW-相遇问题.cpp](./07-SearchTreesAndHashTables/HW-相遇问题.cpp) | 哈希表统计坐标乘积相同的点对数 |
| [HW-线段维护.cpp](./07-SearchTreesAndHashTables/HW-线段维护.cpp) | set 维护互不相交线段集合 |

### 08 并查集
| 文件 | 题目 |
|------|------|
| [联通分量.cpp](./08-DisjointSet/联通分量.cpp) | 并查集统计无向图连通分量数 |
| [HW-assert分析.cpp](./08-DisjointSet/HW-assert分析.cpp) | 并查集判断相等/不等约束是否存在矛盾 |
| [HW-字符串映射.cpp](./08-DisjointSet/HW-字符串映射.cpp) | 并查集判断字符串映射关系 |
| [HW-都市天际线4.cpp](./08-DisjointSet/HW-都市天际线4.cpp) | 并查集+二分答案选择信号基站 |

### 09 图论基础
| 文件 | 题目 |
|------|------|
| [DFS和BFS.cpp](./09-Graph/DFS和BFS.cpp) | 递归 DFS、迭代栈 DFS 和队列 BFS |
| [HW-构造无向图.cpp](./09-Graph/HW-构造无向图.cpp) | 由度数序列构造无向图 |
| [HW-图上DFS.cpp](./09-Graph/HW-图上DFS.cpp) | 并查集+DFS 判断桥边 |
| [HW-图上的环.cpp](./09-Graph/HW-图上的环.cpp) | 并查集检测无向图中的环 |
| [HW-沙漠绿化.cpp](./09-Graph/HW-沙漠绿化.cpp) | 计算合法绿化方案的费用之积 |
| [岛屿数量.cpp](./09-Graph/岛屿数量.cpp) | DFS 洪水填充统计岛屿数量和最大面积 |

### 10 图的应用与生成树
| 文件 | 题目 |
|------|------|
| [HW-奇怪的排序2.cpp](./10-GraphApplicationsAndSpanningTrees/HW-奇怪的排序2.cpp) | 优先队列优化的字典序最小拓扑排序 |
| [HW-小游戏.cpp](./10-GraphApplicationsAndSpanningTrees/HW-小游戏.cpp) | 拓扑排序判断颜色矩阵能否清空 |
| [HW-平面最小生成树.cpp](./10-GraphApplicationsAndSpanningTrees/HW-平面最小生成树.cpp) | Kruskal 求平面最小生成树 |
| [HW-最小公倍数与最小生成树.cpp](./10-GraphApplicationsAndSpanningTrees/HW-最小公倍数与最小生成树.cpp) | Kruskal 求边权为 lcm 的最小生成树 |

### 11 最短路径
| 文件 | 题目 |
|------|------|
| [dijkstra算法.cpp](./11-ShortestPath/dijkstra算法.cpp) | Dijkstra 单源最短路（优先队列优化） |
| [阈值距离内邻居最少的城市.cpp](./11-ShortestPath/阈值距离内邻居最少的城市.cpp) | Floyd-Warshall + 阈值邻居统计 |
| [HW-传递闭包.cpp](./11-ShortestPath/HW-传递闭包.cpp) | bitset 优化的 Floyd 传递闭包 |
| [HW-冲刺.cpp](./11-ShortestPath/HW-冲刺.cpp) | Dijkstra 求双速度最短时间 |
| [HW-卡牌游戏.cpp](./11-ShortestPath/HW-卡牌游戏.cpp) | Floyd-Warshall 统计固定距离节点对 |
| [HW-开关.cpp](./11-ShortestPath/HW-开关.cpp) | Dijkstra + 状态压缩 DP 求最小开关花费 |

### 12 贪心算法
| 文件 | 题目 |
|------|------|
| [HW-度假村.cpp](./12-GreedyAlgorithm/HW-度假村.cpp) | 贪心枚举独居人数最大化收益 |
| [HW-最小的或.cpp](./12-GreedyAlgorithm/HW-最小的或.cpp) | 逐位贪心计算不可表示的整数之和 |
| [HW-灯带.cpp](./12-GreedyAlgorithm/HW-灯带.cpp) | 贪心扫描统计最少灯带段数 |
| [HW-选课.cpp](./12-GreedyAlgorithm/HW-选课.cpp) | 贪心放置+倒序修正安排课程 |

### 13 动态规划
| 文件 | 题目 |
|------|------|
| [HW-数组分割.cpp](./13-DynamicProgramming/HW-数组分割.cpp) | 0-1 背包判断等和分割 |
| [HW-硬币组合.cpp](./13-DynamicProgramming/HW-硬币组合.cpp) | 完全背包求凑出目标金额的组合数 |
| [HW-编辑距离.cpp](./13-DynamicProgramming/HW-编辑距离.cpp) | 二维 DP 求最小编辑距离 |
| [HW-距离之和.cpp](./13-DynamicProgramming/HW-距离之和.cpp) | 换根 DP 求树中每个节点到所有节点的距离之和 |

## 环境要求

- C++20 兼容编译器（GCC 10+ / MSVC 2019+）
- 使用 `clang-format` 统一代码风格（配置文件 `.clang-format` 已包含在仓库中）

## 许可证

MIT

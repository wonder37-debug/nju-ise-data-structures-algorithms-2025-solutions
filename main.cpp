#include <iostream>
#include <vector>
#include <queue>      // 仅用于 BFS
#include <algorithm>  // 用于 reverse 路径

using namespace std;

struct point {
    int x,y,z;
    bool operator<(const point&other)const{
        return z<other.z;
    }
};

// 迷宫的单元格坐标
struct Point {
    int r, c; // 行 (row), 列 (column)
};

// 辅助函数：打印路径
void printPath(const vector<Point>& path) {
    if (path.empty()) {
        cout << "未找到路径。" << endl;
        return;
    }
    cout << "找到路径：" << endl;
    for (size_t i = 0; i < path.size(); ++i) {
        cout << "(" << path[i].r << ", " << path[i].c << ")";
        if (i < path.size() - 1) {
            cout << " -> ";
        }
    }
    cout << endl;
}

class SimpleSolverDFS {
private:
    vector<Point> path; // 存储当前路径
    int rows, cols;

    // 检查 (r, c) 是否有效且可访问
    bool isValid(const vector<vector<int>>& maze, int r, int c) {
        return r < rows && c < cols && maze[r][c] == 0;
    }

    // DFS 递归函数
    bool solve(const vector<vector<int>>& maze, int r, int c) {
        // 1. 检查当前点是否无效（越界或撞墙）
        if (!isValid(maze, r, c)) {
            return false;
        }

        // 2. 将当前点加入路径
        path.push_back({r, c});

        // 3. (递归基) 检查是否到达终点
        if (r == rows - 1 && c == cols - 1) {
            return true; // 找到了！
        }

        // 4. 递归探索：先尝试向下，再尝试向右
        if (solve(maze, r + 1, c)) { // 尝试向下
            return true;
        }
        if (solve(maze, r, c + 1)) { // 尝试向右
            return true;
        }

        // 5. 回溯 (Backtrack)
        // 如果向下和向右都走不通，说明当前点是死路，移出路径
        path.pop_back();
        return false;
    }

public:
    vector<Point> findPath(const vector<vector<int>>& maze) {
        rows = maze.size();
        if (rows == 0) return {};
        cols = maze[0].size();

        path.clear();

        if (solve(maze, 0, 0)) {
            return path;
        } else {
            return {}; // 未找到路径
        }
    }
};


class SimpleSolverBFS {
private:
    int rows, cols;
    // 检查 (r, c) 是否有效
    bool isValid(const vector<vector<int>>& maze, int r, int c) {
        // 只需要检查边界和是否为墙
        return r < rows && c < cols && maze[r][c] == 0;
    }

public:
    vector<Point> findPath(const vector<vector<int>>& maze) {
        rows = maze.size();
        if (rows == 0) return {};
        cols = maze[0].size();

        // 检查起点和终点
        if (maze[0][0] == 1 || maze[rows-1][cols-1] == 1) {
            return {};
        }

        // parent 数组用于回溯路径
        // parent[r][c] = p 表示 (r, c) 是从 p 走过来的
        vector<vector<Point>> parent(rows, vector<Point>(cols, {-1, -1}));

        queue<Point> q; // BFS 使用的队列
        q.push({0, 0});

        bool found = false;

        while (!q.empty()) {
            Point curr = q.front();
            q.pop();

            // 检查是否到达终点
            if (curr.r == rows - 1 && curr.c == cols - 1) {
                found = true;
                break;
            }

            // 1. 尝试向下
            int nr = curr.r + 1;
            int nc = curr.c;
            if (isValid(maze, nr, nc) && parent[nr][nc].r == -1) { // -1 表示未访问
                parent[nr][nc] = curr; // 记录父节点
                q.push({nr, nc});
            }

            // 2. 尝试向右
            nr = curr.r;
            nc = curr.c + 1;
            if (isValid(maze, nr, nc) && parent[nr][nc].r == -1) { // -1 表示未访问
                parent[nr][nc] = curr; // 记录父节点
                q.push({nr, nc});
            }
        }

        // 回溯路径
        vector<Point> path;
        if (found) {
            Point curr = {rows - 1, cols - 1}; // 从终点开始
            while (curr.r != -1) {
                path.push_back(curr);
                curr = parent[curr.r][curr.c];
            }
            reverse(path.begin(), path.end()); // 路径是反的，需要反转
        }

        return path;
    }
};

int main() {
    // 0 = 通路, 1 = 墙
    vector<vector<int>> maze = {
        {0, 0, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0},
        {1, 0, 1, 0}
    };

    cout << "--- 简化版 DFS ---" << endl;
    SimpleSolverDFS dfsSolver;
    vector<Point> dfsPath = dfsSolver.findPath(maze);
    printPath(dfsPath);

    cout << "\n--- 简化版 BFS ---" << endl;
    SimpleSolverBFS bfsSolver;
    vector<Point> bfsPath = bfsSolver.findPath(maze);
    printPath(bfsPath);

    return 0;
}
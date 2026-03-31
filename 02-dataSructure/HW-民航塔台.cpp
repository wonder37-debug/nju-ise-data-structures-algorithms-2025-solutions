/*
 * 民航塔台：模拟机场航班队列，支持入队（Addplanes）和起飞（fly）操作，队列满输出 full，空输出 empty
 */
#include <iostream>
#include <string>
#include <queue>   // 1. 包含 queue 头文件
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int m, n;
    cin >> n >> m;
    int op = 0;

    // 2. 声明一个 std::queue
    queue<string> planeQueue;

    while (n--) {
        cin >> op;
        string airline;
        switch (op) {
            case 1: { // 对应 Addplanes
                cin >> airline;

                if (planeQueue.size() >= m) {
                    cout << "full\n";
                } else {
                    // 3. 使用 .push() (在队尾添加)
                    planeQueue.push(airline);
                }
                break;
            }
            case 2: { // 对应 fly

                if (planeQueue.empty()) {
                    cout << "empty\n";
                } else {
                    // 4. .front() (访问队首)
                    cout << planeQueue.front() << "\n";

                    // 5. .pop() (移除队首)
                    planeQueue.pop();
                }
                break;
            }
            case 3: { // 对应 planesLength

                cout << planeQueue.size() << "\n";
                break;
            }
            default:
                return 0;
        }
    }

    return 0;
}
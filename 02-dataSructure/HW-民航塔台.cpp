/*
 * 民航塔台：模拟机场航班队列，支持入队（Addplanes）和起飞（fly）操作，队列满输出 full，空输出 empty
 */
#include <iostream>
#include <string>
#include <queue>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int m, n;
    cin >> n >> m;
    int op = 0;
    queue<string> planeQueue;

    while (n--) {
        cin >> op;
        string airline;
        switch (op) {
        case 1: {  // 对应 Addplanes
            cin >> airline;

            if (planeQueue.size() >= m) {
                cout << "full\n";
            } else {
                planeQueue.push(airline);
            }
            break;
        }
        case 2: {  // 对应 fly

            if (planeQueue.empty()) {
                cout << "empty\n";
            } else {
                cout << planeQueue.front() << "\n";
                planeQueue.pop();
            }
            break;
        }
        case 3: {  // 对应 planesLength

            cout << planeQueue.size() << "\n";
            break;
        }
        default:
            return 0;
        }
    }

    return 0;
}
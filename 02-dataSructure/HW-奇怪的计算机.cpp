/*
 * 奇怪的计算机：模拟一台只支持 echo（输出字符）和 cp（复制粘贴历史指令）两种操作的计算机，执行 k
 * 条指令后输出结果
 */
#include <iostream>
#include <string>
#include <cmath>
using namespace std;
#define MAX 200000

struct opcode {
    string op;
    char c;
    int m;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    opcode opcodes[MAX];
    int n, k;
    cin >> n >> k;
    int tail = 0;
    while (n--) {
        string op;
        cin >> op;
        opcodes[tail].op = op;
        if (op == "echo") {
            char c;
            cin >> c;
            opcodes[tail].c = c;
            tail++;
        } else if (op == "cp") {
            int m;
            cin >> m;
            opcodes[tail].m = m;
            tail++;
        }
    }
    for (int i = 0; i < min(k, tail); ++i) {
        if (opcodes[i].op == "echo") {
            cout << opcodes[i].c;
        } else {
            for (int j = 0; j < opcodes[i].m && tail < MAX; ++j) {
                opcodes[tail++] = opcodes[j];
            }
        }
    }
    return 0;
}
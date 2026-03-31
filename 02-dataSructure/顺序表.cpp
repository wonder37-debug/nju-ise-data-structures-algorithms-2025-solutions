/*
 * 顺序表的实现：包含初始化、尾插、按位插入、按值查找、按位删除、打印等基本操作
 */
#include <iostream>

using namespace std;

#define MAXSIZE 100

typedef int ElemType;

struct SqList {
    ElemType data[MAXSIZE];
    int length;
};

void InitList(SqList& L) {  // 初始化
    L.length = 0;
    cout << "初始化成功" << endl;
}

void appendElem(SqList& L, ElemType e) {  // 尾插
    if (L.length >= MAXSIZE) {
        cout << "顺序表已满" << endl;
        return;
    }
    L.data[L.length] = e;
    L.length++;
}

void listElem(SqList& L) {
    cout << "顺序表元素为：";
    for (int i = 0; i < L.length; i++) {
        cout << L.data[i] << " ";
    }
    cout << endl;
}

void insertElem(SqList& L, int pos, ElemType e) {  // 插入
    if (pos < 1 || pos > L.length) {
        cout << "插入位置不合法" << endl;
        return;
    }
    if (L.length >= MAXSIZE) {
        cout << "顺序表已满" << endl;
        return;
    }
    for (int i = L.length - 1; i >= pos - 1; i--) {
        L.data[i + 1] = L.data[i];
    }
    L.data[pos - 1] = e;
    L.length++;
}

void deleteElem(SqList& L, int pos, ElemType& e) {  // 删除
    if (pos < 1 || pos > L.length) {
        cout << "删除位置不合法" << endl;
        return;
    }
    e = L.data[pos - 1];
    for (int i = pos - 1; i < L.length - 1; i++) {
        L.data[i] = L.data[i + 1];
    }
    L.length--;
}

int findElem(SqList& L, ElemType e) {
    for (int i = 0; i < L.length; i++) {
        if (L.data[i] == e) {
            return i + 1;
        }
    }
    cout << "未找到元素" << endl;
    return 0;
}

int main() {
    SqList L{};
    InitList(L);
    appendElem(L, 1);
    appendElem(L, 25);
    appendElem(L, 37);
    appendElem(L, 49);
    insertElem(L, 2, 13);
    listElem(L);

    ElemType e;
    deleteElem(L, 3, e);
    cout << "删除的元素为：" << e << endl;
    listElem(L);

    ElemType f = 37;
    cout << "查找的元素" << f << "位置为：" << findElem(L, f) << endl;
}
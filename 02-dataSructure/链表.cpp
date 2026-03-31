/*
 * 链表的实现：包含头插法、尾插法、按位插入、按值查找、删除节点、反转链表等操作
 */
#include <iostream>
using namespace std;
typedef int ElemType;

struct Node {
    ElemType data;
    Node* next;
};

Node* InitList() {  // 初始化链表
    Node* head = new Node;
    head->data = 0;
    head->next = nullptr;
    return head;
}

void insertHead(Node* head, ElemType e) {  // 头插法
    Node* p = new Node;
    p->data = e;
    p->next = head->next;  // 先让新节点指向头结点下一个结点
    head->next = p;        // 再让头结点指向新节点
}

void listNode(Node* L) {  // 遍历链表
    Node* p = L->next;    // 创建一个指针p，指向第一个结点
    while (p != nullptr) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

Node* get_tail(Node* L) {
    Node* p = L;
    while (p->next != nullptr) {
        p = p->next;
    }
    return p;
}

void insertTail(Node* L, ElemType e) {  // 尾插法
    Node* p = new Node;
    p->data = e;
    p->next = nullptr;
    get_tail(L)->next = p;
}

void insertNode(Node* L, int pos, ElemType e) {  // 插入结点
    // 找到插入位置的前一个结点
    Node* p = L;
    for (int i = 0; i < pos - 1; i++) {
        p = p->next;
        if (p == nullptr) {
            cout << "插入位置不合法" << endl;
            return;
        }
    }
    // 创建新结点
    Node* q = new Node;
    q->data = e;
    q->next = p->next;  // 先让新结点指向插入位置后驱结点
    p->next = q;        // 再让插入位置前驱结点指向新结点
}

int main() {
    Node* list = InitList();
    insertHead(list, 1);
    insertHead(list, 12);
    insertHead(list, 24);
    // 头插法和排列的顺序是相反的
    listNode(list);

    insertTail(list, 37);
    insertTail(list, 42);
    listNode(list);

    insertNode(list, 2, 99);
    listNode(list);
}
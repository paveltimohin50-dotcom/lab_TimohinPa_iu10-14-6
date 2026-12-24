#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void pushFront(Node*& head, int x)
{
    head = new Node{x, head};
}

void pushBack(Node*& head, int x)
{
    Node* p = new Node{x, nullptr};
    if (!head) {
        head = p;
        return;
    }
    Node* last = head;
    while (last->next) last = last->next;
    last->next = p;
}

bool insertAt(Node*& head, int pos, int x)
{
    if (pos < 0) return false;
    if (pos == 0) {
        pushFront(head, x);
        return true;
    }
    Node* p = head;
    for (int i = 1; i < pos && p; i++) p = p->next;
    if (!p) return false;
    p->next = new Node{x, p->next};
    return true;
}

Node* findByValue(Node* head, int x)
{
    while (head && head->data != x) head = head->next;
    return head;
}

bool removeFirst(Node*& head, int x)
{
    Node* p = head;
    Node* prev = nullptr;
    while (p && p->data != x) {
        prev = p;
        p = p->next;
    }
    if (!p) return false;
    if (prev) prev->next = p->next;
    else head = p->next;
    delete p;
    return true;
}

int length(Node* head)
{
    int n = 0;
    for (Node* p = head; p; p = p->next) n++;
    return n;
}

void printList(Node* head)
{
    if (!head) cout << "(пусто)";
    for (Node* p = head; p; p = p->next) {
        cout << p->data;
        if (p->next) cout << " -> ";
    }
    cout << '\n';
}

void clearList(Node*& head)
{
    while (head) {
        Node* p = head;
        head = head->next;
        delete p;
    }
}

int main()
{
    Node* head = nullptr;
    int cmd, x, pos;
    cout << "1 x — в начало, 2 x — в конец\n"
         << "3 pos x — вставить на позицию pos (от 0)\n"
         << "4 x — найти, 5 x — удалить первое вхождение\n"
         << "6 — вывод, 7 — длина, 8 — очистить, 0 — выход\n";
    while (cin >> cmd && cmd != 0) {
        if (cmd == 3 && !(cin >> pos)) break;
        if (cmd >= 1 && cmd <= 5 && !(cin >> x)) break;
        switch (cmd) {
        case 1: pushFront(head, x); break;
        case 2: pushBack(head, x); break;
        case 3:
            if (!insertAt(head, pos, x)) cout << "Ошибка позиции\n";
            break;
        case 4:
            if (findByValue(head, x)) cout << "Найдено\n";
            else cout << "Не найдено\n";
            break;
        case 5:
            if (!removeFirst(head, x)) cout << "Не найдено\n";
            break;
        case 6: printList(head); break;
        case 7: cout << "Длина: " << length(head) << '\n'; break;
        case 8: clearList(head); break;
        }
    }
    clearList(head);
    return 0;
}

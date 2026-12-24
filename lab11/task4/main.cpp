#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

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

void clearList(Node*& head)
{
    while (head) {
        Node* p = head;
        head = head->next;
        delete p;
    }
}

bool hasCycle(Node* head)
{
    Node* slow = head;
    Node* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) return true;
    }
    return false;
}

int main()
{
    Node* head = nullptr;
    int x;
    cout << "Введите числа до 0:\n";
    while (cin >> x && x != 0) pushBack(head, x);
    cout << "Индекс начала цикла от 0, без цикла -1: ";
    int pos = -1;
    cin >> pos;
    Node* last = nullptr;
    Node* start = nullptr;
    int i = 0;
    for (Node* p = head; p; p = p->next) {
        if (i == pos) start = p;
        last = p;
        i++;
    }
    if (pos < -1 || pos >= i) {
        cout << "Ошибка позиции\n";
        clearList(head);
        return 1;
    }
    if (last) last->next = start;
    if (hasCycle(head)) cout << "Есть цикл\n";
    else cout << "Цикла нет\n";
    if (last) last->next = nullptr;
    clearList(head);
    return 0;
}

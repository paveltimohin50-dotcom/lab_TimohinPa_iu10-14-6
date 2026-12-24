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

void removeDuplicates(Node* head)
{
    for (Node* p = head; p; p = p->next) {
        Node* q = p;
        while (q->next) {
            if (q->next->data == p->data) {
                Node* extra = q->next;
                q->next = extra->next;
                delete extra;
            } else {
                q = q->next;
            }
        }
    }
}

int main()
{
    Node* head = nullptr;
    int x;
    cout << "Введите числа до 0:\n";
    while (cin >> x && x != 0) pushBack(head, x);
    cout << "Исходный список: ";
    printList(head);
    removeDuplicates(head);
    cout << "Без повторов: ";
    printList(head);
    clearList(head);
    return 0;
}

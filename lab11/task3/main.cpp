#include <iostream>
#include <chrono>
#include <random>
#include <iomanip>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void pushFront(Node*& head, int x)
{
    head = new Node{x, head};
}

void clearList(Node*& head)
{
    while (head) {
        Node* p = head;
        head = head->next;
        delete p;
    }
}

void insertFront(int a[], int n, int x)
{
    for (int i = n; i > 0; i--) a[i] = a[i - 1];
    a[0] = x;
}

bool equalData(const int a[], int n, Node* p)
{
    for (int i = 0; i < n; i++) {
        if (!p || p->data != a[i]) return false;
        p = p->next;
    }
    return p == nullptr;
}

int main()
{
    const int n = 10000;
    int values[n], a[n];
    Node* head = nullptr;
    mt19937 gen(42);
    uniform_int_distribution<int> dist(0, 1000000);
    for (int i = 0; i < n; i++) values[i] = dist(gen);

    auto start = chrono::steady_clock::now();
    for (int i = 0; i < n; i++) insertFront(a, i, values[i]);
    auto middle = chrono::steady_clock::now();
    for (int i = 0; i < n; i++) pushFront(head, values[i]);
    auto end = chrono::steady_clock::now();

    double t1 = chrono::duration<double, milli>(middle - start).count();
    double t2 = chrono::duration<double, milli>(end - middle).count();
    cout << fixed << setprecision(4);
    cout << "Число вставок: " << n << '\n';
    cout << "Массив: " << t1 << " мс\n";
    cout << "Список: " << t2 << " мс\n";
    cout << "В среднем за вставку, нс: "
         << t1 * 1000000 / n << " и " << t2 * 1000000 / n << '\n';
    bool same = equalData(a, n, head);
    cout << "Порядок совпадает: " << boolalpha << same << '\n';
    clearList(head);
    return same ? 0 : 1;
}

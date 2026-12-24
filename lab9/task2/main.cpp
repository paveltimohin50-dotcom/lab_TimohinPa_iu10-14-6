#include <iostream>
#include <cstddef>
#include <iomanip>
using namespace std;

struct A { char c; double d; short s; int i; };
struct B { int i; double d; char c; short s; };
struct C { double d; int i; short s; char c; };

#pragma pack(push, 1)
struct Packed { char c; double d; short s; int i; };
#pragma pack(pop)

struct Empty {};
struct Letter { char c; };
struct Pair { int x; int y = 0; };

template <class T>
void printLayout(const char name[])
{
    cout << setw(8) << name << setw(7) << sizeof(T)
         << setw(7) << alignof(T)
         << setw(5) << offsetof(T, c)
         << setw(5) << offsetof(T, i)
         << setw(5) << offsetof(T, d)
         << setw(5) << offsetof(T, s) << '\n';
}

int main()
{
    cout << "Выравнивание типов в байтах:\n";
    cout << "char " << alignof(char) << ", int " << alignof(int)
         << ", double " << alignof(double)
         << ", short " << alignof(short) << '\n';
    cout << "    Тип   size  align    c    i    d    s\n";
    printLayout<A>("A");
    printLayout<B>("B");
    printLayout<C>("C");
    printLayout<Packed>("Packed");
    cout << "Экономия C по сравнению с A: "
         << sizeof(A) - sizeof(C) << " байт\n";
    cout << "Пустая структура: " << sizeof(Empty) << '\n';
    cout << "Один char: " << sizeof(Letter)
         << ", выравнивание: " << alignof(Letter) << '\n';
    Pair p = {7};
    cout << "Поля Pair: " << p.x << ' ' << p.y << '\n';
    C a[2] = {};
    cout << "Адреса соседних элементов: "
         << &a[0] << " и " << &a[1] << '\n';
    cout << "Шаг в байтах: " << sizeof(a[0]) << '\n';
    return 0;
}

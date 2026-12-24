#include <iostream>
#include <iomanip>
#include <chrono>
#include <fstream>
using namespace std;

void change(int& a, int& b)
{
    int t = a;
    a = b;
    b = t;
}

void quickSort(int mas[], int left, int right)
{
    while (left < right) {
        int pivot = mas[right];
        int k = left;
        for (int i = left; i < right; i++) {
            if (mas[i] <= pivot) {
                change(mas[i], mas[k]);
                k++;
            }
        }
        change(mas[k], mas[right]);
        // Рекурсивный вызов только для меньшей части.
        if (k - left < right - k) {
            quickSort(mas, left, k - 1);
            left = k + 1;
        } else {
            quickSort(mas, k + 1, right);
            right = k - 1;
        }
    }
}

void selectionSort(int mas[], int n)
{
    for (int i = 0; i < n - 1; i++) {
        int imin = i;
        for (int j = i + 1; j < n; j++) {
            if (mas[j] < mas[imin]) imin = j;
        }
        change(mas[i], mas[imin]);
    }
}

bool checkOrder(const int mas[], int n)
{
    for (int i = 1; i < n; i++) {
        if (mas[i - 1] > mas[i]) return false;
    }
    return true;
}

int main()
{
    const int limit = 20000;
    const int sizes[] = {1000, 5000, limit};
    int mas[limit] = {}, a[limit], b[limit];
    ifstream in("lab7f_in.txt");
    if (!in) return 1;
    int count = 0;
    in >> count;
    if (count != limit) return 1;
    for (int i = 0; i < limit; i++) in >> mas[i];

    cout << fixed << setprecision(3) << boolalpha;
    for (int n : sizes) {
        for (int i = 0; i < n; i++) {
            a[i] = mas[i];
            b[i] = mas[i];
        }

        auto start = chrono::steady_clock::now();
        quickSort(a, 0, n - 1);
        auto middle = chrono::steady_clock::now();
        selectionSort(b, n);
        auto end = chrono::steady_clock::now();
        double quickTime = chrono::duration<double, milli>(middle - start).count();
        double selectTime = chrono::duration<double, milli>(end - middle).count();

        cout << "N=" << n << " быстрая: " << quickTime
             << " мс; sorted=" << checkOrder(a, n) << '\n';
        cout << "N=" << n << " выбором: " << selectTime
             << " мс; sorted=" << checkOrder(b, n) << '\n';
    }
    return 0;
}

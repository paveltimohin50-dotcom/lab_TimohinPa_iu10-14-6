#include <iostream>
#include <limits>
using namespace std;

void mergeSorted(const int a[], int n, const int b[], int m,
                 int c[])
{
    int i = 0, j = 0, k = 0;
    while (i < n && j < m) {
        if (a[i] <= b[j]) c[k++] = a[i++];
        else c[k++] = b[j++];
    }
    while (i < n) c[k++] = a[i++];
    while (j < m) c[k++] = b[j++];
}

bool myConcat(char dest[], int size, const char src[])
{
    int n = 0, m = 0;
    while (n < size && dest[n] != '\0') n++;
    while (src[m] != '\0') m++;
    if (n + m >= size) return false;
    for (int i = 0; i <= m; i++) dest[n + i] = src[i];
    return true;
}

int main()
{
    int n, m, a[100], b[100], c[200];
    cout << "Введите размеры массивов: ";
    if (!(cin >> n >> m) || n < 0 || m < 0
        || n > 100 || m > 100) return 1;
    cout << "Введите элементы по неубыванию:\n";
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int j = 0; j < m; j++) cin >> b[j];
    if (!cin) return 1;
    mergeSorted(a, n, b, m, c);
    cout << "Массив: ";
    for (int i = 0; i < n + m; i++) cout << c[i] << ' ';
    cout << '\n';

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    char s[32], t[32];
    cout << "Введите две строки по отдельности:\n";
    if (!cin.getline(s, 32) || !cin.getline(t, 32)) return 1;
    if (!myConcat(s, 32, t)) cout << "Не хватает места\n";
    cout << "Строка: " << s << '\n';
    return 0;
}

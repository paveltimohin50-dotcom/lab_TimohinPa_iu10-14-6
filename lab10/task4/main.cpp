#include <iostream>
using namespace std;

bool firstNotGreater(const char a[], const char b[])
{
    int i = 0;
    while (a[i] == b[i]) {
        i++;
        if ((a[i] & 192) != 128) return true;
    }
    return (unsigned char)a[i] < (unsigned char)b[i];
}

void copyChar(const char s[], int& i, char result[], int& k)
{
    do {
        result[k++] = s[i++];
    } while ((s[i] & 192) == 128);
}

void mergeStrings(const char a[], const char b[], char result[])
{
    int i = 0, j = 0, k = 0;
    while (a[i] != '\0' && b[j] != '\0') {
        if (firstNotGreater(a + i, b + j))
            copyChar(a, i, result, k);
        else
            copyChar(b, j, result, k);
    }
    while (a[i] != '\0') copyChar(a, i, result, k);
    while (b[j] != '\0') copyChar(b, j, result, k);
    result[k] = '\0';
}

int main()
{
    char a[256], b[256], result[511];
    cout << "Введите две строки по возрастанию кодов:\n";
    if (!cin.getline(a, 256) || !cin.getline(b, 256)) return 1;
    mergeStrings(a, b, result);
    cout << "Результат: " << result << '\n';
    return 0;
}

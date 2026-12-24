#include <iostream>
using namespace std;

int myStrLen(const char s[])
{
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

int countWords(const char s[])
{
    int words = 0, i = 0;
    while (s[i] != '\0') {
        while (s[i] == ' ') i++;
        if (s[i] != '\0') words++;
        while (s[i] != '\0' && s[i] != ' ') i++;
    }
    return words;
}

void reversePart(char s[], int left, int right)
{
    while (left < right) {
        char t = s[left];
        s[left] = s[right];
        s[right] = t;
        left++;
        right--;
    }
}

void myReverse(char s[])
{
    int n = myStrLen(s);
    int i = 0;
    while (i < n) {
        int j = i + 1;
        while (j < n && (s[j] & 192) == 128) j++;
        reversePart(s, i, j - 1);
        i = j;
    }
    reversePart(s, 0, n - 1);
}

int main()
{
    char s[256];
    cout << "Введите строку: ";
    if (!cin.getline(s, 256)) return 1;
    cout << "Длина в байтах: " << myStrLen(s) << '\n';
    cout << "Слов: " << countWords(s) << '\n';
    myReverse(s);
    cout << "Перевёрнутая строка: " << s << '\n';
    return 0;
}

#include <iostream>
using namespace std;

const int sizeMax = 256;

int myStrLen(const char s[])
{
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

int myStrStr(const char s[], const char t[])
{
    if (t[0] == '\0') return 0;
    for (int i = 0; s[i] != '\0'; i++) {
        int j = 0;
        while (t[j] != '\0' && s[i + j] == t[j]) j++;
        if (t[j] == '\0') return i;
    }
    return -1;
}

bool replaceAll(char s[], const char t[], const char r[])
{
    char result[sizeMax];
    int i = 0, k = 0;
    int len = myStrLen(t);
    if (len == 0) return false;
    while (s[i] != '\0') {
        int pos = myStrStr(s + i, t);
        int count = pos;
        if (pos == -1) count = myStrLen(s + i);
        for (int j = 0; j < count; j++) {
            if (k == sizeMax - 1) return false;
            result[k++] = s[i++];
        }
        if (pos == -1) break;
        for (int j = 0; r[j] != '\0'; j++) {
            if (k == sizeMax - 1) return false;
            result[k++] = r[j];
        }
        i += len;
    }
    result[k] = '\0';
    for (int j = 0; j <= k; j++) s[j] = result[j];
    return true;
}

int main()
{
    char s[sizeMax], t[sizeMax], r[sizeMax];
    cout << "Строка, шаблон и замена на отдельных строках:\n";
    if (!cin.getline(s, sizeMax) || !cin.getline(t, sizeMax)
        || !cin.getline(r, sizeMax)) return 1;

    cout << "Первое вхождение: " << myStrStr(s, t) << '\n';
    if (t[0] == '\0') cout << "Пустой шаблон\n";
    else if (!replaceAll(s, t, r)) cout << "Не хватает места\n";
    cout << "Строка: " << s << '\n';
    return 0;
}

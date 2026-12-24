#include <iostream>
using namespace std;

enum Tag { NONE, INT, FLOAT, TEXT };

union Value {
    long long i;
    double f;
    char text[32];
};

struct SensorValue {
    Tag tag = NONE;
    Value data;
};

void setInt(SensorValue& s, long long x)
{
    s.data.i = x;
    s.tag = INT;
}

void setFloat(SensorValue& s, double x)
{
    s.data.f = x;
    s.tag = FLOAT;
}

void setText(SensorValue& s, const char str[])
{
    int n = 0;
    while (n < 31 && str[n] != '\0') n++;
    while (n > 0 && (str[n] & 192) == 128) n--;
    for (int i = 0; i < n; i++) s.data.text[i] = str[i];
    s.data.text[n] = '\0';
    s.tag = TEXT;
}

bool getInt(const SensorValue& s, long long& x)
{
    if (s.tag != INT) return false;
    x = s.data.i;
    return true;
}

bool getFloat(const SensorValue& s, double& x)
{
    if (s.tag != FLOAT) return false;
    x = s.data.f;
    return true;
}

bool getText(const SensorValue& s, const char*& str)
{
    if (s.tag != TEXT) return false;
    str = s.data.text;
    return true;
}

void printValue(const SensorValue& s)
{
    long long i;
    double f;
    const char* text;
    if (getInt(s, i)) cout << "INT: " << i;
    else if (getFloat(s, f)) cout << "FLOAT: " << f;
    else if (getText(s, text)) cout << "TEXT: " << text;
    else cout << "NONE";
    cout << '\n';
}

int main()
{
    SensorValue s;
    long long x;
    cout << "Размер union: " << sizeof(Value) << '\n';
    cout << "Размер структуры: " << sizeof(s) << '\n';
    printValue(s);
    if (!getInt(s, x)) cout << "Нет значения\n";
    setInt(s, 42);
    printValue(s);
    setFloat(s, 23.5);
    printValue(s);
    if (!getInt(s, x)) cout << "Ошибка типа: ожидался INT\n";
    setText(s, "Датчик включён");
    printValue(s);
    setText(s, "1234567890123456789012345678901");
    printValue(s);
    setText(s, "1234567890123456789012345678901ABC");
    printValue(s);
    return 0;
}

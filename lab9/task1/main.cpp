#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cctype>
using namespace std;

struct Student {
    string surname, name;
    int group, marks[3];
};

int readNumber(int low, int high)
{
    int x;
    while (true) {
        if (cin >> x && x >= low && x <= high
            && (cin.eof() || isspace(cin.peek()))) return x;
        if (cin.eof()) return -1;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Повторите ввод: ";
    }
}

bool readStudent(Student& s)
{
    do {
        cout << "Фамилия: ";
        if (!getline(cin, s.surname)) return false;
    } while (s.surname.find_first_not_of(" \t") == string::npos);
    do {
        cout << "Имя: ";
        if (!getline(cin, s.name)) return false;
    } while (s.name.find_first_not_of(" \t") == string::npos);
    cout << "Номер группы: ";
    s.group = readNumber(0, numeric_limits<int>::max());
    if (s.group < 0) return false;
    cout << "Три оценки от 1 до 5: ";
    for (int i = 0; i < 3; i++) {
        s.marks[i] = readNumber(1, 5);
        if (s.marks[i] < 0) return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

double average(const Student& s)
{
    return (s.marks[0] + s.marks[1] + s.marks[2]) / 3.0;
}

void printStudent(const Student& s)
{
    cout << s.surname << " " << s.name << ", группа " << s.group;
    cout << ", оценки: ";
    for (int i = 0; i < 3; i++) cout << s.marks[i] << ' ';
    cout << " средний балл: " << average(s) << '\n';
}

int bestStudent(const Student a[], int n)
{
    int best = 0;
    for (int i = 1; i < n; i++) {
        if (average(a[i]) > average(a[best])) best = i;
    }
    return best;
}

int main()
{
    const int n = 5;
    Student a[n];
    for (int i = 0; i < n; i++) {
        cout << "Студент " << i + 1 << '\n';
        if (!readStudent(a[i])) return 1;
    }
    cout << fixed << setprecision(2);
    for (int i = 0; i < n; i++) printStudent(a[i]);
    cout << "Лучший студент: ";
    printStudent(a[bestStudent(a, n)]);
    return 0;
}

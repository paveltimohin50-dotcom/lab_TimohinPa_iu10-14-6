#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <utility>
using namespace std;

const int digits = 10;
const int maxValue = 1000000;
const int sizes[] = {1000, 5000, 20000, 50000};
const int runs = 5;
const int seed = 20;
const int percent = 100;
const int kinds = 2;
const int basicMethods = 3;
const int allMethods = basicMethods + 1;

template<class T>
bool isSorted(const vector<T>& a)
{
    for (size_t i = 1; i < a.size(); i++)
        if (a[i - 1] > a[i]) return false;
    return true;
}

template<class T>
void selectionSort(vector<T>& a)
{
    int n = int(a.size());
    for (int i = 0; i < n - 1; i++) {
        int minPos = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[minPos]) minPos = j;
        if (minPos != i) swap(a[i], a[minPos]);
    }
}

template<class T>
void bubbleSort(vector<T>& a)
{
    for (int end = int(a.size()) - 1; end > 0; end--) {
        bool swapped = false;
        for (int j = 0; j < end; j++) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

template<class T>
void insertionSort(vector<T>& a)
{
    for (int i = 1; i < int(a.size()); i++) {
        T key = a[i];
        int j = i;
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

void countingSort(vector<int>& a)
{
    int count[digits] = {};
    for (int x : a) count[x]++;
    int k = 0;
    for (int x = 0; x < digits; x++)
        for (int j = 0; j < count[x]; j++) a[k++] = x;
}

template<class T>
void showResult(const char* name, const vector<T>& a)
{
    cout << name << ": ";
    for (T x : a) cout << x << ' ';
    cout << " sorted=" << isSorted(a) << '\n';
}

template<class T>
void showSorts(const vector<T>& source)
{
    vector<T> a = source;
    selectionSort(a);
    showResult("Выбор", a);
    a = source;
    bubbleSort(a);
    showResult("Пузырёк", a);
    a = source;
    insertionSort(a);
    showResult("Вставки", a);
}

template<class T>
bool readArray(istream& in, vector<T>& a)
{
    int n;
    if (!(in >> n) || n < 0) return false;
    for (int i = 0; i < n; i++) {
        T x;
        if (!(in >> x)) return false;
        a.push_back(x);
    }
    return true;
}

bool example(istream& in, int type)
{
    if (type == 1) {
        vector<int> a;
        if (!readArray(in, a)) return false;
        showSorts(a);
        for (int x : a)
            if (x < 0 || x >= digits) return true;
        countingSort(a);
        showResult("Подсчёт", a);
    } else if (type == 2) {
        vector<double> a;
        if (!readArray(in, a)) return false;
        showSorts(a);
    } else return false;
    return true;
}

void fillRandom(vector<int>& a, int high, mt19937& gen)
{
    uniform_int_distribution<int> value(0, high);
    for (int& x : a) x = value(gen);
}

void mixOnePercent(vector<int>& a, mt19937& gen)
{
    int n = int(a.size());
    vector<int> pos(n);
    for (int i = 0; i < n; i++) pos[i] = i;
    for (int i = 0; i + 1 < n / percent; i += 2) {
        uniform_int_distribution<int> first(i, n - 1);
        swap(pos[i], pos[first(gen)]);
        uniform_int_distribution<int> second(i + 1, n - 1);
        swap(pos[i + 1], pos[second(gen)]);
        swap(a[pos[i]], a[pos[i + 1]]);
    }
}

double measure(vector<int>& a, void (*sortArray)(vector<int>&))
{
    auto start = chrono::steady_clock::now();
    sortArray(a);
    auto finish = chrono::steady_clock::now();
    return chrono::duration<double, milli>(finish - start).count();
}

bool experiment(bool onlyDigits)
{
    const char* names[] = {"Выбор", "Пузырёк", "Вставки", "Подсчёт"};
    void (*sorts[])(vector<int>&) = {
        selectionSort<int>, bubbleSort<int>, insertionSort<int>, countingSort
    };
    int methods = onlyDigits ? allMethods : basicMethods;
    int high = onlyDigits ? digits - 1 : maxValue;
    mt19937 gen(seed);
    cout << "\nДиапазон 0.." << high << ", прогонов: " << runs << '\n';
    cout << "Среднее время в мс. Порядок столбцов:\n";
    for (int j = 0; j < methods; j++) cout << names[j] << "  ";
    cout << '\n' << fixed << setprecision(6);

    for (int n : sizes) {
        double total[kinds][allMethods] = {};
        vector<int> source(n), a;
        for (int r = 0; r < runs; r++) {
            fillRandom(source, high, gen);
            for (int kind = 0; kind < kinds; kind++) {
                if (kind == 1) {
                    source = a;
                    mixOnePercent(source, gen);
                }
                for (int j = 0; j < methods; j++) {
                    a = source;
                    total[kind][j] += measure(a, sorts[j]);
                    if (!isSorted(a)) return false;
                }
            }
        }
        for (int kind = 0; kind < kinds; kind++) {
            cout << "n=" << n;
            if (kind == 0) cout << " случайный";
            else cout << " почти отсортированный";
            for (int j = 0; j < methods; j++)
                cout << "  " << total[kind][j] / runs;
            cout << "  sorted=true" << endl;
        }
    }
    return true;
}

int main()
{
    cout << boolalpha << setprecision(15);
    cout << "1 — клавиатура, 2 — файл, 3 — замеры: ";
    int mode;
    if (!(cin >> mode)) return 1;
    if (mode == 3) {
        if (experiment(false) && experiment(true)) return 0;
        cout << "Ошибка сортировки\n";
        return 1;
    }

    cout << "1 — int, 2 — double: ";
    int type;
    if (!(cin >> type)) return 1;
    if (mode == 1) {
        cout << "Введите длину и элементы массива:\n";
        if (example(cin, type)) return 0;
    } else if (mode == 2) {
        cout << "Путь к файлу: ";
        string path;
        getline(cin >> ws, path);
        ifstream file(path);
        if (!file) {
            cout << "Файл не открыт\n";
            return 1;
        }
        if (example(file, type)) return 0;
    }
    cout << "Ошибка ввода\n";
    return 1;
}

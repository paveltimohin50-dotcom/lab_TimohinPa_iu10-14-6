#include <iostream>
#include <iomanip>
#include <vector>
#include <random>
#include <chrono>
#include <utility>
using namespace std;

const int digits = 10;
const int seed = 20;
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

void fillRandom(vector<int>& a, int high, mt19937& gen)
{
    uniform_int_distribution<int> value(0, high);
    for (int& x : a) x = value(gen);
}

double measure(vector<int>& a, void (*sortArray)(vector<int>&))
{
    auto start = chrono::steady_clock::now();
    sortArray(a);
    auto finish = chrono::steady_clock::now();
    return chrono::duration<double, milli>(finish - start).count();
}

const char* names[] = {"Выбор", "Пузырёк", "Вставки", "Подсчёт"};
void (*sorts[])(vector<int>&) = {
    selectionSort<int>, bubbleSort<int>, insertionSort<int>, countingSort
};

const int maxValue = 1000000;
const int sizes[] = {1000, 5000, 20000, 50000};
const int runs = 5;

bool experiment(bool onlyDigits)
{
    int methods = onlyDigits ? allMethods : basicMethods;
    int high = onlyDigits ? digits - 1 : maxValue;
    mt19937 gen(seed);
    cout << "\nДиапазон 0.." << high << ", прогонов: " << runs << '\n';
    cout << "Среднее время в мс. Порядок столбцов:\n";
    for (int j = 0; j < methods; j++) cout << names[j] << "  ";
    cout << '\n' << fixed << setprecision(6);

    for (int n : sizes) {
        double total[allMethods] = {};
        vector<int> source(n);
        for (int r = 0; r < runs; r++) {
            fillRandom(source, high, gen);
            for (int j = 0; j < methods; j++) {
                vector<int> a = source;
                total[j] += measure(a, sorts[j]);
                if (!isSorted(a)) return false;
            }
        }
        cout << "n=" << n;
        for (int j = 0; j < methods; j++)
            cout << "  " << total[j] / runs;
        cout << "  sorted=true" << endl;
    }
    return true;
}

int main()
{
    if (experiment(false) && experiment(true)) return 0;
    cout << "Ошибка сортировки\n";
    return 1;
}

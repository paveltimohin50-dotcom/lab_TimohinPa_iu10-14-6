#include <iostream>
#include <iomanip>
#include <vector>
#include <utility>
using namespace std;

const int digits = 10;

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
bool readArray(vector<T>& a)
{
    int n;
    if (!(cin >> n) || n < 0) return false;
    for (int i = 0; i < n; i++) {
        T x;
        if (!(cin >> x)) return false;
        a.push_back(x);
    }
    return true;
}

int main()
{
    cout << boolalpha << setprecision(15);
    cout << "Тип данных (1 — int, 2 — double): ";
    int type;
    if (!(cin >> type) || (type != 1 && type != 2)) return 1;
    cout << "Введите длину и элементы массива:\n";
    if (type == 1) {
        vector<int> a;
        if (!readArray(a)) return 1;
        showSorts(a);
        for (int x : a)
            if (x < 0 || x >= digits) return 0;
        countingSort(a);
        showResult("Подсчёт", a);
    } else {
        vector<double> a;
        if (!readArray(a)) return 1;
        showSorts(a);
    }
    return 0;
}

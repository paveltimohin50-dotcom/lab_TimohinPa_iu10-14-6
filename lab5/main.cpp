#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

const int limit = 30;

void findColumns(double mas[][limit], int n, int& imin, int& imax)
{
    double low = mas[0][0], high = mas[0][0];
    imin = 0;
    imax = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (mas[i][j] < low) {
                low = mas[i][j];
                imin = j;
            }
            if (mas[i][j] > high) {
                high = mas[i][j];
                imax = j;
            }
        }
    }
}

void changeColumns(double mas[][limit], int n, int a, int b)
{
    for (int i = 0; i < n; i++) {
        double t = mas[i][a];
        mas[i][a] = mas[i][b];
        mas[i][b] = t;
    }
}

double diagonal(double mas[][limit], int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++) sum += mas[i][i];
    return sum;
}

void printMatrix(double mas[][limit], int n, ostream& out)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) out << mas[i][j] << ' ';
        out << '\n';
    }
}

int main()
{
    int n = 0;
    cout << "Введите порядок матрицы: ";
    cin >> n;
    if (n < 1 || n > limit) return 1;

    double mas[limit][limit];
    srand(time(0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            mas[i][j] = -10.0 + 20.0 * rand() / (RAND_MAX + 1.0);
        }
    }
    cout << fixed << setprecision(3);
    cout << "Исходная матрица:\n";
    printMatrix(mas, n, cout);
    int imin, imax;
    findColumns(mas, n, imin, imax);
    changeColumns(mas, n, imin, imax);
    cout << "Столбцы: " << imin + 1 << ' ' << imax + 1 << '\n';
    printMatrix(mas, n, cout);
    cout << "Сумма диагонали: " << diagonal(mas, n) << '\n';
    return 0;
}

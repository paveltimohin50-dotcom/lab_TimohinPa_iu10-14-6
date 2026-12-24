#include <iostream>
using namespace std;

struct Matrix {
    double a[2][2];
};

void readMatrix(Matrix& m)
{
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++) cin >> m.a[i][j];
}

void printMatrix(const Matrix& m)
{
    for (int i = 0; i < 2; i++)
        cout << m.a[i][0] << ' ' << m.a[i][1] << '\n';
}

double det(const Matrix& m)
{
    return m.a[0][0] * m.a[1][1] - m.a[0][1] * m.a[1][0];
}

Matrix multiply(const Matrix& a, const Matrix& b)
{
    Matrix c = {};
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            for (int k = 0; k < 2; k++)
                c.a[i][j] += a.a[i][k] * b.a[k][j];
    return c;
}

Matrix power(Matrix a, int n)
{
    Matrix result = {{{1, 0}, {0, 1}}};
    while (n > 0) {
        if (n % 2 == 1) result = multiply(result, a);
        n /= 2;
        if (n > 0) a = multiply(a, a);
    }
    return result;
}

int main()
{
    Matrix a = {}, b = {};
    int n;
    cout << "Введите матрицу A по строкам:\n";
    readMatrix(a);
    cout << "Введите матрицу B по строкам:\n";
    readMatrix(b);
    cout << "Степень n: ";
    if (!(cin >> n) || n < 0) return 1;
    cout << "det A = " << det(a) << '\n';
    cout << "det B = " << det(b) << '\n';
    cout << "A * B:\n";
    printMatrix(multiply(a, b));
    cout << "A^n:\n";
    printMatrix(power(a, n));
    return 0;
}

#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <QString>
#include <iostream>
using namespace std;

// Соединяем строки с числами, пропуская комментарии.
QString readData(QTextStream& in)
{
    QString data;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty() && !line.startsWith('#')) data += line + ' ';
    }
    return data;
}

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

void printMatrix(double mas[][limit], int n, QTextStream& out)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) out << mas[i][j] << ' ';
        out << '\n';
    }
}


int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    QFile fin("lab5f_in.txt"), fout("lab5f_out.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text)) {
        cout << "Не удалось открыть входной файл\n";
        return 1;
    }
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text)) {
        cout << "Не удалось открыть выходной файл\n";
        return 1;
    }
    QTextStream in(&fin), out(&fout);
    out.setRealNumberNotation(QTextStream::FixedNotation);
    out.setRealNumberPrecision(6);
    QString data = readData(in);
    QTextStream nums(&data, QIODevice::ReadOnly);
    int n = 0;
    nums >> n;
    if (n < 1 || n > limit) return 1;
    double mas[limit][limit] = {};
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            nums >> mas[i][j];
        }
    }

    out << "Исходная матрица:\n";
    printMatrix(mas, n, out);
    int imin, imax;
    findColumns(mas, n, imin, imax);
    changeColumns(mas, n, imin, imax);
    out << "Столбцы: " << imin + 1 << ' ' << imax + 1 << '\n';
    printMatrix(mas, n, out);
    out << "Сумма диагонали: " << diagonal(mas, n) << '\n';
    out.flush();
    fin.close();
    fout.close();
    return 0;
}

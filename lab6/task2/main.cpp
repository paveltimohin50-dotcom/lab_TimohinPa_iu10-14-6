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


int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    QFile fin("lab4f_in.txt"), fout("lab4f_out.txt");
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
    if (n < 5 || n > 30) return 1;
    double mas[30] = {};
    for (int i = 0; i < n; i++) {
        nums >> mas[i];
    }

    double product = 1, sum = 0;
    bool found = false;
    int imin = 0;
    out << "Исходный массив:";
    for (int i = 0; i < n; i++) {
        out << ' ' << mas[i];
        if (mas[i] > 0) {
            product *= mas[i];
            found = true;
        }
        if (mas[i] < mas[imin]) imin = i;
    }
    for (int i = 0; i < imin; i++) sum += mas[i];
    out << "\nПроизведение: ";
    if (found) out << product;
    else out << "положительных чисел нет";
    out << "\nСумма до минимума: " << sum << '\n';

    for (int start = 0; start < 2; start++) {
        for (int i = start; i + 2 < n; i += 2) {
            for (int j = start; j + 2 < n; j += 2) {
                if (mas[j] > mas[j + 2]) {
                    double t = mas[j];
                    mas[j] = mas[j + 2];
                    mas[j + 2] = t;
                }
            }
        }
    }
    out << "Отсортированный массив:";
    for (int i = 0; i < n; i++) out << ' ' << mas[i];
    out << '\n';
    out.flush();
    fin.close();
    fout.close();
    return 0;
}

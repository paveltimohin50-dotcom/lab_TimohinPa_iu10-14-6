#include <QCoreApplication>
#include <QFile>
#include <QTextStream>
#include <QString>
#include <iostream>
#include <cmath>
using namespace std;

int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    QFile fin("lab1f_in.txt"), fout("lab1f_out.txt");
    if (!fin.open(QIODevice::ReadOnly | QIODevice::Text)) {
        cout << "Не удалось открыть входной файл\n";
        return 1;
    }
    if (!fout.open(QIODevice::WriteOnly | QIODevice::Text)) {
        cout << "Не удалось открыть выходной файл\n";
        return 1;
    }
    QTextStream in(&fin), out(&fout);
    const QString border = "+----------+----------+------------+------------+\n";
    out << border
        << "|        m |        n |         z1 |         z2 |\n"
        << border;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty() || line.startsWith('#')) continue;
        QTextStream row(&line, QIODevice::ReadOnly);
        double m = 0, n = 0;
        row >> m >> n;
        double a = sqrt(m), b = sqrt(n);
        double z1 = ((m - 1) * a - (n - 1) * b)
                  / (m * (a * b + n + m - 1));
        double z2 = (a - b) / m;
        out << QString("| %1 | %2 | %3 | %4 |\n")
                   .arg(m, 8, 'g', 6)
                   .arg(n, 8, 'g', 6)
                   .arg(z1, 10, 'f', 4)
                   .arg(z2, 10, 'f', 4);
    }
    out << border;
    out.flush();
    fin.close();
    fout.close();
    return 0;
}

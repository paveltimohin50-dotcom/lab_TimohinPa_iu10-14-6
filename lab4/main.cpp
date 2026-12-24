#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int main()
{
    int n = 0;
    cout<<"Кол-во элем. n от 5 до 30: ";
    cin >> n;
    if (n < 5 || n > 30) return 1;
    double mas[30];
    srand (time(0));
    for (int i =0;i < n;i++) {
        mas[i]=-5.0 + 10.0*(rand() / (double)RAND_MAX);
        cout << fixed << setprecision(3) << setw(8) << mas[i] << " ";
    }
    cout << endl;
    double p = 1.0;
    bool found = false;
    for (int i = 0; i < n;i++) {
        if (mas[i] > 0) {
            p *= mas[i];
            found = true;
        }
    }
    if (found) {
        cout << "Произведение положительных чисел: " << p << endl;
    } else {
        cout << "Положительных чисел нет" << endl;
    }
    double k = mas[0];
    int m = 0;
    for (int i = 0; i < n;i++) {
        if (mas[i] < k) {
            k=mas[i];
            m=i;
        }
    }
    double s=0.0;
    for (int i=0; i < m;i++) {
        s+=mas[i];
    }
    cout << "Сумма элементов до мин. знач.:" << setprecision(3) << s << endl;
    double c;
    for (int i=0; i < (n-2);i+=2) {
        for (int j=0;j < (n-2);j+=2) {
            if (mas[j] > mas[j+2]) {
                c=mas[j+2];
                mas[j+2]=mas[j];
                mas[j]=c;
            }
        }
    }
    for (int i=1; i < (n-2);i+=2) {
        for (int j=1;j < (n-2);j+=2) {
            if (mas[j] > mas[j+2]) {
                c=mas[j+2];
                mas[j+2]=mas[j];
                mas[j]=c;
            }
        }
    }
    cout << "Отсортированный массив: " << endl;
    for (int i =0;i < n;i++) {
        cout << fixed << setprecision(3) << setw(8) << mas[i] << " ";
     }
    return 0;
}

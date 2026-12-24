#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    double m = 0, n = 0;
    cout << "Введите m и n: ";
    cin >> m >> n;

    double a = sqrt(m), b = sqrt(n);
    double z1 = ((m - 1) * a - (n - 1) * b)
              / (m * (a * b + n + m - 1));
    double z2 = (a - b) / m;

    cout << "z1 = " << z1 << endl;
    cout << "z2 = " << z2 << endl;
    return 0;
}

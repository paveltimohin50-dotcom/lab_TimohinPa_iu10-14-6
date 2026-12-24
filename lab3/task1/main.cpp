#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    double s = 0, p = 0;
    double k = 0, x, y;
    cout << "Введите Xнач, Xкон и шаг: ";
    cin >> s >> p >> k;
    if (k <= 0) return 1;

    cout << "x | y\n";
    double steps = (p - s) / k;
    for (long long i = 0; i <= steps + 1e-10; i++) {
        x = s + i * k;
        if (x<0) {
            y=-1*x/2;
        }
        else if ((x>=0) && (x<=2)) {
            y=-1*sqrt(4 - x*x) + 2;
        }
        else if ((x>2) && (x<=4)){
            y=sqrt(4 - (x-2)*(x-2));
        }
        else {
            y=-1*x/2+2;
        }
        cout << x << " | " << y << endl;
    }
    return 0;
}

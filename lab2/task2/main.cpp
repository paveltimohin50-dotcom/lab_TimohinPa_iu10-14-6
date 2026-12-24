#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    double x = 0, y = 0;

    cout << "Введите значение x: " ;
    cin >> x;
    cout << "Введите значение y: " ;
    cin >> y;
    double p = (x - 2) * (x - 2) - 3;
    bool top = x >= 0 && y >= 0 && y <= x && y >= p;
    bool bottom = x >= 0 && y <= -x && y >= p;
    if (top || bottom) {
        cout << "Точка (" << x << "," << y << ") попадает в область";

    }
    else {
        cout << "Точка " << x << ", " << y << " не попадает в область";
    }
    return 0;
}

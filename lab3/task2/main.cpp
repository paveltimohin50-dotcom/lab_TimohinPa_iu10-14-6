#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int main()
{
    double x,y;
    srand(time(0));
    for (int i =0;i < 10;i++) {
        x=-5.0 + 10.0*(rand() / (double)RAND_MAX);
        y=-5.0 + 10.0*(rand() / (double)RAND_MAX);
        double p = (x - 2) * (x - 2) - 3;
        bool top = x >= 0 && y >= 0 && y <= x && y >= p;
        bool bottom = x >= 0 && y <= -x && y >= p;
        if (top || bottom) {
            cout << "Точка ("<< fixed << setprecision(3) << x << "," << y << ") входит в область" << endl;
        }
        else {
             cout << "Точка ("<< fixed << setprecision(3) << x << "," << y << ") не входит в область" << endl;
        }
    }
    return 0;
}

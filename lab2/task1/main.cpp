#include <iostream>
#include <cmath>

using namespace std;

int main()
{
    float x = 0, y;

    cout << "Введите значение x: " ;
    cin >> x;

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
    cout << "Значение y = " << y<< endl;

    return 0;
}

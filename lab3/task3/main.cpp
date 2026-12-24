#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

void sineIntegralSeries(double x, double epsilon, long double &value,
                        int &terms)
{
    const long double xSquared = static_cast<long double>(x) * x;
    long double term = x;
    value = term;
    terms = 1;

    for (int n = 0; ; ++n) {
        const long double odd = 2.0L * n + 1.0L;
        const long double nextOdd = odd + 2.0L;
        term *= -xSquared * odd / (nextOdd * nextOdd * (odd + 1.0L));

        // После этого порога модули последующих членов убывают.
        if (odd + 1 >= fabs(x) && fabs(term) <= epsilon / 2)
            return;

        value += term;
        ++terms;
    }
}

int main()
{
    double xBegin = 0, xEnd = 0, dx = 0, epsilon = 0;
    cout << "Введите Xнач Xкон dx epsilon: ";
    cin >> xBegin >> xEnd >> dx >> epsilon;
    if (dx <= 0 || epsilon <= 0) return 1;
    if (xBegin < -8 || xEnd > 8) return 1;

    cout << fixed << setprecision(12);
    cout << "x | Si(x) | членов ряда\n";
    double steps = (xEnd - xBegin) / dx;
    for (long long i = 0; i <= steps + 1e-10; i++) {
        double x = xBegin + i * dx;
        long double value;
        int terms;
        sineIntegralSeries(x, epsilon, value, terms);
        cout << x << " | " << value << " | " << terms << '\n';
    }
    return 0;
}

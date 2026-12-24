#include <iostream>
using namespace std;

long long factorial(int n)
{
    if (n <= 1)
        return 1;
    return n * factorial(n - 1);
}

int digitSum(long long number)
{
    if (number < 10)
        return int(number);
    return int(number % 10) + digitSum(number / 10);
}

int main()
{
    int n = 0;
    cout << "Введите n (0..20): ";
    cin >> n;
    if (n < 0 || n > 20) return 1;

    long long number = 0;
    cout << "Введите натуральное число: ";
    cin >> number;

    cout << n << "! = " << factorial(n) << '\n';
    cout << "Сумма цифр = " << digitSum(number) << '\n';
    return 0;
}

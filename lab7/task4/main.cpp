#include <iostream>
using namespace std;

long long waysTwo(int n)
{
    if (n < 0) return 0;
    if (n == 0) return 1;
    return waysTwo(n - 1) + waysTwo(n - 2);
}

long long waysThree(int n, long long memo[])
{
    if (n < 0) return 0;
    if (n == 0) return 1;
    if (memo[n] != 0) return memo[n];

    memo[n] = waysThree(n - 1, memo) + waysThree(n - 2, memo)
            + waysThree(n - 3, memo);
    return memo[n];
}

int main()
{
    const int limit = 35;
    int n = 0;
    cout << "Введите число ступеней: ";
    cin >> n;
    if (n < 0 || n > limit) return 1;

    long long memo[limit + 1] = {};
    cout << "Шаги 1 и 2: " << waysTwo(n) << '\n';
    cout << "Шаги 1, 2 и 3: " << waysThree(n, memo) << '\n';
    return 0;
}

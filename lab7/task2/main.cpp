#include <iostream>
using namespace std;

void moveDisks(int count, int from, int auxiliary, int to, long long &moves)
{
    if (count == 0)
        return;

    moveDisks(count - 1, from, to, auxiliary, moves);
    cout << from << " -> " << to << '\n';
    ++moves;
    moveDisks(count - 1, auxiliary, from, to, moves);
}

int main()
{
    ios::sync_with_stdio(false);
    int n = 0;
    cout << "Введите число дисков (0..20): ";
    cin >> n;
    if (n < 0 || n > 20) return 1;

    long long moves = 0;
    moveDisks(n, 1, 2, 3, moves);
    const long long expected = (1LL << n) - 1;
    cout << "Количество ходов: " << moves << '\n';
    cout << "Ожидаемое количество: " << expected << '\n';
    return moves == expected ? 0 : 1;
}

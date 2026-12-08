#include <iostream>
#include <vector>

using namespace std;

long long calls = 0;

long long fib_naive(int n) {
    calls++;
    if (n <= 1) return n;
    return fib_naive(n - 1) + fib_naive(n - 2);
}

long long fib_memo(int n, vector<long long>& memo) {
    calls++;
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);
    return memo[n];
}

long long fib_tab(int n) {
    if (n <= 1) return n;
    vector<long long> dp(n + 1);
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

void solve(int n) {
    cout << "f(" << n << ") = f(" << n - 1 << ") + f(" << n - 2 << ") = "
         << fib_tab(n - 1) << " + " << fib_tab(n - 2) << " = " << fib_tab(n) << endl;

    calls = 0;
    long long a = fib_naive(n);
    cout << "Наївна рекурсія:  " << a << ", викликів: " << calls << endl;

    calls = 0;
    vector<long long> memo(n + 1, -1);
    long long b = fib_memo(n, memo);
    cout << "Мемоїзація:       " << b << ", викликів: " << calls << endl;

    long long c = fib_tab(n);
    cout << "Табличний метод:  " << c << endl;
}

int main() {
    cout << "Задача 1" << endl;
    solve(7);
    cout << endl << "Задача 2" << endl;
    solve(21);
    return 0;
}

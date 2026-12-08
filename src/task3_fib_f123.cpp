#include <iostream>
#include <string>
#include <vector>

using namespace std;

typedef unsigned __int128 u128;

string to_str(u128 x) {
    if (x == 0) return "0";
    string s;
    while (x > 0) {
        s += char('0' + (int)(x % 10));
        x /= 10;
    }
    return string(s.rbegin(), s.rend());
}

u128 fib_memo(int n, vector<u128>& memo, vector<bool>& done) {
    if (n <= 1) return n;
    if (done[n]) return memo[n];
    memo[n] = fib_memo(n - 1, memo, done) + fib_memo(n - 2, memo, done);
    done[n] = true;
    return memo[n];
}

u128 fib_tab(int n) {
    if (n <= 1) return n;
    vector<u128> dp(n + 1);
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i - 1] + dp[i - 2];
    return dp[n];
}

unsigned long long fib_tab64(int n) {
    unsigned long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        unsigned long long t = a + b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    const int n = 123;
    cout << "Задача 3: f(123) = f(122) + f(121)" << endl;
    cout << "f(122) = " << to_str(fib_tab(122)) << endl;
    cout << "f(121) = " << to_str(fib_tab(121)) << endl;

    vector<u128> memo(n + 1, 0);
    vector<bool> done(n + 1, false);
    cout << "Мемоїзація:      f(123) = " << to_str(fib_memo(n, memo, done)) << endl;
    cout << "Табличний метод: f(123) = " << to_str(fib_tab(n)) << endl;
    cout << "unsigned long long (переповнення): f(123) = " << fib_tab64(n) << endl;
    cout << "Найбільше f(n) у unsigned long long: f(93) = " << fib_tab64(93) << endl;
    return 0;
}

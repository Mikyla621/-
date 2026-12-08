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

int main() {
    int n;
    cout << "Задача 4: f(n) = f(n-1) + f(n-2)" << endl;
    cout << "Введіть n (0 <= n <= 186): ";
    cin >> n;
    if (n < 0 || n > 186) {
        cout << "Помилка: значення n поза допустимим діапазоном" << endl;
        return 1;
    }
    vector<u128> memo(n + 1, 0);
    vector<bool> done(n + 1, false);
    u128 a = fib_memo(n, memo, done);
    u128 b = fib_tab(n);
    cout << "Мемоїзація:      f(" << n << ") = " << to_str(a) << endl;
    cout << "Табличний метод: f(" << n << ") = " << to_str(b) << endl;
    cout << (a == b ? "Результати збігаються" : "Результати відрізняються") << endl;
    return 0;
}

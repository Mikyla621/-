#include <chrono>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;
using namespace std::chrono;

const long long MOD = 1000000007LL;
long long calls = 0;

long long fib_naive(int n) {
    calls++;
    if (n <= 1) return n;
    return (fib_naive(n - 1) + fib_naive(n - 2)) % MOD;
}

long long fib_memo(int n, vector<long long>& memo) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];
    memo[n] = (fib_memo(n - 1, memo) + fib_memo(n - 2, memo)) % MOD;
    return memo[n];
}

long long fib_tab(int n) {
    if (n <= 1) return n;
    vector<long long> dp(n + 1);
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = (dp[i - 1] + dp[i - 2]) % MOD;
    return dp[n];
}

long long fib_tab_opt(int n) {
    long long a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        long long t = (a + b) % MOD;
        a = b;
        b = t;
    }
    return a;
}

double ms_since(steady_clock::time_point t0) {
    return duration<double, milli>(steady_clock::now() - t0).count();
}

int main(int argc, char* argv[]) {
    if (argc >= 3) {
        int n = atoi(argv[2]);
        vector<long long> memo(n + 1, -1);
        cout << fib_memo(n, memo) << endl;
        return 0;
    }
    cout << "Наївна рекурсія:" << endl;
    for (int n : {30, 35, 40}) {
        calls = 0;
        auto t0 = steady_clock::now();
        long long r = fib_naive(n);
        double t = ms_since(t0);
        cout << "n=" << n << " f=" << r << " викликів=" << calls
             << " час=" << t << " мс" << endl;
    }
    cout << "Мемоїзація, табличний метод, табличний метод з O(1) пам'яті:"
         << endl;
    for (int n : {1000, 10000, 50000, 1000000, 10000000}) {
        int reps = (n <= 50000) ? 200 : 5;
        long long rm = -2, rt = -2, ro = -2;
        double tm = -1, tt, to;
        if (n <= 50000) {
            auto t0 = steady_clock::now();
            for (int k = 0; k < reps; k++) {
                vector<long long> memo(n + 1, -1);
                rm = fib_memo(n, memo);
            }
            tm = ms_since(t0) / reps;
        }
        auto t1 = steady_clock::now();
        for (int k = 0; k < reps; k++) rt = fib_tab(n);
        tt = ms_since(t1) / reps;
        auto t2 = steady_clock::now();
        for (int k = 0; k < reps; k++) ro = fib_tab_opt(n);
        to = ms_since(t2) / reps;
        cout << "n=" << n << " f=" << rt << " memo=";
        if (tm >= 0) cout << tm << " мс"; else cout << "-";
        bool ok = (ro == rt) && (tm < 0 || rm == rt);
        cout << " tab=" << tt << " мс tab_opt=" << to << " мс  (збіг: "
             << ok << ")" << endl;
    }
    return 0;
}

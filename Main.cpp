#include <iostream>
#include <chrono>
#include <vector>

using namespace std;
using namespace std::chrono;

// === ЗАДАНИЕ 1: Наивная рекурсия ===
int call_count = 0;

int fibonacci_naive(int n) {
    call_count++;
    if (n <= 1) return n;
    return fibonacci_naive(n - 1) + fibonacci_naive(n - 2);
}

// === ЗАДАНИЕ 2: Оптимизированная версия ===
int fibonacci_dp(int n, vector<int>& memo) {
    if (n <= 1) return n;
    if (memo[n] != -1) return memo[n];

    memo[n] = fibonacci_dp(n - 1, memo) + fibonacci_dp(n - 2, memo);
    return memo[n];
}

int fibonacci_dp_wrapper(int n) {
    vector<int> memo(n + 1, -1);
    return fibonacci_dp(n, memo);
}

int main() {
    setlocale(LC_ALL, "Russian");

    int n;
    cout << "Введите n для вычисления n-го числа Фибоначчи: ";
    cin >> n;

    // Тест наивной версии
    cout << "\n=== Наивная рекурсия ===" << endl;
    call_count = 0;
    auto start_naive = high_resolution_clock::now();
    int result_naive = fibonacci_naive(n);
    auto end_naive = high_resolution_clock::now();
    auto duration_naive = duration_cast<milliseconds>(end_naive - start_naive);

    cout << "F(" << n << ") = " << result_naive << endl;
    cout << "Количество вызовов: " << call_count << endl;
    cout << "Время выполнения: " << duration_naive.count() << " мс" << endl;

    // Тест оптимизированной версии
    cout << "\n=== Оптимизированная версия (DP) ===" << endl;
    auto start_dp = high_resolution_clock::now();
    int result_dp = fibonacci_dp_wrapper(n);
    auto end_dp = high_resolution_clock::now();
    auto duration_dp = duration_cast<milliseconds>(end_dp - start_dp);

    cout << "F(" << n << ") = " << result_dp << endl;
    cout << "Время выполнения: " << duration_dp.count() << " мс" << endl;

    return 0;
}
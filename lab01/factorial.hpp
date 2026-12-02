#pragma once

// A volatile read keeps the calculation inside the measured loop.
inline long long factorial_work()
{
    volatile int number = 10;
    long long sum = 0;
    for (int attempt = 0; attempt < 10000000; ++attempt) {
        int n = number;
        int factorial = 1;
        for (int i = 2; i <= n; ++i) {
            factorial *= i;
        }
        sum += factorial;
    }
    return sum;
}

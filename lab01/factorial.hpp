#pragma once

constexpr int repetitions = 10'000'000;

inline int repeat_factorial()
{
    volatile int number = 10;
    volatile int result = 0;
    for (int repeat = 0; repeat < repetitions; ++repeat)
    {
        const int n = number;
        int value = 1;
        for (int k = 2; k <= n; ++k)
        {
            value *= k;
        }
        result = value;
    }
    return result;
}

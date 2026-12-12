#pragma once

constexpr int repetitions = 10'000'000;

inline int repeat_factorial()
{
    int result = 0;
    for (int repeat = 0; repeat < repetitions; ++repeat)
    {
        result = 1;
        for (int k = 2; k <= 10; ++k)
            result *= k;
    }
    return result;
}

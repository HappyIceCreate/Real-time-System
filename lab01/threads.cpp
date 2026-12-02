#include <chrono>
#include <iostream>
#include <thread>
#include "factorial.hpp"

int main()
{
    using Clock = std::chrono::steady_clock;
    auto start = Clock::now();
    long long first = factorial_work();
    long long second = factorial_work();
    double sequential = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
    long long expected = first + second;

    start = Clock::now();
    std::thread a([&] { first = factorial_work(); });
    std::thread b([&] { second = factorial_work(); });
    a.join();
    b.join();
    double parallel = std::chrono::duration<double, std::milli>(Clock::now() - start).count();

    std::cout << "Sequential: " << sequential << " ms\n";
    std::cout << "Parallel:   " << parallel << " ms\n";
    std::cout << "Checksums: " << expected << " / " << first + second << '\n';
    return expected == first + second ? 0 : 1;
}

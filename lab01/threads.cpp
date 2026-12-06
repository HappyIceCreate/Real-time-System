#include "factorial.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

int results[2] = {};

void Func(std::string name)
{
    const int slot = name == "t1" ? 0 : 1;
    results[slot] = repeat_factorial();
}

int main()
{
    using Clock = std::chrono::steady_clock;

    auto start = Clock::now();
    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    thread1.join();
    thread2.join();
    auto end = Clock::now();
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Parallel:   " << std::chrono::duration<double>(end - start).count()
              << " s, t1 = " << results[0] << ", t2 = " << results[1] << '\n';

    start = Clock::now();
    Func("t1");
    Func("t2");
    end = Clock::now();
    std::cout << "Sequential: " << std::chrono::duration<double>(end - start).count()
              << " s, t1 = " << results[0] << ", t2 = " << results[1] << '\n';
}

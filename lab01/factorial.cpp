#include <ctime>
#include <iostream>
#include "factorial.hpp"

int main()
{
    std::clock_t start = std::clock();
    long long sum = factorial_work();
    double ms = 1000.0 * (std::clock() - start) / CLOCKS_PER_SEC;
    std::cout << "10! = " << sum / 10000000 << '\n';
    std::cout << "Attempts: 10000000\nChecksum: " << sum << '\n';
    std::cout << "Elapsed: " << ms << " ms\n";
}

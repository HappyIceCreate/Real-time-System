#include "factorial.hpp"
#include <time.h>
#include <iomanip>
#include <iostream>

int main()
{
    clock_t start = clock();
    const int value = repeat_factorial();
    clock_t end = clock();
    double seconds = static_cast<double>(end - start) / CLOCKS_PER_SEC;
    std::cout << "10! = " << value << ", repetitions = " << repetitions << '\n';
    std::cout << std::fixed << std::setprecision(3) << "clock: " << seconds << " s\n";
}

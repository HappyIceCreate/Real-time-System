#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <string_view>
#include <thread>

std::mutex output_mutex;

void count(const char* name, bool synchronized)
{
    using Clock = std::chrono::steady_clock;
    const auto deadline = Clock::now() + std::chrono::seconds(1);
    long double value = 0;
    while (Clock::now() < deadline)
        value += 1e-9L;

    const auto print = [&] {
        std::cout << name << ": " << value << '\n';
    };
    if (synchronized) {
        const std::lock_guard lock(output_mutex);
        print();
    } else {
        print();
    }
}

int main(int argc, char** argv)
{
    if (argc > 2 || (argc == 2 && std::string_view(argv[1]) != "--no-mutex")) {
        std::cerr << "Usage: lab02 [--no-mutex]\n";
        return 2;
    }
    const bool synchronized = argc == 1;
    std::cout << std::fixed << std::setprecision(9)
              << "Lab 2 | " << (synchronized ? "mutex" : "no mutex") << '\n';
    for (int run = 1; run <= 3; ++run) {
        std::cout << "Run " << run << '\n';
        std::thread first(count, "t1", synchronized);
        std::thread second(count, "t2", synchronized);
        std::thread third(count, "t3", synchronized);
        first.join();
        second.join();
        third.join();
    }
}

#include <algorithm>
#include <array>
#include <chrono>
#include <charconv>
#include <cstdint>
#include <string_view>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#define NOMINMAX
#include <Windows.h>

#ifdef CUSTOM_MUTEX
#include "craft_mutex.h"
CraftMutex table_mutex;
#else
std::mutex table_mutex;
#endif

using Clock = std::chrono::steady_clock;

struct Diner
{
    std::int64_t dish = 3000;
    std::int64_t eaten = 0;
    bool served = false;
};

enum class Outcome { running, fired, unpaid, resigned };

std::array<Diner, 3> diners;
Outcome outcome = Outcome::running;
int rounds = 0;

void cook(int efficiency_factor, Clock::time_point deadline)
{
    while (true)
    {
        {
            std::lock_guard lock(table_mutex);
            if (outcome != Outcome::running)
            {
                break;
            }
            if (Clock::now() >= deadline)
            {
                outcome = Outcome::resigned;
                break;
            }
            if (std::none_of(diners.begin(), diners.end(), [](const Diner& diner)
                { return diner.served; }))
            {
                for (auto& diner : diners)
                {
                    if (diner.eaten <= 10000)
                    {
                        diner.dish += efficiency_factor / 3;
                        diner.served = true;
                    }
                }
                ++rounds;
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
}

void eat(int index, int gluttony)
{
    while (true)
    {
        {
            std::lock_guard lock(table_mutex);
            auto& diner = diners[index];
            if (outcome != Outcome::running || diner.eaten > 10000)
            {
                break;
            }
            if (diner.served)
            {
                const auto bite = std::min<std::int64_t>(diner.dish, gluttony);
                diner.dish -= bite;
                diner.eaten += bite;
                diner.served = false;

                if (diner.dish == 0)
                {
                    outcome = Outcome::fired;
                }
                else if (std::all_of(diners.begin(), diners.end(), [](const Diner& other)
                    { return other.eaten > 10000; }))
                {
                    outcome = Outcome::unpaid;
                }
            }
        }
        std::this_thread::yield();
    }
}

bool positive_integer(std::string_view text, int& value)
{
    const char* end = text.data() + text.size();
    const auto parsed = std::from_chars(text.data(), end, value);
    return parsed.ec == std::errc{} && parsed.ptr == end && value > 0;
}

int main(int argc, char* argv[])
{
    SetConsoleOutputCP(CP_UTF8);
    const std::string mode = argc == 2 ? argv[1] : "";
    int efficiency_factor = 0;
    int gluttony = 0;
    if (argc == 3)
    {
        if (!positive_integer(argv[1], gluttony)
            || !positive_integer(argv[2], efficiency_factor)
            || efficiency_factor % 3 != 0)
        {
            std::cerr << "Use positive integers. Efficiency_factor must be divisible by 3.\n";
            return 1;
        }
    }
    else if (mode == "fired")
    {
        efficiency_factor = 3;
        gluttony = 4000;
    }
    else if (mode == "unpaid")
    {
        efficiency_factor = 12003;
        gluttony = 4000;
    }
    else if (mode == "resigned")
    {
        efficiency_factor = 3;
        gluttony = 1;
    }
    else
    {
        std::cerr << "Choose fired, unpaid, resigned, or pass gluttony efficiency_factor.\n";
        return 1;
    }

#ifdef CUSTOM_MUTEX
    std::cout << "Mutex: CraftMutex (compare_exchange_weak)\n";
#else
    std::cout << "Mutex: std::mutex\n";
#endif
    std::cout << "gluttony = " << gluttony << ", efficiency_factor = "
              << efficiency_factor << '\n';
    const auto start = Clock::now();
    std::thread cook_thread(cook, efficiency_factor, start + std::chrono::seconds(5));
    std::thread first(eat, 0, gluttony);
    std::thread second(eat, 1, gluttony);
    std::thread third(eat, 2, gluttony);
    cook_thread.join();
    first.join();
    second.join();
    third.join();

    for (std::size_t index = 0; index < diners.size(); ++index)
    {
        std::cout << "Diner " << index + 1 << ": eaten = " << diners[index].eaten
                  << ", dish = " << diners[index].dish << '\n';
    }
    std::cout << "Rounds: " << rounds << ", elapsed: "
              << std::chrono::duration<double>(Clock::now() - start).count() << " s\n";
    if (outcome == Outcome::fired)
    {
        std::cout << "Кука уволили\n";
    }
    else if (outcome == Outcome::unpaid)
    {
        std::cout << "Кук не получил зарплату.\n";
    }
    else
    {
        std::cout << "Кук уволился сам!\n";
    }
}

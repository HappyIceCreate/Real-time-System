#include <chrono>
#include <charconv>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <string>
#include <string_view>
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

constexpr int diner_count = 3;
constexpr int initial_nuggets = 3000;
constexpr int eaten_limit = 10000;

struct Diner
{
    std::int64_t dish = initial_nuggets;
    std::int64_t eaten = 0;
    bool can_eat = false;
};

enum class Outcome
{
    running,
    fired,
    unpaid,
    resigned
};

// Пока потоки работают, все эти данные читаются и меняются под table_mutex.
Diner diners[diner_count];
Outcome outcome = Outcome::running;
int rounds = 0;

// Обе проверки вызываются с уже захваченным мьютексом.
bool everyone_finished_eating()
{
    for (const Diner& diner : diners)
    {
        if (diner.can_eat)
            return false;
    }
    return true;
}

bool all_diners_burst()
{
    for (const Diner& diner : diners)
    {
        if (diner.eaten <= eaten_limit)
            return false;
    }
    return true;
}

void cook(int portion_per_plate, Clock::time_point deadline)
{
    while (true)
    {
        {
            std::lock_guard lock(table_mutex);
            if (outcome != Outcome::running)
            {
                return;
            }
            if (Clock::now() >= deadline)
            {
                outcome = Outcome::resigned;
                return;
            }
            // Следующая подача начнётся, когда каждый едок сделал свой ход.
            if (everyone_finished_eating())
            {
                for (Diner& diner : diners)
                {
                    if (diner.eaten <= eaten_limit)
                    {
                        diner.dish += portion_per_plate;
                        diner.can_eat = true;
                    }
                }
                ++rounds;
            }
        }
        // Повар ждёт вне блокировки, чтобы едоки могли взять еду.
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
}

void eat(int index, int gluttony)
{
    while (true)
    {
        {
            std::lock_guard lock(table_mutex);
            Diner& diner = diners[index];
            if (outcome != Outcome::running || diner.eaten > eaten_limit)
            {
                return;
            }
            if (diner.can_eat)
            {
                // Едок не может съесть больше, чем лежит у него на тарелке.
                std::int64_t bite = gluttony;
                if (diner.dish < bite)
                    bite = diner.dish;

                diner.dish -= bite;
                diner.eaten += bite;
                diner.can_eat = false;

                if (diner.dish == 0)
                {
                    outcome = Outcome::fired;
                }
                else if (all_diners_burst())
                {
                    outcome = Outcome::unpaid;
                }
            }
        }
        // Мьютекс уже отпущен. Другие потоки могут продолжить работу.
        std::this_thread::yield();
    }
}

bool positive_integer(std::string_view text, int& value)
{
    const char* end = text.data() + text.size();
    const auto [next, error] = std::from_chars(text.data(), end, value);
    return error == std::errc{} && next == end && value > 0;
}

bool read_coefficients(int argc, char* argv[], int& gluttony, int& efficiency_factor)
{
    if (argc == 3)
    {
        if (!positive_integer(argv[1], gluttony)
            || !positive_integer(argv[2], efficiency_factor)
            || efficiency_factor % diner_count != 0)
        {
            std::cerr << "Use positive integers. Efficiency_factor must be divisible by 3.\n";
            return false;
        }
        return true;
    }

    std::string mode;
    if (argc == 2)
        mode = argv[1];

    if (mode == "fired")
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
        return false;
    }
    return true;
}

void print_result(Clock::time_point start)
{
    for (int index = 0; index < diner_count; ++index)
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

int main(int argc, char* argv[])
{
    SetConsoleOutputCP(CP_UTF8);
    int gluttony = 0;
    int efficiency_factor = 0;
    if (!read_coefficients(argc, argv, gluttony, efficiency_factor))
        return 1;

#ifdef CUSTOM_MUTEX
    std::cout << "Mutex: CraftMutex (compare_exchange_weak)\n";
#else
    std::cout << "Mutex: std::mutex\n";
#endif
    std::cout << "gluttony = " << gluttony << ", efficiency_factor = "
              << efficiency_factor << '\n';

    const int portion_per_plate = efficiency_factor / diner_count;
    const auto start = Clock::now();
    const auto deadline = start + std::chrono::seconds(5);
    std::thread cook_thread(cook, portion_per_plate, deadline);
    std::thread first(eat, 0, gluttony);
    std::thread second(eat, 1, gluttony);
    std::thread third(eat, 2, gluttony);
    cook_thread.join();
    first.join();
    second.join();
    third.join();

    print_result(start);
}

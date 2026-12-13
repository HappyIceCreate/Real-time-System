#include <charconv>
#include <functional>
#include <iostream>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>

void coin_sharing(const char* name, int& pocket, int& companion, int& coins,
                  std::mutex& mutex, bool first, bool verbose, int reserved)
{
    while (true) {
        {
            const std::lock_guard lock(mutex);
            if (coins <= reserved)
                return;
            if (pocket < companion || (first && pocket == companion)) {
                --coins;
                ++pocket;
                if (verbose)
                    std::cout << name << ": " << pocket << " / " << companion
                              << " | remaining " << coins << '\n';
                continue;
            }
        }
        std::this_thread::yield();
    }
}

bool share(int total, bool verbose)
{
    int coins = total;
    int bob = 0;
    int tom = 0;
    std::mutex mutex;
    {
        std::thread first(coin_sharing, "Bob", std::ref(bob), std::ref(tom),
                                 std::ref(coins), std::ref(mutex), true, verbose, total % 2);
        std::thread second(coin_sharing, "Tom", std::ref(tom), std::ref(bob),
                                  std::ref(coins), std::ref(mutex), false, verbose, total % 2);
        first.join();
        second.join();
    }
    std::cout << total << " | Bob " << bob << " | Tom " << tom
              << " | grave " << coins << " | total " << bob + tom + coins << '\n';
    return bob == tom && coins == total % 2 && bob + tom + coins == total;
}

int main(int argc, char** argv)
{
    if (argc == 2 && std::string_view(argv[1]) == "--examples") {
        for (int total : {0, 1, 2, 5, 100, 101}) {
            if (!share(total, false))
                return 1;
        }
        return 0;
    }

    if (argc > 2) {
        std::cerr << "Usage: lab03 [nonnegative coin count | --examples]\n";
        return 2;
    }

    std::string input;
    if (argc == 1) {
        std::cout << "Enter the number of coins: " << std::flush;
        std::getline(std::cin, input);
    } else {
        input = argv[1];
    }

    const auto first = input.find_first_not_of(" \t\r");
    const auto last = input.find_last_not_of(" \t\r");
    if (first == std::string::npos) {
        std::cerr << "Enter a nonnegative whole number of coins.\n";
        return 2;
    }

    int total = 0;
    const char* number_end = input.data() + last + 1;
    const auto [end, error] = std::from_chars(input.data() + first, number_end, total);
    if (error != std::errc{} || end != number_end || total < 0) {
        std::cerr << "Enter a nonnegative whole number of coins.\n";
        return 2;
    }
    return share(total, true) ? 0 : 1;
}

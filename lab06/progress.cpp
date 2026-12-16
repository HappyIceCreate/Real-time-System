#include <coroutine>
#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
#include <string>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

struct promise_type
{
    int current_value = 0;

    auto get_return_object()
    {
        return std::coroutine_handle<promise_type>::from_promise(*this);
    }

    std::suspend_always initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}

    std::suspend_always yield_value(int value)
    {
        current_value = value;
        return {};
    }
};

struct task
{
    std::coroutine_handle<promise_type> handle;

    task(std::coroutine_handle<promise_type> h) : handle(h) {}
    task(const task&) = delete;
    task& operator=(const task&) = delete;
    ~task() { if (handle) handle.destroy(); }

    void resume() { handle.resume(); }
    bool done() const { return handle.done(); }
    int get_value() const { return handle.promise().current_value; }
};

namespace std
{
    template<>
    struct coroutine_traits<task, int>
    {
        using promise_type = ::promise_type;
    };
}

task long_computation(int steps)
{
    for (int i = 1; i <= steps; ++i)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        co_yield i;
    }
    co_return;
}

void print_progress(int current, int total)
{
    const float percent = static_cast<float>(current) / total * 100.f;
    const std::wstring name = L"Кумыс";
    std::wstring pattern = name;
    for (int copy = 1; copy < 5; ++copy)
    {
        pattern += L"|" + name;
    }
    const auto filled = current * pattern.size() / total;
    std::wstring bar(pattern.size(), L' ');
    bar.replace(0, filled, pattern, 0, filled);
    std::wcout << L"\r[" << bar << L"] " << std::fixed
               << std::setprecision(1) << std::setw(5) << percent << L"%" << std::flush;
}

int main()
{
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
#endif
    constexpr int total_steps = 100;
    auto coro = long_computation(total_steps);
    while (!coro.done())
    {
        coro.resume();
        if (!coro.done())
        {
            print_progress(coro.get_value(), total_steps);
        }
    }
    std::wcout << L"\nDONE\n";
}

#pragma once

#include <atomic>

class CraftMutex
{
public:
    void lock() noexcept
    {
        while (true)
        {
            // Каждая попытка захвата ожидает, что мьютекс свободен.
            bool expected = false;
            if (locked.compare_exchange_strong(expected, true))
            {
                return;
            }
        }
    }

    void unlock() noexcept
    {
        locked.store(false);
    }

private:
    std::atomic<bool> locked{false};
};

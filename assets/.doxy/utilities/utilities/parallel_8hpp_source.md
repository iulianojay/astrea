

# File parallel.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**utilities**](dir_bc3eec91113c7b4aa38cf4b314cc4587.md) **>** [**utilities**](dir_e80a6df966dae334846d11eed150d587.md) **>** [**parallel.hpp**](parallel_8hpp.md)

[Go to the documentation of this file](parallel_8hpp.md)


```C++

#pragma once

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <exception>
#include <mutex>
#include <thread>
#include <vector>

namespace astrea {
namespace utilities {

template <typename Fn>
void parallel_for(const std::size_t count, Fn&& fn, const std::size_t maxThreads = 0)
{
    if (count == 0) { return; }

    const std::size_t hardware = std::max<std::size_t>(std::thread::hardware_concurrency(), 1);
    const std::size_t nThreads = std::min({ count, maxThreads > 0 ? maxThreads : hardware });
    if (nThreads == 1) {
        for (std::size_t ii = 0; ii < count; ++ii) { fn(ii); }
        return;
    }

    // Aim for ~16 chunks per thread: coarse enough to keep the atomic cheap, fine enough to balance load.
    const std::size_t chunk = std::max<std::size_t>(1, count / (nThreads * 16));
    std::atomic<std::size_t> next{ 0 };
    std::atomic<bool> failed{ false };
    std::exception_ptr error;
    std::mutex errorMutex;

    const auto worker = [&]() {
        while (!failed.load(std::memory_order_relaxed)) {
            const std::size_t first = next.fetch_add(chunk, std::memory_order_relaxed);
            if (first >= count) { return; }
            const std::size_t last = std::min(first + chunk, count);
            try {
                for (std::size_t ii = first; ii < last; ++ii) { fn(ii); }
            }
            catch (...) {
                std::lock_guard lock(errorMutex);
                if (!error) { error = std::current_exception(); }
                failed.store(true, std::memory_order_relaxed);
                return;
            }
        }
    };

    {
        std::vector<std::jthread> threads;
        threads.reserve(nThreads - 1);
        for (std::size_t ii = 1; ii < nThreads; ++ii) { threads.emplace_back(worker); }
        worker();
    } // jthreads join here

    if (error) { std::rethrow_exception(error); }
}

} // namespace utilities
} // namespace astrea
```



/**
 * @file parallel.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Minimal dependency-free parallel_for built on std::jthread.
 * @date 2026-12-03
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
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

/**
 * @brief Run fn(i) for every i in [0, count) across all hardware threads.
 *
 * Indices are handed out dynamically in small chunks, so uneven per-index cost balances itself.
 * Unlike std::execution::par, this is always parallel: libstdc++ silently runs the parallel
 * policies serially unless TBB is linked.
 *
 * fn must be safe to call concurrently for distinct indices. The first exception thrown by fn is
 * rethrown on the calling thread after all workers have stopped.
 *
 * @tparam Fn Callable taking a std::size_t index.
 * @param count Number of indices to process.
 * @param fn The work to run for each index.
 * @param maxThreads Upper bound on worker threads (0 = hardware concurrency).
 */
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

/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <atomic>
#include <chrono>
#include <mutex>
#include <set>
#include <stdexcept>
#include <thread>
#include <vector>

#include <gtest/gtest.h>

#include <utilities/parallel.hpp>

using namespace astrea::utilities;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(ParallelForTest, VisitsEveryIndexExactlyOnce)
{
    constexpr std::size_t N = 10007;
    std::vector<std::atomic<int>> hits(N);
    parallel_for(N, [&](std::size_t ii) { hits[ii].fetch_add(1); });
    for (const auto& hit : hits) { ASSERT_EQ(hit.load(), 1); }
}

TEST(ParallelForTest, EmptyRangeDoesNothing)
{
    std::atomic<int> calls{ 0 };
    parallel_for(0, [&](std::size_t) { calls.fetch_add(1); });
    ASSERT_EQ(calls.load(), 0);
}

TEST(ParallelForTest, UsesMultipleThreads)
{
    if (std::thread::hardware_concurrency() < 2) { GTEST_SKIP() << "Single-core machine"; }
    std::mutex mutex;
    std::set<std::thread::id> ids;
    parallel_for(256, [&](std::size_t) {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        std::lock_guard lock(mutex);
        ids.insert(std::this_thread::get_id());
    });
    ASSERT_GT(ids.size(), 1u);
}

TEST(ParallelForTest, RethrowsWorkerException)
{
    ASSERT_THROW(
        parallel_for(1000, [](std::size_t ii) {
            if (ii == 500) { throw std::runtime_error("boom"); }
        }),
        std::runtime_error
    );
}

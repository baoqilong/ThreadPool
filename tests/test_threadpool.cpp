#include "../include/ThreadPool.h"
#include <gtest/gtest.h>
#include <atomic>
#include <vector>

TEST(ThreadPoolTest, ConcurrentIncrement) {
    ThreadPool pool(8);
    const int tasks = 1000;
    std::atomic<int> counter{0};
    std::vector<std::future<void>> futures;
    for (int i = 0; i < tasks; ++i) {
        futures.emplace_back(pool.enqueue([&counter]() {
            counter.fetch_add(1, std::memory_order_relaxed);
        }));
    }
    for (auto &f : futures) f.get();
    EXPECT_EQ(counter.load(), tasks);
}

TEST(ThreadPoolTest, ReturnValue) {
    ThreadPool pool(4);
    auto fut = pool.enqueue([](int a, int b) { return a + b; }, 2, 3);
    EXPECT_EQ(fut.get(), 5);
}

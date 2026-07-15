#include <gtest/gtest.h>
#include "llme/thread_pool.h"
#include <atomic>

using namespace llme;

TEST(ThreadPoolTest, SimpleEnqueue) {
    ThreadPool pool(2);
    std::atomic<int> result(0);
    pool.enqueue([&result] { result = 42; });
    while (result != 42) {
        this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT_EQ(result.load(), 42);
}

TEST(ThreadPoolTest, MultipleTasks) {
    ThreadPool pool(4);
    std::atomic<int> counter(0);
    for (int i = 0; i < 10; ++i) {
        pool.enqueue([&counter] { counter++; });
    }
    while (counter < 10) {
        this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT_EQ(counter.load(), 10);
}

TEST(ThreadPoolTest, VoidTask) {
    ThreadPool pool(2);
    std::atomic<bool> run(false);
    pool.enqueue([&run] { run = true; });
    while (!run) {
        this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT_TRUE(run.load());
}

TEST(ThreadPoolTest, DestroyPool) {
    EXPECT_NO_THROW({
        ThreadPool pool(2);
    });
}

TEST(ThreadPoolTest, ConcurrentAccess) {
    ThreadPool pool(2);
    std::atomic<int> counter(0);
    for (int i = 0; i < 100; ++i) {
        pool.enqueue([&counter] {
            counter++;
        });
    }
    while (counter < 100) {
        this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    EXPECT_EQ(counter.load(), 100);
}

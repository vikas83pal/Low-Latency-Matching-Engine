#include <gtest/gtest.h>
#include "llme/thread_safe_queue.h"
#include <vector>

using namespace llme;

TEST(QueueTest, PushPop) {
    ThreadSafeQueue<int> q;
    q.push(1);
    q.push(2);
    EXPECT_EQ(q.size(), 2);
    int val = 0;
    EXPECT_TRUE(q.try_pop(val));
    EXPECT_EQ(val, 1);
    EXPECT_TRUE(q.try_pop(val));
    EXPECT_EQ(val, 2);
    EXPECT_FALSE(q.try_pop(val));
}

TEST(QueueTest, WaitAndPop) {
    ThreadSafeQueue<int> q;
    Thread t([&q] {
        this_thread::sleep_for(std::chrono::milliseconds(10));
        q.push(42);
    });

    int val = 0;
    q.wait_and_pop(val);
    EXPECT_EQ(val, 42);
    if (t.joinable()) t.join();
}

TEST(QueueTest, EmptySize) {
    ThreadSafeQueue<int> q;
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0);
    q.push(5);
    EXPECT_FALSE(q.empty());
    EXPECT_EQ(q.size(), 1);
}

TEST(QueueTest, ThreadSafety) {
    ThreadSafeQueue<int> q;
    std::vector<Thread> producers;
    for (int i = 0; i < 5; ++i) {
        producers.emplace_back(Thread([&q, i] {
            q.push(i);
        }));
    }

    for (auto& t : producers) {
        t.join();
    }

    EXPECT_EQ(q.size(), 5);
}

TEST(QueueTest, TryPopEmpty) {
    ThreadSafeQueue<int> q;
    int val = -1;
    EXPECT_FALSE(q.try_pop(val));
    EXPECT_EQ(val, -1);
}

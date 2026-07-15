#pragma once
#include "llme/sync.h"
#include <vector>
#include <queue>
#include <functional>

namespace llme {

/**
 * @class ThreadPool
 * @brief Lightweight thread pool for executing background tasks.
 */
class ThreadPool {
public:
    explicit ThreadPool(size_t threads) : stop_(false) {
        for (size_t i = 0; i < threads; ++i) {
            workers_.emplace_back([this] {
                while (true) {
                    std::function<void()> task;
                    {
                        UniqueLock lock(queueMutex_);
                        condition_.wait(lock, [this] { return stop_ || !tasks_.empty(); });
                        if (stop_ && tasks_.empty()) return;
                        task = std::move(tasks_.front());
                        tasks_.pop();
                    }
                    task();
                }
            });
        }
    }

    void enqueue(std::function<void()> task) {
        {
            UniqueLock lock(queueMutex_);
            if (stop_) throw std::runtime_error("enqueue on stopped ThreadPool");
            tasks_.push(std::move(task));
        }
        condition_.notify_one();
    }

    ~ThreadPool() {
        {
            UniqueLock lock(queueMutex_);
            stop_ = true;
        }
        condition_.notify_all();
        for (Thread& worker : workers_) {
            if (worker.joinable()) worker.join();
        }
    }

private:
    std::vector<Thread> workers_;
    std::queue<std::function<void()>> tasks_;
    Mutex queueMutex_;
    ConditionVariable condition_;
    bool stop_;
};

} // namespace llme

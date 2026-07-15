#pragma once
#include "llme/sync.h"
#include <queue>

namespace llme {

/**
 * @class ThreadSafeQueue
 * @brief Thread-safe FIFO queue for producer-consumer pipelines.
 */
template <typename T>
class ThreadSafeQueue {
public:
    ThreadSafeQueue() = default;

    void push(T value) {
        LockGuard lock(mutex_);
        (void)lock;
        queue_.push(std::move(value));
        cond_.notify_one();
    }

    bool try_pop(T& value) {
        LockGuard lock(mutex_);
        (void)lock;
        if (queue_.empty()) {
            return false;
        }
        value = std::move(queue_.front());
        queue_.pop();
        return true;
    }

    void wait_and_pop(T& value) {
        UniqueLock lock(mutex_);
        cond_.wait(lock, [this] { return !queue_.empty(); });
        value = std::move(queue_.front());
        queue_.pop();
    }

    size_t size() const {
        LockGuard lock(mutex_);
        (void)lock;
        return queue_.size();
    }

    bool empty() const {
        LockGuard lock(mutex_);
        (void)lock;
        return queue_.empty();
    }

private:
    mutable Mutex mutex_;
    std::queue<T> queue_;
    ConditionVariable cond_;
};

} // namespace llme

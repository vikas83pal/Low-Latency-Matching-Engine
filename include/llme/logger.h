#pragma once
#include "llme/thread_safe_queue.h"
#include "llme/sync.h"
#include <string>
#include <atomic>
#include <iostream>

namespace llme {

/**
 * @class Logger
 * @brief Thread-safe async logger using a background thread.
 */
class Logger {
public:
    static Logger& instance() {
        static Logger inst;
        return inst;
    }

    void log(std::string msg) {
        if (enabled_) {
            queue_.push(std::move(msg));
        }
    }

    void start() {
        if (running_) return;
        running_ = true;
        thread_ = Thread([this] {
            std::string msg;
            while (running_ || !queue_.empty()) {
                if (queue_.try_pop(msg)) {
                    LockGuard lock(stdoutMutex_);
                    (void)lock;
                    std::cout << "[LOG] " << msg << std::endl;
                } else {
                    this_thread::sleep_for(std::chrono::milliseconds(1));
                }
            }
        });
    }

    void stop() {
        if (!running_) return;
        running_ = false;
        if (thread_.joinable()) {
            thread_.join();
        }
    }

    void setEnabled(bool enabled) {
        enabled_ = enabled;
    }

private:
    Logger() : running_(false), enabled_(true) {}
    ~Logger() { stop(); }

    ThreadSafeQueue<std::string> queue_;
    Thread thread_;
    std::atomic<bool> running_;
    std::atomic<bool> enabled_;
    Mutex stdoutMutex_;
};

} // namespace llme

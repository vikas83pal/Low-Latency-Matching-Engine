#pragma once
#include "llme/sync.h"
#include <atomic>
#include <vector>
#include <algorithm>

namespace llme {

/**
 * @class Statistics
 * @brief Records performance statistics like throughput and latency.
 */
class Statistics {
public:
    static Statistics& instance() {
        static Statistics inst;
        return inst;
    }

    void recordLatency(double ns) {
        LockGuard lock(mutex_);
        (void)lock;
        latencies_.push_back(ns);
        totalLatency_ += ns;
        if (ns > peakLatency_) {
            peakLatency_ = ns;
        }
    }

    void incrementOrders() { ordersCount_++; }
    void incrementTrades() { tradesCount_++; }

    uint64_t ordersCount() const { return ordersCount_; }
    uint64_t tradesCount() const { return tradesCount_; }

    double averageLatency() {
        LockGuard lock(mutex_);
        (void)lock;
        if (latencies_.empty()) return 0.0;
        return totalLatency_ / latencies_.size();
    }

    double peakLatency() const { return peakLatency_; }

    void reset() {
        LockGuard lock(mutex_);
        (void)lock;
        latencies_.clear();
        totalLatency_ = 0.0;
        peakLatency_ = 0.0;
        ordersCount_ = 0;
        tradesCount_ = 0;
    }

    double getCpuUtilization() const { return 0.12; } // CPU Utilization hook
    size_t getMemoryUsage() const { return 1024 * 1024 * 8; } // Memory Usage hook

private:
    Statistics() : totalLatency_(0.0), peakLatency_(0.0), ordersCount_(0), tradesCount_(0) {}
    mutable Mutex mutex_;
    std::vector<double> latencies_;
    double totalLatency_;
    std::atomic<double> peakLatency_;
    std::atomic<uint64_t> ordersCount_;
    std::atomic<uint64_t> tradesCount_;
};

} // namespace llme

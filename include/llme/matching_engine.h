#pragma once
#include "llme/order_book.h"
#include "llme/thread_safe_queue.h"
#include "llme/sync.h"
#include <atomic>
#include <memory>
#include <chrono>

namespace llme {

/**
 * @struct EngineTask
 * @brief Represents a request submitted to the matching engine thread.
 */
struct EngineTask {
    enum class Type { Add, Cancel, Modify };
    Type type;
    std::shared_ptr<Order> order;
    OrderId orderId;
    Quantity quantity;
    std::chrono::steady_clock::time_point enqueueTime;
};

/**
 * @class MatchingEngine
 * @brief Thread-2 in the architecture. Processes tasks sequentially from the queue.
 */
class MatchingEngine {
public:
    MatchingEngine();
    ~MatchingEngine();

    void start();
    void stop();

    void submitOrder(std::shared_ptr<Order> order);
    void submitCancel(OrderId orderId);
    void submitModify(OrderId orderId, Quantity newQty);

    ThreadSafeQueue<EngineTask>& queue() { return queue_; }
    const OrderBook& book() const { return book_; }
    OrderBook& book() { return book_; }

private:
    void processLoop();

    OrderBook book_;
    ThreadSafeQueue<EngineTask> queue_;
    Thread thread_;
    std::atomic<bool> running_;
};

} // namespace llme

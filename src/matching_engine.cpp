#include "llme/matching_engine.h"
#include "llme/statistics.h"
#include "llme/logger.h"

namespace llme {

MatchingEngine::MatchingEngine() : running_(false) {}

MatchingEngine::~MatchingEngine() {
    stop();
}

void MatchingEngine::start() {
    if (running_) return;
    running_ = true;
    thread_ = Thread([this] { processLoop(); });
}

void MatchingEngine::stop() {
    if (!running_) return;
    running_ = false;
    // Push dummy task to unblock queue wait
    EngineTask dummy{EngineTask::Type::Cancel, nullptr, 0, 0, std::chrono::steady_clock::now()};
    queue_.push(std::move(dummy));
    if (thread_.joinable()) {
        thread_.join();
    }
}

void MatchingEngine::submitOrder(std::shared_ptr<Order> order) {
    EngineTask task{EngineTask::Type::Add, std::move(order), 0, 0, std::chrono::steady_clock::now()};
    queue_.push(std::move(task));
}

void MatchingEngine::submitCancel(OrderId orderId) {
    EngineTask task{EngineTask::Type::Cancel, nullptr, orderId, 0, std::chrono::steady_clock::now()};
    queue_.push(std::move(task));
}

void MatchingEngine::submitModify(OrderId orderId, Quantity newQty) {
    EngineTask task{EngineTask::Type::Modify, nullptr, orderId, newQty, std::chrono::steady_clock::now()};
    queue_.push(std::move(task));
}

void MatchingEngine::processLoop() {
    EngineTask task;
    while (running_) {
        queue_.wait_and_pop(task);
        if (!running_) break;

        // Skip dummy tasks used for shutdown signal
        if (task.type == EngineTask::Type::Cancel && task.orderId == 0) {
            continue;
        }

        auto startTime = std::chrono::steady_clock::now();
        switch (task.type) {
            case EngineTask::Type::Add:
                if (task.order) {
                    book_.addOrder(task.order);
                    Statistics::instance().incrementOrders();
                    Logger::instance().log("Order Added: " + std::to_string(task.order->id()));
                }
                break;
            case EngineTask::Type::Cancel:
                book_.cancelOrder(task.orderId);
                Logger::instance().log("Order Cancelled: " + std::to_string(task.orderId));
                break;
            case EngineTask::Type::Modify:
                book_.modifyOrder(task.orderId, task.quantity);
                Logger::instance().log("Order Modified: " + std::to_string(task.orderId));
                break;
        }

        auto endTime = std::chrono::steady_clock::now();
        double elapsedNs = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime).count();
        Statistics::instance().recordLatency(elapsedNs);
    }
}

} // namespace llme

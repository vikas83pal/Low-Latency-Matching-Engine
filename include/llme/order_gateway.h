#pragma once
#include "llme/matching_engine.h"
#include "llme/order.h"
#include "llme/validator.h"
#include <memory>
#include <atomic>

namespace llme {

/**
 * @class OrderGateway
 * @brief Thread-1 in the architecture. Receives orders from external sources/tests.
 */
class OrderGateway {
public:
    OrderGateway(MatchingEngine& engine);
    ~OrderGateway();

    void start();
    void stop();

    bool receiveOrder(OrderId id, Side side, Price price, Quantity qty);
    bool receiveCancel(OrderId id);
    bool receiveModify(OrderId id, Quantity newQty);

private:
    MatchingEngine& engine_;
    std::atomic<bool> running_;
};

} // namespace llme

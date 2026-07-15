#pragma once
#include "llme/order.h"
#include <memory>

namespace llme {

/**
 * @class Validator
 * @brief Validates incoming orders for constraints (positive price, quantity, etc.).
 */
class Validator {
public:
    static bool validate(const std::shared_ptr<Order>& order) {
        if (!order) return false;
        if (order->id() == 0) return false;
        if (order->qty() == 0) return false;
        if (order->price() <= 0.0) return false;
        return true;
    }
};

} // namespace llme

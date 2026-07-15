#pragma once
#include "llme/types.h"

namespace llme {

/**
 * @class Order
 * @brief Represents a limit order in the matching engine.
 */
class Order {
public:
    Order(OrderId id, Side side, Price price, Quantity qty)
        : id_(id), side_(side), price_(price), qty_(qty), remainingQty_(qty), status_(OrderStatus::New) {
        timestamp_ = std::chrono::steady_clock::now();
    }

    OrderId id() const { return id_; }
    Side side() const { return side_; }
    Price price() const { return price_; }
    Quantity qty() const { return qty_; }
    Quantity remainingQty() const { return remainingQty_; }
    OrderStatus status() const { return status_; }
    Timestamp timestamp() const { return timestamp_; }

    void fill(Quantity q) {
        if (q >= remainingQty_) {
            remainingQty_ = 0;
            status_ = OrderStatus::Filled;
        } else {
            remainingQty_ -= q;
            status_ = OrderStatus::PartiallyFilled;
        }
    }

    void cancel() {
        remainingQty_ = 0;
        status_ = OrderStatus::Cancelled;
    }

    void modify(Quantity newQty) {
        remainingQty_ = newQty;
    }

private:
    OrderId id_;
    Side side_;
    Price price_;
    Quantity qty_;
    Quantity remainingQty_;
    OrderStatus status_;
    Timestamp timestamp_;
};

} // namespace llme

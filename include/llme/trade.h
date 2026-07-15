#pragma once
#include "llme/types.h"

namespace llme {

/**
 * @class Trade
 * @brief Represents a completed trade event between a buyer and a seller.
 */
class Trade {
public:
    Trade(uint64_t tradeId, OrderId buyId, OrderId sellId, Price price, Quantity qty)
        : tradeId_(tradeId), buyId_(buyId), sellId_(sellId), price_(price), qty_(qty) {
        timestamp_ = std::chrono::steady_clock::now();
    }

    uint64_t tradeId() const { return tradeId_; }
    OrderId buyId() const { return buyId_; }
    OrderId sellId() const { return sellId_; }
    Price price() const { return price_; }
    Quantity qty() const { return qty_; }
    Timestamp timestamp() const { return timestamp_; }

private:
    uint64_t tradeId_;
    OrderId buyId_;
    OrderId sellId_;
    Price price_;
    Quantity qty_;
    Timestamp timestamp_;
};

} // namespace llme

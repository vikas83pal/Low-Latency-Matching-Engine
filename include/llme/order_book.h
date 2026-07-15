#pragma once
#include "llme/order.h"
#include "llme/trade.h"
#include <map>
#include <list>
#include <memory>
#include <unordered_map>
#include <vector>


namespace llme {

/**
 * @class OrderBook
 * @brief Manages limit order books with price-time priority matching.
 */
class OrderBook {
public:
    OrderBook();

    std::vector<Trade> addOrder(std::shared_ptr<Order> order);
    bool cancelOrder(OrderId orderId);
    bool modifyOrder(OrderId orderId, Quantity newQty);

    Optional<Price> bestBid() const;
    Optional<Price> bestAsk() const;

    const std::vector<Trade>& trades() const { return trades_; }
    std::shared_ptr<Order> getOrder(OrderId orderId) const;

    size_t size() const { return lookup_.size(); }
    size_t buySize() const;
    size_t sellSize() const;

private:
    using OrderList = std::list<std::shared_ptr<Order>>;

    std::map<Price, OrderList, std::greater<Price>> bids_;
    std::map<Price, OrderList> asks_;
    std::unordered_map<OrderId, std::shared_ptr<Order>> lookup_;
    std::vector<Trade> trades_;
    uint64_t tradeIdCounter_ = 1;

    std::vector<Trade> match(std::shared_ptr<Order> order);
    void insert(std::shared_ptr<Order> order);
    void remove(std::shared_ptr<Order> order);
};

} // namespace llme

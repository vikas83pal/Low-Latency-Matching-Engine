#include "llme/order_book.h"
#include "llme/statistics.h"
#include "llme/logger.h"
#include "llme/utility.h"
#include <algorithm>

namespace llme {

OrderBook::OrderBook() = default;

std::vector<Trade> OrderBook::addOrder(std::shared_ptr<Order> order) {
    lookup_[order->id()] = order;
    auto matchedTrades = match(order);
    if (order->remainingQty() > 0 && order->status() != OrderStatus::Cancelled) {
        insert(order);
    } else {
        if (order->status() == OrderStatus::Filled) {
            lookup_.erase(order->id());
        }
    }
    return matchedTrades;
}

bool OrderBook::cancelOrder(OrderId orderId) {
    auto it = lookup_.find(orderId);
    if (it == lookup_.end()) return false;
    auto order = it->second;
    if (order->status() == OrderStatus::Filled || order->status() == OrderStatus::Cancelled) {
        return false;
    }
    order->cancel();
    remove(order);
    lookup_.erase(it);
    return true;
}

bool OrderBook::modifyOrder(OrderId orderId, Quantity newQty) {
    auto it = lookup_.find(orderId);
    if (it == lookup_.end()) return false;
    auto order = it->second;
    if (order->status() == OrderStatus::Filled || order->status() == OrderStatus::Cancelled) {
        return false;
    }

    if (newQty <= order->remainingQty()) {
        order->modify(newQty);
        if (newQty == 0) {
            order->cancel();
            remove(order);
            lookup_.erase(it);
        }
        return true;
    }

    // Size increase loses priority
    Side side = order->side();
    Price price = order->price();
    cancelOrder(orderId);

    auto newOrder = std::make_shared<Order>(orderId, side, price, newQty);
    addOrder(newOrder);
    return true;
}

Optional<Price> OrderBook::bestBid() const {
    if (bids_.empty()) return Optional<Price>();
    return bids_.begin()->first;
}

Optional<Price> OrderBook::bestAsk() const {
    if (asks_.empty()) return Optional<Price>();
    return asks_.begin()->first;
}

std::shared_ptr<Order> OrderBook::getOrder(OrderId orderId) const {
    auto it = lookup_.find(orderId);
    if (it == lookup_.end()) return nullptr;
    return it->second;
}

size_t OrderBook::buySize() const {
    size_t total = 0;
    for (auto const& pair : bids_) {
        total += pair.second.size();
    }
    return total;
}

size_t OrderBook::sellSize() const {
    size_t total = 0;
    for (auto const& pair : asks_) {
        total += pair.second.size();
    }
    return total;
}

std::vector<Trade> OrderBook::match(std::shared_ptr<Order> order) {
    std::vector<Trade> matched;
    if (order->side() == Side::Buy) {
        while (!asks_.empty() && order->remainingQty() > 0) {
            auto bestAskIt = asks_.begin();
            Price askPrice = bestAskIt->first;
            if (askPrice > order->price()) break;

            auto& list = bestAskIt->second;
            while (!list.empty() && order->remainingQty() > 0) {
                auto resting = list.front();
                Quantity fillQty = std::min(order->remainingQty(), resting->remainingQty());

                order->fill(fillQty);
                resting->fill(fillQty);

                Trade t(tradeIdCounter_++, order->id(), resting->id(), resting->price(), fillQty);
                matched.push_back(t);
                trades_.push_back(t);
                Statistics::instance().incrementTrades();

                Logger::instance().log("Trade #" + std::to_string(t.tradeId()) + ": Buy " + std::to_string(t.buyId()) + " x Sell " + std::to_string(t.sellId()) + " | Qty: " + std::to_string(t.qty()) + " @ " + Utility::formatPrice(t.price()));

                if (resting->status() == OrderStatus::Filled) {
                    lookup_.erase(resting->id());
                    list.pop_front();
                }
            }
            if (list.empty()) {
                asks_.erase(bestAskIt);
            }
        }
    } else {
        while (!bids_.empty() && order->remainingQty() > 0) {
            auto bestBidIt = bids_.begin();
            Price bidPrice = bestBidIt->first;
            if (bidPrice < order->price()) break;

            auto& list = bestBidIt->second;
            while (!list.empty() && order->remainingQty() > 0) {
                auto resting = list.front();
                Quantity fillQty = std::min(order->remainingQty(), resting->remainingQty());

                order->fill(fillQty);
                resting->fill(fillQty);

                Trade t(tradeIdCounter_++, resting->id(), order->id(), resting->price(), fillQty);
                matched.push_back(t);
                trades_.push_back(t);
                Statistics::instance().incrementTrades();

                Logger::instance().log("Trade #" + std::to_string(t.tradeId()) + ": Buy " + std::to_string(t.buyId()) + " x Sell " + std::to_string(t.sellId()) + " | Qty: " + std::to_string(t.qty()) + " @ " + Utility::formatPrice(t.price()));

                if (resting->status() == OrderStatus::Filled) {
                    lookup_.erase(resting->id());
                    list.pop_front();
                }
            }
            if (list.empty()) {
                bids_.erase(bestBidIt);
            }
        }
    }
    return matched;
}

void OrderBook::insert(std::shared_ptr<Order> order) {
    if (order->side() == Side::Buy) {
        bids_[order->price()].push_back(order);
    } else {
        asks_[order->price()].push_back(order);
    }
}

void OrderBook::remove(std::shared_ptr<Order> order) {
    if (order->side() == Side::Buy) {
        auto it = bids_.find(order->price());
        if (it != bids_.end()) {
            it->second.remove(order);
            if (it->second.empty()) {
                bids_.erase(it);
            }
        }
    } else {
        auto it = asks_.find(order->price());
        if (it != asks_.end()) {
            it->second.remove(order);
            if (it->second.empty()) {
                asks_.erase(it);
            }
        }
    }
}

} // namespace llme

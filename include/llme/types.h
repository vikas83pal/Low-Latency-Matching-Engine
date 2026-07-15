#pragma once

#include <chrono>
#include <cstdint>
#include <string>

namespace llme {

enum class Side { Buy, Sell };
enum class OrderType { Limit };
enum class OrderStatus { New, PartiallyFilled, Filled, Cancelled, Rejected };

using OrderId = uint64_t;
using Price = double;
using Quantity = uint64_t;
using Timestamp = std::chrono::steady_clock::time_point;

inline std::string sideToString(Side s) {
    return s == Side::Buy ? "BUY" : "SELL";
}

inline std::string statusToString(OrderStatus s) {
    switch (s) {
        case OrderStatus::New: return "New";
        case OrderStatus::PartiallyFilled: return "PartiallyFilled";
        case OrderStatus::Filled: return "Filled";
        case OrderStatus::Cancelled: return "Cancelled";
        case OrderStatus::Rejected: return "Rejected";
    }
    return "Unknown";
}

template <typename T>
class Optional {
public:
    Optional() : has_value_(false) {}
    Optional(T val) : val_(val), has_value_(true) {}

    bool has_value() const { return has_value_; }
    const T& value() const { return val_; }
    const T& operator*() const { return val_; }
    bool operator!() const { return !has_value_; }
    explicit operator bool() const { return has_value_; }

private:
    T val_{};
    bool has_value_;
};

constexpr auto nullopt = nullptr;

} // namespace llme


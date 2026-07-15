#include <gtest/gtest.h>
#include "llme/order.h"

using namespace llme;

TEST(OrderTest, Construction) {
    Order o(1, Side::Buy, 100.50, 50);
    EXPECT_EQ(o.id(), 1);
    EXPECT_EQ(o.side(), Side::Buy);
    EXPECT_DOUBLE_EQ(o.price(), 100.50);
    EXPECT_EQ(o.qty(), 50);
    EXPECT_EQ(o.remainingQty(), 50);
    EXPECT_EQ(o.status(), OrderStatus::New);
}

TEST(OrderTest, PartialFill) {
    Order o(1, Side::Buy, 100.50, 50);
    o.fill(20);
    EXPECT_EQ(o.remainingQty(), 30);
    EXPECT_EQ(o.status(), OrderStatus::PartiallyFilled);
}

TEST(OrderTest, FullFill) {
    Order o(1, Side::Buy, 100.50, 50);
    o.fill(50);
    EXPECT_EQ(o.remainingQty(), 0);
    EXPECT_EQ(o.status(), OrderStatus::Filled);
}

TEST(OrderTest, OverFill) {
    Order o(1, Side::Buy, 100.50, 50);
    o.fill(60);
    EXPECT_EQ(o.remainingQty(), 0);
    EXPECT_EQ(o.status(), OrderStatus::Filled);
}

TEST(OrderTest, Cancel) {
    Order o(1, Side::Buy, 100.50, 50);
    o.cancel();
    EXPECT_EQ(o.remainingQty(), 0);
    EXPECT_EQ(o.status(), OrderStatus::Cancelled);
}

TEST(OrderTest, Modify) {
    Order o(1, Side::Buy, 100.50, 50);
    o.modify(30);
    EXPECT_EQ(o.remainingQty(), 30);
}

TEST(OrderTest, SideToString) {
    EXPECT_EQ(sideToString(Side::Buy), "BUY");
    EXPECT_EQ(sideToString(Side::Sell), "SELL");
}

TEST(OrderTest, StatusToString) {
    EXPECT_EQ(statusToString(OrderStatus::New), "New");
    EXPECT_EQ(statusToString(OrderStatus::PartiallyFilled), "PartiallyFilled");
    EXPECT_EQ(statusToString(OrderStatus::Filled), "Filled");
    EXPECT_EQ(statusToString(OrderStatus::Cancelled), "Cancelled");
    EXPECT_EQ(statusToString(OrderStatus::Rejected), "Rejected");
}

TEST(OrderTest, Timestamp) {
    Order o(1, Side::Buy, 100.50, 50);
    auto ts = o.timestamp();
    auto now = std::chrono::steady_clock::now();
    EXPECT_TRUE(ts <= now);
}

TEST(OrderTest, MultipleFills) {
    Order o(1, Side::Buy, 100.50, 100);
    o.fill(30);
    EXPECT_EQ(o.remainingQty(), 70);
    EXPECT_EQ(o.status(), OrderStatus::PartiallyFilled);
    o.fill(40);
    EXPECT_EQ(o.remainingQty(), 30);
    EXPECT_EQ(o.status(), OrderStatus::PartiallyFilled);
    o.fill(30);
    EXPECT_EQ(o.remainingQty(), 0);
    EXPECT_EQ(o.status(), OrderStatus::Filled);
}

#include <gtest/gtest.h>
#include "llme/order_book.h"
#include "llme/statistics.h"
#include "llme/logger.h"

using namespace llme;

class OrderBookTest : public ::testing::Test {
protected:
    void SetUp() override {
        Logger::instance().setEnabled(false);
        Statistics::instance().reset();
    }
    OrderBook book;
};

TEST_F(OrderBookTest, EmptyBook) {
    EXPECT_EQ(book.size(), 0);
    EXPECT_FALSE(book.bestBid().has_value());
    EXPECT_FALSE(book.bestAsk().has_value());
}

TEST_F(OrderBookTest, AddBuyOrder) {
    auto o = std::make_shared<Order>(1, Side::Buy, 100.0, 10);
    book.addOrder(o);
    EXPECT_EQ(book.size(), 1);
    EXPECT_EQ(book.buySize(), 1);
    EXPECT_EQ(book.sellSize(), 0);
    EXPECT_DOUBLE_EQ(*book.bestBid(), 100.0);
}

TEST_F(OrderBookTest, AddSellOrder) {
    auto o = std::make_shared<Order>(1, Side::Sell, 100.0, 10);
    book.addOrder(o);
    EXPECT_EQ(book.size(), 1);
    EXPECT_EQ(book.buySize(), 0);
    EXPECT_EQ(book.sellSize(), 1);
    EXPECT_DOUBLE_EQ(*book.bestAsk(), 100.0);
}

TEST_F(OrderBookTest, AddMultipleBids) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    book.addOrder(std::make_shared<Order>(2, Side::Buy, 101.0, 10));
    EXPECT_EQ(book.size(), 2);
    EXPECT_DOUBLE_EQ(*book.bestBid(), 101.0); // Best bid is highest
}

TEST_F(OrderBookTest, AddMultipleAsks) {
    book.addOrder(std::make_shared<Order>(1, Side::Sell, 100.0, 10));
    book.addOrder(std::make_shared<Order>(2, Side::Sell, 99.0, 10));
    EXPECT_EQ(book.size(), 2);
    EXPECT_DOUBLE_EQ(*book.bestAsk(), 99.0); // Best ask is lowest
}

TEST_F(OrderBookTest, FullMatch) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    auto trades = book.addOrder(std::make_shared<Order>(2, Side::Sell, 100.0, 10));
    EXPECT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].qty(), 10);
    EXPECT_DOUBLE_EQ(trades[0].price(), 100.0);
    EXPECT_EQ(book.size(), 0); // Both filled
}

TEST_F(OrderBookTest, PartialMatchBuyResting) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 15));
    auto trades = book.addOrder(std::make_shared<Order>(2, Side::Sell, 100.0, 10));
    EXPECT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].qty(), 10);
    EXPECT_EQ(book.size(), 1);
    auto resting = book.getOrder(1);
    ASSERT_NE(resting, nullptr);
    EXPECT_EQ(resting->remainingQty(), 5);
}

TEST_F(OrderBookTest, PartialMatchSellResting) {
    book.addOrder(std::make_shared<Order>(1, Side::Sell, 100.0, 15));
    auto trades = book.addOrder(std::make_shared<Order>(2, Side::Buy, 100.0, 10));
    EXPECT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].qty(), 10);
    EXPECT_EQ(book.size(), 1);
    auto resting = book.getOrder(1);
    ASSERT_NE(resting, nullptr);
    EXPECT_EQ(resting->remainingQty(), 5);
}

TEST_F(OrderBookTest, PriceTimePriorityFIFO) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    book.addOrder(std::make_shared<Order>(2, Side::Buy, 100.0, 10));
    // Sell 10, should match order 1 first
    auto trades = book.addOrder(std::make_shared<Order>(3, Side::Sell, 100.0, 10));
    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].buyId(), 1);
    EXPECT_EQ(trades[0].sellId(), 3);
}

TEST_F(OrderBookTest, CancelOrder) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    EXPECT_TRUE(book.cancelOrder(1));
    EXPECT_EQ(book.size(), 0);
}

TEST_F(OrderBookTest, CancelNonExistent) {
    EXPECT_FALSE(book.cancelOrder(999));
}

TEST_F(OrderBookTest, ModifyReduceQty) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    EXPECT_TRUE(book.modifyOrder(1, 5));
    auto o = book.getOrder(1);
    ASSERT_NE(o, nullptr);
    EXPECT_EQ(o->remainingQty(), 5);
}

TEST_F(OrderBookTest, ModifyIncreaseQtyLosesPriority) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    book.addOrder(std::make_shared<Order>(2, Side::Buy, 100.0, 10));
    // Modify 1 to 15 (should lose priority to 2)
    EXPECT_TRUE(book.modifyOrder(1, 15));
    // Match 10, should match 2 first
    auto trades = book.addOrder(std::make_shared<Order>(3, Side::Sell, 100.0, 10));
    ASSERT_EQ(trades.size(), 1);
    EXPECT_EQ(trades[0].buyId(), 2);
}

TEST_F(OrderBookTest, SweepsMultipleLevels) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    book.addOrder(std::make_shared<Order>(2, Side::Buy, 99.0, 10));
    // Sell 15 @ 98.0
    auto trades = book.addOrder(std::make_shared<Order>(3, Side::Sell, 98.0, 15));
    ASSERT_EQ(trades.size(), 2);
    EXPECT_EQ(trades[0].qty(), 10);
    EXPECT_DOUBLE_EQ(trades[0].price(), 100.0);
    EXPECT_EQ(trades[1].qty(), 5);
    EXPECT_DOUBLE_EQ(trades[1].price(), 99.0);
}

TEST_F(OrderBookTest, BestBidAskSelfCorrects) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    EXPECT_DOUBLE_EQ(*book.bestBid(), 100.0);
    book.cancelOrder(1);
    EXPECT_FALSE(book.bestBid().has_value());
}

TEST_F(OrderBookTest, GetOrder) {
    auto o = std::make_shared<Order>(1, Side::Buy, 100.0, 10);
    book.addOrder(o);
    EXPECT_EQ(book.getOrder(1), o);
    EXPECT_EQ(book.getOrder(2), nullptr);
}

TEST_F(OrderBookTest, TradeHistory) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    book.addOrder(std::make_shared<Order>(2, Side::Sell, 100.0, 10));
    EXPECT_EQ(book.trades().size(), 1);
}

TEST_F(OrderBookTest, ModifyNonExistent) {
    EXPECT_FALSE(book.modifyOrder(999, 10));
}

TEST_F(OrderBookTest, NoMatchSelf) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    auto trades = book.addOrder(std::make_shared<Order>(2, Side::Buy, 100.0, 10));
    EXPECT_EQ(trades.size(), 0);
}

TEST_F(OrderBookTest, ModifyToZeroCancels) {
    book.addOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    EXPECT_TRUE(book.modifyOrder(1, 0));
    EXPECT_EQ(book.size(), 0);
}

#include <gtest/gtest.h>
#include "llme/matching_engine.h"
#include "llme/statistics.h"
#include "llme/logger.h"

using namespace llme;

class MatchingEngineTest : public ::testing::Test {
protected:
    void SetUp() override {
        Logger::instance().setEnabled(false);
        Statistics::instance().reset();
    }
};

TEST_F(MatchingEngineTest, StartStop) {
    MatchingEngine engine;
    EXPECT_NO_THROW(engine.start());
    EXPECT_NO_THROW(engine.stop());
}

TEST_F(MatchingEngineTest, SubmitOrderAsync) {
    MatchingEngine engine;
    engine.start();

    auto o = std::make_shared<Order>(1, Side::Buy, 100.0, 10);
    engine.submitOrder(o);

    this_thread::sleep_for(std::chrono::milliseconds(20));

    EXPECT_EQ(engine.book().size(), 1);
    EXPECT_EQ(Statistics::instance().ordersCount(), 1);

    engine.stop();
}

TEST_F(MatchingEngineTest, SubmitCancelAsync) {
    MatchingEngine engine;
    engine.start();

    auto o = std::make_shared<Order>(1, Side::Buy, 100.0, 10);
    engine.submitOrder(o);
    engine.submitCancel(1);

    this_thread::sleep_for(std::chrono::milliseconds(20));

    EXPECT_EQ(engine.book().size(), 0);

    engine.stop();
}

TEST_F(MatchingEngineTest, SubmitModifyAsync) {
    MatchingEngine engine;
    engine.start();

    auto o = std::make_shared<Order>(1, Side::Buy, 100.0, 10);
    engine.submitOrder(o);
    engine.submitModify(1, 5);

    this_thread::sleep_for(std::chrono::milliseconds(20));

    auto ord = engine.book().getOrder(1);
    ASSERT_NE(ord, nullptr);
    EXPECT_EQ(ord->remainingQty(), 5);

    engine.stop();
}

TEST_F(MatchingEngineTest, SubmitAndMatchAsync) {
    MatchingEngine engine;
    engine.start();

    engine.submitOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    engine.submitOrder(std::make_shared<Order>(2, Side::Sell, 100.0, 10));

    this_thread::sleep_for(std::chrono::milliseconds(20));

    EXPECT_EQ(engine.book().size(), 0);
    EXPECT_EQ(Statistics::instance().tradesCount(), 1);

    engine.stop();
}

TEST_F(MatchingEngineTest, StopWhileQueueNotEmpty) {
    MatchingEngine engine;
    engine.submitOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    engine.start();
    this_thread::sleep_for(std::chrono::milliseconds(10));
    engine.stop();
    EXPECT_EQ(engine.book().size(), 1);
}

TEST_F(MatchingEngineTest, StatsReset) {
    Statistics::instance().incrementOrders();
    EXPECT_EQ(Statistics::instance().ordersCount(), 1);
    Statistics::instance().reset();
    EXPECT_EQ(Statistics::instance().ordersCount(), 0);
}

TEST_F(MatchingEngineTest, StatsLatencyRecording) {
    Statistics::instance().recordLatency(100.0);
    Statistics::instance().recordLatency(200.0);
    EXPECT_DOUBLE_EQ(Statistics::instance().averageLatency(), 150.0);
    EXPECT_DOUBLE_EQ(Statistics::instance().peakLatency(), 200.0);
}

TEST_F(MatchingEngineTest, MockHooks) {
    EXPECT_DOUBLE_EQ(Statistics::instance().getCpuUtilization(), 0.12);
    EXPECT_EQ(Statistics::instance().getMemoryUsage(), 1024 * 1024 * 8);
}

TEST_F(MatchingEngineTest, SubmitDuplicateOrders) {
    MatchingEngine engine;
    engine.start();
    engine.submitOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    engine.submitOrder(std::make_shared<Order>(1, Side::Buy, 100.0, 10));
    this_thread::sleep_for(std::chrono::milliseconds(20));
    // The second order should overwrite the lookup, but the size level will have 2 items.
    EXPECT_EQ(engine.book().size(), 1);
    engine.stop();
}

#include <gtest/gtest.h>
#include "llme/validator.h"

using namespace llme;

TEST(ValidatorTest, ValidOrder) {
    auto o = std::make_shared<Order>(1, Side::Buy, 100.0, 10);
    EXPECT_TRUE(Validator::validate(o));
}

TEST(ValidatorTest, NullOrder) {
    EXPECT_FALSE(Validator::validate(nullptr));
}

TEST(ValidatorTest, ZeroId) {
    auto o = std::make_shared<Order>(0, Side::Buy, 100.0, 10);
    EXPECT_FALSE(Validator::validate(o));
}

TEST(ValidatorTest, ZeroQty) {
    auto o = std::make_shared<Order>(1, Side::Buy, 100.0, 0);
    EXPECT_FALSE(Validator::validate(o));
}

TEST(ValidatorTest, ZeroOrNegativePrice) {
    auto o1 = std::make_shared<Order>(1, Side::Buy, 0.0, 10);
    EXPECT_FALSE(Validator::validate(o1));

    auto o2 = std::make_shared<Order>(2, Side::Buy, -50.0, 10);
    EXPECT_FALSE(Validator::validate(o2));
}

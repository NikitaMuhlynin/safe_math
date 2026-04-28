#include <gtest/gtest.h>
#include <stdexcept>
#include <limits>

#include "../include/safe_math/safe_math.hpp"

TEST(SafeMathAddTest, NormalAddition) {
    EXPECT_EQ(SafeMath::add(1, 2), 3);
    EXPECT_EQ(SafeMath::add(0, 0), 0);
    EXPECT_EQ(SafeMath::add(123456, 654321), 777777);
}

TEST(SafeMathAddTest, NegativeNumbers) {
    EXPECT_EQ(SafeMath::add(-1, -2), -3);
    EXPECT_EQ(SafeMath::add(-100, 50), -50);
    EXPECT_EQ(SafeMath::add(50, -100), -50);
}

TEST(SafeMathAddTest, PositiveOverflow) {
    EXPECT_THROW(
        SafeMath::add(std::numeric_limits<long long>::max(), 1),
        std::overflow_error
    );
}

TEST(SafeMathAddTest, NegativeOverflow) {
    EXPECT_THROW(
        SafeMath::add(std::numeric_limits<long long>::min(), -1),
        std::overflow_error
    );
}

TEST(SafeMathAddTest, EdgeCases) {
    EXPECT_EQ(SafeMath::add(std::numeric_limits<long long>::max() - 1, 1),
              std::numeric_limits<long long>::max());
    EXPECT_EQ(SafeMath::add(std::numeric_limits<long long>::min() + 1, -1),
              std::numeric_limits<long long>::min());
}
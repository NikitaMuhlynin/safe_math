#include <gtest/gtest.h>
#include <stdexcept>
#include <limits>

#include "../include/safe_math/safe_math.hpp"

// addition tests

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

// subtract tests

TEST(SafeMathSubTest, NormalSubtract) {
    EXPECT_EQ(SafeMath::subtract(10, 5), 5);
    EXPECT_EQ(SafeMath::subtract(0, 0), 0);
    EXPECT_EQ(SafeMath::subtract(654321, 123456), 530865);
}

TEST(SafeMathSubTest, NegativeNumbers) {
    EXPECT_EQ(SafeMath::subtract(-1, -2), 1);
    EXPECT_EQ(SafeMath::subtract(-100, 50), -150);
    EXPECT_EQ(SafeMath::subtract(50, -100), 150);
}

TEST(SafeMathSubTest, PositiveOverflow) {
    EXPECT_THROW(
        SafeMath::subtract(1, std::numeric_limits<long long>::min()),
        std::overflow_error
    );
}

TEST(SafeMathSubTest, NegativeOverflow) {
    EXPECT_THROW(
        SafeMath::subtract(std::numeric_limits<long long>::min(), 1),
        std::overflow_error
    );
}

TEST(SafeMathSubTest, EdgeCases) {
    EXPECT_EQ(SafeMath::subtract(-1, std::numeric_limits<long long>::min()),
              std::numeric_limits<long long>::max());
    EXPECT_EQ(SafeMath::subtract(-1, std::numeric_limits<long long>::max()),
              std::numeric_limits<long long>::min());
}

// multiplication tests

TEST(SafeMathMulTest, NormalMultiplication) {
    EXPECT_EQ(SafeMath::multiply(6, 7), 42);
    EXPECT_EQ(SafeMath::multiply(6, 0), 0);
    EXPECT_EQ(SafeMath::multiply(0, 7), 0);
}

TEST(SafeMathMulTest, NegativeMultiplication) {
    EXPECT_EQ(SafeMath::multiply(6, -7), -42);
    EXPECT_EQ(SafeMath::multiply(-2, -5), 10);
    EXPECT_EQ(SafeMath::multiply(-6, 0), 0);
}

TEST(SafeMathMulTest, PositiveOverflow) {
    EXPECT_THROW(
        SafeMath::multiply(std::numeric_limits<long long>::max(), 2),
        std::overflow_error
    );
}

TEST(SafeMathMulTest, NegativeOverflow) {
    EXPECT_THROW(
        SafeMath::multiply(std::numeric_limits<long long>::min(), 2),
        std::overflow_error
    );
}

TEST(SafeMathMulTest, EdgeCases) {
    EXPECT_EQ(SafeMath::multiply(std::numeric_limits<long long>::max(), 1),
              std::numeric_limits<long long>::max());
    EXPECT_EQ(SafeMath::multiply(std::numeric_limits<long long>::min(), 1),
              std::numeric_limits<long long>::min());
}

// division tests

TEST(SafeMathDivTest, NormalDivision) {
    EXPECT_EQ(SafeMath::divide(42, 21), 2);
    EXPECT_EQ(SafeMath::divide(15, 3), 5);
    EXPECT_EQ(SafeMath::divide(0, 1), 0);
}

TEST(SafeMathDivTest, NegativeDivision) {
    EXPECT_EQ(SafeMath::divide(-42, 21), -2);
    EXPECT_EQ(SafeMath::divide(15, -3), -5);
    EXPECT_EQ(SafeMath::divide(-1, -1), 1);
}

TEST(SafeMathDivTest, Overflow) {
    EXPECT_THROW(
        SafeMath::divide(std::numeric_limits<long long>::min(), -1),
        std::overflow_error
    );
}

TEST(SafeMathDivTest, DivisionByZero) {
    EXPECT_THROW(
        SafeMath::divide(1, 0), 
        std::invalid_argument
    );
}

TEST(SafeMathDivTest, EdgeCases) {
    EXPECT_EQ(
        SafeMath::divide(std::numeric_limits<long long>::min(), 1),
        std::numeric_limits<long long>::min()
    );
    EXPECT_EQ(
        SafeMath::divide(std::numeric_limits<long long>::max(), 1),
        std::numeric_limits<long long>::max()
    );
}

// power tests

TEST(SafeMathPowTest, NormalPow) {
    EXPECT_EQ(SafeMath::power(2, 10), 1024);
    EXPECT_EQ(SafeMath::power(5, 3), 125);
    EXPECT_EQ(SafeMath::power(18, 2), 324);
}

TEST(SafeMathPowTest, NegativeBasePow) {
    EXPECT_EQ(SafeMath::power(-2, 10), 1024);
    EXPECT_EQ(SafeMath::power(-5, 3), -125);
    EXPECT_EQ(SafeMath::power(-18, 5), -1889568);
}

TEST(SafeMathPowTest, NegativeExponentPow) {
    EXPECT_THROW(
        SafeMath::power(2, -10),
        std::invalid_argument
    );
}

TEST(SafeMathPowTest, Overflow) {
    EXPECT_THROW(
        SafeMath::power(90, 40),
        std::overflow_error
    );
}

TEST(SafeMathPowTest, EdgeCases) {
    EXPECT_EQ(
        SafeMath::power(std::numeric_limits<long long>::max(), 1),
        std::numeric_limits<long long>::max()
    );
    EXPECT_EQ(
        SafeMath::power(std::numeric_limits<long long>::min(), 1),
        std::numeric_limits<long long>::min()
    );
}

// factorial tests

TEST(SafeMathFactTest, NormalFact) {
    EXPECT_EQ(SafeMath::factorial(6), 720);
    EXPECT_EQ(SafeMath::factorial(10), 3628800);
    EXPECT_EQ(SafeMath::factorial(12), 479001600);
}

TEST(SafeMathFactTest, BaseCases) {
    EXPECT_EQ(SafeMath::factorial(0), 1);
    EXPECT_EQ(SafeMath::factorial(1), 1);
    EXPECT_EQ(SafeMath::factorial(2), 2);
}

TEST(SafeMathFactTest, NegativeFact) {
    EXPECT_THROW(
        SafeMath::factorial(-6), 
        std::invalid_argument
    );
}

TEST(SafeMathFactTest, Overflow) {
    EXPECT_THROW(
        SafeMath::factorial(21),
        std::overflow_error
    );
}

TEST(SafeMathFactTest, EdgeCase) {
    EXPECT_EQ(
        SafeMath::factorial(20), 
        2432902008176640000LL
    );
}
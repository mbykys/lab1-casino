#include <gtest/gtest.h>
#include "Bet.hpp"

TEST(NumberBetTest, WinningCondition) {
    NumberBet bet(Money(50), RouletteNumber(17));

    EXPECT_TRUE(bet.isWinning(RouletteNumber(17)));
    EXPECT_FALSE(bet.isWinning(RouletteNumber(18)));
}

TEST(NumberBetTest, PayoutIsCorrect) {
    NumberBet bet(Money(10), RouletteNumber(5));
    EXPECT_EQ(bet.calculatePayout(), Money(360));
}

TEST(NumberBetTest, OutOfBoundsNumberThrows) {
    EXPECT_THROW(NumberBet(Money(100), RouletteNumber(-5)), std::invalid_argument);
    EXPECT_THROW(NumberBet(Money(100), RouletteNumber(37)), std::invalid_argument);
}
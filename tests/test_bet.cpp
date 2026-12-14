#include <gtest/gtest.h>
#include "Bet.hpp"
#include "CasinoErrors.hpp"

TEST(ColorBetTest, RejectsGreenColorWithDomainError) {
    // Arrange
    const Money stake(100);

    // Act & Assert
    EXPECT_THROW(ColorBet(stake, RouletteColor::Green), DomainError);
}

TEST(ColorBetTest, WinsWhenColorMatches) {
    // Arrange
    const ColorBet bet(Money(100), RouletteColor::Red);
    const RouletteNumber redNumber(1);

    // Act
    const bool won = bet.isWinning(redNumber);

    // Assert
    EXPECT_TRUE(won);
}

TEST(ColorBetTest, LosesOnOppositeColorAndZero) {
    // Arrange
    const ColorBet bet(Money(100), RouletteColor::Red);
    const RouletteNumber blackNumber(2);
    const RouletteNumber zero(0);

    // Act
    const bool wonOnBlack = bet.isWinning(blackNumber);
    const bool wonOnZero = bet.isWinning(zero);

    // Assert
    EXPECT_FALSE(wonOnBlack);
    EXPECT_FALSE(wonOnZero);
}

TEST(ColorBetTest, CalculatesTwoToOneTotalPayout) {
    // Arrange
    const ColorBet bet(Money(150), RouletteColor::Black);

    // Act
    const Money payout = bet.calculatePayout();

    // Assert
    EXPECT_EQ(bet.getMoney(), Money(150));
    EXPECT_EQ(payout, Money(300));
}

TEST(NumberBetTest, WinsOnlyOnExactNumber) {
    // Arrange
    const NumberBet bet(Money(50), RouletteNumber(17));
    const RouletteNumber winning(17);
    const RouletteNumber losing(18);

    // Act
    const bool wonOnMatch = bet.isWinning(winning);
    const bool wonOnMiss = bet.isWinning(losing);

    // Assert
    EXPECT_EQ(bet.getChosenNumber(), RouletteNumber(17));
    EXPECT_TRUE(wonOnMatch);
    EXPECT_FALSE(wonOnMiss);
}

TEST(NumberBetTest, CalculatesThirtySixMultiplierTotalPayout) {
    // Arrange
    const NumberBet bet(Money(10), RouletteNumber(5));

    // Act
    const Money payout = bet.calculatePayout();

    // Assert
    EXPECT_EQ(bet.getMoney(), Money(10));
    EXPECT_EQ(payout, Money(360));
}
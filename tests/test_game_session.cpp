#include <gtest/gtest.h>
#include "GameSession.hpp"

TEST(GameSessionTest, ValidRoundUpdatesBalancesAndConservesTotalMoney) {
    // Arrange
    Player player(1, "TestPlayer", Money(1000));
    CasinoBank bank(Money(10000));
    const Table table(Money(10), Money(1000));
    RouletteWheel wheel(42);
    GameSession session(player, bank, table, wheel);
    const ColorBet bet(Money(100), RouletteColor::Red);
    const Money initialTotal = player.getBalance() + bank.getBalance();

    // Act
    auto result = session.playRound(bet);

    // Assert
    ASSERT_TRUE(result.has_value());
    const RoundOutcome& outcome = result.value();
    EXPECT_EQ(player.getBalance() + bank.getBalance(), initialTotal);

    if (outcome.winningNumber.getColor() == RouletteColor::Red) {
        EXPECT_TRUE(outcome.won);
        EXPECT_EQ(outcome.payout, Money(200));
        EXPECT_EQ(player.getBalance(), Money(1100));
        EXPECT_EQ(bank.getBalance(), Money(9900));
    } else {
        EXPECT_FALSE(outcome.won);
        EXPECT_EQ(outcome.payout, Money(0));
        EXPECT_EQ(player.getBalance(), Money(900));
        EXPECT_EQ(bank.getBalance(), Money(10100));
    }
}

TEST(GameSessionTest, ReturnsBetBelowMinErrorWithoutChangingBalances) {
    // Arrange
    Player player(1, "TestPlayer", Money(1000));
    CasinoBank bank(Money(10000));
    const Table table(Money(100), Money(1000));
    RouletteWheel wheel(42);
    GameSession session(player, bank, table, wheel);
    const ColorBet smallBet(Money(50), RouletteColor::Red);

    // Act
    auto result = session.playRound(smallBet);

    // Assert
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), RoundError::BetBelowMin);
    EXPECT_EQ(player.getBalance(), Money(1000));
    EXPECT_EQ(bank.getBalance(), Money(10000));
}

TEST(GameSessionTest, ReturnsBetAboveMaxErrorWithoutChangingBalances) {
    // Arrange
    Player player(1, "TestPlayer", Money(5000));
    CasinoBank bank(Money(10000));
    const Table table(Money(100), Money(1000));
    RouletteWheel wheel(42);
    GameSession session(player, bank, table, wheel);
    const ColorBet hugeBet(Money(1500), RouletteColor::Red);

    // Act
    auto result = session.playRound(hugeBet);

    // Assert
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), RoundError::BetAboveMax);
    EXPECT_EQ(player.getBalance(), Money(5000));
    EXPECT_EQ(bank.getBalance(), Money(10000));
}

TEST(GameSessionTest, ReturnsPlayerInsufficientFundsWithoutChangingBalances) {
    // Arrange
    Player player(1, "PoorPlayer", Money(200));
    CasinoBank bank(Money(10000));
    const Table table(Money(100), Money(1000));
    RouletteWheel wheel(42);
    GameSession session(player, bank, table, wheel);
    const ColorBet bet(Money(500), RouletteColor::Black);

    // Act
    auto result = session.playRound(bet);

    // Assert
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), RoundError::PlayerInsufficientFunds);
    EXPECT_EQ(player.getBalance(), Money(200));
    EXPECT_EQ(bank.getBalance(), Money(10000));
}

TEST(GameSessionTest, ReturnsCasinoInsufficientFundsWithoutChangingBalances) {
    // Arrange
    Player player(1, "HighRoller", Money(5000));
    CasinoBank bank(Money(1000));
    const Table table(Money(10), Money(5000));
    RouletteWheel wheel(42);
    GameSession session(player, bank, table, wheel);
    const NumberBet bet(Money(1000), RouletteNumber(17));

    // Act
    auto result = session.playRound(bet);

    // Assert
    ASSERT_FALSE(result.has_value());
    EXPECT_EQ(result.error(), RoundError::CasinoInsufficientFunds);
    EXPECT_EQ(player.getBalance(), Money(5000));
    EXPECT_EQ(bank.getBalance(), Money(1000));
}
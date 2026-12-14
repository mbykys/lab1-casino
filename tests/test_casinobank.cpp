#include <gtest/gtest.h>
#include "CasinoBank.hpp"
#include "CasinoErrors.hpp"

TEST(CasinoBankTest, InitializesBalanceCorrectly) {
    // Arrange
    const Money initialFunds(10000);

    // Act
    const CasinoBank bank(initialFunds);

    // Assert
    EXPECT_EQ(bank.getBalance(), Money(10000));
}

TEST(CasinoBankTest, DepositIncreasesBalance) {
    // Arrange
    CasinoBank bank(Money(10000));
    const Money incomingBet(500);

    // Act
    bank.deposit(incomingBet);

    // Assert
    EXPECT_EQ(bank.getBalance(), Money(10500));
}

TEST(CasinoBankTest, WithdrawDecreasesBalance) {
    // Arrange
    CasinoBank bank(Money(10000));
    const Money payout(2500);

    // Act
    bank.withdraw(payout);

    // Assert
    EXPECT_EQ(bank.getBalance(), Money(7500));
}

TEST(CasinoBankTest, WithdrawExceedingBalanceThrowsAndKeepsBalanceUnchanged) {
    // Arrange
    CasinoBank bank(Money(1000));
    const Money excessive(1500);

    // Act & Assert
    EXPECT_THROW(bank.withdraw(excessive), InsufficientFundsError);
    EXPECT_EQ(bank.getBalance(), Money(1000));
}   
#include <gtest/gtest.h>
#include "CasinoErrors.hpp"
#include "Player.hpp"

TEST(PlayerTest, InitializesFieldsCorrectly) {
    // Arrange
    const Money initialBalance(1000);

    // Act
    const Player player(1, "Alice", initialBalance);

    // Assert
    EXPECT_EQ(player.getId(), 1);
    EXPECT_EQ(player.getName(), "Alice");
    EXPECT_EQ(player.getBalance(), Money(1000));
}

TEST(PlayerTest, NegativeIdThrowsDomainError) {
    // Arrange
    const Money initialBalance(100);

    // Act & Assert
    EXPECT_THROW(Player(-1, "Alice", initialBalance), DomainError);
}

TEST(PlayerTest, EmptyNameThrowsDomainError) {
    // Arrange
    const Money initialBalance(100);

    // Act & Assert
    EXPECT_THROW(Player(1, "", initialBalance), DomainError);
}

TEST(PlayerTest, DepositIncreasesBalance) {
    // Arrange
    Player player(1, "Bob", Money(500));
    const Money prize(200);

    // Act
    player.deposit(prize);

    // Assert
    EXPECT_EQ(player.getBalance(), Money(700));
}

TEST(PlayerTest, WithdrawDecreasesBalance) {
    // Arrange
    Player player(1, "Charlie", Money(500));
    const Money bet(200);

    // Act
    player.withdraw(bet);

    // Assert
    EXPECT_EQ(player.getBalance(), Money(300));
}

TEST(PlayerTest, WithdrawExceedingBalanceThrowsAndKeepsBalanceUnchanged) {
    // Arrange
    Player player(1, "Dave", Money(100));
    const Money excessive(200);

    // Act & Assert
    EXPECT_THROW(player.withdraw(excessive), InsufficientFundsError);
    EXPECT_EQ(player.getBalance(), Money(100));
}

TEST(PlayerTest, RenameUpdatesNameKeepingId) {
    // Arrange
    Player player(1, "OldName", Money(500));

    // Act
    player.rename("NewName");

    // Assert
    EXPECT_EQ(player.getId(), 1);
    EXPECT_EQ(player.getName(), "NewName");
}

TEST(PlayerTest, RenameToEmptyThrowsAndKeepsOldName) {
    // Arrange
    Player player(1, "ValidName", Money(500));

    // Act & Assert
    EXPECT_THROW(player.rename(""), DomainError);
    EXPECT_EQ(player.getName(), "ValidName");
}

TEST(PlayerTest, EntityEqualityDependsOnlyOnId) {
    // Arrange
    const Player first(1, "Alice", Money(1000));
    const Player sameIdDifferentState(1, "AliceRenamed", Money(500));
    const Player differentIdSameState(2, "Alice", Money(1000));

    // Act & Assert
    EXPECT_EQ(first, sameIdDifferentState);
    EXPECT_NE(first, differentIdSameState);
}
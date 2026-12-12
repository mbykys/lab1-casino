#include <gtest/gtest.h>
#include "Player.hpp"

TEST(PlayerTest, Initialization) {
    Player p(1, "Alice", Money(1000));
    EXPECT_EQ(p.getId(), 1);
    EXPECT_EQ(p.getName(), "Alice");
    EXPECT_EQ(p.getBalance(), Money(1000));
}

TEST(PlayerTest, InvalidIdOrEmptyNameThrows) {
    EXPECT_THROW(Player(-1, "Alice", Money(100)), std::invalid_argument);
    EXPECT_THROW(Player(1, "", Money(100)), std::invalid_argument);
}

TEST(PlayerTest, DepositIncreasesBalance) {
    Player p(1, "Bob", Money(500));
    p.deposit(Money(200));
    EXPECT_EQ(p.getBalance(), Money(700));
}

TEST(PlayerTest, WithdrawDecreasesBalance) {
    Player p(1, "Charlie", Money(500));
    p.withdraw(Money(200));
    EXPECT_EQ(p.getBalance(), Money(300));
}

TEST(PlayerTest, WithdrawThrowsWhenInsufficientFunds) {
    Player p(1, "Dave", Money(100));
    EXPECT_THROW(p.withdraw(Money(200)), std::invalid_argument);
}

TEST(PlayerTest, RenameMutatesStateKeepingId) {
    Player p(1, "OldName", Money(500));
    p.rename("NewName");
    EXPECT_EQ(p.getId(), 1);
    EXPECT_EQ(p.getName(), "NewName");
    EXPECT_THROW(p.rename(""), std::invalid_argument);
}

TEST(PlayerTest, EqualityIsBasedOnlyOnId) {
    Player p1(1, "Alice", Money(1000));
    Player p2(1, "AliceUpdated", Money(500));
    Player p3(2, "Alice", Money(1000));

    EXPECT_EQ(p1, p2);
    EXPECT_NE(p1, p3);
}
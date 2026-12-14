#include <gtest/gtest.h>
#include "CasinoErrors.hpp"
#include "Table.hpp"

TEST(TableTest, StoresMinAndMaxLimits) {
    // Arrange
    const Money minBet(100);
    const Money maxBet(10000);

    // Act
    const Table table(minBet, maxBet);

    // Assert
    EXPECT_EQ(table.getMinBet(), Money(100));
    EXPECT_EQ(table.getMaxBet(), Money(10000));
}

TEST(TableTest, MinGreaterThanMaxThrowsDomainError) {
    // Arrange
    const Money minBet(5000);
    const Money maxBet(100);

    // Act & Assert
    EXPECT_THROW(Table(minBet, maxBet), DomainError);
}

TEST(TableTest, ValidateBetAcceptsBoundaryAndInnerValues) {
    // Arrange
    const Table table(Money(100), Money(1000));

    // Act & Assert
    EXPECT_NO_THROW(table.validateBet(Money(100)));
    EXPECT_NO_THROW(table.validateBet(Money(500)));
    EXPECT_NO_THROW(table.validateBet(Money(1000)));
}

TEST(TableTest, ValidateBetBelowMinThrowsBetLimitError) {
    // Arrange
    const Table table(Money(100), Money(1000));
    const Money tooSmall(50);

    // Act & Assert
    EXPECT_THROW(table.validateBet(tooSmall), BetLimitError);
}

TEST(TableTest, ValidateBetAboveMaxThrowsBetLimitError) {
    // Arrange
    const Table table(Money(100), Money(1000));
    const Money tooLarge(1500);

    // Act & Assert
    EXPECT_THROW(table.validateBet(tooLarge), BetLimitError);
}
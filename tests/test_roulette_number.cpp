#include <gtest/gtest.h>
#include "CasinoErrors.hpp"
#include "RouletteNumber.hpp"

TEST(RouletteNumberTest, ZeroIsGreen) {
    // Arrange & Act
    const RouletteNumber zero(0);

    // Assert
    EXPECT_EQ(zero.getValue(), 0);
    EXPECT_EQ(zero.getColor(), RouletteColor::Green);
}

TEST(RouletteNumberTest, RedNumbersAcrossRangesHaveRedColor) {
    // Arrange & Act
    const RouletteNumber n1(1);
    const RouletteNumber n12(12);
    const RouletteNumber n19(19);
    const RouletteNumber n32(32);

    // Assert
    EXPECT_EQ(n1.getColor(), RouletteColor::Red);
    EXPECT_EQ(n12.getColor(), RouletteColor::Red);
    EXPECT_EQ(n19.getColor(), RouletteColor::Red);
    EXPECT_EQ(n32.getColor(), RouletteColor::Red);
}

TEST(RouletteNumberTest, BlackNumbersAcrossRangesHaveBlackColor) {
    // Arrange & Act
    const RouletteNumber n2(2);
    const RouletteNumber n11(11);
    const RouletteNumber n20(20);
    const RouletteNumber n29(29);

    // Assert
    EXPECT_EQ(n2.getColor(), RouletteColor::Black);
    EXPECT_EQ(n11.getColor(), RouletteColor::Black);
    EXPECT_EQ(n20.getColor(), RouletteColor::Black);
    EXPECT_EQ(n29.getColor(), RouletteColor::Black);
}

TEST(RouletteNumberTest, NegativeValueThrowsDomainError) {
    // Arrange
    constexpr int belowMin = -1;

    // Act & Assert
    EXPECT_THROW(RouletteNumber{belowMin}, DomainError);
}

TEST(RouletteNumberTest, ValueAbove36ThrowsDomainError) {
    // Arrange
    constexpr int aboveMax = 37;

    // Act & Assert
    EXPECT_THROW(RouletteNumber{aboveMax}, DomainError);
}

TEST(RouletteNumberTest, ComparesByValue) {
    // Arrange
    const RouletteNumber a(17);
    const RouletteNumber b(17);
    const RouletteNumber c(18);

    // Act & Assert
    EXPECT_EQ(a, b);
    EXPECT_NE(a, c);
}
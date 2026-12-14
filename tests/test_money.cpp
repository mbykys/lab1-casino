#include <gtest/gtest.h>
#include <sstream>
#include "CasinoErrors.hpp"
#include "Money.hpp"

TEST(MoneyTest, StoresInitialAmount) {
    // Arrange & Act
    const Money money(100);

    // Assert
    EXPECT_EQ(money.getAmount(), 100);
}

TEST(MoneyTest, DefaultConstructorCreatesZero) {
    // Arrange & Act
    const Money money;

    // Assert
    EXPECT_EQ(money, Money(0));
}

TEST(MoneyTest, NegativeInitialAmountThrowsDomainError) {
    // Arrange
    constexpr int negativeAmount = -50;

    // Act & Assert
    EXPECT_THROW(Money{negativeAmount}, DomainError);
}

TEST(MoneyTest, ComparesByValue) {
    // Arrange
    const Money a(100);
    const Money b(100);
    const Money c(200);

    // Act & Assert
    EXPECT_EQ(a, b);
    EXPECT_NE(a, c);
    EXPECT_LT(a, c);
    EXPECT_GT(c, a);
}

TEST(MoneyTest, AdditionReturnsNewObjectWithoutMutatingOperands) {
    // Arrange
    const Money left(100);
    const Money right(50);

    // Act
    const Money sum = left + right;

    // Assert
    EXPECT_EQ(sum, Money(150));
    EXPECT_EQ(left, Money(100));
    EXPECT_EQ(right, Money(50));
}

TEST(MoneyTest, SubtractionReturnsNewObjectWithoutMutatingOperands) {
    // Arrange
    const Money initial(100);
    const Money deduction(40);

    // Act
    const Money result = initial - deduction;

    // Assert
    EXPECT_EQ(result, Money(60));
    EXPECT_EQ(initial, Money(100));
    EXPECT_EQ(deduction, Money(40));
}

TEST(MoneyTest, SubtractionBelowZeroThrowsDomainError) {
    // Arrange
    const Money balance(50);
    const Money excessive(100);

    // Act & Assert
    EXPECT_THROW((void)(balance - excessive), DomainError);
    EXPECT_EQ(balance, Money(50));
}

TEST(MoneyTest, MultiplicationReturnsNewObject) {
    // Arrange
    const Money bet(50);

    // Act
    const Money payout = bet * 36;

    // Assert
    EXPECT_EQ(payout, Money(1800));
    EXPECT_EQ(bet, Money(50));
}

TEST(MoneyTest, MultiplicationByNegativeThrowsDomainError) {
    // Arrange
    const Money bet(50);

    // Act & Assert
    EXPECT_THROW((void)(bet * -2), DomainError);
}

TEST(MoneyTest, StreamOutputFormatsAmount) {
    // Arrange
    const Money amount(750);
    std::ostringstream out;

    // Act
    out << amount;

    // Assert
    EXPECT_EQ(out.str(), "750");
}
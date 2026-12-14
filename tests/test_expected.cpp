#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <string>
#include "CasinoErrors.hpp"
#include "Expected.hpp"

TEST(ExpectedTest, HoldsValueAndConvertsToTrue) {
    // Arrange & Act
    const Expected<int, std::string> result(42);

    // Assert
    EXPECT_TRUE(result.has_value());
    EXPECT_TRUE(static_cast<bool>(result));
    EXPECT_EQ(result.value(), 42);
}

TEST(ExpectedTest, HoldsErrorAndConvertsToFalse) {
    // Arrange & Act
    const Expected<int, std::string> result(std::string("failed"));

    // Assert
    EXPECT_FALSE(result.has_value());
    EXPECT_FALSE(static_cast<bool>(result));
    EXPECT_EQ(result.error(), "failed");
}

TEST(ExpectedTest, AccessingErrorWhenHoldingValueThrowsLogicError) {
    // Arrange
    const Expected<int, std::string> result(10);

    // Act & Assert
    EXPECT_THROW((void)result.error(), std::logic_error);
}

TEST(ExpectedTest, AccessingValueWhenHoldingErrorThrowsLogicError) {
    // Arrange
    const Expected<int, std::string> result(std::string("err"));

    // Act & Assert
    EXPECT_THROW((void)result.value(), std::logic_error);
}

TEST(ExpectedTest, ValueOrReturnsStoredValueWhenPresent) {
    // Arrange
    const Expected<int, std::string> result(77);

    // Act
    const int extracted = result.value_or(-1);

    // Assert
    EXPECT_EQ(extracted, 77);
}

TEST(ExpectedTest, ValueOrReturnsDefaultWhenHoldingError) {
    // Arrange
    const Expected<int, std::string> result(std::string("err"));

    // Act
    const int extracted = result.value_or(-1);

    // Assert
    EXPECT_EQ(extracted, -1);
}

TEST(ExpectedTest, SupportsMoveOnlyValueTypes) {
    // Arrange
    auto ptr = std::make_unique<int>(99);
    Expected<std::unique_ptr<int>, std::string> result(std::move(ptr));

    // Act
    auto extracted = std::move(result).value();

    // Assert
    ASSERT_NE(extracted, nullptr);
    EXPECT_EQ(*extracted, 99);
}

TEST(CasinoErrorsTest, DerivedErrorsAreCatchableThroughBaseHierarchy) {
    // Arrange
    bool caughtAsRuleViolation = false;
    bool caughtAsCasinoError = false;
    std::string capturedMessage;

    // Act
    try {
        throw BetLimitError("Ставка вне лимитов");
    } catch (const RuleViolationError& e) {
        caughtAsRuleViolation = true;
        capturedMessage = e.what();
    }

    try {
        throw JournalIoError("Файл не открыт");
    } catch (const CasinoError& e) {
        caughtAsCasinoError = true;
    }

    // Assert
    EXPECT_TRUE(caughtAsRuleViolation);
    EXPECT_TRUE(caughtAsCasinoError);
    EXPECT_EQ(capturedMessage, "Ставка вне лимитов");
}
#include <gtest/gtest.h>
#include <vector>
#include "RouletteWheel.hpp"

TEST(RouletteWheelTest, SpinsStayWithinEuropeanRouletteRange) {
    // Arrange
    RouletteWheel wheel(42);
    constexpr int spinsCount = 100;

    // Act & Assert
    for (int i = 0; i < spinsCount; ++i) {
        const RouletteNumber result = wheel.spin();
        EXPECT_GE(result.getValue(), 0);
        EXPECT_LE(result.getValue(), 36);
    }
}

TEST(RouletteWheelTest, SameSeedProducesIdenticalSequence) {
    // Arrange
    RouletteWheel wheelA(12345);
    RouletteWheel wheelB(12345);
    std::vector<int> sequenceA;
    std::vector<int> sequenceB;

    // Act
    for (int i = 0; i < 20; ++i) {
        sequenceA.push_back(wheelA.spin().getValue());
        sequenceB.push_back(wheelB.spin().getValue());
    }

    // Assert
    EXPECT_EQ(sequenceA, sequenceB);
}

TEST(RouletteWheelTest, DifferentSeedsProduceDifferentSequences) {
    // Arrange
    RouletteWheel wheelA(42);
    RouletteWheel wheelB(999);
    std::vector<int> sequenceA;
    std::vector<int> sequenceB;

    // Act
    for (int i = 0; i < 20; ++i) {
        sequenceA.push_back(wheelA.spin().getValue());
        sequenceB.push_back(wheelB.spin().getValue());
    }

    // Assert
    EXPECT_NE(sequenceA, sequenceB);
}
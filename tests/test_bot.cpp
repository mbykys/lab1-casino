#include <gtest/gtest.h>
#include "BotEngine.hpp"
#include "BotStrategy.hpp"

TEST(MartingaleStrategyTest, DoublesBetAfterLossAndResetsAfterWin) {
    // Arrange
    const Table table(Money(100), Money(10000));
    const Player player(1, "Bot", Money(5000));
    MartingaleStrategy strategy(Money(100), RouletteColor::Red);

    // Act
    auto bet1 = strategy.generateBet(table, player);
    strategy.updateFeedback(false);
    auto bet2 = strategy.generateBet(table, player);
    strategy.updateFeedback(true);
    auto bet3 = strategy.generateBet(table, player);

    // Assert
    ASSERT_NE(bet1, nullptr);
    ASSERT_NE(bet2, nullptr);
    ASSERT_NE(bet3, nullptr);
    EXPECT_EQ(bet1->getMoney(), Money(100));
    EXPECT_EQ(bet2->getMoney(), Money(200));
    EXPECT_EQ(bet3->getMoney(), Money(100));
}

TEST(MartingaleStrategyTest, CapsBetAtTableMaximum) {
    // Arrange
    const Table table(Money(100), Money(300));
    const Player player(1, "Bot", Money(5000));
    MartingaleStrategy strategy(Money(200), RouletteColor::Red);
    strategy.updateFeedback(false); // Следующая желаемая ставка: 400

    // Act
    auto bet = strategy.generateBet(table, player);

    // Assert
    ASSERT_NE(bet, nullptr);
    EXPECT_EQ(bet->getMoney(), Money(300));
}

TEST(MartingaleStrategyTest, CapsBetAtPlayerBalance) {
    // Arrange
    const Table table(Money(100), Money(10000));
    const Player player(1, "Bot", Money(250));
    MartingaleStrategy strategy(Money(200), RouletteColor::Red);
    strategy.updateFeedback(false); // Следующая желаемая ставка: 400

    // Act
    auto bet = strategy.generateBet(table, player);

    // Assert
    ASSERT_NE(bet, nullptr);
    EXPECT_EQ(bet->getMoney(), Money(250));
}

TEST(MartingaleStrategyTest, ReturnsNullptrWhenBalanceBelowTableMin) {
    // Arrange
    const Table table(Money(100), Money(10000));
    const Player player(1, "Bot", Money(50));
    MartingaleStrategy strategy(Money(100), RouletteColor::Red);

    // Act
    auto bet = strategy.generateBet(table, player);

    // Assert
    EXPECT_EQ(bet, nullptr);
}

TEST(BotEngineTest, RunsSimulationRespectingSpinLimitAndConservationLaw) {
    // Arrange
    Player player(1, "AutoBot", Money(1000));
    CasinoBank bank(Money(100000));
    const Table table(Money(100), Money(10000));
    RouletteWheel wheel(42);
    GameSession session(player, bank, table, wheel);
    MartingaleStrategy strategy(Money(100), RouletteColor::Red);
    GameJournal journal;
    const Money initialTotal = player.getBalance() + bank.getBalance();
    BotEngine engine(session, player, table, bank, strategy, journal,
                     10, Money(50000), Money(0));

    // Act
    engine.run();

    // Assert
    EXPECT_GT(journal.getRecords().size(), 0u);
    EXPECT_LE(journal.getRecords().size(), 10u);
    EXPECT_EQ(player.getBalance() + bank.getBalance(), initialTotal);
}
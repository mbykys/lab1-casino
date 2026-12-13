#include "BotStrategy.hpp"
#include <algorithm>

MartingaleStrategy::MartingaleStrategy(const Money& baseBet, RouletteColor color)
    : baseBetAmount(baseBet), currentBetAmount(baseBet), preferredColor(color) {}

std::unique_ptr<Bet> MartingaleStrategy::generateBet(const Table& table, const Player& player) {
    Money amountToBet = std::min({currentBetAmount, player.getBalance(), table.getMaxBet()});

    if (amountToBet < table.getMinBet()) {
        return nullptr;
    }

    return std::make_unique<ColorBet>(amountToBet, preferredColor);
}

void MartingaleStrategy::updateFeedback(bool won) {
    if (won) {
        currentBetAmount = baseBetAmount;
    } else {
        currentBetAmount = currentBetAmount * 2;
    }
}
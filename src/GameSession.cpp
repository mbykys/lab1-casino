#include "GameSession.hpp"

std::string toString(RoundError error) {
    switch (error) {
        case RoundError::BetBelowMin:
            return "Ставка ниже минимального лимита стола.";
        case RoundError::BetAboveMax:
            return "Ставка превышает максимальный лимит стола.";
        case RoundError::PlayerInsufficientFunds:
            return "На балансе игрока недостаточно средств для ставки.";
        case RoundError::CasinoInsufficientFunds:
            return "В кассе казино недостаточно средств для выплаты потенциального выигрыша.";
    }
    return "Неизвестная ошибка раунда.";
}

GameSession::GameSession(Player& p, CasinoBank& b, const Table& t, RouletteWheel& w)
    : player(p), bank(b), table(t), wheel(w) {}

Expected<RoundOutcome, RoundError> GameSession::playRound(const Bet& bet) {
    const Money betMoney = bet.getMoney();

    if (betMoney < table.getMinBet()) {
        return RoundError::BetBelowMin;
    }
    if (betMoney > table.getMaxBet()) {
        return RoundError::BetAboveMax;
    }

    if (player.getBalance() < betMoney) {
        return RoundError::PlayerInsufficientFunds;
    }

    const Money potentialPayout = bet.calculatePayout();
    const Money potentialBankLoss = potentialPayout - betMoney;
    if (bank.getBalance() < potentialBankLoss) {
        return RoundError::CasinoInsufficientFunds;
    }

    player.withdraw(betMoney);
    RouletteNumber winningNumber = wheel.spin();
    bool won = bet.isWinning(winningNumber);
    Money actualPayout(0);

    if (won) {
        bank.withdraw(potentialBankLoss);
        actualPayout = potentialPayout;
        player.deposit(actualPayout);
    } else {
        bank.deposit(betMoney);
    }

    return RoundOutcome{winningNumber, won, actualPayout};
}
#include "GameSession.hpp"
#include <stdexcept>

GameSession::GameSession(Player& p, CasinoBank& b, const Table& t, RouletteWheel& w) : player(p), bank(b), table(t), wheel(w) {}

RouletteNumber GameSession::playRound(const Bet& bet) {
    table.validateBet(bet.getMoney());

    Money potentialBankLoss = bet.calculatePayout() - bet.getMoney();
    if (bank.getBalance() < potentialBankLoss) {
        throw std::runtime_error("В кассе казино недостаточно средств для выплаты потенциального выигрыша. Игра остановлена.");
    }

    player.withdraw(bet.getMoney());

    RouletteNumber winningNumber = wheel.spin();

    if (bet.isWinning(winningNumber)) {

        bank.withdraw(potentialBankLoss);
        player.deposit(bet.calculatePayout());
    } else {
        bank.deposit(bet.getMoney());
    }

    return winningNumber;
}
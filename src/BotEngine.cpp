#include "BotEngine.hpp"
#include <iostream>

BotEngine::BotEngine(GameSession& s, Player& p, const Table& t, CasinoBank& b,
                     BotStrategy& strat, GameJournal& j,
                     int spins, const Money& target, const Money& limit)
    : session(s), player(p), table(t), bank(b), strategy(strat), journal(j),
      maxSpins(spins), winTarget(target), lossLimit(limit) {}

void BotEngine::run() {
    std::cout << "\n[БОТ] Запуск автоматической сессии...\n";

    for (int i = 1; i <= maxSpins; ++i) {
        if (player.getBalance() >= winTarget) {
            std::cout << "[БОТ] Остановка: достигнута цель по выигрышу ("
                      << player.getBalance() << ")\n";
            break;
        }
        if (player.getBalance() <= lossLimit) {
            std::cout << "[БОТ] Остановка: достигнут лимит потерь (Осталось "
                      << player.getBalance() << ")\n";
            break;
        }

        auto bet = strategy.generateBet(table, player);
        if (!bet) {
            std::cout << "[БОТ] Остановка: бот не может сделать ставку "
                         "(недостаточно средств или лимиты стола).\n";
            break;
        }

        std::cout << "[БОТ] Спин " << i << ": ставка " << bet->getMoney() << "\n";

        auto result = session.playRound(*bet);
        if (!result) {
            std::cerr << "[БОТ] Остановка: " << toString(result.error()) << "\n";
            break;
        }

        const RoundOutcome& outcome = result.value();
        if (outcome.won) {
            std::cout << "      Победа! Выпало " << outcome.winningNumber.getValue()
                      << " (" << outcome.winningNumber.getColorName()
                      << "), выплата: " << outcome.payout << "\n";
        } else {
            std::cout << "      Проигрыш. Выпало " << outcome.winningNumber.getValue()
                      << " (" << outcome.winningNumber.getColorName() << ")\n";
        }

        journal.addRecord("Бот (Мартингейл)", outcome.winningNumber, outcome.payout,
                          player.getBalance(), bank.getBalance());

        strategy.updateFeedback(outcome.won);
    }

    std::cout << "[БОТ] Сессия завершена. Итоговый баланс: "
              << player.getBalance() << "\n";
}
#pragma once
#include <string>
#include "Player.hpp"
#include "CasinoBank.hpp"
#include "Table.hpp"
#include "RouletteWheel.hpp"
#include "Bet.hpp"
#include "Expected.hpp"

enum class RoundError {
    BetBelowMin,
    BetAboveMax,
    PlayerInsufficientFunds,
    CasinoInsufficientFunds
};

std::string toString(RoundError error);

struct RoundOutcome {
    RouletteNumber winningNumber;
    bool won;
    Money payout;
};

class GameSession {
private:
    Player& player;
    CasinoBank& bank;
    const Table& table;
    RouletteWheel& wheel;

public:
    GameSession(Player& p, CasinoBank& b, const Table& t, RouletteWheel& w);

    Expected<RoundOutcome, RoundError> playRound(const Bet& bet);
};
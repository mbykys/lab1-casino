#include "Table.hpp"

Table::Table(const Money& minBetLimit, const Money& maxBetLimit) : 
minBet(minBetLimit), maxBet(maxBetLimit) { 
    if (minBet > maxBet) {
        throw DomainError("Минимальная ставка не может превышать максимальную");
    }
}

Money Table::getMinBet() const { return minBet; }
Money Table::getMaxBet() const { return maxBet; }

void Table::validateBet(const Money& betAmount) const {
    if (betAmount < minBet) {
        throw BetLimitError("Ставка меньше минимальной"); 
    }
    if (betAmount > maxBet) {
        throw BetLimitError("Ставка больше максимальной"); 
    }
}
#include "Table.hpp"

Table::Table(const Money& minBetLimit, const Money& maxBetLimit) : 
minBet(minBetLimit), maxBet(maxBetLimit) { 
    if (minBet > maxBet) {
        throw std::invalid_argument("Мин ставка не может быть больше макс");
    }
}

Money Table::getMinBet() const { return minBet; }
Money Table::getMaxBet() const { return maxBet; }

void Table::validateBet(const Money& betAmount) const {
    if (betAmount < minBet) {
        throw std::invalid_argument("Ставка меньше минимальной"); 
    }
    if (betAmount > maxBet) {
        throw std::invalid_argument("Ставка больше максимальной"); 
    }
}
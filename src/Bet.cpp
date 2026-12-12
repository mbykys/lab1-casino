#include "Bet.hpp"
#include <stdexcept>

Bet::Bet(Money betAmount) : amount(betAmount) {}

Money Bet::getMoney() const {
    return amount;
}
ColorBet::ColorBet(Money betAmount, RouletteColor color)
    : Bet(betAmount), chosenColor(color) {
    if (color == RouletteColor::Green) {
        throw std::invalid_argument("Нельзя ставить на зеленый цвет. Ставьте на число 0.");
    }
}

bool ColorBet::isWinning(const RouletteNumber& winningNumber) const {
    return winningNumber.getColor() == chosenColor;
}

Money ColorBet::calculatePayout() const {
    return amount * 2;
}

NumberBet::NumberBet(Money betAmount, RouletteNumber number)
    : Bet(betAmount), chosenNumber(number) {}

RouletteNumber NumberBet::getChosenNumber() const {
    return chosenNumber;
}

bool NumberBet::isWinning(const RouletteNumber& winningNumber) const {
    return winningNumber == chosenNumber;
}

Money NumberBet::calculatePayout() const {
    return amount * 36;
}
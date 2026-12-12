#pragma once
#include "Money.hpp"
#include "RouletteNumber.hpp"

class Bet {
protected:
    Money amount;

public:
    explicit Bet(Money betAmount);
    virtual ~Bet() = default;

    Money getMoney() const; 

    virtual bool isWinning(const RouletteNumber& winningNumber) const = 0;
    virtual Money calculatePayout() const = 0;
};

class ColorBet : public Bet {
private:
    RouletteColor chosenColor;

public:
    ColorBet(Money betAmount, RouletteColor color);

    bool isWinning(const RouletteNumber& winningNumber) const override;
    Money calculatePayout() const override;
};

class NumberBet : public Bet {
private:
    RouletteNumber chosenNumber;

public:
    NumberBet(Money betAmount, RouletteNumber number);

    RouletteNumber getChosenNumber() const;
    bool isWinning(const RouletteNumber& winningNumber) const override;
    Money calculatePayout() const override;
};
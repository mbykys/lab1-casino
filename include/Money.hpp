#pragma once
#include <compare>
#include <ostream>
#include <stdexcept>
#include "CasinoErrors.hpp"

class Money {
private:
    int amount;

public:
    explicit Money(int initial_amount = 0);

    int getAmount() const;

    auto operator<=>(const Money&) const = default;

    Money operator+(const Money other) const {
        return Money{amount + other.amount};
    }

    Money operator-(const Money other) const {
        return Money{amount - other.amount};
    }

    friend std::ostream& operator<<(std::ostream& os, const Money& m) {
        return os << m.amount;
    }

    Money operator*(int multiplier) const {
        if (multiplier < 0) {
            throw DomainError("Множитель суммы не может быть отрицательным");
        }
        return Money{amount * multiplier};
    }
};
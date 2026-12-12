#pragma once
#include <compare>
#include <ostream>
#include <stdexcept>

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

    Money operator*(int multiplier) const {
        return Money{amount * multiplier};
    }

    friend std::ostream& operator<<(std::ostream& os, const Money& m) {
        return os << m.amount;
    }
};
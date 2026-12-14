#include "Money.hpp"
#include "CasinoErrors.hpp"

Money::Money(int initial_amount) {
    if (initial_amount < 0) {
        throw DomainError("Сумма не может быть отрицательной");
    }
    amount = initial_amount;
}

int Money::getAmount() const {
    return amount;
}
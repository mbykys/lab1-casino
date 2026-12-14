#include "CasinoBank.hpp"
#include "CasinoErrors.hpp"

CasinoBank::CasinoBank(const Money& initialBalance) : balance(initialBalance) {}

Money CasinoBank::getBalance() const {
    return balance;
}

void CasinoBank::withdraw(const Money& amount) {
    if (balance < amount) {
        throw InsufficientFundsError("Недостаточно средств в кассе казино");
    }
    balance = balance - amount;
}

void CasinoBank::deposit(const Money& amount) {
    balance = balance + amount;
}
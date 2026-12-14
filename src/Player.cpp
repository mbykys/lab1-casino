#include "Player.hpp"
#include <utility>
#include "CasinoErrors.hpp"

Player::Player(int playerId, std::string playerName, Money initialBalance)
    : id(playerId), name(std::move(playerName)), balance(initialBalance) {
    if (id < 0) {
        throw DomainError("ID игрока не может быть отрицательным");
    }
    if (name.empty()) {
        throw DomainError("Имя игрока не может быть пустым");
    }
}

int Player::getId() const {
    return id;
}

const std::string& Player::getName() const {
    return name;
}

Money Player::getBalance() const {
    return balance;
}

void Player::rename(std::string newName) {
    if (newName.empty()) {
        throw DomainError("Имя игрока не может быть пустым");
    }
    name = std::move(newName);
}

void Player::withdraw(Money amount) {
    if (balance < amount) {
        throw InsufficientFundsError("Недостаточно средств на балансе игрока");
    }
    balance = balance - amount;
}

void Player::deposit(Money amount) {
    balance = balance + amount; 
}
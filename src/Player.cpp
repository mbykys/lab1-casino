#include "Player.hpp"
#include <utility>

Player::Player(int playerId, std::string playerName, Money initialBalance)
    : id(playerId), name(std::move(playerName)), balance(initialBalance) {
    if (id < 0) {
        throw std::invalid_argument("ID игрока не может быть отрицательным");
    }
    if (name.empty()) {
        throw std::invalid_argument("Имя игрока не может быть пустым");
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
        throw std::invalid_argument("Имя игрока не может быть пустым");
    }
    name = std::move(newName);
}

void Player::withdraw(Money amount) {
    balance = balance - amount;
}

void Player::deposit(Money amount) {
    balance = balance + amount; 
}
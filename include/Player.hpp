#pragma once
#include <stdexcept>
#include <string>
#include "Money.hpp"

class Player {
private:
    int id;
    std::string name;
    Money balance;

public:
    Player(int playerId, std::string playerName, Money initialBalance);

    int getId() const;
    const std::string& getName() const;
    Money getBalance() const;

    void rename(std::string newName);
    void withdraw(Money amount);
    void deposit(Money amount);

    bool operator==(const Player& other) const {
        return id == other.id;
    }
};
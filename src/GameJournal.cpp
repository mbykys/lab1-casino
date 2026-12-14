#include "GameJournal.hpp"
#include "CasinoErrors.hpp"
#include <fstream>
#include <sstream>

void GameJournal::addRecord(const std::string& betInfo, const RouletteNumber& outcome, 
                            const Money& payout, const Money& playerBalance, const Money& bankBalance) {
    RoundRecord record{
        betInfo,
        outcome.getValue(),
        outcome.getColorName(),
        payout.getAmount(),
        playerBalance.getAmount(),
        bankBalance.getAmount()
    };
    records.push_back(record);
}

void GameJournal::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw JournalIoError("Не удалось открыть файл для сохранения журнала: " + filename);
    }

    file << "Ставка,Выпало число,Цвет,Выплата,Баланс Игрока,Баланс Кассы\n";

    for (const auto& record : records) {
        file << record.betInfo << ","
             << record.outcomeNumber << ","
             << record.outcomeColor << ","
             << record.payoutAmount << ","
             << record.playerBalance << ","
             << record.bankBalance << "\n";
    }
}

void GameJournal::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw JournalIoError("Не удалось открыть файл для чтения журнала: " + filename);
    }

    records.clear(); 
    std::string line;
    
    std::getline(file, line); 

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        try {
            std::stringstream ss(line);
            std::string token;
            RoundRecord record;

            if (!std::getline(ss, record.betInfo, ',')) throw JournalParseError("Отсутствует описание ставки");
            if (!std::getline(ss, token, ',')) throw JournalParseError("Отсутствует выпавшее число");
            record.outcomeNumber = std::stoi(token);

            if (!std::getline(ss, record.outcomeColor, ',')) throw JournalParseError("Отсутствует цвет");
            if (!std::getline(ss, token, ',')) throw JournalParseError("Отсутствует выплата");
            record.payoutAmount = std::stoi(token);

            if (!std::getline(ss, token, ',')) throw JournalParseError("Отсутствует баланс игрока");
            record.playerBalance = std::stoi(token);

            if (!std::getline(ss, token, ',')) throw JournalParseError("Отсутствует баланс кассы");
            record.bankBalance = std::stoi(token);

            records.push_back(record);
        } catch (const JournalParseError&) {
            throw;
        } catch (const std::exception&) {
            throw JournalParseError("Некорректный числовой формат в строке журнала: " + line);
        }
    }
}

const std::vector<RoundRecord>& GameJournal::getRecords() const {
    return records;
}
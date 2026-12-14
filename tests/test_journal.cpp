#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include "CasinoErrors.hpp"
#include "GameJournal.hpp"

TEST(GameJournalTest, AddRecordAppendsExpectedFields) {
    // Arrange
    GameJournal journal;
    const RouletteNumber outcome(17);

    // Act
    journal.addRecord("Число 17", outcome, Money(360), Money(1350), Money(9650));

    // Assert
    ASSERT_EQ(journal.getRecords().size(), 1u);
    const RoundRecord& rec = journal.getRecords().front();
    EXPECT_EQ(rec.betInfo, "Число 17");
    EXPECT_EQ(rec.outcomeNumber, 17);
    EXPECT_EQ(rec.payoutAmount, 360);
    EXPECT_EQ(rec.playerBalance, 1350);
    EXPECT_EQ(rec.bankBalance, 9650);
}

TEST(GameJournalTest, SaveAndLoadRoundTripPreservesAllRecords) {
    // Arrange
    const std::string filename = "test_journal_roundtrip.csv";
    GameJournal source;
    source.addRecord("Цвет: Красное", RouletteNumber(1), Money(200), Money(1100), Money(9900));
    source.addRecord("Число 0", RouletteNumber(0), Money(0), Money(1000), Money(10000));
    GameJournal loaded;

    // Act
    source.saveToFile(filename);
    loaded.loadFromFile(filename);
    std::filesystem::remove(filename);

    // Assert
    ASSERT_EQ(loaded.getRecords().size(), 2u);
    EXPECT_EQ(loaded.getRecords()[0].betInfo, "Цвет: Красное");
    EXPECT_EQ(loaded.getRecords()[0].outcomeNumber, 1);
    EXPECT_EQ(loaded.getRecords()[0].playerBalance, 1100);
    EXPECT_EQ(loaded.getRecords()[1].outcomeNumber, 0);
    EXPECT_EQ(loaded.getRecords()[1].bankBalance, 10000);
}

TEST(GameJournalTest, LoadNonExistentFileThrowsJournalIoError) {
    // Arrange
    GameJournal journal;
    const std::string missingFile = "definitely_missing_journal_12345.csv";

    // Act & Assert
    EXPECT_THROW(journal.loadFromFile(missingFile), JournalIoError);
}

TEST(GameJournalTest, LoadCorruptedCsvThrowsJournalParseError) {
    // Arrange
    const std::string filename = "test_journal_corrupted.csv";
    {
        std::ofstream out(filename);
        out << "Ставка,Выпало число,Цвет,Выплата,Баланс Игрока,Баланс Кассы\n";
        out << "Цвет: Красное,NOT_A_NUMBER,Красное,200,1100,9900\n";
    }
    GameJournal journal;

    // Act & Assert
    EXPECT_THROW(journal.loadFromFile(filename), JournalParseError);
    std::filesystem::remove(filename);
}
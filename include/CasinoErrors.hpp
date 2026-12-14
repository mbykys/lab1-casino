#pragma once
#include <exception>
#include <string>
#include <utility>

class CasinoError : public std::exception {
private:
    std::string msg_;

public:
    explicit CasinoError(std::string message) : msg_(std::move(message)) {}

    const char* what() const noexcept override {
        return msg_.c_str();
    }
};

class DomainError : public CasinoError {
public:
    using CasinoError::CasinoError;
};

class RuleViolationError : public CasinoError {
public:
    using CasinoError::CasinoError;
};

class BetLimitError : public RuleViolationError {
public:
    using RuleViolationError::RuleViolationError;
};

class InsufficientFundsError : public RuleViolationError {
public:
    using RuleViolationError::RuleViolationError;
};

class CasinoBankruptcyError : public RuleViolationError {
public:
    using RuleViolationError::RuleViolationError;
};

class JournalError : public CasinoError {
public:
    using CasinoError::CasinoError;
};

class JournalIoError : public JournalError {
public:
    using JournalError::JournalError;
};

class JournalParseError : public JournalError {
public:
    using JournalError::JournalError;
};
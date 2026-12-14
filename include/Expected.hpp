#pragma once
#include <concepts>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <variant>

template <typename T, typename E>
    requires (!std::same_as<std::remove_cvref_t<T>, std::remove_cvref_t<E>>)
class [[nodiscard]] Expected {
private:
    std::variant<T, E> storage_;

public:
    Expected(const T& val) : storage_(std::in_place_index<0>, val) {}
    Expected(T&& val) : storage_(std::in_place_index<0>, std::move(val)) {}

    Expected(const E& err) : storage_(std::in_place_index<1>, err) {}
    Expected(E&& err) : storage_(std::in_place_index<1>, std::move(err)) {}

    [[nodiscard]] bool has_value() const noexcept {
        return storage_.index() == 0;
    }

    explicit operator bool() const noexcept {
        return has_value();
    }

    T& value() & {
        if (!has_value()) {
            throw std::logic_error("Expected содержит ошибку, а не значение");
        }
        return std::get<0>(storage_);
    }

    const T& value() const& {
        if (!has_value()) {
            throw std::logic_error("Expected содержит ошибку, а не значение");
        }
        return std::get<0>(storage_);
    }

    T&& value() && {
        if (!has_value()) {
            throw std::logic_error("Expected содержит ошибку, а не значение");
        }
        return std::get<0>(std::move(storage_));
    }

    E& error() & {
        if (has_value()) {
            throw std::logic_error("Expected содержит значение, а не ошибку");
        }
        return std::get<1>(storage_);
    }

    const E& error() const& {
        if (has_value()) {
            throw std::logic_error("Expected содержит значение, а не ошибку");
        }
        return std::get<1>(storage_);
    }

    E&& error() && {
        if (has_value()) {
            throw std::logic_error("Expected содержит значение, а не ошибку");
        }
        return std::get<1>(std::move(storage_));
    }

    template <typename U>
    T value_or(U&& defaultValue) const& {
        return has_value()
            ? std::get<0>(storage_)
            : static_cast<T>(std::forward<U>(defaultValue));
    }
};
#pragma once
#include <stdexcept>
#include <string>

// 1. Виняток-нащадок від стандартного (std::logic_error)
class DivisionByZeroException : public std::logic_error {
public:
    DivisionByZeroException(const std::string& msg = "Помилка: Ділення на нуль!")
        : std::logic_error(msg) {}
};

// 2. Власний виняток (не успадкований від стандартних)
class FracBoundsException {
    std::string message;
public:
    FracBoundsException(const std::string& msg) : message(msg) {}
    std::string GetMessage() const { return message; }
};
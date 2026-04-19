#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include "Exceptions.h"

using namespace std;

class DigitString {
protected:
    string value;
    void RemoveLeadingZeros();

public:
    DigitString();
    // Ініціалізація літерним рядком з генерацією стандартного винятку
    DigitString(const string& val) throw(std::invalid_argument);
    DigitString(const DigitString& other);

    string GetValue() const { return value; }
    void SetValue(const string& val) throw(std::invalid_argument);

    operator string() const;

    DigitString& operator=(const DigitString& other);
    DigitString& operator++();
    DigitString operator++(int);
    DigitString& operator--();
    DigitString operator--(int);

    friend DigitString operator+(const DigitString& a, const DigitString& b);
    friend DigitString operator-(const DigitString& a, const DigitString& b);
    friend DigitString operator*(const DigitString& a, const DigitString& b);
    // Операції, що можуть генерувати виняток ділення на нуль
    friend DigitString operator/(const DigitString& a, const DigitString& b) throw(DivisionByZeroException);
    friend DigitString operator%(const DigitString& a, const DigitString& b) throw(DivisionByZeroException);

    friend bool operator==(const DigitString& a, const DigitString& b);
    friend bool operator!=(const DigitString& a, const DigitString& b);
    friend bool operator>(const DigitString& a, const DigitString& b);
    friend bool operator<(const DigitString& a, const DigitString& b);
    friend bool operator>=(const DigitString& a, const DigitString& b);
    friend bool operator<=(const DigitString& a, const DigitString& b);

    friend ostream& operator<<(ostream& out, const DigitString& obj);
    friend istream& operator>>(istream& in, DigitString& obj);
};
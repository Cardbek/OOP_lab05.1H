#pragma once
#include "DigitString.h"
#include <iostream>

using namespace std;

class FractionPriv : private DigitString {
    unsigned short fracPart;

public:
    static const unsigned short FRAC_BASE = 10000;

    FractionPriv(const string& iPart = "0", unsigned short fPart = 0) throw(std::invalid_argument, FracBoundsException*);
    FractionPriv(const FractionPriv& other);

    string GetIntPart() const { return GetValue(); }
    void SetIntPart(const string& val) throw(std::invalid_argument) { SetValue(val); }

    unsigned short GetFracPart() const { return fracPart; }
    void SetFracPart(unsigned short val) throw(FracBoundsException*);

    operator string() const;
    FractionPriv& operator=(const FractionPriv& other);

    FractionPriv& operator++();
    FractionPriv operator++(int);
    FractionPriv& operator--();
    FractionPriv operator--(int);

    friend FractionPriv operator+(const FractionPriv& a, const FractionPriv& b);
    friend FractionPriv operator-(const FractionPriv& a, const FractionPriv& b);
    friend FractionPriv operator*(const FractionPriv& a, const FractionPriv& b);
    friend FractionPriv operator/(const FractionPriv& a, const FractionPriv& b) throw(DivisionByZeroException);
    friend FractionPriv operator%(const FractionPriv& a, const FractionPriv& b) throw(DivisionByZeroException);

    friend bool operator>(const FractionPriv& a, const FractionPriv& b);
    friend bool operator<(const FractionPriv& a, const FractionPriv& b);
    friend bool operator==(const FractionPriv& a, const FractionPriv& b);
    friend bool operator!=(const FractionPriv& a, const FractionPriv& b);
    friend bool operator>=(const FractionPriv& a, const FractionPriv& b);
    friend bool operator<=(const FractionPriv& a, const FractionPriv& b);

    friend ostream& operator<<(ostream& out, const FractionPriv& obj);
    friend istream& operator>>(istream& in, FractionPriv& obj) throw(std::invalid_argument, FracBoundsException*);
};
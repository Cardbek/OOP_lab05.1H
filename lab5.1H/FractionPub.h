#pragma once
#include "DigitString.h"
#include <iostream>

using namespace std;

class FractionPub : public DigitString {
    unsigned short fracPart;

public:
    static const unsigned short FRAC_BASE = 10000;

    FractionPub(const string& iPart = "0", unsigned short fPart = 0) throw(std::invalid_argument, FracBoundsException*);
    FractionPub(const FractionPub& other);

    unsigned short GetFracPart() const { return fracPart; }
    void SetFracPart(unsigned short val) throw(FracBoundsException*);

    operator string() const;
    FractionPub& operator=(const FractionPub& other);

    FractionPub& operator++();
    FractionPub operator++(int);
    FractionPub& operator--();
    FractionPub operator--(int);

    friend FractionPub operator+(const FractionPub& a, const FractionPub& b);
    friend FractionPub operator-(const FractionPub& a, const FractionPub& b);
    friend FractionPub operator*(const FractionPub& a, const FractionPub& b);
    friend FractionPub operator/(const FractionPub& a, const FractionPub& b) throw(DivisionByZeroException);
    friend FractionPub operator%(const FractionPub& a, const FractionPub& b) throw(DivisionByZeroException);

    friend bool operator>(const FractionPub& a, const FractionPub& b);
    friend bool operator<(const FractionPub& a, const FractionPub& b);
    friend bool operator==(const FractionPub& a, const FractionPub& b);
    friend bool operator!=(const FractionPub& a, const FractionPub& b);
    friend bool operator>=(const FractionPub& a, const FractionPub& b);
    friend bool operator<=(const FractionPub& a, const FractionPub& b);

    friend ostream& operator<<(ostream& out, const FractionPub& obj);
    friend istream& operator>>(istream& in, FractionPub& obj) throw(std::invalid_argument, FracBoundsException*);
};
#include "FractionPub.h"
#include <sstream>
#include <iomanip>

FractionPub::FractionPub(const string& iPart, unsigned short fPart) throw(std::invalid_argument, FracBoundsException*)
    : DigitString(iPart) {
    SetFracPart(fPart);
}

FractionPub::FractionPub(const FractionPub& other)
    : DigitString(other), fracPart(other.fracPart) {
}

void FractionPub::SetFracPart(unsigned short val) throw(FracBoundsException*) {
    if (val >= FRAC_BASE) {
        throw new FracBoundsException("Дробова частина перевищує допустимий ліміт FRAC_BASE у FractionPub!");
    }
    fracPart = val;
}

FractionPub::operator string() const {
    stringstream ss;
    ss << GetValue() << "." << setfill('0') << setw(4) << fracPart;
    return ss.str();
}

FractionPub& FractionPub::operator=(const FractionPub& other) {
    if (this != &other) {
        DigitString::operator=(other);
        fracPart = other.fracPart;
    }
    return *this;
}

FractionPub& FractionPub::operator++() {
    DigitString::operator++();
    return *this;
}

FractionPub FractionPub::operator++(int) {
    FractionPub temp = *this;
    ++(*this);
    return temp;
}

FractionPub& FractionPub::operator--() {
    DigitString::operator--();
    return *this;
}

FractionPub FractionPub::operator--(int) {
    FractionPub temp = *this;
    --(*this);
    return temp;
}

FractionPub operator+(const FractionPub& a, const FractionPub& b) {
    unsigned int sumFrac = a.fracPart + b.fracPart;
    DigitString sumInt = static_cast<DigitString>(a) + static_cast<DigitString>(b);

    if (sumFrac >= FractionPub::FRAC_BASE) {
        sumFrac -= FractionPub::FRAC_BASE;
        sumInt = sumInt + DigitString("1");
    }
    return FractionPub(sumInt.GetValue(), sumFrac);
}

FractionPub operator-(const FractionPub& a, const FractionPub& b) {
    if (a < b) return FractionPub("0", 0);

    DigitString diffInt;
    unsigned short diffFrac;

    if (a.fracPart < b.fracPart) {
        diffFrac = a.fracPart + FractionPub::FRAC_BASE - b.fracPart;
        diffInt = (static_cast<DigitString>(a) - DigitString("1")) - static_cast<DigitString>(b);
    }
    else {
        diffFrac = a.fracPart - b.fracPart;
        diffInt = static_cast<DigitString>(a) - static_cast<DigitString>(b);
    }
    return FractionPub(diffInt.GetValue(), diffFrac);
}

FractionPub operator*(const FractionPub& a, const FractionPub& b) {
    DigitString numA = static_cast<DigitString>(a) * DigitString(to_string(FractionPub::FRAC_BASE)) + DigitString(to_string(a.fracPart));
    DigitString numB = static_cast<DigitString>(b) * DigitString(to_string(FractionPub::FRAC_BASE)) + DigitString(to_string(b.fracPart));

    DigitString product = numA * numB;
    DigitString newIntPart = product / DigitString(to_string(FractionPub::FRAC_BASE * FractionPub::FRAC_BASE));
    DigitString newFracStr = (product / DigitString(to_string(FractionPub::FRAC_BASE))) % DigitString(to_string(FractionPub::FRAC_BASE));

    return FractionPub(newIntPart.GetValue(), stoi(newFracStr.GetValue()));
}

FractionPub operator/(const FractionPub& a, const FractionPub& b) throw(DivisionByZeroException) {
    DigitString numA = static_cast<DigitString>(a) * DigitString(to_string(FractionPub::FRAC_BASE)) + DigitString(to_string(a.fracPart));
    DigitString numB = static_cast<DigitString>(b) * DigitString(to_string(FractionPub::FRAC_BASE)) + DigitString(to_string(b.fracPart));

    if (numB == DigitString("0")) throw DivisionByZeroException("Ділення на нуль у FractionPub!");

    DigitString intPart = numA / numB;
    DigitString rem = numA % numB;
    DigitString fracPartStr = (rem * DigitString(to_string(FractionPub::FRAC_BASE))) / numB;

    return FractionPub(intPart.GetValue(), stoi(fracPartStr.GetValue()));
}

FractionPub operator%(const FractionPub& a, const FractionPub& b) throw(DivisionByZeroException) {
    DigitString numA = static_cast<DigitString>(a) * DigitString(to_string(FractionPub::FRAC_BASE)) + DigitString(to_string(a.fracPart));
    DigitString numB = static_cast<DigitString>(b) * DigitString(to_string(FractionPub::FRAC_BASE)) + DigitString(to_string(b.fracPart));

    if (numB == DigitString("0")) throw DivisionByZeroException("Ділення на нуль у FractionPub!");

    DigitString rem = numA % numB;
    DigitString newIntPart = rem / DigitString(to_string(FractionPub::FRAC_BASE));
    DigitString newFracPart = rem % DigitString(to_string(FractionPub::FRAC_BASE));

    return FractionPub(newIntPart.GetValue(), stoi(newFracPart.GetValue()));
}

bool operator>(const FractionPub& a, const FractionPub& b) {
    if (static_cast<DigitString>(a) > static_cast<DigitString>(b)) return true;
    if (static_cast<DigitString>(a) < static_cast<DigitString>(b)) return false;
    return a.fracPart > b.fracPart;
}

bool operator<(const FractionPub& a, const FractionPub& b) { return b > a; }
bool operator==(const FractionPub& a, const FractionPub& b) {
    return static_cast<DigitString>(a) == static_cast<DigitString>(b) && a.fracPart == b.fracPart;
}
bool operator!=(const FractionPub& a, const FractionPub& b) { return !(a == b); }
bool operator>=(const FractionPub& a, const FractionPub& b) { return !(a < b); }
bool operator<=(const FractionPub& a, const FractionPub& b) { return !(a > b); }

ostream& operator<<(ostream& out, const FractionPub& obj) {
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, FractionPub& obj) throw(std::invalid_argument, FracBoundsException*) {
    string iStr; unsigned short fVal;
    cout << " Integer part: "; in >> iStr;
    cout << " Fractional part (0-9999): "; in >> fVal;
    obj.SetValue(iStr);
    obj.SetFracPart(fVal);
    return in;
}
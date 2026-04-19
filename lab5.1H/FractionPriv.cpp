#include "FractionPriv.h"
#include <sstream>
#include <iomanip>

FractionPriv::FractionPriv(const string& iPart, unsigned short fPart) throw(std::invalid_argument, FracBoundsException*)
    : DigitString(iPart) {
    SetFracPart(fPart);
}

FractionPriv::FractionPriv(const FractionPriv& other)
    : DigitString(other.GetIntPart()), fracPart(other.fracPart) {
}

void FractionPriv::SetFracPart(unsigned short val) throw(FracBoundsException*) {
    if (val >= FRAC_BASE) {
        throw new FracBoundsException("Дробова частина перевищує допустимий ліміт FRAC_BASE у FractionPriv!");
    }
    fracPart = val;
}

FractionPriv::operator string() const {
    stringstream ss;
    ss << GetIntPart() << "." << setfill('0') << setw(4) << fracPart;
    return ss.str();
}

FractionPriv& FractionPriv::operator=(const FractionPriv& other) {
    if (this != &other) {
        SetIntPart(other.GetIntPart());
        fracPart = other.fracPart;
    }
    return *this;
}

FractionPriv& FractionPriv::operator++() {
    DigitString temp(GetIntPart());
    ++temp;
    SetIntPart(temp.GetValue());
    return *this;
}

FractionPriv FractionPriv::operator++(int) {
    FractionPriv temp = *this;
    ++(*this);
    return temp;
}

FractionPriv& FractionPriv::operator--() {
    DigitString temp(GetIntPart());
    --temp;
    SetIntPart(temp.GetValue());
    return *this;
}

FractionPriv FractionPriv::operator--(int) {
    FractionPriv temp = *this;
    --(*this);
    return temp;
}

FractionPriv operator+(const FractionPriv& a, const FractionPriv& b) {
    unsigned int sumFrac = a.fracPart + b.fracPart;
    DigitString sumInt = DigitString(a.GetIntPart()) + DigitString(b.GetIntPart());

    if (sumFrac >= FractionPriv::FRAC_BASE) {
        sumFrac -= FractionPriv::FRAC_BASE;
        sumInt = sumInt + DigitString("1");
    }
    return FractionPriv(sumInt.GetValue(), sumFrac);
}

FractionPriv operator-(const FractionPriv& a, const FractionPriv& b) {
    DigitString intA(a.GetIntPart());
    DigitString intB(b.GetIntPart());

    if (intA < intB || (intA == intB && a.fracPart < b.fracPart))
        return FractionPriv("0", 0);

    DigitString diffInt;
    unsigned short diffFrac;

    if (a.fracPart < b.fracPart) {
        diffFrac = a.fracPart + FractionPriv::FRAC_BASE - b.fracPart;
        diffInt = (intA - DigitString("1")) - intB;
    }
    else {
        diffFrac = a.fracPart - b.fracPart;
        diffInt = intA - intB;
    }
    return FractionPriv(diffInt.GetValue(), diffFrac);
}

FractionPriv operator*(const FractionPriv& a, const FractionPriv& b) {
    DigitString numA = DigitString(a.GetIntPart()) * DigitString(to_string(FractionPriv::FRAC_BASE)) + DigitString(to_string(a.fracPart));
    DigitString numB = DigitString(b.GetIntPart()) * DigitString(to_string(FractionPriv::FRAC_BASE)) + DigitString(to_string(b.fracPart));

    DigitString product = numA * numB;
    DigitString newIntPart = product / DigitString(to_string(FractionPriv::FRAC_BASE * FractionPriv::FRAC_BASE));
    DigitString newFracStr = (product / DigitString(to_string(FractionPriv::FRAC_BASE))) % DigitString(to_string(FractionPriv::FRAC_BASE));

    return FractionPriv(newIntPart.GetValue(), stoi(newFracStr.GetValue()));
}

FractionPriv operator/(const FractionPriv& a, const FractionPriv& b) throw(DivisionByZeroException) {
    DigitString numA = DigitString(a.GetIntPart()) * DigitString(to_string(FractionPriv::FRAC_BASE)) + DigitString(to_string(a.fracPart));
    DigitString numB = DigitString(b.GetIntPart()) * DigitString(to_string(FractionPriv::FRAC_BASE)) + DigitString(to_string(b.fracPart));

    if (numB == DigitString("0")) throw DivisionByZeroException("Ділення на нуль у FractionPriv!");

    DigitString intPart = numA / numB;
    DigitString rem = numA % numB;
    DigitString fracPartStr = (rem * DigitString(to_string(FractionPriv::FRAC_BASE))) / numB;

    return FractionPriv(intPart.GetValue(), stoi(fracPartStr.GetValue()));
}

FractionPriv operator%(const FractionPriv& a, const FractionPriv& b) throw(DivisionByZeroException) {
    DigitString numA = DigitString(a.GetIntPart()) * DigitString(to_string(FractionPriv::FRAC_BASE)) + DigitString(to_string(a.fracPart));
    DigitString numB = DigitString(b.GetIntPart()) * DigitString(to_string(FractionPriv::FRAC_BASE)) + DigitString(to_string(b.fracPart));

    if (numB == DigitString("0")) throw DivisionByZeroException("Ділення на нуль у FractionPriv!");

    DigitString rem = numA % numB;
    DigitString newIntPart = rem / DigitString(to_string(FractionPriv::FRAC_BASE));
    DigitString newFracPart = rem % DigitString(to_string(FractionPriv::FRAC_BASE));

    return FractionPriv(newIntPart.GetValue(), stoi(newFracPart.GetValue()));
}

bool operator>(const FractionPriv& a, const FractionPriv& b) {
    if (DigitString(a.GetIntPart()) > DigitString(b.GetIntPart())) return true;
    if (DigitString(a.GetIntPart()) < DigitString(b.GetIntPart())) return false;
    return a.fracPart > b.fracPart;
}

bool operator<(const FractionPriv& a, const FractionPriv& b) { return b > a; }

bool operator==(const FractionPriv& a, const FractionPriv& b) {
    return DigitString(a.GetIntPart()) == DigitString(b.GetIntPart()) && a.fracPart == b.fracPart;
}

bool operator!=(const FractionPriv& a, const FractionPriv& b) { return !(a == b); }
bool operator>=(const FractionPriv& a, const FractionPriv& b) { return !(a < b); }
bool operator<=(const FractionPriv& a, const FractionPriv& b) { return !(a > b); }

ostream& operator<<(ostream& out, const FractionPriv& obj) {
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, FractionPriv& obj) throw(std::invalid_argument, FracBoundsException*) {
    string iStr; unsigned short fVal;
    cout << " Integer part: "; in >> iStr;
    cout << " Fractional part (0-9999): "; in >> fVal;
    obj.SetIntPart(iStr);
    obj.SetFracPart(fVal);
    return in;
}
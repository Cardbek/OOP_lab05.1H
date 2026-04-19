#include "DigitString.h"
#include <vector>
#include <cctype>

void DigitString::RemoveLeadingZeros() {
    size_t nonZero = value.find_first_not_of('0');
    if (nonZero != string::npos) {
        value = value.substr(nonZero);
    }
    else {
        value = "0";
    }
}

DigitString::DigitString() : value("0") {}

DigitString::DigitString(const string& val) throw(std::invalid_argument) {
    SetValue(val);
}

DigitString::DigitString(const DigitString& other) : value(other.value) {}

void DigitString::SetValue(const string& val) throw(std::invalid_argument) {
    value = "";
    for (char c : val) {
        if (!isdigit(c)) {
            // Генерація стандартного винятку
            throw std::invalid_argument("Рядок містить недопустимі символи (не цифри)!");
        }
        value += c;
    }
    if (value.empty()) value = "0";
    RemoveLeadingZeros();
}

DigitString::operator string() const { return value; }

DigitString& DigitString::operator=(const DigitString& other) {
    if (this != &other) value = other.value;
    return *this;
}

DigitString& DigitString::operator++() {
    *this = *this + DigitString("1");
    return *this;
}

DigitString DigitString::operator++(int) {
    DigitString temp = *this;
    ++(*this);
    return temp;
}

DigitString& DigitString::operator--() {
    if (*this > DigitString("0")) *this = *this - DigitString("1");
    return *this;
}

DigitString DigitString::operator--(int) {
    DigitString temp = *this;
    --(*this);
    return temp;
}

bool operator==(const DigitString& a, const DigitString& b) { return a.value == b.value; }
bool operator!=(const DigitString& a, const DigitString& b) { return !(a == b); }

bool operator>(const DigitString& a, const DigitString& b) {
    if (a.value.length() != b.value.length())
        return a.value.length() > b.value.length();
    return a.value > b.value;
}

bool operator<(const DigitString& a, const DigitString& b) { return b > a; }
bool operator>=(const DigitString& a, const DigitString& b) { return !(a < b); }
bool operator<=(const DigitString& a, const DigitString& b) { return !(a > b); }

DigitString operator+(const DigitString& a, const DigitString& b) {
    string res = "";
    int carry = 0, i = a.value.length() - 1, j = b.value.length() - 1;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a.value[i--] - '0';
        if (j >= 0) sum += b.value[j--] - '0';
        res = to_string(sum % 10) + res;
        carry = sum / 10;
    }
    return DigitString(res);
}

DigitString operator-(const DigitString& a, const DigitString& b) {
    if (a < b) return DigitString("0");
    string res = "";
    int borrow = 0, i = a.value.length() - 1, j = b.value.length() - 1;
    while (i >= 0) {
        int diff = (a.value[i--] - '0') - borrow;
        if (j >= 0) diff -= (b.value[j--] - '0');
        if (diff < 0) { diff += 10; borrow = 1; }
        else { borrow = 0; }
        res = to_string(diff) + res;
    }
    DigitString result(res);
    result.RemoveLeadingZeros();
    return result;
}

DigitString operator*(const DigitString& a, const DigitString& b) {
    if (a.value == "0" || b.value == "0") return DigitString("0");
    int n = a.value.length(), m = b.value.length();
    vector<int> res(n + m, 0);
    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            int mul = (a.value[i] - '0') * (b.value[j] - '0');
            int sum = mul + res[i + j + 1];
            res[i + j + 1] = sum % 10;
            res[i + j] += sum / 10;
        }
    }
    string s = "";
    for (int num : res) s += to_string(num);
    DigitString result(s);
    result.RemoveLeadingZeros();
    return result;
}

DigitString operator/(const DigitString& a, const DigitString& b) throw(DivisionByZeroException) {
    if (b.value == "0") throw DivisionByZeroException("Ділення на нуль у класі DigitString!");
    DigitString current("0"), res("0");
    for (char c : a.value) {
        current = current * DigitString("10") + DigitString(string(1, c));
        int count = 0;
        while (current >= b) {
            current = current - b;
            count++;
        }
        res = res * DigitString("10") + DigitString(to_string(count));
    }
    res.RemoveLeadingZeros();
    return res;
}

DigitString operator%(const DigitString& a, const DigitString& b) throw(DivisionByZeroException) {
    if (b.value == "0") throw DivisionByZeroException("Ділення на нуль у класі DigitString!");
    DigitString current("0");
    for (char c : a.value) {
        current = current * DigitString("10") + DigitString(string(1, c));
        while (current >= b) current = current - b;
    }
    return current;
}

ostream& operator<<(ostream& out, const DigitString& obj) {
    out << string(obj);
    return out;
}

istream& operator>>(istream& in, DigitString& obj) {
    string temp;
    in >> temp;
    obj.SetValue(temp);
    return in;
}
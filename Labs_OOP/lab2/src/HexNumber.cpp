#include "../include/HexNumber.hpp"
#include <stdexcept>
#include <algorithm>

HexNumber::HexNumber() : digits({0}) {}

HexNumber::HexNumber(const size_t& n, unsigned char t) {
    if (n == 0) {
        throw std::invalid_argument("Size cannot be zero");
    }
    if (t > 15) {
        throw std::invalid_argument("Hex digit must be between 0 and 15");
    }
    digits.resize(n, t);
    removeLeadingZeros();
}

HexNumber::HexNumber(const std::initializer_list<unsigned char>& t) {
    if (t.size() == 0) {
        digits = {0};
        return;
    }
    for (auto digit : t) {
        if (digit > 15) {
            throw std::invalid_argument("Hex digit must be between 0 and 15");
        }
        digits.push_back(digit);
    }
    removeLeadingZeros();
}

HexNumber::HexNumber(const std::string& t) {
    if (t.empty()) {
        throw std::invalid_argument("String cannot be empty");
    }
    for (size_t i = 0; i < t.length(); ++i) {
        digits.push_back(charToHex(t[i]));
    }
    removeLeadingZeros();
}

HexNumber::HexNumber(const HexNumber& other) : digits(other.digits) {}

HexNumber::HexNumber(HexNumber&& other) noexcept : digits(std::move(other.digits)) {
    other.digits = {0};
}

HexNumber::~HexNumber() noexcept {}

HexNumber& HexNumber::operator=(const HexNumber& other) {
    if (this != &other) {
        digits = other.digits;
    }
    return *this;
}

HexNumber& HexNumber::operator=(HexNumber&& other) noexcept {
    if (this != &other) {
        digits = std::move(other.digits);
        other.digits = {0};
    }
    return *this;
}

unsigned char HexNumber::charToHex(char c) {
    if (c >= '0' && c <= '9') {
        return static_cast<unsigned char>(c - '0');
    } else if (c >= 'A' && c <= 'F') {
        return static_cast<unsigned char>(c - 'A' + 10);
    } else if (c >= 'a' && c <= 'f') {
        return static_cast<unsigned char>(c - 'a' + 10);
    } else {
        throw std::invalid_argument(std::string("Invalid hex character: ") + c);
    }
}

char HexNumber::hexToChar(unsigned char hex) {
    if (hex < 10) {
        return static_cast<char>('0' + hex);
    } else if (hex < 16) {
        return static_cast<char>('A' + (hex - 10));
    } else {
        throw std::invalid_argument("Invalid hex digit");
    }
}

void HexNumber::removeLeadingZeros() {
    size_t firstNonZero = 0;
    while (firstNonZero < digits.size() && digits[firstNonZero] == 0) {
        firstNonZero++;
    }
    if (firstNonZero == digits.size()) {
        digits = {0};
        return;
    }
    digits.erase(digits.begin(), digits.begin() + firstNonZero);
}

HexNumber HexNumber::add(const HexNumber& other) const {
    std::vector<unsigned char> result;
    size_t maxLength = std::max(digits.size(), other.digits.size());
    std::vector<unsigned char> a = digits;
    std::vector<unsigned char> b = other.digits;
    
    while (a.size() < maxLength) {
        a.insert(a.begin(), 0);
    }
    while (b.size() < maxLength) {
        b.insert(b.begin(), 0);
    }
    unsigned char carry = 0;
    for (int i = maxLength - 1; i >= 0; --i) {
        unsigned char sum = a[i] + b[i] + carry;
        carry = sum / 16;
        result.insert(result.begin(), sum % 16);
    }
    if (carry) {
        result.insert(result.begin(), carry);
    }
    
    HexNumber hexResult;
    hexResult.digits = result;
    hexResult.removeLeadingZeros();
    return hexResult;
}

HexNumber HexNumber::subtract(const HexNumber& other) const {
    if (lessThan(other)) {
        throw std::invalid_argument("Cannot subtract larger number from smaller");
    }
    
    std::vector<unsigned char> result;
    std::vector<unsigned char> a = digits;
    std::vector<unsigned char> b = other.digits;
    size_t maxLength = std::max(a.size(), b.size());
    while (a.size() < maxLength){
        a.insert(a.begin(), 0);
    }
    while (b.size() < maxLength) {
        b.insert(b.begin(), 0);
    }
    unsigned char borrow = 0;
    for (int i = maxLength - 1; i >= 0; --i) {
        int diff = a[i] - b[i] - borrow;
        if (diff < 0) {
            diff += 16;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.insert(result.begin(), static_cast<unsigned char>(diff));
    }
    
    HexNumber hexResult;
    hexResult.digits = result;
    hexResult.removeLeadingZeros();
    return hexResult;
}

bool HexNumber::equals(const HexNumber& other) const {
    return digits == other.digits;
}

bool HexNumber::lessThan(const HexNumber& other) const {
    if (digits.size() != other.digits.size()) {
        return digits.size() < other.digits.size();
    }
    for (size_t i = 0; i < digits.size(); ++i) {
        if (digits[i] != other.digits[i]) {
            return digits[i] < other.digits[i];
        }
    }
    return false;
}

bool HexNumber::greaterThan(const HexNumber& other) const {
    return !lessThan(other) && !equals(other);
}

std::string HexNumber::toString() const {
    if (digits.empty()) {
        return "0";
    }
    std::string result;
    for (size_t i = 0; i < digits.size(); ++i) {
        result += hexToChar(digits[i]);
    }
    return result;
}

size_t HexNumber::getLength() const {
    return digits.size();
}
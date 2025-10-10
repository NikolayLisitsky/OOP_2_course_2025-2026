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
    
    for (char c : t) {
        digits.push_back(charToHex(c));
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
        return c - '0';
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    throw std::invalid_argument("Invalid hex character");
}

char HexNumber::hexToChar(unsigned char hex) {
    if (hex < 10) {
        return '0' + hex;
    }
    if (hex < 16) {
        return 'A' + (hex - 10);
    }
    throw std::invalid_argument("Invalid hex digit");
}

void HexNumber::removeLeadingZeros() {
    auto it = digits.begin();
    while (it != digits.end() && *it == 0) {
        it++;
    }
    
    if (it == digits.end()) {
        digits = {0};
    } else {
        digits.erase(digits.begin(), it);
    }
}

HexNumber HexNumber::add(const HexNumber& other) const {
    std::vector<unsigned char> result;
    size_t maxSize = std::max(digits.size(), other.digits.size());
    
    std::vector<unsigned char> left = digits;
    std::vector<unsigned char> right = other.digits;
    
    // Pad the shorter number with leading zeros
    left.insert(left.begin(), maxSize - left.size(), 0);
    right.insert(right.begin(), maxSize - right.size(), 0);
    
    unsigned char carry = 0;
    for (int i = maxSize - 1; i >= 0; i--) {
        unsigned char sum = left[i] + right[i] + carry;
        carry = sum / 16;
        result.insert(result.begin(), sum % 16);
    }
    
    if (carry > 0) {
        result.insert(result.begin(), carry);
    }
    
    HexNumber sumResult;
    sumResult.digits = result;
    sumResult.removeLeadingZeros();
    return sumResult;
}

HexNumber HexNumber::subtract(const HexNumber& other) const {
    if (lessThan(other)) {
        throw std::invalid_argument("Cannot subtract larger number");
    }
    
    std::vector<unsigned char> result;
    size_t maxSize = std::max(digits.size(), other.digits.size());
    
    std::vector<unsigned char> left = digits;
    std::vector<unsigned char> right = other.digits;
    
    // Pad the shorter number with leading zeros
    left.insert(left.begin(), maxSize - left.size(), 0);
    right.insert(right.begin(), maxSize - right.size(), 0);
    
    unsigned char borrow = 0;
    for (int i = maxSize - 1; i >= 0; i--) {
        int difference = left[i] - right[i] - borrow;
        
        if (difference < 0) {
            difference += 16;
            borrow = 1;
        } else {
            borrow = 0;
        }
        
        result.insert(result.begin(), static_cast<unsigned char>(difference));
    }
    
    HexNumber diffResult;
    diffResult.digits = result;
    diffResult.removeLeadingZeros();
    return diffResult;
}

bool HexNumber::equals(const HexNumber& other) const {
    return digits == other.digits;
}

bool HexNumber::lessThan(const HexNumber& other) const {
    if (digits.size() != other.digits.size()) {
        return digits.size() < other.digits.size();
    }
    
    for (size_t i = 0; i < digits.size(); i++) {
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
    std::string output;
    for (unsigned char digit : digits) {
        output += hexToChar(digit);
    }
    return output;
}

size_t HexNumber::getLength() const {
    return digits.size();
}
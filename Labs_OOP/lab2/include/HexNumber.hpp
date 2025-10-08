#ifndef HEXNUMBER_HPP
#define HEXNUMBER_HPP

#include <string>
#include <vector>

class HexNumber {
private:
    std::vector<unsigned char> digits;
    
    static unsigned char charToHex(char c);
    static char hexToChar(unsigned char hex);
    void removeLeadingZeros();
    
public:
    HexNumber();
    HexNumber(const size_t& n, unsigned char t = 0);
    HexNumber(const std::initializer_list<unsigned char>& t);
    HexNumber(const std::string& t);
    HexNumber(const HexNumber& other);
    HexNumber(HexNumber&& other) noexcept;
    virtual ~HexNumber() noexcept;
    
    HexNumber& operator=(const HexNumber& other);
    HexNumber& operator=(HexNumber&& other) noexcept;
    
    HexNumber add(const HexNumber& other) const;
    HexNumber subtract(const HexNumber& other) const;
    
    bool equals(const HexNumber& other) const;
    bool lessThan(const HexNumber& other) const;
    bool greaterThan(const HexNumber& other) const;
    
    std::string toString() const;
    size_t getLength() const;
    
    const std::vector<unsigned char>& getDigits() const {return digits;}
};

#endif
#pragma once
#include <string>

class PasswordGenerator {
private:
    int length;
    bool useDigits;
    bool useUpper;
    bool useSymbols;

    static const std::string LOWER;
    static const std::string UPPER;
    static const std::string DIGITS;
    static const std::string SYMBOLS;

public:
    PasswordGenerator(int len, bool digits, bool upper, bool symbols);

    std::string generate() const;

    int  getLength()     const { return length; }
    bool getUseDigits()  const { return useDigits; }
    bool getUseUpper()   const { return useUpper; }
    bool getUseSymbols() const { return useSymbols; }
};
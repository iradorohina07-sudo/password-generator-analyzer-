#include "PasswordGenerator.h"
#include <random>
#include <stdexcept>
#include <algorithm>

const std::string PasswordGenerator::LOWER   = "abcdefghijklmnopqrstuvwxyz";
const std::string PasswordGenerator::UPPER   = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string PasswordGenerator::DIGITS  = "0123456789";
const std::string PasswordGenerator::SYMBOLS = "!@#$%^&*()_+-=[]{}|;:,.<>?";

PasswordGenerator::PasswordGenerator(int len, bool digits, bool upper, bool symbols)
    : length(len), useDigits(digits), useUpper(upper), useSymbols(symbols) {
    if (len < 4 || len > 64)
        throw std::invalid_argument("Длина должна быть от 4 до 64");
}

std::string PasswordGenerator::generate() const {
    std::random_device rd;
    std::mt19937 gen(rd());
    auto pick = [&gen](const std::string& chars) {
        std::uniform_int_distribution<std::size_t> dist(0, chars.size() - 1);
        return chars[dist(gen)];
    };

    std::string pool = LOWER;
    if (useDigits)  pool += DIGITS;
    if (useUpper)   pool += UPPER;
    if (useSymbols) pool += SYMBOLS;

    // Сначала выделяем отдельное место каждой выбранной категории.
    std::string password;
    password.reserve(length);
    password += pick(LOWER);
    if (useDigits)  password += pick(DIGITS);
    if (useUpper)   password += pick(UPPER);
    if (useSymbols) password += pick(SYMBOLS);

    while (password.size() < static_cast<std::size_t>(length))
        password += pick(pool);

    std::shuffle(password.begin(), password.end(), gen);
    return password;
}

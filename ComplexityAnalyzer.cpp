#include "ComplexityAnalyzer.h"
#include <cctype>

int ComplexityAnalyzer::analyze(const std::string& password) const {
    bool hasLower  = false;
    bool hasUpper  = false;
    bool hasDigit  = false;
    bool hasSymbol = false;

    for (char c : password) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (std::islower(uc))      hasLower  = true;
        else if (std::isupper(uc)) hasUpper  = true;
        else if (std::isdigit(uc)) hasDigit  = true;
        else if (!std::isalnum(uc)) hasSymbol = true;
    }

    int score = 0;
    if (hasLower)  score += 5;
    if (hasUpper)  score += 5;
    if (hasDigit)  score += 5;
    if (hasSymbol) score += 5;
    return score;
}

int ComplexityAnalyzer::maxScore() const {
    return 20; // 4 категории по 5 баллов
}
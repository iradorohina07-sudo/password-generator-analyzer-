#include "LengthAnalyzer.h"

int LengthAnalyzer::analyze(const std::string& password) const {
    if (password.length() >= 12) return 10;
    if (password.length() >= 8)  return 6;
    return 2;
}

int LengthAnalyzer::maxScore() const {
    return 10;
}
#pragma once
#include "IAnalyzer.h"

class LengthAnalyzer : public IAnalyzer {
public:
    int analyze(const std::string& password) const override;
    int maxScore() const override;
};
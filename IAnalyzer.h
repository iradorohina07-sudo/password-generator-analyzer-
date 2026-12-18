#pragma once
#include <string>

class IAnalyzer {
public:
    virtual ~IAnalyzer() = default;
    virtual int analyze(const std::string& password) const = 0;
    virtual int maxScore() const = 0;
};
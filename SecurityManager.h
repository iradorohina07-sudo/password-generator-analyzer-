#pragma once
#include <string>
#include <vector>
#include <memory>
#include "IAnalyzer.h"

class SecurityManager {
private:
    std::vector<std::string> history;
    std::vector<std::shared_ptr<IAnalyzer>> analyzers;

public:
    SecurityManager();

    void checkPassword(const std::string& password);
    void printHistory() const;

    int totalMaxScore() const;
};
#include "SecurityManager.h"
#include "LengthAnalyzer.h"
#include "ComplexityAnalyzer.h"
#include <iostream>

SecurityManager::SecurityManager() {
    analyzers.push_back(std::make_shared<LengthAnalyzer>());
    analyzers.push_back(std::make_shared<ComplexityAnalyzer>());
}

int SecurityManager::totalMaxScore() const {
    int sum = 0;
    for (const auto& a : analyzers) sum += a->maxScore();
    return sum;
}

void SecurityManager::checkPassword(const std::string& password) {
    if (password.empty() || password.find_first_not_of(" ") == std::string::npos) {
        std::cout << "Пароль не должен быть пустым.\n";
        return;
    }
    for (unsigned char c : password) {
        if (c < 33 || c > 126) {
            std::cout << "Допустимы только символы ASCII без пробелов.\n";
            return;
        }
    }

    int totalScore = 0;
    for (const auto& analyzer : analyzers) {
        totalScore += analyzer->analyze(password);
    }

    int maxScore = totalMaxScore();
    int percent = (maxScore > 0) ? (totalScore * 100) / maxScore : 0;
    if (percent > 100) percent = 100;

    std::cout << "Баллы: " << totalScore << " из " << maxScore << "\n";
    std::cout << "Учебная оценка: " << percent << "%\n";

    if (percent >= 80)      std::cout << "Статус: ОЧЕНЬ НАДЁЖНЫЙ\n";
    else if (percent >= 60) std::cout << "Статус: НАДЁЖНЫЙ\n";
    else if (percent >= 40) std::cout << "Статус: СРЕДНИЙ\n";
    else                    std::cout << "Статус: СЛАБЫЙ\n";

    history.push_back(std::to_string(percent) + "%");
}

void SecurityManager::printHistory() const {
    std::cout << "\n--- История оценок ---\n";
    if (history.empty()) {
        std::cout << "(пусто)\n";
        return;
    }
    for (const auto& p : history) {
        std::cout << p << "\n";
    }
}
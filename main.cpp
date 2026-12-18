#include <iostream>
#include <string>
#include <sstream>
#include <cstdlib>

#include "PasswordGenerator.h"
#include "SecurityManager.h"

#ifdef _WIN32
#include <windows.h>
#endif

static std::string readLine() {
    std::string line;
    if (!std::getline(std::cin, line)) std::exit(0);
    return line;
}

static int readInt(const std::string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        std::cout << prompt;
        std::istringstream input(readLine());
        char extra;
        if (input >> value && !(input >> extra) && value >= minVal && value <= maxVal)
            return value;
        std::cout << "Ошибка ввода. Введите число от " << minVal << " до " << maxVal << ".\n";
    }
}

static bool readBool(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt << " (y/n): ";
        s = readLine();
        if (s == "y" || s == "Y" || s == "д" || s == "Д") return true;
        if (s == "n" || s == "N" || s == "н" || s == "Н") return false;
        std::cout << "Введите y или n.\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    SecurityManager manager;

    std::cout << "=== Генератор и анализатор паролей ===\n";

    while (true) {
        std::cout << "\nМеню:\n"
                  << "  1 - Сгенерировать пароль\n"
                  << "  2 - Проверить свой пароль\n"
                  << "  3 - Показать историю\n"
                  << "  0 - Выход\n";

        int choice = readInt("Выбор: ", 0, 3);

        if (choice == 0) {
            std::cout << "Выход.\n";
            break;
        }
        else if (choice == 1) {
            int len = readInt("Длина пароля (4-64): ", 4, 64);
            bool digits  = readBool("Использовать цифры?");
            bool upper   = readBool("Использовать заглавные буквы?");
            bool symbols = readBool("Использовать спецсимволы?");

            PasswordGenerator gen(len, digits, upper, symbols);
            std::string pass = gen.generate();

            std::cout << "\nСгенерированный пароль: " << pass << "\n";
            manager.checkPassword(pass);
        }
        else if (choice == 2) {
            std::cout << "Введите учебный пароль (латиница, цифры, знаки без пробелов): ";
            std::string pass = readLine();
            manager.checkPassword(pass);
        }
        else if (choice == 3) {
            manager.printHistory();
        }
    }

    return 0;
}

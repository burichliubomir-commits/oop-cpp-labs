#include <iostream>
#include <fstream>
#include <strstream>
#include <limits>
#include <stdexcept>
#include "Football.h"

int main() {
    Football match("Champions_League", 2, 1, 4);
    const char* fileName = "football.txt";
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n1. Показати матч (успадковані та override методи)\n"
                  << "2. Ввести матч з консолі (operator>>)\n"
                  << "3. Записати матч у файл (ofstream)\n"
                  << "4. Зчитати матч із файлу (ifstream)\n"
                  << "5. Рядковий потік поверх char[] (istrstream / ostrstream)\n"
                  << "6. Поліморфізм (SportGame* -> Football)\n"
                  << "0. Вихід\n> ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        try {
            switch (choice) {
                case 1: {
                    std::cout << "\n----------------------------------------\n"
                              << match << "\n"
                              << "----------------------------------------\n";
                    break;
                }
                case 2: {
                    std::cout << "Введіть (Ліга Голи1 Голи2 ДоданийЧас): ";
                    if (!(std::cin >> match)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        throw std::runtime_error("Помилка формату вводу");
                    }
                    break;
                }
                case 3: {
                    std::ofstream out(fileName);
                    if (!out) throw std::runtime_error("Не вдалося відкрити файл для запису");
                    out << match.getLeague() << " "
                        << match.getHomeGoals() << " "
                        << match.getAwayGoals() << " "
                        << match.getExtraTime() << "\n";
                    std::cout << "Записано у " << fileName << "\n";
                    break;
                }
                case 4: {
                    std::ifstream in(fileName);
                    if (!in) throw std::runtime_error("Файл не знайдено");
                    Football temp;
                    if (!(in >> temp)) throw std::runtime_error("Помилка читання з файлу");
                    match = temp;
                    std::cout << "Зчитано з файлу:\n" << match << "\n";
                    break;
                }
                case 5: {
                    char input[] = "La_Liga 3 3 6";
                    std::istrstream inStr(input);
                    Football streamMatch;
                    if (!(inStr >> streamMatch)) throw std::runtime_error("Помилка читання з рядка");

                    char output[512] = {};
                    std::ostrstream outStr(output, sizeof(output));
                    streamMatch.printInfo(outStr);
                    outStr << std::ends; // ставимо '\0' в кінець масиву

                    std::cout << "З рядкового потоку:\n" << output << "\n";
                    break;
                }
                case 6: {
                    SportGame* ptr = new Football("UPL", 1, 0, 3);
                    std::cout << *ptr << "\n";
                    delete ptr;
                    break;
                }
                case 0:
                    break;
                default:
                    std::cout << "Невірний вибір\n";
            }
        } catch (const std::exception& e) {
            std::cerr << "Помилка: " << e.what() << "\n";
        }
    }
    return 0;
}
#include <iostream>
#include <stdexcept>
#include "ArrayUtils.h"

template <typename T>
static T readInput(const char* prompt) {
    T value;
    std::cout << prompt;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        throw std::invalid_argument("Введено некоректне значення!");
    }
    std::cin.ignore(10000, '\n');
    return value;
}

template <typename T>
static void handleArray(T* arr, int size) {
    std::cout << "\nПоточний список елементів:\n";
    printArray(arr, size);

    int index = readInput<int>("Введіть індекс елемента для заміни: ");
    if (index < 0 || index >= size) {
        throw std::out_of_range("Індекс поза межами масиву!");
    }

    T newValue = readInput<T>("Введіть нове значення: ");
    replaceElement(arr, size, index, newValue);

    std::cout << "Оновлений список елементів:\n";
    printArray(arr, size);
}

int main() {
    int intArr[] = {10, 20, 30, 40, 50};
    constexpr int intSize = sizeof(intArr) / sizeof(intArr[0]);

    double doubleArr[] = {1.5, 2.5, 3.5, 4.5};
    constexpr int doubleSize = sizeof(doubleArr) / sizeof(doubleArr[0]);

    int choice = -1;

    do {
        std::cout << "\n-- Меню:\n";
        std::cout << "1. Робота з масивом int\n";
        std::cout << "2. Робота з масивом double\n";
        std::cout << "0. Вихід\n";

        try {
            choice = readInput<int>("Ваш вибір: ");

            switch (choice) {
                case 1:
                    handleArray(intArr, intSize);
                    break;
                case 2:
                    handleArray(doubleArr, doubleSize);
                    break;
                case 0:
                    std::cout << "Завершення роботи програми.\n";
                    break;
                default:
                    std::cout << "Невірний пункт меню! Спробуйте ще раз.\n";
                    break;
            }
        } catch (const std::exception& e) {
            std::cerr << "Помилка: " << e.what() << "\n";
        }
    } while (choice != 0);

    return 0;
}
#include <iostream>
#include <stdexcept>
#include "FileHandler.h"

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
static void printArray(const T* arr, const int size) {
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << "   ";
    }
    std::cout << "\n";
}

template <typename T>
static void processFile(const char* filename, const T* sourceArr, int size) {
    FileHandler<T> handler(filename);

    std::cout << "\nВихідний масив: ";
    printArray(sourceArr, size);

    handler.open(std::ios::out | std::ios::trunc);
    handler.write(sourceArr, size);
    handler.close();
    std::cout << "Дані записано у файл '" << filename << "'.\n";

    T* buffer = new T[size]{};
    try {
        handler.open(std::ios::in);
        int readCount = handler.read(buffer, size);
        handler.close();

        std::cout << "Зчитано з файлу (" << readCount << " ел.): ";
        printArray(buffer, readCount);
    } catch (...) {
        delete[] buffer;
        throw;
    }

    delete[] buffer;
}

int main() {
    // int
    const int intData[] = {10, 25, 40, 55, 70};
    constexpr int intSize = sizeof(intData) / sizeof(intData[0]);

    // double
    constexpr double doubleData[] = {1.25, 3.5, 7.75, 9.1};
    constexpr int doubleSize = sizeof(doubleData) / sizeof(doubleData[0]);

    int choice = -1;

    do {
        std::cout << "\n-- Меню:\n";
        std::cout << "1. Запис та зчитування масиву int (int_data.txt)\n";
        std::cout << "2. Запис та зчитування масиву double (double_data.txt)\n";
        std::cout << "0. Вихід\n";

        try {
            choice = readInput<int>("Ваш вибір: ");

            switch (choice) {
                case 1:
                    processFile("int_data.txt", intData, intSize);
                    break;
                case 2:
                    processFile("double_data.txt", doubleData, doubleSize);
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
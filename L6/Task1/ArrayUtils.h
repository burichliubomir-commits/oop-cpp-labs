#pragma once

#include <iostream>
#include <stdexcept>

template <typename T>
void replaceElement(T* arr, const int size, int index, const T& newValue) {
    if (arr == nullptr || size <= 0) {
        throw std::invalid_argument("Масив порожній або не ініціалізований.");
    }
    if (index < 0 || index >= size) {
        throw std::out_of_range("Індекс виходить за межі масиву.");
    }
    arr[index] = newValue;
}

template <typename T>
void printArray(const T* arr, const int size) {
    for (int i = 0; i < size; ++i) {
        std::cout << "[" << i << "] = " << arr[i] << "   ";
    }
    std::cout << "\n";
}
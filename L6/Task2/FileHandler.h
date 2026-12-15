#pragma once

#include <fstream>
#include <cstring>
#include <stdexcept>

template <typename T>
class FileHandler {
private:
    char* filename;
    std::fstream file;

    static char* copyStr(const char* src) {
        if (src == nullptr || src[0] == '\0') {
            throw std::invalid_argument("Ім'я файлу не може бути порожнім.");
        }
        char* dest = new char[std::strlen(src) + 1];
        std::strcpy(dest, src);
        return dest;
    }

public:
    explicit FileHandler(const char* fname) : filename(copyStr(fname)) {}

    FileHandler(const FileHandler&) = delete;
    FileHandler& operator=(const FileHandler&) = delete;

    ~FileHandler() {
        close();
        delete[] filename;
    }

    void open(const std::ios::openmode mode) {
        close();
        file.clear();
        file.open(filename, mode);
        if (!file.is_open()) {
            throw std::runtime_error("Не вдалося відкрити файл.");
        }
    }

    void close() {
        if (file.is_open()) {
            file.close();
        }
    }

    void write(const T& item) {
        if (!file.is_open()) {
            throw std::runtime_error("Файл не відкрито для запису.");
        }
        file << item << '\n';
        if (file.fail()) {
            throw std::runtime_error("Помилка запису у файл.");
        }
    }

    void write(const T* arr, const int size) {
        if (arr == nullptr || size <= 0) {
            throw std::invalid_argument("Некоректний масив для запису.");
        }
        for (int i = 0; i < size; ++i) {
            write(arr[i]);
        }
    }

    bool read(T& item) {
        if (!file.is_open()) {
            throw std::runtime_error("Файл не відкрито для зчитування.");
        }
        return static_cast<bool>(file >> item);
    }

    int read(T* arr, const int maxSize) {
        if (arr == nullptr || maxSize <= 0) {
            throw std::invalid_argument("Некоректний буфер для зчитування.");
        }
        int count = 0;
        while (count < maxSize && read(arr[count])) {
            ++count;
        }
        return count;
    }
};
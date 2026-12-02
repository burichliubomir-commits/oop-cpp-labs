#include "Employee.h"
#include <cstring>
#include <ostream>

char* Employee::copyString(const char *src) {
    if (src == nullptr) return nullptr;
    char* dest = new char[std::strlen(src) + 1];
    std::strcpy(dest, src);
    return dest;
}

Employee::Employee(const char* name, const int id)
    : name(copyString(name)), id(id >= 0 ? id : 0) {}

Employee::Employee(const Employee& other)
    : name(copyString(other.name)), id(other.id >= 0 ? other.id : 0) {}

Employee& Employee::operator=(const Employee& other) {
    if (this == &other) return *this;
    delete[] name;
    name = copyString(other.name);
    id = other.id;
    return *this;
}

void Employee::setName(const char *newName) {
    if (newName == nullptr || this->name == newName) return;
    delete[] name;
    name = copyString(newName);
}

void Employee::setId(const int newId) {
    id = newId >= 0 ? newId : 0;
}

void Employee::printInfo(std::ostream &os) const {
    os << "ID: "           << getId()
       << "\n| ПІБ: "      << getName()
       << "\n| Зарплата: " << calculateSalary() << " грн" << std::endl;
}

std::ostream & operator<<(std::ostream &os, const Employee &emp) {
    emp.printInfo(os);
    return os;
}

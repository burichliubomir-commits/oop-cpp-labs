#pragma once
#include <iosfwd>

class Employee {
protected:
    char *name{nullptr};
    int id{};

    static char* copyString(const char *src);
public:
    Employee() = default;
    Employee(const char* name, int id);
    Employee(const Employee& other);
    Employee& operator=(const Employee& other);

    virtual ~Employee() { delete[] name; }

    const char* getName() const { return name ? name : "Невідомий"; }
    int getId() const { return id; }

    void setName(const char* newName);
    void setId(int newId);

    virtual double calculateSalary() const = 0;
    virtual void printInfo(std::ostream& os) const;

    friend std::ostream& operator<<(std::ostream& os, const Employee& emp);
};

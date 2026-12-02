#include <iostream>
#include "HourlyEmployee.h"
#include "SalariedEmployee.h"

static void printTeam(const char* teamName, Employee* team[], int size) {
    std::cout << "=== " << teamName << " ===\n";
    double total = 0.0;

    for (int i = 0; i < size; ++i) {
        std::cout << *team[i] << "-------------------------\n";
        total += team[i]->calculateSalary();
    }

    std::cout << "Загальна зарплата: " << total << " грн\n\n";
}

int main() {
    Employee* team1[2] = {
        new HourlyEmployee("Петренко Іван", 101, 450.0, 160.0),
        new SalariedEmployee("Коваль Олена", 102, 42000.0, 8000.0)
    };

    Employee* team2[2] = {
        new HourlyEmployee("Шевченко Максим", 201, 300.0, 175.0),
        new SalariedEmployee("Ткаченко Дмитро", 202, 28000.0)
    };

    printTeam("Команда розробки", team1, 2);
    printTeam("Команда тестування", team2, 2);

    const Employee& empRef = *team1[0];
    std::cout << "Виклик через посилання: " << empRef.getName()
              << " — " << empRef.calculateSalary() << " грн\n";

    for (int i = 0; i < 2; ++i) {
        delete team1[i];
        delete team2[i];
    }

    return 0;
}
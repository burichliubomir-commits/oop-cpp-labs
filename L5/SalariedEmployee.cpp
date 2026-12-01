#include "SalariedEmployee.h"
#include <ostream>

SalariedEmployee::SalariedEmployee(const char* name, const int id, const double monthlySalary, const double bonus)
    : Employee(name, id),
      monthlySalary(monthlySalary >= 0 ? monthlySalary : 0.0),
      bonus(bonus >= 0 ? bonus : 0.0) {}

void SalariedEmployee::setMonthlySalary(const double newSalary) {
    monthlySalary = (newSalary >= 0) ? newSalary : 0.0;
}

void SalariedEmployee::setBonus(const double newBonus) {
    bonus = (newBonus >= 0) ? newBonus : 0.0;
}

double SalariedEmployee::calculateSalary() const {
    return monthlySalary + bonus;
}

void SalariedEmployee::printInfo(std::ostream& os) const {
    Employee::printInfo(os);
    os << "| Тип: Фіксований оклад\n"
       << "| Оклад: " << monthlySalary << " грн\n"
       << "| Премія: " << bonus << " грн\n";
}
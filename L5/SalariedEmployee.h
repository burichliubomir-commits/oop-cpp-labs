#pragma once
#include "Employee.h"

class SalariedEmployee : public Employee {
private:
    double monthlySalary{};
    double bonus{};

public:
    SalariedEmployee() = default;
    SalariedEmployee(const char* name, int id, double monthlySalary, double bonus = 0.0);

    double getMonthlySalary() const { return monthlySalary; }
    double getBonus() const { return bonus; }

    void setMonthlySalary(double newSalary);
    void setBonus(double newBonus);

    double calculateSalary() const override;
    void printInfo(std::ostream& os) const override;
};
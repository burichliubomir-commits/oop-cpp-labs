#pragma once
#include "Employee.h"

class HourlyEmployee : public Employee {
private:
    double hourlyRate{};
    double hoursWorked{};
public:
    HourlyEmployee() = default;
    HourlyEmployee(const char* name, int id, double hourlyRate, double hoursWorked);

    double getHourlyRate() const { return hourlyRate; }
    double getHoursWorked() const { return hoursWorked; }

    void setHourlyRate(double newRate);
    void setHoursWorked(double newWorked);

    double calculateSalary() const override;
    void printInfo(std::ostream &os) const override;

};

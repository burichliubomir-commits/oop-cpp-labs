#include "HourlyEmployee.h"
#include <ostream>

HourlyEmployee::HourlyEmployee(const char* name, const int id, const double hourlyRate, const double hoursWorked)
    : Employee(name, id),
      hourlyRate(hourlyRate >= 0 ? hourlyRate : 0.0),
      hoursWorked(hoursWorked >= 0 ? hoursWorked : 0.0) {}

void HourlyEmployee::setHourlyRate(const double newRate) {
    hourlyRate = (newRate >= 0) ? newRate : 0.0;
}

void HourlyEmployee::setHoursWorked(const double newWorked) {
    hoursWorked = (newWorked >= 0) ? newWorked : 0.0;
}

double HourlyEmployee::calculateSalary() const {
    return hourlyRate * hoursWorked;
}

void HourlyEmployee::printInfo(std::ostream& os) const {
    Employee::printInfo(os);
    os << "| Тип: Погодинна оплата\n"
       << "| Ставка: " << hourlyRate << " грн/год\n"
       << "| Відпрацьовано: " << hoursWorked << " год\n";
}
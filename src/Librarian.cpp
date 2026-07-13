#include "Librarian.h"
#include <iostream>

Librarian::Librarian(int id_, std::string name_, std::string email_, std::string employeeId_)
    : Person(id_, std::move(name_), std::move(email_)), employeeId(std::move(employeeId_)) {}

std::string Librarian::getRole() const { return "Librarian"; }

void Librarian::displayInfo() const {
    Person::displayInfo();
    std::cout << " | Employee ID: " << employeeId << "\n";
}

const std::string &Librarian::getEmployeeId() const { return employeeId; }

#pragma once
#include "Person.h"

class Librarian : public Person {
private:
    std::string employeeId;

public:
    Librarian(int id_, std::string name_, std::string email_, std::string employeeId_);

    std::string getRole() const override;
    void displayInfo() const override;

    const std::string &getEmployeeId() const;
};

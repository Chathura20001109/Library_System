#include "Person.h"
#include <iostream>

Person::Person(int id_, std::string name_, std::string email_)
    : id(id_), name(std::move(name_)), email(std::move(email_)) {}

int Person::getId() const { return id; }
const std::string &Person::getName() const { return name; }
const std::string &Person::getEmail() const { return email; }

void Person::displayInfo() const {
    std::cout << "[" << getRole() << "] ID: " << id << " | Name: " << name
              << " | Email: " << email;
}

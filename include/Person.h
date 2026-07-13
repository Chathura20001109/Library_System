#pragma once
#include <string>

// Abstract base class demonstrating polymorphism: Member and Librarian
// both derive from Person and override getRole()/displayInfo().
class Person {
protected:
    int id;
    std::string name;
    std::string email;

public:
    Person(int id_, std::string name_, std::string email_);
    virtual ~Person() = default;

    int getId() const;
    const std::string &getName() const;
    const std::string &getEmail() const;

    virtual std::string getRole() const = 0; // pure virtual -> abstract class
    virtual void displayInfo() const;
};

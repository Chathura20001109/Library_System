#pragma once
#include "Person.h"
#include <vector>

enum class MembershipType { STANDARD, PREMIUM };

std::string membershipTypeToString(MembershipType t);
MembershipType stringToMembershipType(const std::string &s);

class Member : public Person {
private:
    MembershipType type;
    std::vector<int> borrowedBookIds;
    std::vector<int> reservedBookIds;
    double fineBalance;

public:
    Member(int id_, std::string name_, std::string email_,
           MembershipType type_ = MembershipType::STANDARD);

    std::string getRole() const override;
    void displayInfo() const override;

    MembershipType getMembershipType() const;
    int getBorrowLimit() const; // PREMIUM = 8, STANDARD = 4

    const std::vector<int> &getBorrowedBooks() const;
    void borrowBook(int bookId);
    void returnBookId(int bookId);

    const std::vector<int> &getReservedBooks() const;
    void addReservation(int bookId);
    void removeReservation(int bookId);

    double getFineBalance() const;
    void addFine(double amount);
    void payFine(double amount);
    bool hasOutstandingFines() const;

    // Needed for file persistence round-tripping
    void setBorrowedBooks(std::vector<int> ids);
    void setReservedBooks(std::vector<int> ids);
    void setFineBalance(double balance);
};

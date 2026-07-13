#include "Member.h"
#include "Exceptions.h"
#include <algorithm>
#include <iostream>

std::string membershipTypeToString(MembershipType t) {
    return t == MembershipType::PREMIUM ? "PREMIUM" : "STANDARD";
}

MembershipType stringToMembershipType(const std::string &s) {
    return s == "PREMIUM" ? MembershipType::PREMIUM : MembershipType::STANDARD;
}

Member::Member(int id_, std::string name_, std::string email_, MembershipType type_)
    : Person(id_, std::move(name_), std::move(email_)), type(type_), fineBalance(0.0) {}

std::string Member::getRole() const { return "Member"; }

void Member::displayInfo() const {
    Person::displayInfo();
    std::cout << " | Membership: " << membershipTypeToString(type)
              << " | Borrowed: " << borrowedBookIds.size() << "/" << getBorrowLimit()
              << " | Fines: " << fineBalance << "\n";
}

MembershipType Member::getMembershipType() const { return type; }

int Member::getBorrowLimit() const { return type == MembershipType::PREMIUM ? 8 : 4; }

const std::vector<int> &Member::getBorrowedBooks() const { return borrowedBookIds; }

void Member::borrowBook(int bookId) {
    if (static_cast<int>(borrowedBookIds.size()) >= getBorrowLimit()) {
        throw BorrowLimitExceededException(name);
    }
    borrowedBookIds.push_back(bookId);
}

void Member::returnBookId(int bookId) {
    borrowedBookIds.erase(std::remove(borrowedBookIds.begin(), borrowedBookIds.end(), bookId),
                           borrowedBookIds.end());
}

const std::vector<int> &Member::getReservedBooks() const { return reservedBookIds; }

void Member::addReservation(int bookId) { reservedBookIds.push_back(bookId); }

void Member::removeReservation(int bookId) {
    reservedBookIds.erase(std::remove(reservedBookIds.begin(), reservedBookIds.end(), bookId),
                           reservedBookIds.end());
}

double Member::getFineBalance() const { return fineBalance; }

void Member::addFine(double amount) { fineBalance += amount; }

void Member::payFine(double amount) {
    fineBalance -= amount;
    if (fineBalance < 0) fineBalance = 0;
}

bool Member::hasOutstandingFines() const { return fineBalance > 0.0; }

void Member::setBorrowedBooks(std::vector<int> ids) { borrowedBookIds = std::move(ids); }
void Member::setReservedBooks(std::vector<int> ids) { reservedBookIds = std::move(ids); }
void Member::setFineBalance(double balance) { fineBalance = balance; }

#pragma once
#include "Date.h"
#include <string>
#include <iostream>

enum class TransactionStatus { ACTIVE, RETURNED, OVERDUE };

class Transaction {
private:
    int id;
    int bookId;
    int memberId;
    Date issueDate;
    Date dueDate;
    Date returnDate; // meaningful only when returned == true
    bool returned;
    double fineCharged;

public:
    Transaction(int id_, int bookId_, int memberId_, Date issueDate_, Date dueDate_);

    int getId() const;
    int getBookId() const;
    int getMemberId() const;
    const Date &getIssueDate() const;
    const Date &getDueDate() const;
    const Date &getReturnDate() const;
    bool isReturned() const;
    double getFineCharged() const;

    void markReturned(const Date &returnDate_, double fine);
    TransactionStatus getStatus(const Date &currentDate) const;

    friend std::ostream &operator<<(std::ostream &os, const Transaction &t);
};

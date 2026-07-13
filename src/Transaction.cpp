#include "Transaction.h"
#include <iomanip>

Transaction::Transaction(int id_, int bookId_, int memberId_, Date issueDate_, Date dueDate_)
    : id(id_), bookId(bookId_), memberId(memberId_), issueDate(issueDate_), dueDate(dueDate_),
      returnDate(dueDate_), returned(false), fineCharged(0.0) {}

int Transaction::getId() const { return id; }
int Transaction::getBookId() const { return bookId; }
int Transaction::getMemberId() const { return memberId; }
const Date &Transaction::getIssueDate() const { return issueDate; }
const Date &Transaction::getDueDate() const { return dueDate; }
const Date &Transaction::getReturnDate() const { return returnDate; }
bool Transaction::isReturned() const { return returned; }
double Transaction::getFineCharged() const { return fineCharged; }

void Transaction::markReturned(const Date &returnDate_, double fine) {
    returnDate = returnDate_;
    returned = true;
    fineCharged = fine;
}

TransactionStatus Transaction::getStatus(const Date &currentDate) const {
    if (returned) return TransactionStatus::RETURNED;
    if (currentDate > dueDate) return TransactionStatus::OVERDUE;
    return TransactionStatus::ACTIVE;
}

std::ostream &operator<<(std::ostream &os, const Transaction &t) {
    os << std::left << std::setw(6) << t.id << std::setw(8) << t.bookId << std::setw(9)
       << t.memberId << std::setw(13) << t.issueDate.toString() << std::setw(13)
       << t.dueDate.toString() << std::setw(13)
       << (t.returned ? t.returnDate.toString() : std::string("-")) << std::setw(10)
       << (t.returned ? "Returned" : "Active") << std::fixed << std::setprecision(2)
       << t.fineCharged;
    return os;
}

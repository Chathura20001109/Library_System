#include "Library.h"
#include "Exceptions.h"
#include <algorithm>
#include <iostream>
#include <iomanip>

Library::Library() : currentDate(1, 1, 2026) {}

// ---------------- Book management ----------------

int Library::addBook(const std::string &title, const std::string &author, const std::string &isbn,
                      Genre genre, int year, int copies) {
    int id = books.reserveId();
    books.add(id, Book(id, title, author, isbn, genre, year, copies));
    return id;
}

void Library::removeBook(int id) {
    Book *b = books.find(id);
    if (!b) throw BookNotFoundException(id);
    if (b->getAvailableCopies() != b->getTotalCopies()) {
        throw InvalidOperationException("Cannot remove \"" + b->getTitle() +
                                         "\": some copies are still checked out.");
    }
    books.remove(id);
}

Book &Library::getBook(int id) {
    Book *b = books.find(id);
    if (!b) throw BookNotFoundException(id);
    return *b;
}

std::vector<Book *> Library::getAllBooks() { return books.getAll(); }

std::vector<Book *> Library::searchByTitle(const std::string &keyword) {
    return books.findIf([&](const Book &b) {
        return b.getTitle().find(keyword) != std::string::npos;
    });
}

std::vector<Book *> Library::searchByAuthor(const std::string &keyword) {
    return books.findIf([&](const Book &b) {
        return b.getAuthor().find(keyword) != std::string::npos;
    });
}

std::vector<Book *> Library::searchByGenre(Genre genre) {
    return books.findIf([&](const Book &b) { return b.getGenre() == genre; });
}

void Library::sortBooks(std::vector<Book *> &list,
                         const std::function<bool(const Book *, const Book *)> &cmp) {
    std::sort(list.begin(), list.end(), cmp);
}

// ---------------- Member management ----------------

int Library::addMember(const std::string &name, const std::string &email, MembershipType type) {
    int id = members.reserveId();
    members.add(id, Member(id, name, email, type));
    return id;
}

void Library::removeMember(int id) {
    Member *m = members.find(id);
    if (!m) throw MemberNotFoundException(id);
    if (!m->getBorrowedBooks().empty()) {
        throw InvalidOperationException(m->getName() + " still has borrowed books outstanding.");
    }
    if (m->hasOutstandingFines()) {
        throw InvalidOperationException(m->getName() + " has unpaid fines.");
    }
    members.remove(id);
}

Member &Library::getMember(int id) {
    Member *m = members.find(id);
    if (!m) throw MemberNotFoundException(id);
    return *m;
}

std::vector<Member *> Library::getAllMembers() { return members.getAll(); }

// ---------------- Librarian management ----------------

int Library::addLibrarian(const std::string &name, const std::string &email,
                           const std::string &employeeId) {
    int id = librarians.reserveId();
    librarians.add(id, Librarian(id, name, email, employeeId));
    return id;
}

std::vector<Librarian *> Library::getAllLibrarians() { return librarians.getAll(); }

// ---------------- Circulation ----------------

void Library::issueBook(int bookId, int memberId) {
    Book *b = books.find(bookId);
    if (!b) throw BookNotFoundException(bookId);
    Member *m = members.find(memberId);
    if (!m) throw MemberNotFoundException(memberId);

    if (m->getFineBalance() > MAX_FINE_BEFORE_BLOCK) {
        throw InvalidOperationException(m->getName() +
                                         " must settle outstanding fines before borrowing more.");
    }
    if (!b->isAvailable()) throw BookUnavailableException(b->getTitle());

    b->checkOut();              // may throw BookUnavailableException
    m->borrowBook(bookId);      // may throw BorrowLimitExceededException

    int txId = transactions.reserveId();
    Date due = currentDate.addDays(LOAN_PERIOD_DAYS);
    transactions.add(txId, Transaction(txId, bookId, memberId, currentDate, due));

    incrementBorrowCount(bookId);

    std::cout << "Issued \"" << b->getTitle() << "\" to " << m->getName() << ". Due "
              << due.toString() << ".\n";
}

void Library::returnBook(int bookId, int memberId) {
    Book *b = books.find(bookId);
    if (!b) throw BookNotFoundException(bookId);
    Member *m = members.find(memberId);
    if (!m) throw MemberNotFoundException(memberId);

    // find the active transaction for this book+member
    auto matches = transactions.findIf([&](const Transaction &t) {
        return t.getBookId() == bookId && t.getMemberId() == memberId && !t.isReturned();
    });
    if (matches.empty()) {
        throw InvalidOperationException("No active loan found for this book and member.");
    }
    Transaction *t = matches.front();

    double fine = 0.0;
    if (currentDate > t->getDueDate()) {
        int daysLate = t->getDueDate().daysBetween(currentDate);
        fine = daysLate * FINE_PER_DAY;
        m->addFine(fine);
    }
    t->markReturned(currentDate, fine);

    m->returnBookId(bookId);
    b->checkIn();

    std::cout << "\"" << b->getTitle() << "\" returned by " << m->getName() << ".";
    if (fine > 0) {
        std::cout << " Overdue fine charged: " << std::fixed << std::setprecision(2) << fine;
    }
    std::cout << "\n";

    // Notify next member in the reservation queue, if any
    auto qit = reservationQueues.find(bookId);
    if (qit != reservationQueues.end() && !qit->second.empty()) {
        int nextMemberId = qit->second.front();
        qit->second.pop();
        Member *nextMember = members.find(nextMemberId);
        if (nextMember) {
            nextMember->removeReservation(bookId);
            std::cout << "Notice: \"" << b->getTitle() << "\" is now available for "
                      << nextMember->getName() << " (reservation).\n";
        }
    }
}

void Library::reserveBook(int bookId, int memberId) {
    Book *b = books.find(bookId);
    if (!b) throw BookNotFoundException(bookId);
    Member *m = members.find(memberId);
    if (!m) throw MemberNotFoundException(memberId);

    if (b->isAvailable()) {
        throw InvalidOperationException("\"" + b->getTitle() +
                                         "\" is currently available; no need to reserve.");
    }
    reservationQueues[bookId].push(memberId);
    m->addReservation(bookId);
    std::cout << m->getName() << " has been placed on the waitlist for \"" << b->getTitle()
              << "\" (position " << reservationQueues[bookId].size() << ").\n";
}

std::vector<Transaction *> Library::getMemberHistory(int memberId) {
    return transactions.findIf([&](const Transaction &t) { return t.getMemberId() == memberId; });
}

std::vector<Transaction *> Library::getOverdueTransactions() {
    return transactions.findIf([&](const Transaction &t) {
        return t.getStatus(currentDate) == TransactionStatus::OVERDUE;
    });
}

// ---------------- Simulated clock ----------------

void Library::advanceDate(int days) {
    currentDate = currentDate.addDays(days);
    std::cout << "Date advanced to " << currentDate.toString() << ".\n";
}

const Date &Library::getCurrentDate() const { return currentDate; }

// ---------------- Reports ----------------

void Library::printInventoryReport() {
    auto all = books.getAll();
    std::cout << "\n===== INVENTORY REPORT (" << all.size() << " titles) =====\n";
    std::cout << std::left << std::setw(5) << "ID" << std::setw(28) << "Title" << std::setw(18)
              << "Author" << std::setw(14) << "Genre" << std::setw(8) << "Year" << std::setw(12)
              << "Avail/Total" << "\n"
              << std::string(85, '-') << "\n";
    for (Book *b : all) std::cout << *b << "\n";
}

void Library::printOverdueReport() {
    auto overdue = getOverdueTransactions();
    std::cout << "\n===== OVERDUE REPORT (" << overdue.size() << " loans) =====\n";
    if (overdue.empty()) {
        std::cout << "No overdue loans. Nicely done.\n";
        return;
    }
    std::cout << std::left << std::setw(6) << "TxID" << std::setw(8) << "BookID" << std::setw(9)
              << "MemberID" << std::setw(13) << "Issued" << std::setw(13) << "Due" << std::setw(13)
              << "Returned" << std::setw(10) << "Status" << "Fine\n"
              << std::string(85, '-') << "\n";
    for (Transaction *t : overdue) {
        int daysLate = t->getDueDate().daysBetween(currentDate);
        double projectedFine = daysLate * FINE_PER_DAY;
        std::cout << *t << " (projected: " << std::fixed << std::setprecision(2) << projectedFine
                   << ")\n";
    }
}

void Library::printTopBorrowedBooks(int topN) {
    std::vector<std::pair<int, int>> counts(borrowCounts.begin(), borrowCounts.end());
    std::sort(counts.begin(), counts.end(),
              [](const auto &a, const auto &b) { return a.second > b.second; });

    std::cout << "\n===== TOP " << topN << " MOST BORROWED BOOKS =====\n";
    int shown = 0;
    for (auto &pair : counts) {
        if (shown >= topN) break;
        Book *b = books.find(pair.first);
        if (!b) continue;
        std::cout << shown + 1 << ". " << b->getTitle() << " — " << pair.second
                  << " time(s) borrowed\n";
        ++shown;
    }
    if (shown == 0) std::cout << "No borrowing activity yet.\n";
}

// ---------------- Persistence hooks ----------------

Repository<Book> &Library::getBookRepo() { return books; }
Repository<Member> &Library::getMemberRepo() { return members; }
Repository<Librarian> &Library::getLibrarianRepo() { return librarians; }
Repository<Transaction> &Library::getTransactionRepo() { return transactions; }

void Library::setCurrentDate(const Date &d) { currentDate = d; }

void Library::incrementBorrowCount(int bookId) { borrowCounts[bookId]++; }

int Library::getBorrowCount(int bookId) const {
    auto it = borrowCounts.find(bookId);
    return it != borrowCounts.end() ? it->second : 0;
}

void Library::restoreReservationQueue(int bookId, const std::vector<int> &memberIds) {
    std::queue<int> q;
    for (int id : memberIds) q.push(id);
    reservationQueues[bookId] = q;
}

std::vector<int> Library::getReservationQueueSnapshot(int bookId) const {
    std::vector<int> result;
    auto it = reservationQueues.find(bookId);
    if (it == reservationQueues.end()) return result;
    std::queue<int> copy = it->second;
    while (!copy.empty()) {
        result.push_back(copy.front());
        copy.pop();
    }
    return result;
}

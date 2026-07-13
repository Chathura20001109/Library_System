#pragma once
#include "Repository.h"
#include "Book.h"
#include "Member.h"
#include "Librarian.h"
#include "Transaction.h"
#include "Date.h"
#include <map>
#include <queue>
#include <vector>
#include <functional>
#include <string>

class Library {
private:
    Repository<Book> books;
    Repository<Member> members;
    Repository<Librarian> librarians;
    Repository<Transaction> transactions;

    std::map<int, std::queue<int>> reservationQueues; // bookId -> waiting memberIds
    std::unordered_map<int, int> borrowCounts;         // bookId -> total times borrowed

    Date currentDate;

public:
    static const int LOAN_PERIOD_DAYS = 14;
    static constexpr double FINE_PER_DAY = 5.0;
    static const int MAX_FINE_BEFORE_BLOCK = 50; // members can't borrow above this fine balance

    Library();

    // ---------- Book management ----------
    int addBook(const std::string &title, const std::string &author, const std::string &isbn,
                Genre genre, int year, int copies);
    void removeBook(int id);
    Book &getBook(int id);
    std::vector<Book *> getAllBooks();
    std::vector<Book *> searchByTitle(const std::string &keyword);
    std::vector<Book *> searchByAuthor(const std::string &keyword);
    std::vector<Book *> searchByGenre(Genre genre);
    static void sortBooks(std::vector<Book *> &list,
                           const std::function<bool(const Book *, const Book *)> &cmp);

    // ---------- Member management ----------
    int addMember(const std::string &name, const std::string &email, MembershipType type);
    void removeMember(int id);
    Member &getMember(int id);
    std::vector<Member *> getAllMembers();

    // ---------- Librarian management ----------
    int addLibrarian(const std::string &name, const std::string &email,
                      const std::string &employeeId);
    std::vector<Librarian *> getAllLibrarians();

    // ---------- Circulation ----------
    void issueBook(int bookId, int memberId);
    void returnBook(int bookId, int memberId);
    void reserveBook(int bookId, int memberId);
    std::vector<Transaction *> getMemberHistory(int memberId);
    std::vector<Transaction *> getOverdueTransactions();

    // ---------- Simulated clock ----------
    void advanceDate(int days);
    const Date &getCurrentDate() const;

    // ---------- Reports ----------
    void printInventoryReport();
    void printOverdueReport();
    void printTopBorrowedBooks(int topN);

    // ---------- Persistence hooks (see FileManager) ----------
    Repository<Book> &getBookRepo();
    Repository<Member> &getMemberRepo();
    Repository<Librarian> &getLibrarianRepo();
    Repository<Transaction> &getTransactionRepo();
    void setCurrentDate(const Date &d);
    void incrementBorrowCount(int bookId);
    int getBorrowCount(int bookId) const;
    void restoreReservationQueue(int bookId, const std::vector<int> &memberIds);
    std::vector<int> getReservationQueueSnapshot(int bookId) const;
};

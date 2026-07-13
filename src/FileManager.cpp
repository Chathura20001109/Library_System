#include "FileManager.h"
#include <fstream>
#include <sstream>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif

namespace {

std::string joinInts(const std::vector<int> &ids) {
    std::ostringstream oss;
    for (size_t i = 0; i < ids.size(); ++i) {
        oss << ids[i];
        if (i + 1 < ids.size()) oss << ",";
    }
    return oss.str();
}

std::vector<int> splitInts(const std::string &s) {
    std::vector<int> result;
    std::stringstream ss(s);
    std::string tok;
    while (std::getline(ss, tok, ',')) {
        if (!tok.empty()) result.push_back(std::stoi(tok));
    }
    return result;
}

void ensureDir(const std::string &dir) {
#ifdef _WIN32
    _mkdir(dir.c_str());
#else
    mkdir(dir.c_str(), 0755);
#endif
}

} // namespace

void FileManager::saveAll(Library &lib, const std::string &dir) {
    ensureDir(dir);

    // ---- books.txt ----
    {
        std::ofstream f(dir + "/books.txt");
        for (Book *b : lib.getBookRepo().getAll()) {
            f << b->getId() << "|" << b->getTitle() << "|" << b->getAuthor() << "|"
              << b->getIsbn() << "|" << genreToString(b->getGenre()) << "|" << b->getPublishYear()
              << "|" << b->getTotalCopies() << "|" << b->getAvailableCopies() << "\n";
        }
    }

    // ---- members.txt ----
    {
        std::ofstream f(dir + "/members.txt");
        for (Member *m : lib.getMemberRepo().getAll()) {
            f << m->getId() << "|" << m->getName() << "|" << m->getEmail() << "|"
              << membershipTypeToString(m->getMembershipType()) << "|"
              << joinInts(m->getBorrowedBooks()) << "|" << joinInts(m->getReservedBooks()) << "|"
              << m->getFineBalance() << "\n";
        }
    }

    // ---- librarians.txt ----
    {
        std::ofstream f(dir + "/librarians.txt");
        for (Librarian *l : lib.getLibrarianRepo().getAll()) {
            f << l->getId() << "|" << l->getName() << "|" << l->getEmail() << "|"
              << l->getEmployeeId() << "\n";
        }
    }

    // ---- transactions.txt ----
    {
        std::ofstream f(dir + "/transactions.txt");
        for (Transaction *t : lib.getTransactionRepo().getAll()) {
            f << t->getId() << "|" << t->getBookId() << "|" << t->getMemberId() << "|"
              << t->getIssueDate().toString() << "|" << t->getDueDate().toString() << "|"
              << (t->isReturned() ? 1 : 0) << "|" << t->getReturnDate().toString() << "|"
              << t->getFineCharged() << "\n";
        }
    }

    // ---- reservations.txt ----
    {
        std::ofstream f(dir + "/reservations.txt");
        for (Book *b : lib.getBookRepo().getAll()) {
            auto q = lib.getReservationQueueSnapshot(b->getId());
            if (!q.empty()) f << b->getId() << "|" << joinInts(q) << "\n";
        }
    }

    // ---- meta.txt (current date, next-ids, borrow counts) ----
    {
        std::ofstream f(dir + "/meta.txt");
        f << "DATE|" << lib.getCurrentDate().toString() << "\n";
        f << "NEXTID_BOOK|" << lib.getBookRepo().getNextId() << "\n";
        f << "NEXTID_MEMBER|" << lib.getMemberRepo().getNextId() << "\n";
        f << "NEXTID_LIBRARIAN|" << lib.getLibrarianRepo().getNextId() << "\n";
        f << "NEXTID_TX|" << lib.getTransactionRepo().getNextId() << "\n";
        for (Book *b : lib.getBookRepo().getAll()) {
            int c = lib.getBorrowCount(b->getId());
            if (c > 0) f << "BORROWCOUNT|" << b->getId() << "|" << c << "\n";
        }
    }
}

void FileManager::loadAll(Library &lib, const std::string &dir) {
    // ---- books.txt ----
    {
        std::ifstream f(dir + "/books.txt");
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string tok;
            std::getline(ss, tok, '|'); int id = std::stoi(tok);
            std::string title, author, isbn, genreStr;
            std::getline(ss, title, '|');
            std::getline(ss, author, '|');
            std::getline(ss, isbn, '|');
            std::getline(ss, genreStr, '|');
            std::getline(ss, tok, '|'); int year = std::stoi(tok);
            std::getline(ss, tok, '|'); int total = std::stoi(tok);
            std::getline(ss, tok, '|'); int avail = std::stoi(tok);

            Book b(id, title, author, isbn, stringToGenre(genreStr), year, total);
            // reconcile available copies (checked-out copies survive reload)
            int checkedOut = total - avail;
            for (int i = 0; i < checkedOut; ++i) b.checkOut();
            lib.getBookRepo().add(id, b);
        }
    }

    // ---- members.txt ----
    {
        std::ifstream f(dir + "/members.txt");
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string tok;
            std::getline(ss, tok, '|'); int id = std::stoi(tok);
            std::string name, email, typeStr, borrowedStr, reservedStr, fineStr;
            std::getline(ss, name, '|');
            std::getline(ss, email, '|');
            std::getline(ss, typeStr, '|');
            std::getline(ss, borrowedStr, '|');
            std::getline(ss, reservedStr, '|');
            std::getline(ss, fineStr, '|');

            Member m(id, name, email, stringToMembershipType(typeStr));
            for (int bid : splitInts(borrowedStr)) m.borrowBook(bid);
            m.setReservedBooks(splitInts(reservedStr));
            if (!fineStr.empty()) m.setFineBalance(std::stod(fineStr));
            lib.getMemberRepo().add(id, m);
        }
    }

    // ---- librarians.txt ----
    {
        std::ifstream f(dir + "/librarians.txt");
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string tok, name, email, empId;
            std::getline(ss, tok, '|'); int id = std::stoi(tok);
            std::getline(ss, name, '|');
            std::getline(ss, email, '|');
            std::getline(ss, empId, '|');
            lib.getLibrarianRepo().add(id, Librarian(id, name, email, empId));
        }
    }

    // ---- transactions.txt ----
    {
        std::ifstream f(dir + "/transactions.txt");
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string tok;
            std::getline(ss, tok, '|'); int id = std::stoi(tok);
            std::getline(ss, tok, '|'); int bookId = std::stoi(tok);
            std::getline(ss, tok, '|'); int memberId = std::stoi(tok);
            std::string issueStr, dueStr;
            std::getline(ss, issueStr, '|');
            std::getline(ss, dueStr, '|');
            std::getline(ss, tok, '|'); bool returned = (tok == "1");
            std::string returnStr;
            std::getline(ss, returnStr, '|');
            std::getline(ss, tok, '|'); double fine = tok.empty() ? 0.0 : std::stod(tok);

            Transaction t(id, bookId, memberId, Date::fromString(issueStr), Date::fromString(dueStr));
            if (returned) t.markReturned(Date::fromString(returnStr), fine);
            lib.getTransactionRepo().add(id, t);
        }
    }

    // ---- reservations.txt ----
    {
        std::ifstream f(dir + "/reservations.txt");
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string tok, idsStr;
            std::getline(ss, tok, '|'); int bookId = std::stoi(tok);
            std::getline(ss, idsStr, '|');
            lib.restoreReservationQueue(bookId, splitInts(idsStr));
        }
    }

    // ---- meta.txt ----
    {
        std::ifstream f(dir + "/meta.txt");
        std::string line;
        while (std::getline(f, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string key;
            std::getline(ss, key, '|');
            if (key == "DATE") {
                std::string dateStr;
                std::getline(ss, dateStr, '|');
                lib.setCurrentDate(Date::fromString(dateStr));
            } else if (key == "NEXTID_BOOK") {
                std::string v; std::getline(ss, v, '|');
                lib.getBookRepo().setNextId(std::stoi(v));
            } else if (key == "NEXTID_MEMBER") {
                std::string v; std::getline(ss, v, '|');
                lib.getMemberRepo().setNextId(std::stoi(v));
            } else if (key == "NEXTID_LIBRARIAN") {
                std::string v; std::getline(ss, v, '|');
                lib.getLibrarianRepo().setNextId(std::stoi(v));
            } else if (key == "NEXTID_TX") {
                std::string v; std::getline(ss, v, '|');
                lib.getTransactionRepo().setNextId(std::stoi(v));
            } else if (key == "BORROWCOUNT") {
                std::string bidStr, cntStr;
                std::getline(ss, bidStr, '|');
                std::getline(ss, cntStr, '|');
                int bookId = std::stoi(bidStr);
                int cnt = std::stoi(cntStr);
                for (int i = 0; i < cnt; ++i) lib.incrementBorrowCount(bookId);
            }
        }
    }
}

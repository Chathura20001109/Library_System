#include "Library.h"
#include "FileManager.h"
#include "AuthSystem.h"
#include "Exceptions.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif
#include "Library.h"

const std::string DATA_DIR = "data";
const std::string AUTH_FILE = DATA_DIR + "/auth.txt";

// ---------------- Input helpers ----------------

int readInt(const std::string &prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) {
            return 0;
        }
        std::cout << "Invalid input. Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string readLine(const std::string &prompt) {
    std::string value;
    std::cout << prompt;
    if (!std::getline(std::cin, value)) {
        return "exit";
    }
    return value;
}

Genre readGenre() {
    std::cout << "Genre options: 1.Fiction 2.Non-Fiction 3.Science 4.History 5.Technology "
                 "6.Biography 7.Fantasy 8.Other\n";
    int choice = readInt("Choose genre: ");
    switch (choice) {
        case 1: return Genre::FICTION;
        case 2: return Genre::NONFICTION;
        case 3: return Genre::SCIENCE;
        case 4: return Genre::HISTORY;
        case 5: return Genre::TECHNOLOGY;
        case 6: return Genre::BIOGRAPHY;
        case 7: return Genre::FANTASY;
        default: return Genre::OTHER;
    }
}

void printBookList(const std::vector<Book *> &list) {
    if (list.empty()) { std::cout << "No books found.\n"; return; }
    std::cout << std::left << std::setw(5) << "ID" << std::setw(28) << "Title" << std::setw(18)
              << "Author" << std::setw(14) << "Genre" << std::setw(8) << "Year" << std::setw(12)
              << "Avail/Total" << "\n" << std::string(85, '-') << "\n";
    for (Book *b : list) std::cout << *b << "\n";
}

// ---------------- Seed data on first run ----------------

void seedDemoData(Library &lib, AuthSystem &auth) {
    auth.registerUser("admin", "admin123", Role::ADMIN, 0);

    int librarianId = lib.addLibrarian("Alice Nguyen", "alice@library.org", "EMP-001");
    auth.registerUser("alice", "lib123", Role::LIBRARIAN, librarianId);

    int m1 = lib.addMember("Bob Carter", "bob@example.com", MembershipType::STANDARD);
    auth.registerUser("bob", "member123", Role::MEMBER, m1);

    int m2 = lib.addMember("Priya Shah", "priya@example.com", MembershipType::PREMIUM);
    auth.registerUser("priya", "member123", Role::MEMBER, m2);

    lib.addBook("The Pragmatic Programmer", "David Thomas", "978-0135957059",
                Genre::TECHNOLOGY, 2019, 3);
    lib.addBook("Dune", "Frank Herbert", "978-0441013593", Genre::FANTASY, 1965, 2);
    lib.addBook("Sapiens", "Yuval Noah Harari", "978-0062316097", Genre::NONFICTION, 2011, 4);
    lib.addBook("A Brief History of Time", "Stephen Hawking", "978-0553380163", Genre::SCIENCE,
                1988, 2);
    lib.addBook("Steve Jobs", "Walter Isaacson", "978-1451648539", Genre::BIOGRAPHY, 2011, 1);

    std::cout << "\n(First run detected — demo accounts created)\n"
              << "  admin  / admin123   (Administrator)\n"
              << "  alice  / lib123     (Librarian)\n"
              << "  bob    / member123  (Member)\n"
              << "  priya  / member123  (Member, Premium)\n\n";
}

// ---------------- Role-specific menus ----------------

void catalogMenu(Library &lib) {
    int choice;
    do {
        std::cout << "\n--- Catalog Search ---\n1. Browse all books\n2. Search by title\n"
                     "3. Search by author\n4. Search by genre\n5. Sort by title\n"
                     "6. Sort by availability\n0. Back\n";
        choice = readInt("Choice: ");
        try {
            switch (choice) {
                case 1: printBookList(lib.getAllBooks()); break;
                case 2: printBookList(lib.searchByTitle(readLine("Keyword: "))); break;
                case 3: printBookList(lib.searchByAuthor(readLine("Keyword: "))); break;
                case 4: printBookList(lib.searchByGenre(readGenre())); break;
                case 5: {
                    auto all = lib.getAllBooks();
                    Library::sortBooks(all, [](const Book *a, const Book *b) {
                        return a->getTitle() < b->getTitle();
                    });
                    printBookList(all);
                    break;
                }
                case 6: {
                    auto all = lib.getAllBooks();
                    Library::sortBooks(all, [](const Book *a, const Book *b) {
                        return a->getAvailableCopies() > b->getAvailableCopies();
                    });
                    printBookList(all);
                    break;
                }
                case 0: break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const LibraryException &e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

void adminBookMenu(Library &lib) {
    int choice;
    do {
        std::cout << "\n--- Book Administration ---\n1. Add book\n2. Remove book\n"
                     "3. Add copies to existing book\n0. Back\n";
        choice = readInt("Choice: ");
        try {
            switch (choice) {
                case 1: {
                    std::string title = readLine("Title: ");
                    std::string author = readLine("Author: ");
                    std::string isbn = readLine("ISBN: ");
                    Genre g = readGenre();
                    int year = readInt("Publish year: ");
                    int copies = readInt("Number of copies: ");
                    int id = lib.addBook(title, author, isbn, g, year, copies);
                    std::cout << "Added with Book ID " << id << ".\n";
                    break;
                }
                case 2: {
                    int id = readInt("Book ID to remove: ");
                    lib.removeBook(id);
                    std::cout << "Removed.\n";
                    break;
                }
                case 3: {
                    int id = readInt("Book ID: ");
                    int n = readInt("Copies to add: ");
                    lib.getBook(id).addCopies(n);
                    std::cout << "Updated.\n";
                    break;
                }
                case 0: break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const LibraryException &e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

void circulationMenu(Library &lib) {
    int choice;
    do {
        std::cout << "\n--- Circulation ---\n1. Issue book\n2. Return book\n3. Reserve book\n"
                     "4. Advance simulated date\n0. Back\n";
        choice = readInt("Choice: ");
        try {
            switch (choice) {
                case 1: {
                    int bookId = readInt("Book ID: ");
                    int memberId = readInt("Member ID: ");
                    lib.issueBook(bookId, memberId);
                    break;
                }
                case 2: {
                    int bookId = readInt("Book ID: ");
                    int memberId = readInt("Member ID: ");
                    lib.returnBook(bookId, memberId);
                    break;
                }
                case 3: {
                    int bookId = readInt("Book ID: ");
                    int memberId = readInt("Member ID: ");
                    lib.reserveBook(bookId, memberId);
                    break;
                }
                case 4: {
                    int days = readInt("Days to advance: ");
                    lib.advanceDate(days);
                    break;
                }
                case 0: break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const LibraryException &e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

void memberAdminMenu(Library &lib, AuthSystem &auth) {
    int choice;
    do {
        std::cout << "\n--- Member Administration ---\n1. Register new member\n"
                     "2. List members\n3. View member's fine balance\n4. Pay fine\n0. Back\n";
        choice = readInt("Choice: ");
        try {
            switch (choice) {
                case 1: {
                    std::string name = readLine("Name: ");
                    std::string email = readLine("Email: ");
                    int typeChoice = readInt("Membership type (1=Standard, 2=Premium): ");
                    MembershipType type =
                        typeChoice == 2 ? MembershipType::PREMIUM : MembershipType::STANDARD;
                    int id = lib.addMember(name, email, type);
                    std::string username = readLine("Login username for this member: ");
                    std::string password = readLine("Login password: ");
                    auth.registerUser(username, password, Role::MEMBER, id);
                    std::cout << "Member registered with ID " << id << ".\n";
                    break;
                }
                case 2: {
                    for (Member *m : lib.getAllMembers()) m->displayInfo();
                    break;
                }
                case 3: {
                    int id = readInt("Member ID: ");
                    std::cout << "Fine balance: " << lib.getMember(id).getFineBalance() << "\n";
                    break;
                }
                case 4: {
                    int id = readInt("Member ID: ");
                    double amount = readInt("Amount to pay: ");
                    lib.getMember(id).payFine(amount);
                    std::cout << "New balance: " << lib.getMember(id).getFineBalance() << "\n";
                    break;
                }
                case 0: break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const LibraryException &e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

void reportsMenu(Library &lib) {
    int choice;
    do {
        std::cout << "\n--- Reports ---\n1. Inventory report\n2. Overdue report\n"
                     "3. Top borrowed books\n0. Back\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: lib.printInventoryReport(); break;
            case 2: lib.printOverdueReport(); break;
            case 3: lib.printTopBorrowedBooks(readInt("How many? ")); break;
            case 0: break;
            default: std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void memberSelfServiceMenu(Library &lib, int memberId) {
    int choice;
    do {
        std::cout << "\n--- My Account ---\n1. Browse catalog\n2. My borrowed books & fines\n"
                     "3. My loan history\n4. Reserve a book\n0. Back\n";
        choice = readInt("Choice: ");
        try {
            switch (choice) {
                case 1: catalogMenu(lib); break;
                case 2: {
                    Member &m = lib.getMember(memberId);
                    std::cout << "Borrowed book IDs: ";
                    for (int id : m.getBorrowedBooks()) std::cout << id << " ";
                    std::cout << "\nFine balance: " << m.getFineBalance() << "\n";
                    break;
                }
                case 3: {
                    for (Transaction *t : lib.getMemberHistory(memberId)) std::cout << *t << "\n";
                    break;
                }
                case 4: {
                    int bookId = readInt("Book ID to reserve: ");
                    lib.reserveBook(bookId, memberId);
                    break;
                }
                case 0: break;
                default: std::cout << "Invalid choice.\n";
            }
        } catch (const LibraryException &e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

// ---------------- Role dashboards ----------------

void adminDashboard(Library &lib, AuthSystem &auth) {
    int choice;
    do {
        std::cout << "\n===== ADMIN DASHBOARD =====\n1. Catalog search\n"
                     "2. Book administration\n3. Circulation\n4. Member administration\n"
                     "5. Reports\n6. List librarians\n0. Logout\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: catalogMenu(lib); break;
            case 2: adminBookMenu(lib); break;
            case 3: circulationMenu(lib); break;
            case 4: memberAdminMenu(lib, auth); break;
            case 5: reportsMenu(lib); break;
            case 6:
                for (Librarian *l : lib.getAllLibrarians()) l->displayInfo();
                break;
            case 0: break;
            default: std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void librarianDashboard(Library &lib, AuthSystem &auth) {
    int choice;
    do {
        std::cout << "\n===== LIBRARIAN DASHBOARD =====\n1. Catalog search\n"
                     "2. Book administration\n3. Circulation\n4. Member administration\n"
                     "5. Reports\n0. Logout\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: catalogMenu(lib); break;
            case 2: adminBookMenu(lib); break;
            case 3: circulationMenu(lib); break;
            case 4: memberAdminMenu(lib, auth); break;
            case 5: reportsMenu(lib); break;
            case 0: break;
            default: std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// ---------------- Login ----------------

void loginLoop(Library &lib, AuthSystem &auth) {
    while (true) {
        std::cout << "\n=========================================\n"
                     "   LIBRARY MANAGEMENT SYSTEM — LOGIN\n"
                     "=========================================\n"
                     "(type 'exit' as username to quit)\n";
        std::string username = readLine("Username: ");
        if (username == "exit") return;
        std::string password = readLine("Password: ");

        Role role;
        int personId;
        if (!auth.authenticate(username, password, role, personId)) {
            std::cout << "Invalid username or password.\n";
            continue;
        }

        std::cout << "Welcome, " << username << "!\n";
        switch (role) {
            case Role::ADMIN: adminDashboard(lib, auth); break;
            case Role::LIBRARIAN: librarianDashboard(lib, auth); break;
            case Role::MEMBER: memberSelfServiceMenu(lib, personId); break;
            default: std::cout << "Unknown role.\n";
        }
        std::cout << "Logged out.\n";
    }
}

// ---------------- Main ----------------

int main() {
#ifdef _WIN32
    _mkdir(DATA_DIR.c_str());
#else
    mkdir(DATA_DIR.c_str(), 0755);
#endif

    Library lib;
    AuthSystem auth;

    struct stat buffer;
    bool firstRun = (stat((DATA_DIR + "/books.txt").c_str(), &buffer) != 0);

    if (firstRun) {
        seedDemoData(lib, auth);
    } else {
        FileManager::loadAll(lib, DATA_DIR);
        auth.loadFromFile(AUTH_FILE);
    }

    loginLoop(lib, auth);

    FileManager::saveAll(lib, DATA_DIR);
    auth.saveToFile(AUTH_FILE);
    std::cout << "All data saved. Goodbye!\n";

    return 0;
}

# Advanced Library Management System (C++17)

A multi-file, object-oriented library management system demonstrating
real-world C++ design: inheritance & polymorphism, templates, custom
exceptions, RAII-friendly resource handling, STL containers/algorithms,
and file-based persistence.

## Features

- **Role-based access** — Admin / Librarian / Member accounts with login
  (`AuthSystem`), each seeing a different menu.
- **Inheritance & polymorphism** — `Person` is an abstract base class;
  `Member` and `Librarian` override `getRole()` / `displayInfo()`.
- **Templates** — a generic `Repository<T>` class handles CRUD storage for
  Books, Members, Librarians, and Transactions without duplicated code.
- **Custom exception hierarchy** — `LibraryException` and subclasses
  (`BookNotFoundException`, `BorrowLimitExceededException`, etc.) instead
  of error codes or silent failures.
- **Real calendar-date arithmetic** — `Date` uses `mktime`/`difftime`
  under the hood, with a simulated "current date" you can advance to test
  overdue fines without waiting in real time.
- **Reservation queues** — `std::queue` waitlists per book; the next
  person in line is automatically notified when a copy is returned.
- **Reports** — inventory, overdue loans (with projected fines), and
  most-borrowed books (using `std::sort` with a custom comparator).
- **Persistence** — all state (books, members, librarians, transactions,
  reservations, login credentials, simulated clock) is saved to
  pipe-delimited files under `data/` and reloaded on the next run.

## Project layout

```
library_system/
├── include/          # headers (one class per file)
├── src/               # implementations + main.cpp
├── Makefile
└── README.md
```

## Build & run

```bash
make            # builds ./library
make run        # build + run
make clean      # remove build artifacts
```

Requires a C++17 compiler (g++ 9+ or clang++ 9+). No external dependencies.

## First run — demo accounts

On first launch (no `data/books.txt` yet) the system seeds sample books
and creates these accounts:

| Username | Password    | Role          |
|----------|-------------|---------------|
| admin    | admin123    | Administrator |
| alice    | lib123      | Librarian     |
| bob      | member123   | Member (Standard) |
| priya    | member123   | Member (Premium)  |

Admins and librarians can register new members (with their own login)
from the "Member administration" menu.

## Design notes

- `Repository<T>` (header-only template) is the single source of CRUD
  logic for every entity type — add/remove/find/findIf, with
  auto-incrementing IDs that survive reloads.
- `Library` is a facade over four repositories plus reservation queues
  and the simulated clock; it's the only class that enforces business
  rules (borrow limits, fine caps, availability checks) and throws the
  custom exceptions when a rule is violated.
- `FileManager` is fully decoupled from `Library`'s internals — it only
  talks through public getters, so swapping the storage format (e.g. to
  JSON or SQLite) would only touch `FileManager.cpp`.
- Password hashing in `AuthSystem` uses `std::hash` purely for demo
  purposes — swap in a real algorithm (bcrypt/argon2) before using this
  anywhere near production.

## Ideas for extending it

- Swap flat-file persistence for SQLite (`sqlite3` C API) or a JSON library.
- Add a `Book` rating/review system.
- Add multithreading to simulate concurrent library branches.
- Wrap the `Library` facade in a REST API (e.g. with cpp-httplib).

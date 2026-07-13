#pragma once
#include <stdexcept>
#include <string>

// Base exception for all library-related errors
class LibraryException : public std::runtime_error {
public:
    explicit LibraryException(const std::string &msg) : std::runtime_error(msg) {}
};

class BookNotFoundException : public LibraryException {
public:
    explicit BookNotFoundException(int id)
        : LibraryException("Book with ID " + std::to_string(id) + " not found.") {}
};

class MemberNotFoundException : public LibraryException {
public:
    explicit MemberNotFoundException(int id)
        : LibraryException("Member with ID " + std::to_string(id) + " not found.") {}
};

class BookUnavailableException : public LibraryException {
public:
    explicit BookUnavailableException(const std::string &title)
        : LibraryException("Book \"" + title + "\" has no available copies.") {}
};

class BorrowLimitExceededException : public LibraryException {
public:
    explicit BorrowLimitExceededException(const std::string &name)
        : LibraryException(name + " has reached their borrowing limit.") {}
};

class AuthenticationException : public LibraryException {
public:
    explicit AuthenticationException(const std::string &msg) : LibraryException(msg) {}
};

class InvalidOperationException : public LibraryException {
public:
    explicit InvalidOperationException(const std::string &msg) : LibraryException(msg) {}
};

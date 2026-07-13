#pragma once
#include <string>
#include <unordered_map>

enum class Role { GUEST, MEMBER, LIBRARIAN, ADMIN };

struct Credentials {
    std::string passwordHash;
    Role role;
    int personId; // 0 for ADMIN (not tied to a Member/Librarian record)
};

// NOTE: uses std::hash for demo purposes only. A production system would
// use a proper salted cryptographic hash (e.g. bcrypt/argon2).
class AuthSystem {
private:
    std::unordered_map<std::string, Credentials> users;
    static std::string hashPassword(const std::string &password);

public:
    void registerUser(const std::string &username, const std::string &password, Role role,
                       int personId);
    bool authenticate(const std::string &username, const std::string &password, Role &outRole,
                       int &outPersonId) const;
    bool userExists(const std::string &username) const;

    void saveToFile(const std::string &path) const;
    void loadFromFile(const std::string &path);
};

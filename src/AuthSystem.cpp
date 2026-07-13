#include "AuthSystem.h"
#include "Exceptions.h"
#include <fstream>
#include <sstream>
#include <functional>

std::string AuthSystem::hashPassword(const std::string &password) {
    std::hash<std::string> hasher;
    return std::to_string(hasher(password));
}

void AuthSystem::registerUser(const std::string &username, const std::string &password, Role role,
                               int personId) {
    if (userExists(username)) {
        throw InvalidOperationException("Username \"" + username + "\" is already taken.");
    }
    users[username] = Credentials{hashPassword(password), role, personId};
}

bool AuthSystem::authenticate(const std::string &username, const std::string &password,
                               Role &outRole, int &outPersonId) const {
    auto it = users.find(username);
    if (it == users.end()) return false;
    if (it->second.passwordHash != hashPassword(password)) return false;
    outRole = it->second.role;
    outPersonId = it->second.personId;
    return true;
}

bool AuthSystem::userExists(const std::string &username) const {
    return users.find(username) != users.end();
}

static std::string roleToString(Role r) {
    switch (r) {
        case Role::ADMIN: return "ADMIN";
        case Role::LIBRARIAN: return "LIBRARIAN";
        case Role::MEMBER: return "MEMBER";
        default: return "GUEST";
    }
}

static Role stringToRole(const std::string &s) {
    if (s == "ADMIN") return Role::ADMIN;
    if (s == "LIBRARIAN") return Role::LIBRARIAN;
    if (s == "MEMBER") return Role::MEMBER;
    return Role::GUEST;
}

void AuthSystem::saveToFile(const std::string &path) const {
    std::ofstream file(path);
    for (const auto &pair : users) {
        file << pair.first << "|" << pair.second.passwordHash << "|"
             << roleToString(pair.second.role) << "|" << pair.second.personId << "\n";
    }
}

void AuthSystem::loadFromFile(const std::string &path) {
    std::ifstream file(path);
    if (!file.is_open()) return;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string username, hash, roleStr, idStr;
        std::getline(ss, username, '|');
        std::getline(ss, hash, '|');
        std::getline(ss, roleStr, '|');
        std::getline(ss, idStr, '|');
        users[username] = Credentials{hash, stringToRole(roleStr), std::stoi(idStr)};
    }
}

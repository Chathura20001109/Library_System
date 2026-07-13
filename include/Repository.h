#pragma once
#include <unordered_map>
#include <vector>
#include <cstddef>

// Generic templated storage/repository used for Book, Member, Librarian and
// Transaction records. Demonstrates C++ templates and keeps CRUD logic in
// one reusable place instead of duplicating it per entity type.
template <typename T>
class Repository {
private:
    std::unordered_map<int, T> items;
    int nextId;

public:
    explicit Repository(int startId = 1) : nextId(startId) {}

    int reserveId() { return nextId++; }
    int getNextId() const { return nextId; }
    void setNextId(int id) { nextId = id; }

    void add(int id, const T &item) { items.insert_or_assign(id, item); }
    bool remove(int id) { return items.erase(id) > 0; }
    bool contains(int id) const { return items.find(id) != items.end(); }

    T *find(int id) {
        auto it = items.find(id);
        return it != items.end() ? &it->second : nullptr;
    }
    const T *find(int id) const {
        auto it = items.find(id);
        return it != items.end() ? &it->second : nullptr;
    }

    std::vector<T *> getAll() {
        std::vector<T *> result;
        result.reserve(items.size());
        for (auto &pair : items) result.push_back(&pair.second);
        return result;
    }

    size_t size() const { return items.size(); }
    bool empty() const { return items.empty(); }

    template <typename Predicate>
    std::vector<T *> findIf(Predicate pred) {
        std::vector<T *> result;
        for (auto &pair : items) {
            if (pred(pair.second)) result.push_back(&pair.second);
        }
        return result;
    }
};

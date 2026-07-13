#pragma once
#include "Library.h"
#include <string>

// Handles reading/writing all library state to disk (pipe-delimited files).
class FileManager {
public:
    static void saveAll(Library &lib, const std::string &dir);
    static void loadAll(Library &lib, const std::string &dir);
};

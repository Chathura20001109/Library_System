#include <iostream>
#include <functional>
#include <string>
int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: compute_hash <password>\n";
        return 1;
    }
    std::string s = argv[1];
    std::hash<std::string> hasher;
    std::cout << hasher(s) << std::endl;
    return 0;
}

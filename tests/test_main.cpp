#include "minidb/database.hpp"

#include <cstdlib>
#include <iostream>

int main() {
    minidb::Database db("test.log");
    if (!db.put("language", "cpp")) {
        std::cerr << "put failed\n";
        return EXIT_FAILURE;
    }
    std::string value;
    if (!db.get("language", value) || value != "cpp") {
        std::cerr << "get failed\n";
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

#include "minidb/command_parser.hpp"
#include "minidb/database.hpp"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int failures = 0;

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "failed: " << message << '\n';
        ++failures;
    }
}

void remove_file(const std::string& path) {
    std::remove(path.c_str());
    std::remove((path + ".compact").c_str());
}

void test_put_get_and_overwrite() {
    const std::string path = "test-put-get.log";
    remove_file(path);
    minidb::Database db(path);
    expect(db.load(), "load empty database");
    expect(db.put("language", "cpp"), "put language");
    expect(db.put("language", "modern-cpp"), "overwrite language");

    std::string value;
    expect(db.get("language", value), "get language");
    expect(value == "modern-cpp", "overwrite keeps newest value");
    expect(db.stats().active_records == 1, "active record count after overwrite");
    remove_file(path);
}

void test_delete_and_rebuild_index() {
    const std::string path = "test-rebuild.log";
    remove_file(path);
    {
        minidb::Database db(path);
        expect(db.load(), "load for rebuild setup");
        expect(db.put("a", "1"), "put a");
        expect(db.put("b", "2"), "put b");
        expect(db.remove("a"), "delete a");
    }
    {
        minidb::Database db(path);
        expect(db.load(), "reload database");
        std::string value;
        expect(!db.get("a", value), "deleted key stays deleted after reload");
        expect(db.get("b", value), "active key is rebuilt");
        expect(value == "2", "rebuilt value is correct");
    }
    remove_file(path);
}

void test_compaction() {
    const std::string path = "test-compact.log";
    remove_file(path);
    minidb::Database db(path);
    expect(db.load(), "load for compact");
    expect(db.put("a", "1"), "put compact a");
    expect(db.put("b", "2"), "put compact b");
    expect(db.remove("a"), "delete compact a");
    expect(db.compact(), "compact database");
    expect(db.stats().tombstones == 0, "tombstones reset");
    expect(db.stats().log_records == 1, "log records match active records after compact");
    remove_file(path);
}

void test_invalid_key_and_parser() {
    const std::string path = "test-invalid.log";
    remove_file(path);
    minidb::Database db(path);
    expect(!db.put("", "value"), "empty key is rejected");

    minidb::Command command = minidb::parse_command("put user Joao Victor");
    expect(command.name == "put", "parser command name");
    expect(command.args.size() == 3, "parser args");
    expect(command.remainder == "Joao Victor", "parser keeps value with spaces");
    remove_file(path);
}

} // namespace

int main() {
    test_put_get_and_overwrite();
    test_delete_and_rebuild_index();
    test_compaction();
    test_invalid_key_and_parser();
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

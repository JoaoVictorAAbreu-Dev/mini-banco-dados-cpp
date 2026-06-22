#include "minidb/command_parser.hpp"
#include "minidb/database.hpp"

#include <iostream>
#include <string>

namespace {

std::string resolve_data_file(int argc, char** argv) {
    for (int i = 1; i + 1 < argc; ++i) {
        if (std::string(argv[i]) == "--data") {
            return argv[i + 1];
        }
    }
    return "data/minidb.log";
}

void print_help() {
    std::cout
        << "Commands:\n"
        << "  put <key> <value>\n"
        << "  get <key>\n"
        << "  delete <key>\n"
        << "  list\n"
        << "  compact\n"
        << "  stats\n"
        << "  help\n"
        << "  exit\n";
}

void print_stats(const minidb::Stats& stats) {
    std::cout
        << "active_records=" << stats.active_records << '\n'
        << "tombstones=" << stats.tombstones << '\n'
        << "log_records=" << stats.log_records << '\n';
}

bool execute_command(minidb::Database& database, const minidb::Command& command) {
    if (command.name.empty()) {
        return true;
    }

    if (command.name == "exit") {
        return false;
    }

    if (command.name == "help") {
        print_help();
        return true;
    }

    if (command.name == "put") {
        if (command.args.size() < 2 || command.remainder.empty()) {
            std::cout << "error: usage put <key> <value>\n";
            return true;
        }
        std::cout << (database.put(command.args[0], command.remainder) ? "ok\n" : "error: could not write record\n");
        return true;
    }

    if (command.name == "get") {
        if (command.args.size() != 1) {
            std::cout << "error: usage get <key>\n";
            return true;
        }
        std::string value;
        if (!database.get(command.args[0], value)) {
            std::cout << "not_found\n";
            return true;
        }
        std::cout << value << '\n';
        return true;
    }

    if (command.name == "delete") {
        if (command.args.size() != 1) {
            std::cout << "error: usage delete <key>\n";
            return true;
        }
        std::cout << (database.remove(command.args[0]) ? "deleted\n" : "not_found\n");
        return true;
    }

    if (command.name == "list") {
        for (const auto& entry : database.list()) {
            std::cout << entry.key << '=' << entry.value << '\n';
        }
        return true;
    }

    if (command.name == "compact") {
        std::cout << (database.compact() ? "compacted\n" : "error: compaction failed\n");
        return true;
    }

    if (command.name == "stats") {
        print_stats(database.stats());
        return true;
    }

    std::cout << "error: unknown command\n";
    return true;
}

} // namespace

int main(int argc, char** argv) {
    minidb::Database database(resolve_data_file(argc, argv));
    if (!database.load()) {
        std::cerr << "error: could not load database\n";
        return 1;
    }

    std::cout << "mini-db ready. Type help for commands.\n";
    std::string line;
    while (std::cout << "mini-db> " && std::getline(std::cin, line)) {
        if (!execute_command(database, minidb::parse_command(line))) {
            break;
        }
    }
    return 0;
}

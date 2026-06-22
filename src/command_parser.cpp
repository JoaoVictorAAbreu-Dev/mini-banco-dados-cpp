#include "minidb/command_parser.hpp"

#include <sstream>

namespace minidb {

Command parse_command(const std::string& line) {
    std::istringstream stream(line);
    Command command;
    stream >> command.name;

    std::string arg;
    while (stream >> arg) {
        command.args.push_back(arg);
    }

    return command;
}

} // namespace minidb

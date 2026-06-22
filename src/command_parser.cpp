#include "minidb/command_parser.hpp"

#include <algorithm>
#include <sstream>

namespace minidb {

Command parse_command(const std::string& line) {
    std::istringstream stream(line);
    Command command;
    stream >> command.name;
    std::transform(command.name.begin(), command.name.end(), command.name.begin(), ::tolower);

    std::string arg;
    while (stream >> arg) {
        command.args.push_back(arg);
    }

    if (command.name == "put" && command.args.size() >= 2) {
        std::string::size_type key_position = line.find(command.args[0]);
        std::string::size_type value_position = line.find(command.args[1], key_position + command.args[0].size());
        command.remainder = value_position == std::string::npos ? "" : line.substr(value_position);
    }

    return command;
}

} // namespace minidb

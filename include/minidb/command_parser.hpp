#pragma once

#include <string>
#include <vector>

namespace minidb {

struct Command {
    std::string name;
    std::vector<std::string> args;
    std::string remainder;
};

Command parse_command(const std::string& line);

} // namespace minidb

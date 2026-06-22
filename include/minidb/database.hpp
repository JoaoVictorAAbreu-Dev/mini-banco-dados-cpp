#pragma once

#include <map>
#include <string>
#include <vector>

namespace minidb {

struct Entry {
    std::string key;
    std::string value;
};

struct Stats {
    std::size_t active_records = 0;
    std::size_t tombstones = 0;
    std::size_t log_records = 0;
};

class Database {
public:
    explicit Database(std::string data_file);

    bool load();
    bool put(const std::string& key, const std::string& value);
    bool remove(const std::string& key);
    bool compact();

    bool exists(const std::string& key) const;
    std::string get(const std::string& key) const;
    std::vector<Entry> list() const;
    Stats stats() const;

private:
    std::string data_file_;
    std::map<std::string, std::string> index_;
    Stats stats_;
};

} // namespace minidb

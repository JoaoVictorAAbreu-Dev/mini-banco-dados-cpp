#include "minidb/database.hpp"

namespace minidb {

Database::Database(std::string data_file) : data_file_(std::move(data_file)) {}

bool Database::load() {
    return true;
}

bool Database::put(const std::string& key, const std::string& value) {
    index_[key] = value;
    stats_.active_records = index_.size();
    ++stats_.log_records;
    return true;
}

bool Database::remove(const std::string& key) {
    if (!exists(key)) {
        return false;
    }
    index_.erase(key);
    stats_.active_records = index_.size();
    ++stats_.tombstones;
    ++stats_.log_records;
    return true;
}

bool Database::compact() {
    stats_.tombstones = 0;
    stats_.log_records = index_.size();
    return true;
}

bool Database::exists(const std::string& key) const {
    return index_.find(key) != index_.end();
}

std::string Database::get(const std::string& key) const {
    auto it = index_.find(key);
    return it == index_.end() ? "" : it->second;
}

std::vector<Entry> Database::list() const {
    std::vector<Entry> entries;
    for (const auto& item : index_) {
        entries.push_back({item.first, item.second});
    }
    return entries;
}

Stats Database::stats() const {
    return stats_;
}

} // namespace minidb

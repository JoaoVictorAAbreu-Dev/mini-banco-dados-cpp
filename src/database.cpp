#include "minidb/database.hpp"

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#include <fstream>
#include <sstream>
#include <utility>

namespace minidb {

namespace {
constexpr const char* put_operation = "PUT";
constexpr const char* delete_operation = "DEL";

bool create_directory_if_needed(const std::string& directory) {
    if (directory.empty()) {
        return true;
    }
#ifdef _WIN32
    return _mkdir(directory.c_str()) == 0 || errno == EEXIST;
#else
    return mkdir(directory.c_str(), 0755) == 0 || errno == EEXIST;
#endif
}

std::string parent_directory(const std::string& path) {
    const std::string::size_type slash = path.find_last_of("/\\");
    if (slash == std::string::npos) {
        return "";
    }
    return path.substr(0, slash);
}
}

Database::Database(std::string data_file) : data_file_(std::move(data_file)) {}

bool Database::load() {
    index_.clear();
    stats_ = {};

    std::ifstream input(data_file_);
    if (!input.is_open()) {
        return true;
    }

    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty() && !apply_record(line)) {
            return false;
        }
    }

    stats_.active_records = index_.size();
    return true;
}

bool Database::put(const std::string& key, const std::string& value) {
    if (!validate_key(key)) {
        return false;
    }
    if (!append_record(put_operation, key, value)) {
        return false;
    }
    index_[key] = value;
    stats_.active_records = index_.size();
    ++stats_.log_records;
    return true;
}

bool Database::remove(const std::string& key) {
    if (!exists(key)) {
        return false;
    }
    if (!append_record(delete_operation, key, "")) {
        return false;
    }
    index_.erase(key);
    stats_.active_records = index_.size();
    ++stats_.tombstones;
    ++stats_.log_records;
    return true;
}

bool Database::compact() {
    const std::string temp_file = data_file_ + ".compact";
    {
        std::ofstream output(temp_file, std::ios::trunc);
        if (!output.is_open()) {
            return false;
        }
        for (const auto& item : index_) {
            output << put_operation << '\t' << item.first << '\t' << item.second << '\n';
        }
    }

    if (std::rename(temp_file.c_str(), data_file_.c_str()) != 0) {
        std::remove(data_file_.c_str());
        if (std::rename(temp_file.c_str(), data_file_.c_str()) != 0) {
            std::remove(temp_file.c_str());
            return false;
        }
    }

    stats_.tombstones = 0;
    stats_.log_records = index_.size();
    return true;
}

bool Database::exists(const std::string& key) const {
    return index_.find(key) != index_.end();
}

bool Database::get(const std::string& key, std::string& value) const {
    auto it = index_.find(key);
    if (it == index_.end()) {
        return false;
    }
    value = it->second;
    return true;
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

bool Database::append_record(const std::string& operation, const std::string& key, const std::string& value) const {
    if (!create_directory_if_needed(parent_directory(data_file_))) {
        return false;
    }

    std::ofstream output(data_file_, std::ios::app);
    if (!output.is_open()) {
        return false;
    }

    output << operation << '\t' << key << '\t' << value << '\n';
    return static_cast<bool>(output);
}

bool Database::apply_record(const std::string& line) {
    std::istringstream stream(line);
    std::string operation;
    std::string key;
    std::string value;

    if (!std::getline(stream, operation, '\t') || !std::getline(stream, key, '\t')) {
        return false;
    }

    if (operation == put_operation) {
        std::getline(stream, value);
        index_[key] = value;
    } else if (operation == delete_operation) {
        index_.erase(key);
        ++stats_.tombstones;
    } else {
        return false;
    }

    ++stats_.log_records;
    return true;
}

bool Database::validate_key(const std::string& key) const {
    return !key.empty() && key.find('\t') == std::string::npos && key.find('\n') == std::string::npos;
}

} // namespace minidb

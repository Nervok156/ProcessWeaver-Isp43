#include "storage/Database.hpp"
#include <iostream>

namespace pw {

Database::Database(const std::string& path) {
    int rc = sqlite3_open(path.c_str(), &db_);
    if (rc != SQLITE_OK) {
        std::string msg = "Не удалось открыть базу данных: ";
        msg += sqlite3_errmsg(db_);
        sqlite3_close(db_);
        throw std::runtime_error(msg);
    }
}

Database::~Database() {
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

void Database::exec(const std::string& sql) {
    char* errMsg = nullptr;
    int rc = sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg);
    if (rc != SQLITE_OK) {
        std::string msg = "SQL ошибка: ";
        msg += errMsg ? errMsg : "unknown";
        sqlite3_free(errMsg);
        throw std::runtime_error(msg);
    }
}

} // namespace pw
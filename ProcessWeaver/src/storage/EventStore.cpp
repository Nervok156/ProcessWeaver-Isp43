#include "storage/EventStore.hpp"
#include <iostream>

namespace pw {

EventStore::EventStore(const std::string& dbPath) : db_(dbPath) {
    initSchema();
}

void EventStore::initSchema() {
    db_.exec(R"(
        CREATE TABLE IF NOT EXISTS runs (
            run_id       INTEGER PRIMARY KEY AUTOINCREMENT,
            source       TEXT NOT NULL,
            started_at   TEXT NOT NULL,
            finished_at  TEXT,
            events_count INTEGER DEFAULT 0
        );
    )");

    db_.exec(R"(
        CREATE TABLE IF NOT EXISTS events (
            id           INTEGER PRIMARY KEY AUTOINCREMENT,
            run_id       INTEGER,
            case_id      TEXT NOT NULL,
            activity     TEXT NOT NULL,
            role         TEXT,
            actor        TEXT,
            timestamp    TEXT NOT NULL,
            payload_json TEXT,
            dedup_hash   INTEGER NOT NULL,
            UNIQUE(dedup_hash)
        );
    )");

    db_.exec(R"(
        CREATE TABLE IF NOT EXISTS import_state (
            source           TEXT PRIMARY KEY,
            last_commit_hash TEXT,
            last_updated     TEXT DEFAULT (datetime('now'))
        );
    )");

    db_.exec("CREATE INDEX IF NOT EXISTS idx_events_case ON events(case_id);");
    db_.exec("CREATE INDEX IF NOT EXISTS idx_events_activity ON events(activity);");
    db_.exec("CREATE INDEX IF NOT EXISTS idx_events_dedup ON events(dedup_hash);");
}

int EventStore::addEvents(const std::vector<Event>& events, const std::string& source) {
    if (events.empty()) return 0;

    db_.exec("INSERT INTO runs (source, started_at) VALUES ('" + source + "', datetime('now'));");

    sqlite3_stmt* stmtId = nullptr;
    sqlite3_prepare_v2(db_.get(), "SELECT last_insert_rowid();", -1, &stmtId, nullptr);
    sqlite3_step(stmtId);
    int runId = sqlite3_column_int(stmtId, 0);
    sqlite3_finalize(stmtId);

    const char* sql = R"(
        INSERT OR IGNORE INTO events
        (run_id, case_id, activity, role, actor, timestamp, payload_json, dedup_hash)
        VALUES (?, ?, ?, ?, ?, ?, ?, ?);
    )";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_.get(), sql, -1, &stmt, nullptr) != SQLITE_OK) {
        throw std::runtime_error("Не удалось подготовить запрос вставки событий");
    }

    int inserted = 0;

    for (const auto& e : events) {
        sqlite3_bind_int(stmt, 1, runId);
        sqlite3_bind_text(stmt, 2, e.case_id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, e.activity.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 4, e.role.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 5, e.actor.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 6, e.timestampToString().c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 7, e.payload_json.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int64(stmt, 8, static_cast<sqlite3_int64>(e.dedup_hash));

        if (sqlite3_step(stmt) == SQLITE_DONE) {
            if (sqlite3_changes(db_.get()) > 0) {
                inserted++;
            }
        }

        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);
    }

    sqlite3_finalize(stmt);

    std::string update = "UPDATE runs SET finished_at = datetime('now'), events_count = " +
                         std::to_string(inserted) + " WHERE run_id = " + std::to_string(runId) + ";";
    db_.exec(update);

    return inserted;
}

std::vector<Event> EventStore::getAllEvents() const {
    std::vector<Event> result;

    const char* sql = R"(
        SELECT case_id, activity, role, actor, timestamp, payload_json, dedup_hash
        FROM events
        ORDER BY timestamp;
    )";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_.get(), sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return result;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Event e;
        e.case_id      = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        e.activity     = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        e.role         = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        e.actor        = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        e.payload_json = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
        e.dedup_hash   = static_cast<uint64_t>(sqlite3_column_int64(stmt, 6));
        result.push_back(e);
    }

    sqlite3_finalize(stmt);
    return result;
}

size_t EventStore::count() const {
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db_.get(), "SELECT COUNT(*) FROM events;", -1, &stmt, nullptr);
    sqlite3_step(stmt);
    size_t cnt = static_cast<size_t>(sqlite3_column_int(stmt, 0));
    sqlite3_finalize(stmt);
    return cnt;
}

std::optional<std::string> EventStore::getLastCommitHash(const std::string& source) const {
    const char* sql = "SELECT last_commit_hash FROM import_state WHERE source = ?;";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db_.get(), sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, source.c_str(), -1, SQLITE_TRANSIENT);

    std::optional<std::string> result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        const char* text = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        if (text) result = text;
    }
    sqlite3_finalize(stmt);
    return result;
}

void EventStore::saveLastCommitHash(const std::string& source, const std::string& hash) {
    const char* sql = R"(
        INSERT INTO import_state (source, last_commit_hash, last_updated)
        VALUES (?, ?, datetime('now'))
        ON CONFLICT(source) DO UPDATE SET
            last_commit_hash = excluded.last_commit_hash,
            last_updated = datetime('now');
    )";

    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db_.get(), sql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, source.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, hash.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_step(stmt);
    sqlite3_finalize(stmt);
}

} // namespace pw
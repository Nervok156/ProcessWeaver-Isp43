#pragma once

#include <string>
#include <chrono>
#include <cstdint>

namespace pw {

struct Event {
    std::string case_id;
    std::string activity;
    std::string role;
    std::string actor;
    std::chrono::system_clock::time_point timestamp;
    std::string date_str;          // оригинальная дата от Git (надёжно)
    std::string payload_json;
    uint64_t dedup_hash = 0;

    std::string timestampToString() const;
};

} // namespace pw
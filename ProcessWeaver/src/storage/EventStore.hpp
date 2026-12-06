#pragma once

#include <string>
#include <vector>
#include <optional>
#include "core/Event.hpp"
#include "storage/Database.hpp"

namespace pw {

class EventStore {
public:
    explicit EventStore(const std::string& dbPath);

    void initSchema();

    // Возвращает количество реально вставленных новых событий
    int addEvents(const std::vector<Event>& events, const std::string& source);

    std::vector<Event> getAllEvents() const;
    size_t count() const;

    // Для инкрементального импорта
    std::optional<std::string> getLastCommitHash(const std::string& source) const;
    void saveLastCommitHash(const std::string& source, const std::string& hash);

private:
    Database db_;
};

} // namespace pw
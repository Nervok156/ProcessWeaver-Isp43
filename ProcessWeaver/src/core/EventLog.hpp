#pragma once

#include <vector>
#include <string>
#include "Event.hpp"

namespace pw {

class EventLog {
public:
    void add(const Event& event);
    void addRange(const std::vector<Event>& events);
    const std::vector<Event>& getAll() const;
    size_t size() const;
    void clear();

    std::vector<Event> filterByActivity(const std::string& activity) const;
    std::vector<Event> filterByActor(const std::string& actor) const;

private:
    std::vector<Event> events_;
};

} // namespace pw
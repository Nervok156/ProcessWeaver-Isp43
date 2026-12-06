#include "core/EventLog.hpp"

namespace pw {

void EventLog::add(const Event& event) {
    events_.push_back(event);
}

void EventLog::addRange(const std::vector<Event>& events) {
    events_.insert(events_.end(), events.begin(), events.end());
}

const std::vector<Event>& EventLog::getAll() const {
    return events_;
}

size_t EventLog::size() const {
    return events_.size();
}

void EventLog::clear() {
    events_.clear();
}

std::vector<Event> EventLog::filterByActivity(const std::string& activity) const {
    std::vector<Event> result;
    for (const auto& e : events_) {
        if (e.activity == activity) {
            result.push_back(e);
        }
    }
    return result;
}

std::vector<Event> EventLog::filterByActor(const std::string& actor) const {
    std::vector<Event> result;
    for (const auto& e : events_) {
        if (e.actor == actor) {
            result.push_back(e);
        }
    }
    return result;
}

} // namespace pw
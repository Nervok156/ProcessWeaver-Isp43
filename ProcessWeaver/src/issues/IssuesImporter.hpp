#pragma once

#include <vector>
#include <string>
#include "core/Event.hpp"

namespace pw {

struct IssueInfo {
    std::string id;
    std::string title;
    std::string state;          // open / closed
    std::string author;
    std::string assignee;
    std::string created_at;
    std::string closed_at;
    std::vector<std::string> labels;
};

class IssuesImporter {
public:
    // Генерирует синтетический набор задач (с объяснением правил)
    static std::vector<IssueInfo> generateSyntheticIssues();

    // Преобразует задачи в события EventLog
    static std::vector<Event> issuesToEvents(const std::vector<IssueInfo>& issues);
};

} // namespace pw
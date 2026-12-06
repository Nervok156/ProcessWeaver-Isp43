#include "issues/IssuesImporter.hpp"
#include <sstream>

namespace pw {

std::vector<IssueInfo> IssuesImporter::generateSyntheticIssues() {
    // Правила генерации (для отчёта и SRS):
    // 1. 6 задач
    // 2. 3 из них закрыты, 3 открыты
    // 3. Разные метки: feature, bug, docs, performance, ui
    // 4. Даты согласованы с реальными коммитами репозитория ARCHER-SITE-13
    // 5. Один основной исполнитель (Nervok156)

    std::vector<IssueInfo> issues;

    issues.push_back({
        "ISSUE-1", "Добавить главную страницу", "closed",
        "Nervok156", "Nervok156",
        "2025-12-09 20:00:00 +0700", "2025-12-09 21:45:00 +0700",
        {"feature"}
    });

    issues.push_back({
        "ISSUE-2", "Исправить отображение на мобильных", "closed",
        "Nervok156", "Nervok156",
        "2025-12-09 21:00:00 +0700", "2025-12-10 17:00:00 +0700",
        {"bug"}
    });

    issues.push_back({
        "ISSUE-3", "Написать README", "closed",
        "Nervok156", "Nervok156",
        "2025-12-10 15:00:00 +0700", "2025-12-10 16:50:00 +0700",
        {"docs"}
    });

    issues.push_back({
        "ISSUE-4", "Добавить галерею изображений", "open",
        "Nervok156", "Nervok156",
        "2025-12-10 17:30:00 +0700", "",
        {"feature"}
    });

    issues.push_back({
        "ISSUE-5", "Оптимизировать загрузку", "open",
        "Nervok156", "",
        "2025-12-10 18:00:00 +0700", "",
        {"performance"}
    });

    issues.push_back({
        "ISSUE-6", "Добавить тёмную тему", "open",
        "Nervok156", "",
        "2025-12-10 18:20:00 +0700", "",
        {"feature", "ui"}
    });

    return issues;
}

std::vector<Event> IssuesImporter::issuesToEvents(const std::vector<IssueInfo>& issues) {
    std::vector<Event> events;

    for (const auto& issue : issues) {
        // 1. IssueCreated
        {
            Event e;
            e.case_id = issue.id;
            e.activity = "IssueCreated";
            e.role = "developer";
            e.actor = issue.author;
            e.date_str = issue.created_at;
            e.payload_json = "{\"title\":\"" + issue.title + 
                             "\",\"state\":\"" + issue.state + 
                             "\",\"date\":\"" + issue.created_at + "\"}";
            e.dedup_hash = std::hash<std::string>{}(issue.id + "_created");
            events.push_back(e);
        }

        // 2. IssueAssigned (если есть исполнитель)
        if (!issue.assignee.empty()) {
            Event e;
            e.case_id = issue.id;
            e.activity = "IssueAssigned";
            e.role = "developer";
            e.actor = issue.assignee;
            e.date_str = issue.created_at;
            e.payload_json = "{\"assignee\":\"" + issue.assignee + 
                             "\",\"date\":\"" + issue.created_at + "\"}";
            e.dedup_hash = std::hash<std::string>{}(issue.id + "_assigned");
            events.push_back(e);
        }

        // 3. IssueClosed (если закрыта)
        if (issue.state == "closed" && !issue.closed_at.empty()) {
            Event e;
            e.case_id = issue.id;
            e.activity = "IssueClosed";
            e.role = "developer";
            e.actor = issue.assignee.empty() ? issue.author : issue.assignee;
            e.date_str = issue.closed_at;
            e.payload_json = "{\"title\":\"" + issue.title + 
                             "\",\"date\":\"" + issue.closed_at + "\"}";
            e.dedup_hash = std::hash<std::string>{}(issue.id + "_closed");
            events.push_back(e);
        }
    }

    return events;
}

} // namespace pw
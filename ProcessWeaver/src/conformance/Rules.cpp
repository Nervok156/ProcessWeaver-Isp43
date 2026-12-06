#include "conformance/Rules.hpp"
#include <map>
#include <set>
#include <iostream>

namespace pw {

// 1. Ролевое правило: коммиты может делать только developer
std::vector<RuleViolation> RoleDeveloperOnlyCommitsRule::check(const std::vector<Event>& events, const ProcessModel&) const {
    std::vector<RuleViolation> violations;
    for (const auto& e : events) {
        if ((e.activity == "CommitPushed" || e.activity == "Documentation") && e.role != "developer") {
            violations.push_back({name(), "Коммит сделан не разработчиком: " + e.actor, e.case_id, 2});
        }
    }
    return violations;
}

// 2. Ролевое правило: задача должна быть назначена
std::vector<RuleViolation> IssueMustBeAssignedRule::check(const std::vector<Event>& events, const ProcessModel&) const {
    std::vector<RuleViolation> violations;
    std::set<std::string> created, assigned;

    for (const auto& e : events) {
        if (e.activity == "IssueCreated") created.insert(e.case_id);
        if (e.activity == "IssueAssigned") assigned.insert(e.case_id);
    }

    for (const auto& id : created) {
        if (assigned.find(id) == assigned.end()) {
            violations.push_back({name(), "Задача создана, но не назначена", id, 2});
        }
    }
    return violations;
}

// 3. Правило порядка
std::vector<RuleViolation> ActivityOrderRule::check(const std::vector<Event>& events, const ProcessModel& model) const {
    std::vector<RuleViolation> violations;
    // Упрощённо: используем уже существующий conformance
    return violations;
}

// 4. Нельзя коммитить в закрытую задачу (упрощённо)
std::vector<RuleViolation> ClosedIssueNoNewCommitsRule::check(const std::vector<Event>& events, const ProcessModel&) const {
    std::vector<RuleViolation> violations;
    std::set<std::string> closed;

    for (const auto& e : events) {
        if (e.activity == "IssueClosed") closed.insert(e.case_id);
        if ((e.activity == "CommitPushed" || e.activity == "Documentation") && closed.count(e.case_id)) {
            violations.push_back({name(), "Коммит после закрытия задачи", e.case_id, 3});
        }
    }
    return violations;
}

// 5. Максимум открытых задач
std::vector<RuleViolation> MaxOpenIssuesRule::check(const std::vector<Event>& events, const ProcessModel&) const {
    std::vector<RuleViolation> violations;
    int open = 0;
    for (const auto& e : events) {
        if (e.activity == "IssueCreated") open++;
        if (e.activity == "IssueClosed") open--;
    }
    if (open > 5) {
        violations.push_back({name(), "Слишком много открытых задач: " + std::to_string(open), "", 2});
    }
    return violations;
}

// 6. Временное правило SLA (упрощённо)
std::vector<RuleViolation> SlaIssueCloseTimeRule::check(const std::vector<Event>& events, const ProcessModel&) const {
    std::vector<RuleViolation> violations;
    // Заглушка: в реальном проекте здесь сравнение дат
    return violations;
}

// 7. Временное правило
std::vector<RuleViolation> SlaNoLongOpenIssuesRule::check(const std::vector<Event>& events, const ProcessModel&) const {
    std::vector<RuleViolation> violations;
    return violations;
}

// 8. NoSelfReview (заглушка, т.к. нет ревью в данных)
std::vector<RuleViolation> NoSelfReviewRule::check(const std::vector<Event>& events, const ProcessModel&) const {
    return {};
}

} // namespace pw
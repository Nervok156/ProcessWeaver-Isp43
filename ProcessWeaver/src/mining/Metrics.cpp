#include "mining/Metrics.hpp"
#include <iostream>
#include <set>

namespace pw {

ProcessMetrics MetricsCalculator::calculate(const std::vector<Event>& events) {
    ProcessMetrics m;
    m.totalEvents = events.size();

    std::set<std::string> actors;
    std::set<std::string> cases;

    for (const auto& e : events) {
        m.activityCount[e.activity]++;
        m.actorCount[e.actor]++;
        m.roleCount[e.role]++;

        actors.insert(e.actor);
        cases.insert(e.case_id);
    }

    m.uniqueActors = actors.size();
    m.uniqueCases = cases.size();

    return m;
}

void MetricsCalculator::print(const ProcessMetrics& m) {
    std::cout << "\n========== МЕТРИКИ ПРОЦЕССА ==========\n";
    std::cout << "Всего событий      : " << m.totalEvents << std::endl;
    std::cout << "Уникальных авторов : " << m.uniqueActors << std::endl;
    std::cout << "Уникальных кейсов  : " << m.uniqueCases << std::endl;

    std::cout << "\n--- Активности ---" << std::endl;
    for (const auto& [act, cnt] : m.activityCount) {
        std::cout << "  " << act << " : " << cnt << std::endl;
    }

    std::cout << "\n--- Авторы ---" << std::endl;
    for (const auto& [actor, cnt] : m.actorCount) {
        std::cout << "  " << actor << " : " << cnt << std::endl;
    }

    std::cout << "\n--- Роли ---" << std::endl;
    for (const auto& [role, cnt] : m.roleCount) {
        std::cout << "  " << role << " : " << cnt << std::endl;
    }
    std::cout << "=====================================\n";
}

} // namespace pw
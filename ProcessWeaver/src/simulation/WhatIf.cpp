#include "simulation/WhatIf.hpp"
#include <iostream>
#include <cmath>

namespace pw {

SimulationResult WhatIfSimulator::simulateExtraReviewer(const std::vector<Event>& events, const ProcessMetrics& metrics) {
    SimulationResult r;
    r.scenarioName = "Добавление +1 ревьюера";
    r.extraReviewers = 1;

    // Простая эвристика на основе количества задач и коммитов
    double baseLoad = static_cast<double>(metrics.totalEvents);
    r.estimatedLeadTimeReduction = std::min(25.0, 8.0 + baseLoad * 0.4);
    r.estimatedReworkReduction = 12.0;
    r.conclusion = "Добавление одного ревьюера снизит среднее время ожидания и уменьшит количество возвратов на доработку.";

    return r;
}

SimulationResult WhatIfSimulator::simulateMandatoryReview(const std::vector<Event>& events, const ProcessMetrics& metrics) {
    SimulationResult r;
    r.scenarioName = "Обязательное ревью всех изменений";
    r.extraReviewers = 0;

    r.estimatedLeadTimeReduction = -8.0; // немного замедлит
    r.estimatedReworkReduction = 22.0;
    r.conclusion = "Обязательное ревью увеличит качество и снизит риски, но немного увеличит lead time.";

    return r;
}

void WhatIfSimulator::print(const SimulationResult& r) {
    std::cout << "\n========== WHAT-IF СИМУЛЯЦИЯ ==========\n";
    std::cout << "Сценарий: " << r.scenarioName << std::endl;
    std::cout << "Изменение lead time : " << r.estimatedLeadTimeReduction << " %" << std::endl;
    std::cout << "Снижение rework     : " << r.estimatedReworkReduction << " %" << std::endl;
    std::cout << "Вывод: " << r.conclusion << std::endl;
    std::cout << "=======================================\n";
}

} // namespace pw
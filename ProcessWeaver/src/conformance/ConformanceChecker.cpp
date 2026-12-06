#include "conformance/ConformanceChecker.hpp"
#include <iostream>
#include <algorithm>
#include <map>

namespace pw {

ConformanceResult ConformanceChecker::check(const std::vector<Event>& events, const ProcessModel& toBe) {
    ConformanceResult result;

    if (events.size() < 2) {
        result.fitness = 1.0;
        return result;
    }

    // Сортируем события по времени
    std::vector<Event> sorted = events;
    std::sort(sorted.begin(), sorted.end(), [](const Event& a, const Event& b) {
        return a.timestampToString() < b.timestampToString();
    });

    // Проходим по последовательным парам событий
    for (size_t i = 1; i < sorted.size(); ++i) {
        const std::string& from = sorted[i-1].activity;
        const std::string& to   = sorted[i].activity;

        result.totalTransitions++;

        if (toBe.hasTransition(from, to)) {
            result.allowedTransitions++;
        } else {
            result.violatedTransitions++;

            Violation v;
            v.case_id = sorted[i].case_id;
            v.from_activity = from;
            v.to_activity = to;
            v.message = "Неразрешённый переход: " + from + " → " + to;
            v.severity = 2;
            result.violations.push_back(v);
        }
    }

    if (result.totalTransitions > 0) {
        result.fitness = static_cast<double>(result.allowedTransitions) / result.totalTransitions;
    } else {
        result.fitness = 1.0;
    }

    return result;
}

void ConformanceChecker::print(const ConformanceResult& result) {
    std::cout << "\n========== ПРОВЕРКА СООТВЕТСТВИЯ (Conformance) ==========\n";
    std::cout << "Всего переходов          : " << result.totalTransitions << std::endl;
    std::cout << "Разрешённых переходов    : " << result.allowedTransitions << std::endl;
    std::cout << "Нарушенных переходов     : " << result.violatedTransitions << std::endl;
    std::cout << "Fitness score            : " << (result.fitness * 100.0) << " %" << std::endl;

    if (!result.violations.empty()) {
        std::cout << "\n--- Нарушения ---" << std::endl;
        int shown = 0;
        for (const auto& v : result.violations) {
            if (shown >= 10) {
                std::cout << "  ... и ещё " << (result.violations.size() - 10) << " нарушений\n";
                break;
            }
            std::cout << "  [" << v.case_id << "] " << v.message << std::endl;
            ++shown;
        }
    } else {
        std::cout << "\nНарушений не обнаружено.\n";
    }

    std::cout << "=========================================================\n";
}

} // namespace pw
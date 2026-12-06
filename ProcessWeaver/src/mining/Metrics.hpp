#pragma once

#include <string>
#include <vector>
#include <map>
#include "core/Event.hpp"

namespace pw {

struct ProcessMetrics {
    size_t totalEvents = 0;
    size_t uniqueActors = 0;
    size_t uniqueCases = 0;

    std::map<std::string, size_t> activityCount;   // сколько раз встречалась каждая активность
    std::map<std::string, size_t> actorCount;      // сколько событий у каждого автора
    std::map<std::string, size_t> roleCount;       // распределение по ролям
};

class MetricsCalculator {
public:
    static ProcessMetrics calculate(const std::vector<Event>& events);
    static void print(const ProcessMetrics& m);
};

} // namespace pw
#pragma once

#include <string>
#include <vector>
#include "core/Event.hpp"
#include "conformance/ProcessModel.hpp"

namespace pw {

struct Violation {
    std::string case_id;
    std::string from_activity;
    std::string to_activity;
    std::string message;
    int severity = 1; // 1 = low, 2 = medium, 3 = high
};

struct ConformanceResult {
    double fitness = 0.0;          // 0.0 .. 1.0
    int totalTransitions = 0;
    int allowedTransitions = 0;
    int violatedTransitions = 0;
    std::vector<Violation> violations;
};

class ConformanceChecker {
public:
    static ConformanceResult check(const std::vector<Event>& events, const ProcessModel& toBe);
    static void print(const ConformanceResult& result);
};

} // namespace pw
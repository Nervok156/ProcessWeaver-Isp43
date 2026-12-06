#pragma once

#include <string>
#include <vector>
#include "core/Event.hpp"
#include "mining/Metrics.hpp"

namespace pw {

struct SimulationResult {
    std::string scenarioName;
    double estimatedLeadTimeReduction = 0.0; // в процентах
    double estimatedReworkReduction = 0.0;
    int extraReviewers = 0;
    std::string conclusion;
};

class WhatIfSimulator {
public:
    // Симуляция 1: добавление ревьюера
    static SimulationResult simulateExtraReviewer(const std::vector<Event>& events, const ProcessMetrics& metrics);

    // Симуляция 2: обязательное ревью для всех задач
    static SimulationResult simulateMandatoryReview(const std::vector<Event>& events, const ProcessMetrics& metrics);

    static void print(const SimulationResult& r);
};

} // namespace pw
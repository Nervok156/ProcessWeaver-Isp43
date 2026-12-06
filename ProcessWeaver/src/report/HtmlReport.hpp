#pragma once

#include <string>
#include <vector>
#include "core/Event.hpp"
#include "mining/Metrics.hpp"
#include "mining/ProcessGraph.hpp"
#include "conformance/ProcessModel.hpp"
#include "conformance/ConformanceChecker.hpp"

namespace pw {

class HtmlReport {
public:
    static void generate(
        const std::string& filename,
        const std::vector<Event>& events,
        const ProcessMetrics& metrics,
        const ProcessGraph& graph,
        const ProcessModel& toBe,
        const ConformanceResult& conformance
    );
};

} // namespace pw
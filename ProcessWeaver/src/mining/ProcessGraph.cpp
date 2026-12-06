#include "mining/ProcessGraph.hpp"
#include <iostream>
#include <algorithm>

namespace pw {

void ProcessGraph::buildFromEvents(const std::vector<Event>& events) {
    matrix_.clear();
    transitions_.clear();

    if (events.empty()) return;

    // Сортируем события по времени (по date_str или timestamp)
    std::vector<Event> sorted = events;
    std::sort(sorted.begin(), sorted.end(), [](const Event& a, const Event& b) {
        return a.timestampToString() < b.timestampToString();
    });

    // Строим переходы: идём по отсортированным событиям
    for (size_t i = 1; i < sorted.size(); ++i) {
        const std::string& from = sorted[i-1].activity;
        const std::string& to   = sorted[i].activity;

        matrix_[from][to]++;
    }

    // Преобразуем матрицу в список переходов
    for (const auto& [from, targets] : matrix_) {
        for (const auto& [to, count] : targets) {
            transitions_.push_back({from, to, count});
        }
    }

    // Сортируем переходы по убыванию частоты
    std::sort(transitions_.begin(), transitions_.end(),
              [](const Transition& a, const Transition& b) {
                  return a.count > b.count;
              });
}

const std::vector<Transition>& ProcessGraph::getTransitions() const {
    return transitions_;
}

std::set<std::string> ProcessGraph::getActivities() const {
    std::set<std::string> acts;
    for (const auto& t : transitions_) {
        acts.insert(t.from);
        acts.insert(t.to);
    }
    return acts;
}

void ProcessGraph::print() const {
    std::cout << "\n========== AS-IS ПРОЦЕСС (граф) ==========\n";
    std::cout << "Переходы (отсортированы по частоте):\n";

    for (const auto& t : transitions_) {
        std::cout << "  " << t.from << "  -->  " << t.to 
                  << "   (" << t.count << " раз)" << std::endl;
    }

    auto acts = getActivities();
    std::cout << "\nВсего уникальных активностей: " << acts.size() << std::endl;
    std::cout << "==========================================\n";
}

std::string ProcessGraph::toDot() const {
    std::string dot = "digraph Process {\n";
    dot += "  rankdir=LR;\n";
    dot += "  node [shape=box, style=rounded];\n\n";

    for (const auto& t : transitions_) {
        dot += "  \"" + t.from + "\" -> \"" + t.to + 
               "\" [label=\"" + std::to_string(t.count) + "\"];\n";
    }

    dot += "}\n";
    return dot;
}

std::string ProcessGraph::toMermaid() const {
    std::string mmd = "graph LR\n";
    for (const auto& t : transitions_) {
        mmd += "  " + t.from + " -->|" + std::to_string(t.count) + "| " + t.to + "\n";
    }
    return mmd;
}

} // namespace pw
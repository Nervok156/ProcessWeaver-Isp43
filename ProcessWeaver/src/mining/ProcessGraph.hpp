#pragma once

#include <string>
#include <vector>
#include <map>
#include <set>
#include "core/Event.hpp"

namespace pw {

struct Transition {
    std::string from;
    std::string to;
    int count = 0;
};

class ProcessGraph {
public:
    // Строим граф из событий
    void buildFromEvents(const std::vector<Event>& events);

    // Получить все переходы
    const std::vector<Transition>& getTransitions() const;

    // Получить список всех активностей
    std::set<std::string> getActivities() const;

    // Вывести граф в консоль
    void print() const;

    // Сгенерировать DOT для Graphviz / Mermaid
    std::string toDot() const;
    std::string toMermaid() const;

private:
    std::vector<Transition> transitions_;
    std::map<std::string, std::map<std::string, int>> matrix_; // from -> (to -> count)
};

} // namespace pw
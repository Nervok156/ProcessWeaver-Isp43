#include "conformance/ProcessModel.hpp"
#include <iostream>

namespace pw {

void ProcessModel::addTransition(const std::string& from, const std::string& to) {
    transitions.push_back({from, to});
    activities.insert(from);
    activities.insert(to);
}

bool ProcessModel::hasTransition(const std::string& from, const std::string& to) const {
    for (const auto& t : transitions) {
        if (t.from == from && t.to == to) return true;
    }
    return false;
}

void ProcessModel::print() const {
    std::cout << "\n========== TO-BE МОДЕЛЬ: " << name << " ==========\n";
    std::cout << "Переходы:\n";
    for (const auto& t : transitions) {
        std::cout << "  " << t.from << "  -->  " << t.to << std::endl;
    }
    std::cout << "Всего активностей: " << activities.size() << std::endl;
    std::cout << "================================================\n";
}

} // namespace pw
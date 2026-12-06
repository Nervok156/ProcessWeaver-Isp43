#pragma once

#include <string>
#include <vector>
#include <map>
#include <set>

namespace pw {

struct TransitionRule {
    std::string from;
    std::string to;
};

class ProcessModel {
public:
    std::string name;
    std::vector<TransitionRule> transitions;
    std::set<std::string> activities;

    void addTransition(const std::string& from, const std::string& to);
    bool hasTransition(const std::string& from, const std::string& to) const;
    void print() const;
};

} // namespace pw
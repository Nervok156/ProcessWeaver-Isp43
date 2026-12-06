#pragma once

#include <string>
#include <vector>
#include "core/Event.hpp"
#include "conformance/ProcessModel.hpp"

namespace pw {

struct RuleViolation {
    std::string ruleName;
    std::string message;
    std::string case_id;
    int severity = 1;
};

class Rule {
public:
    virtual ~Rule() = default;
    virtual std::string name() const = 0;
    virtual std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel& model) const = 0;
};

// --- Конкретные правила ---

class NoSelfReviewRule : public Rule {
public:
    std::string name() const override { return "NoSelfReview"; }
    std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel&) const override;
};

class IssueMustBeAssignedRule : public Rule {
public:
    std::string name() const override { return "IssueMustBeAssigned"; }
    std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel&) const override;
};

class ClosedIssueNoNewCommitsRule : public Rule {
public:
    std::string name() const override { return "ClosedIssueNoNewCommits"; }
    std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel&) const override;
};

class MaxOpenIssuesRule : public Rule {
public:
    std::string name() const override { return "MaxOpenIssues"; }
    std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel&) const override;
};

class ActivityOrderRule : public Rule {
public:
    std::string name() const override { return "ActivityOrder"; }
    std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel& model) const override;
};

class RoleDeveloperOnlyCommitsRule : public Rule {
public:
    std::string name() const override { return "RoleDeveloperOnlyCommits"; }
    std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel&) const override;
};

class SlaIssueCloseTimeRule : public Rule {
public:
    std::string name() const override { return "SlaIssueCloseTime"; }
    std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel&) const override;
};

class SlaNoLongOpenIssuesRule : public Rule {
public:
    std::string name() const override { return "SlaNoLongOpenIssues"; }
    std::vector<RuleViolation> check(const std::vector<Event>& events, const ProcessModel&) const override;
};

} // namespace pw
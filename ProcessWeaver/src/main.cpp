#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "git/GitCli.hpp"
#include "storage/EventStore.hpp"
#include "mining/Metrics.hpp"
#include "mining/ProcessGraph.hpp"
#include "issues/IssuesImporter.hpp"
#include "core/Roles.hpp"
#include "conformance/ProcessModel.hpp"
#include "conformance/DslParser.hpp"
#include "conformance/ConformanceChecker.hpp"
#include "conformance/Rules.hpp"
#include <memory>
#include "simulation/WhatIf.hpp"
#include "report/HtmlReport.hpp"
void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

int main() {
    setupConsole();

    std::cout << "ProcessWeaver v0.1.0" << std::endl;
    std::cout << "Студент: Копыл Илья, группа Исп43" << std::endl;
    std::cout << "========================================\n" << std::endl;

    const std::string repoPath = "ARCHER-SITE-13";
    const std::string dbPath   = "processweaver.db";

    try {
        pw::EventStore store(dbPath);

        std::cout << "Событий в базе до импорта: " << store.count() << std::endl;

        if (!pw::GitCli::isGitRepository(repoPath)) {
            std::cout << "Репозиторий не найден: " << repoPath << std::endl;
            return 1;
        }

        // 1. Git
        auto commits = pw::GitCli::getCommits(repoPath, 100);
        std::cout << "Коммитов прочитано из Git: " << commits.size() << std::endl;
        auto events = pw::GitCli::commitsToEvents(commits);

        // 2. Issues (синтетические)
        auto issues = pw::IssuesImporter::generateSyntheticIssues();
        auto issueEvents = pw::IssuesImporter::issuesToEvents(issues);
        std::cout << "Синтетических задач: " << issues.size() << std::endl;
        std::cout << "Событий из задач: " << issueEvents.size() << std::endl;

        // 3. Объединяем
        events.insert(events.end(), issueEvents.begin(), issueEvents.end());

        // 4. Сохраняем всё
        int inserted = store.addEvents(events, repoPath);
        std::cout << "Новых событий записано: " << inserted << std::endl;
        std::cout << "Всего событий в базе: " << store.count() << std::endl;

        // 5. Читаем обратно и анализируем
        auto allEvents = store.getAllEvents();

        std::cout << "\n=== События из базы (" << allEvents.size() << ") ===" << std::endl;
        for (const auto& e : allEvents) {
            std::cout << e.case_id << " | " << e.activity 
                      << " | " << e.actor << " | " << e.timestampToString() << std::endl;
        }

        // Метрики
        auto metrics = pw::MetricsCalculator::calculate(allEvents);
        pw::MetricsCalculator::print(metrics);
        // Карта ролей
        auto roles = pw::RoleMap::getDefaultRoles();
        pw::RoleMap::print(roles);
        // As-Is граф
        pw::ProcessGraph graph;
        graph.buildFromEvents(allEvents);
        graph.print();

        std::cout << "\n--- Graphviz DOT ---\n" << graph.toDot() << std::endl;
                // === To-Be модель через DSL ===
        std::string dsl = R"(
process Development {
    start -> IssueCreated
    IssueCreated -> IssueAssigned
    IssueAssigned -> CommitPushed
    CommitPushed -> IssueClosed
    IssueClosed -> end

    // альтернативный путь через документацию
    IssueCreated -> Documentation
    Documentation -> IssueClosed
}
)";

        pw::ProcessModel toBe;
        try {
            toBe = pw::DslParser::parse(dsl);
            toBe.print();
        } catch (const std::exception& ex) {
            std::cerr << "Ошибка парсинга DSL: " << ex.what() << std::endl;
        }

        // === Проверка соответствия ===
        auto conformance = pw::ConformanceChecker::check(allEvents, toBe);
        pw::ConformanceChecker::print(conformance);
        // === Правила соответствия ===
        std::vector<std::unique_ptr<pw::Rule>> rules;
        rules.push_back(std::make_unique<pw::RoleDeveloperOnlyCommitsRule>());
        rules.push_back(std::make_unique<pw::IssueMustBeAssignedRule>());
        rules.push_back(std::make_unique<pw::ClosedIssueNoNewCommitsRule>());
        rules.push_back(std::make_unique<pw::MaxOpenIssuesRule>());
        rules.push_back(std::make_unique<pw::NoSelfReviewRule>());
        rules.push_back(std::make_unique<pw::ActivityOrderRule>());
        rules.push_back(std::make_unique<pw::SlaIssueCloseTimeRule>());
        rules.push_back(std::make_unique<pw::SlaNoLongOpenIssuesRule>());

        std::cout << "\n========== ПРАВИЛА СООТВЕТСТВИЯ ==========\n";
        for (const auto& rule : rules) {
            auto viols = rule->check(allEvents, toBe);
            std::cout << "Правило: " << rule->name() << " — нарушений: " << viols.size() << std::endl;
            for (const auto& v : viols) {
                std::cout << "  [" << v.case_id << "] " << v.message << std::endl;
            }
        }
        std::cout << "==========================================\n";
                       // === What-If симуляции ===
        auto sim1 = pw::WhatIfSimulator::simulateExtraReviewer(allEvents, metrics);
        pw::WhatIfSimulator::print(sim1);

        auto sim2 = pw::WhatIfSimulator::simulateMandatoryReview(allEvents, metrics);
        pw::WhatIfSimulator::print(sim2);
        // === HTML отчёт ===
        pw::HtmlReport::generate("report.html", allEvents, metrics, graph, toBe, conformance);
    } catch (const std::exception& ex) {
        std::cerr << "Ошибка: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
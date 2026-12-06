#include "report/HtmlReport.hpp"
#include <fstream>
#include <iostream>

namespace pw {

void HtmlReport::generate(
    const std::string& filename,
    const std::vector<Event>& events,
    const ProcessMetrics& metrics,
    const ProcessGraph& graph,
    const ProcessModel& toBe,
    const ConformanceResult& conformance)
{
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Не удалось создать отчёт: " << filename << std::endl;
        return;
    }

    out << R"(<!DOCTYPE html>
<html lang="ru">
<head>
<meta charset="UTF-8">
<title>ProcessWeaver Report</title>
<style>
body { font-family: Segoe UI, Arial, sans-serif; margin: 40px; background: #f7f9fc; color: #222; }
h1, h2 { color: #1a365d; }
.card { background: white; border-radius: 10px; padding: 20px; margin-bottom: 25px; box-shadow: 0 2px 8px rgba(0,0,0,0.08); }
table { border-collapse: collapse; width: 100%; }
th, td { border: 1px solid #ddd; padding: 8px 12px; text-align: left; }
th { background: #edf2f7; }
.badge { display: inline-block; padding: 3px 8px; border-radius: 6px; font-size: 13px; }
.good { background: #c6f6d5; }
.bad { background: #fed7d7; }
pre { background: #edf2f7; padding: 15px; border-radius: 8px; overflow-x: auto; }
</style>
</head>
<body>
<h1>ProcessWeaver — Отчёт анализа процесса</h1>
<p><b>Студент:</b> Копыл Илья, группа Исп43</p>
)";

    // Метрики
    out << "<div class='card'><h2>Метрики процесса</h2><ul>";
    out << "<li>Всего событий: <b>" << metrics.totalEvents << "</b></li>";
    out << "<li>Уникальных авторов: <b>" << metrics.uniqueActors << "</b></li>";
    out << "<li>Уникальных кейсов: <b>" << metrics.uniqueCases << "</b></li>";
    out << "</ul></div>";

    // Conformance
    out << "<div class='card'><h2>Проверка соответствия (Conformance)</h2>";
    out << "<p>Fitness score: <span class='badge " 
        << (conformance.fitness > 0.6 ? "good" : "bad") << "'>"
        << (conformance.fitness * 100.0) << "%</span></p>";
    out << "<p>Разрешённых переходов: " << conformance.allowedTransitions
        << " / " << conformance.totalTransitions << "</p>";
    out << "</div>";

    // As-Is
    out << "<div class='card'><h2>As-Is процесс (Graphviz DOT)</h2><pre>"
        << graph.toDot() << "</pre></div>";

    // To-Be
    out << "<div class='card'><h2>To-Be модель</h2><ul>";
    for (const auto& t : toBe.transitions) {
        out << "<li>" << t.from << " → " << t.to << "</li>";
    }
    out << "</ul></div>";

    out << "<p style='color:#666; margin-top:40px;'>Сгенерировано системой ProcessWeaver</p>";
    out << "</body></html>";

    out.close();
    std::cout << "\nHTML-отчёт сохранён: " << filename << std::endl;
}

} // namespace pw
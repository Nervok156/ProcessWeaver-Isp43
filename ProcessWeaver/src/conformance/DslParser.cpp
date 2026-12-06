#include "conformance/DslParser.hpp"
#include <sstream>
#include <stdexcept>
#include <algorithm>

namespace pw {

std::string DslParser::trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

ProcessModel DslParser::parse(const std::string& dslText) {
    ProcessModel model;
    std::istringstream stream(dslText);
    std::string line;
    int lineNum = 0;

    while (std::getline(stream, line)) {
        ++lineNum;
        line = trim(line);

        // Пропускаем пустые строки и комментарии
        if (line.empty() || line.starts_with("//")) continue;

        // process Name {
        if (line.starts_with("process ")) {
            size_t start = 8;
            size_t end = line.find('{');
            if (end == std::string::npos) {
                throw std::runtime_error("Строка " + std::to_string(lineNum) + ": ожидалась '{'");
            }
            model.name = trim(line.substr(start, end - start));
            continue;
        }

        // закрывающая скобка
        if (line == "}") continue;

        // переход: From -> To
        size_t arrow = line.find("->");
        if (arrow != std::string::npos) {
            std::string from = trim(line.substr(0, arrow));
            std::string to   = trim(line.substr(arrow + 2));

            if (from.empty() || to.empty()) {
                throw std::runtime_error("Строка " + std::to_string(lineNum) + ": пустой переход");
            }

            model.addTransition(from, to);
            continue;
        }

        throw std::runtime_error("Строка " + std::to_string(lineNum) + ": неверный синтаксис: " + line);
    }

    if (model.name.empty()) {
        throw std::runtime_error("Не указано имя процесса (process Name { ... })");
    }

    return model;
}

} // namespace pw
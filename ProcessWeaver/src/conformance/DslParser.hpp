#pragma once

#include <string>
#include "ProcessModel.hpp"

namespace pw {

class DslParser {
public:
    // Парсит DSL и возвращает модель
    // В случае ошибки выбрасывает исключение с указанием строки
    static ProcessModel parse(const std::string& dslText);

private:
    static std::string trim(const std::string& s);
};

} // namespace pw
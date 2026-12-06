#include "core/Roles.hpp"
#include <iostream>

namespace pw {

std::map<std::string, RoleInfo> RoleMap::getDefaultRoles() {
    std::map<std::string, RoleInfo> roles;

    roles["developer"] = {
        "developer",
        "Разработчик",
        {"Пишет код", "Создаёт коммиты", "Исправляет баги", "Создаёт задачи"}
    };

    roles["reviewer"] = {
        "reviewer",
        "Ревьюер",
        {"Проверяет код", "Одобряет/отклоняет изменения", "Даёт замечания"}
    };

    roles["releaser"] = {
        "releaser",
        "Релиз-менеджер",
        {"Создаёт теги", "Готовит релиз", "Проверяет готовность к выпуску"}
    };

    return roles;
}

void RoleMap::print(const std::map<std::string, RoleInfo>& roles) {
    std::cout << "\n========== КАРТА РОЛЕЙ ==========\n";
    for (const auto& [key, role] : roles) {
        std::cout << "Роль: " << role.name << " (" << role.description << ")\n";
        std::cout << "  Обязанности:\n";
        for (const auto& r : role.responsibilities) {
            std::cout << "    - " << r << "\n";
        }
        std::cout << std::endl;
    }
    std::cout << "=================================\n";
}

} // namespace pw
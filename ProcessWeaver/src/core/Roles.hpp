#pragma once

#include <string>
#include <map>
#include <vector>

namespace pw {

struct RoleInfo {
    std::string name;
    std::string description;
    std::vector<std::string> responsibilities;
};

class RoleMap {
public:
    static std::map<std::string, RoleInfo> getDefaultRoles();
    static void print(const std::map<std::string, RoleInfo>& roles);
};

} // namespace pw
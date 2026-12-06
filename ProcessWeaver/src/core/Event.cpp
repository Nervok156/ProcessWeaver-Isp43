#include "core/Event.hpp"
#include <sstream>
#include <iomanip>
#include <ctime>

namespace pw {

std::string Event::timestampToString() const {
    // Пытаемся достать дату из payload_json
    auto pos = payload_json.find("\"date\":\"");
    if (pos != std::string::npos) {
        pos += 8; // длина "date":"
        auto end = payload_json.find('\"', pos);
        if (end != std::string::npos) {
            std::string date = payload_json.substr(pos, end - pos);
            // Убираем часовой пояс
            size_t tz = date.find(" +");
            if (tz == std::string::npos) tz = date.find(" -");
            if (tz != std::string::npos) {
                return date.substr(0, tz);
            }
            return date;
        }
    }

    return "unknown-date";
}

} // namespace pw
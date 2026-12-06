#include "git/GitCli.hpp"
#include <array>
#include <memory>
#include <stdexcept>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <cstdio>
#include <algorithm>  // для std::transform
#ifdef _WIN32
#define popen _popen
#define pclose _pclose
#endif

namespace pw {

std::string GitCli::execCommand(const std::string& command) {
    std::array<char, 512> buffer;
    std::string result;

    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(command.c_str(), "r"), pclose);
    if (!pipe) {
        throw std::runtime_error("popen() failed!");
    }

    while (fgets(buffer.data(), static_cast<int>(buffer.size()), pipe.get()) != nullptr) {
        result += buffer.data();
    }

    return result;
}

bool GitCli::isGitRepository(const std::string& path) {
    std::string cmd = "git -C \"" + path + "\" rev-parse --is-inside-work-tree 2>nul";
    std::string output = execCommand(cmd);
    return output.find("true") != std::string::npos;
}

std::vector<CommitInfo> GitCli::getCommits(const std::string& repoPath, int maxCount) {
    std::vector<CommitInfo> commits;

    if (!isGitRepository(repoPath)) {
        std::cerr << "Ошибка: " << repoPath << " не является git-репозиторием\n";
        return commits;
    }

    std::string cmd = "git -C \"" + repoPath + "\" log -n " + std::to_string(maxCount) +
                      " --pretty=format:\"%H|%an|%ae|%ad|%s\" --date=iso";

    std::string output = execCommand(cmd);
    std::istringstream stream(output);
    std::string line;

    while (std::getline(stream, line)) {
        if (line.empty()) continue;

        CommitInfo commit;
        std::istringstream lineStream(line);
        std::string part;

        if (std::getline(lineStream, part, '|')) commit.hash = part;
        if (std::getline(lineStream, part, '|')) commit.author = part;
        if (std::getline(lineStream, part, '|')) commit.email = part;
        if (std::getline(lineStream, part, '|')) commit.date = part;
        if (std::getline(lineStream, part)) commit.message = part;

        commits.push_back(commit);
    }

    return commits;
}

uint64_t GitCli::simpleHash(const std::string& str) {
    uint64_t hash = 14695981039346656037ull;
    for (char c : str) {
        hash ^= static_cast<uint64_t>(static_cast<unsigned char>(c));
        hash *= 1099511628211ull;
    }
    return hash;
}

std::vector<Event> GitCli::commitsToEvents(const std::vector<CommitInfo>& commits) {
    std::vector<Event> events;

    for (const auto& c : commits) {
        Event e;
        e.case_id = c.hash.substr(0, 8);
        e.actor = c.author;
        e.role = "developer";
        e.dedup_hash = simpleHash(c.hash);
        e.date_str = c.date;

        // Определяем activity по сообщению коммита
        std::string msg = c.message;
        std::transform(msg.begin(), msg.end(), msg.begin(), ::tolower);

        if (msg.find("fix") != std::string::npos || msg.find("bug") != std::string::npos) {
            e.activity = "BugFix";
        } else if (msg.find("feat") != std::string::npos || msg.find("add") != std::string::npos || msg.find("implement") != std::string::npos) {
            e.activity = "FeatureAdded";
        } else if (msg.find("refactor") != std::string::npos) {
            e.activity = "Refactoring";
        } else if (msg.find("docs") != std::string::npos || msg.find("readme") != std::string::npos) {
            e.activity = "Documentation";
        } else if (msg.find("merge") != std::string::npos) {
            e.activity = "Merge";
        } else if (msg.find("initial") != std::string::npos) {
            e.activity = "InitialCommit";
        } else {
            e.activity = "CommitPushed";
        }

        e.payload_json = "{\"hash\":\"" + c.hash + 
                         "\",\"message\":\"" + c.message + 
                         "\",\"email\":\"" + c.email + 
                         "\",\"date\":\"" + c.date + "\"}";

        // timestamp (оставим как было)
        int year = 0, month = 0, day = 0, hour = 0, min = 0, sec = 0;
        if (sscanf(c.date.c_str(), "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &min, &sec) == 6) {
            std::tm tm = {};
            tm.tm_year = year - 1900;
            tm.tm_mon  = month - 1;
            tm.tm_mday = day;
            tm.tm_hour = hour;
            tm.tm_min  = min;
            tm.tm_sec  = sec;
            tm.tm_isdst = -1;
            time_t raw = std::mktime(&tm);
            e.timestamp = (raw != -1) ? std::chrono::system_clock::from_time_t(raw) : std::chrono::system_clock::now();
        } else {
            e.timestamp = std::chrono::system_clock::now();
        }

        events.push_back(e);
    }

    return events;
}

} // namespace pw
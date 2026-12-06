#pragma once

#include <string>
#include <vector>
#include "core/Event.hpp"

namespace pw {

struct CommitInfo {
    std::string hash;
    std::string author;
    std::string email;
    std::string message;
    std::string date;
};

class GitCli {
public:
    static bool isGitRepository(const std::string& path);
    static std::vector<CommitInfo> getCommits(const std::string& repoPath, int maxCount = 100);
    static std::vector<Event> commitsToEvents(const std::vector<CommitInfo>& commits);

private:
    static std::string execCommand(const std::string& command);
    static uint64_t simpleHash(const std::string& str);
};

} // namespace pw
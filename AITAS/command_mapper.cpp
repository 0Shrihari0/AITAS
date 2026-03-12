/**
 * @file command_mapper.cpp
 * @brief Maps parsed intents to Linux shell commands.
 *
 * Uses an unordered_map for fast O(1) look-up.  Placeholders %1, %2 in the
 * templates are replaced with the user-supplied parameters at mapping time.
 */

#include "command_mapper.h"
#include <algorithm>
#include <climits>
#include <sstream>

// ---------------------------------------------------------------------------
// Constructor – register all known intent → command mappings
// ---------------------------------------------------------------------------

CommandMapper::CommandMapper() {
    // File / directory operations
    commandMap["list_files"]        = "ls -la";
    commandMap["show_directory"]    = "pwd";
    commandMap["create_folder"]     = "mkdir -p %1";
    commandMap["create_file"]       = "touch %1";
    commandMap["delete_file"]       = "rm -i %1";
    commandMap["delete_folder"]     = "rm -ri %1";
    commandMap["move_file"]         = "mv %1 %2";
    commandMap["copy_file"]         = "cp %1 %2";
    commandMap["rename_file"]       = "mv %1 %2";
    commandMap["find_file"]         = "find . -name \"%1\"";
    commandMap["read_file"]         = "cat %1";
    commandMap["change_directory"]  = "cd %1";
    commandMap["clear_screen"]      = "clear";
}

// ---------------------------------------------------------------------------
// mapToShellCommand  –  intent + params → fully-formed shell string
// ---------------------------------------------------------------------------

std::string CommandMapper::mapToShellCommand(const ParsedCommand& cmd) const {
    auto it = commandMap.find(cmd.intent);
    if (it == commandMap.end()) return "";

    std::string shell = it->second;

    // Replace %1, %2, … with actual params
    for (size_t i = 0; i < cmd.params.size(); ++i) {
        std::string placeholder = "%" + std::to_string(i + 1);
        size_t pos = shell.find(placeholder);
        if (pos != std::string::npos) {
            shell.replace(pos, placeholder.length(), cmd.params[i]);
        }
    }

    return shell;
}

// ---------------------------------------------------------------------------
// suggestCorrection  –  Levenshtein-based "did you mean …?" helper
// ---------------------------------------------------------------------------

std::string CommandMapper::suggestCorrection(const std::string& unknown) const {
    int bestDist = INT_MAX;
    std::string bestMatch;

    for (const auto& pair : commandMap) {
        int d = editDistance(unknown, pair.first);
        if (d < bestDist) {
            bestDist  = d;
            bestMatch = pair.first;
        }
    }

    // Only suggest if the edit distance is reasonably small
    if (bestDist <= 4) return bestMatch;
    return "";
}

// ---------------------------------------------------------------------------
// getRegisteredIntents
// ---------------------------------------------------------------------------

std::vector<std::string> CommandMapper::getRegisteredIntents() const {
    std::vector<std::string> intents;
    intents.reserve(commandMap.size());
    for (const auto& pair : commandMap) {
        intents.push_back(pair.first);
    }
    std::sort(intents.begin(), intents.end());
    return intents;
}

// ---------------------------------------------------------------------------
// editDistance  –  basic Levenshtein implementation
// ---------------------------------------------------------------------------

int CommandMapper::editDistance(const std::string& a, const std::string& b) const {
    size_t m = a.size(), n = b.size();
    std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));

    for (size_t i = 0; i <= m; ++i) dp[i][0] = static_cast<int>(i);
    for (size_t j = 0; j <= n; ++j) dp[0][j] = static_cast<int>(j);

    for (size_t i = 1; i <= m; ++i) {
        for (size_t j = 1; j <= n; ++j) {
            int cost = (a[i - 1] == b[j - 1]) ? 0 : 1;
            dp[i][j] = std::min({dp[i - 1][j] + 1,
                                 dp[i][j - 1] + 1,
                                 dp[i - 1][j - 1] + cost});
        }
    }
    return dp[m][n];
}

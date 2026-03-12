/**
 * @file executor.cpp
 * @brief Safe command executor for AITAS.
 *
 * Maintains a blacklist of dangerous patterns and a command history vector.
 * Commands matching any blacklisted pattern are blocked before execution.
 */

#include "executor.h"
#include <iostream>
#include <algorithm>
#include <cstdlib>

// ---------------------------------------------------------------------------
// Constructor – populate the danger list
// ---------------------------------------------------------------------------

Executor::Executor() {
    dangerousPatterns = {
        "rm -rf /",
        "rm -rf /*",
        "rm -rf ~",
        "sudo rm -rf /",
        "sudo rm -rf /*",
        "sudo rm -rf ~",
        "shutdown",
        "reboot",
        "halt",
        "init 0",
        "init 6",
        "mkfs",
        "dd if=",
        ":(){:|:&};:",       // fork bomb
        "chmod -R 777 /",
        "chown -R",
        "mv / ",
        "wget -O- | sh",
        "curl | sh",
    };
}

// ---------------------------------------------------------------------------
// isSafe – check command against the blacklist
// ---------------------------------------------------------------------------

bool Executor::isSafe(const std::string& command) const {
    // Convert to lowercase for case-insensitive matching
    std::string lower = command;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });

    for (const auto& pattern : dangerousPatterns) {
        std::string lowerPattern = pattern;
        std::transform(lowerPattern.begin(), lowerPattern.end(),
                       lowerPattern.begin(),
                       [](unsigned char c) { return std::tolower(c); });

        if (lower.find(lowerPattern) != std::string::npos) {
            return false;
        }
    }
    return true;
}

#include <unistd.h>

// ---------------------------------------------------------------------------
// execute – run a shell command after safety validation
// ---------------------------------------------------------------------------

bool Executor::execute(const std::string& command) {
    if (!isSafe(command)) {
        std::cerr << "\033[1;31m[BLOCKED]\033[0m Dangerous command detected: "
                  << command << "\n";
        std::cerr << "  This command has been blocked for your safety.\n";
        return false;
    }

    // Record in history
    history.push_back(command);

    std::cout << "\033[1;34m[EXEC]\033[0m " << command << "\n";
    std::cout << std::string(50, '-') << "\n";

    int ret = 0;

    // SPECIAL CASE: cd command must be handled by the parent process
    if (command.substr(0, 3) == "cd ") {
        std::string path = command.substr(3);
        // Trim any trailing quotes or spaces
        if (path.front() == '"' && path.back() == '"') path = path.substr(1, path.size() - 2);
        
        ret = chdir(path.c_str());
        if (ret != 0) {
            perror("chdir failed");
        }
    } else {
        ret = std::system(command.c_str());
    }

    std::cout << std::string(50, '-') << "\n";

    if (ret != 0) {
        std::cerr << "\033[1;33m[WARN]\033[0m Command exited with code "
                  << ret << "\n";
    }

    return true;
}

// ---------------------------------------------------------------------------
// getHistory
// ---------------------------------------------------------------------------

const std::vector<std::string>& Executor::getHistory() const {
    return history;
}

#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <string>
#include <vector>

/**
 * @class Executor
 * @brief Safely executes shell commands with a built-in blacklist of
 *        dangerous patterns (rm -rf /, shutdown, reboot, etc.).
 */
class Executor {
public:
    Executor();

    /**
     * @brief Execute a shell command after safety checks.
     * @param command  The shell command string to run.
     * @return true if the command was executed, false if it was blocked.
     */
    bool execute(const std::string& command);

    /**
     * @brief Check whether a command is safe to run.
     * @param command  The shell command string.
     * @return true if the command passes all safety checks.
     */
    bool isSafe(const std::string& command) const;

    /**
     * @brief Get the history of executed commands.
     */
    const std::vector<std::string>& getHistory() const;

private:
    std::vector<std::string> history;           // command history
    std::vector<std::string> dangerousPatterns;  // blacklisted patterns
};

#endif // EXECUTOR_H

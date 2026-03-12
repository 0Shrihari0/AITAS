#ifndef COMMAND_MAPPER_H
#define COMMAND_MAPPER_H

#include <string>
#include <vector>
#include <unordered_map>
#include "parser.h"

/**
 * @class CommandMapper
 * @brief Maps parsed intents to actual Linux shell commands.
 *
 * Uses an unordered_map for O(1) average look-up of intent → shell template.
 */
class CommandMapper {
public:
    CommandMapper();

    /**
     * @brief Map a parsed command to a shell command string.
     * @param cmd  The parsed command with intent and params.
     * @return The fully-formed shell command, or an empty string if unknown.
     */
    std::string mapToShellCommand(const ParsedCommand& cmd) const;

    /**
     * @brief Suggest the closest matching intent for an unknown one.
     * @param unknown  The unrecognised intent string.
     * @return A suggestion string, or empty if nothing is close.
     */
    std::string suggestCorrection(const std::string& unknown) const;

    /**
     * @brief Get all registered intent names.
     */
    std::vector<std::string> getRegisteredIntents() const;

private:
    // intent → shell command template  (use %1, %2 for params)
    std::unordered_map<std::string, std::string> commandMap;

    /** Compute simple edit-distance between two strings. */
    int editDistance(const std::string& a, const std::string& b) const;
};

#endif // COMMAND_MAPPER_H

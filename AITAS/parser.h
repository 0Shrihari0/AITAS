#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

/**
 * @struct ParsedCommand
 * @brief Holds the parsed intent and parameters from a natural language input.
 */
struct ParsedCommand {
    std::string intent;                // e.g. "list_files", "create_folder"
    std::vector<std::string> params;   // e.g. {"project"}, {"a.txt", "docs"}
    bool valid;                        // true if parsing succeeded
};

/**
 * @brief Parse a natural language input string into a structured command.
 * @param input  The raw user input (e.g. "create folder project").
 * @return A ParsedCommand struct with intent, params, and validity flag.
 */
ParsedCommand parseInput(const std::string& input);

/**
 * @brief Trim leading and trailing whitespace from a string.
 */
std::string trim(const std::string& s);

/**
 * @brief Convert a string to lowercase.
 */
std::string toLower(const std::string& s);

#endif // PARSER_H

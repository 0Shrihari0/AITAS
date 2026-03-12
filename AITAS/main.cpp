/**
 * @file main.cpp
 * @brief Entry point for AITAS – AI-Powered Terminal Automation System.
 *
 * Runs an interactive terminal loop that reads natural language input,
 * parses it into intents, maps it to shell commands, and executes them
 * safely.  Falls back to the Python NLP script for unrecognised input.
 */

#include <iostream>
#include <string>
#include <cstdlib>
#include <cstdio>
#include <array>
#include <sstream>

#include "parser.h"
#include "command_mapper.h"
#include "executor.h"

// ANSI colour helpers
static const std::string RESET   = "\033[0m";
static const std::string BOLD    = "\033[1m";
static const std::string GREEN   = "\033[1;32m";
static const std::string CYAN    = "\033[1;36m";
static const std::string YELLOW  = "\033[1;33m";
static const std::string RED     = "\033[1;31m";
static const std::string MAGENTA = "\033[1;35m";

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

/**
 * @brief Call nlp_parser.py as a fallback when the built-in parser fails.
 * @param input  The raw user input.
 * @return The shell command returned by the Python script, or empty string.
 */
static std::string callPythonNLP(const std::string& input) {
    // Build the command – pipe the input to the Python script
    std::string cmd = "python3 nlp_parser.py \"" + input + "\" 2>/dev/null";

    std::array<char, 256> buffer;
    std::string result;

    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) return "";

    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result += buffer.data();
    }
    pclose(pipe);

    // Trim trailing newline
    while (!result.empty() && (result.back() == '\n' || result.back() == '\r'))
        result.pop_back();

    return result;
}

/**
 * @brief Print the welcome banner.
 */
static void printBanner() {
    std::cout << "\n";
    std::cout << CYAN  << "╔══════════════════════════════════════════════════════╗" << RESET << "\n";
    std::cout << CYAN  << "║" << BOLD << GREEN
              << "     █████╗ ██╗████████╗ █████╗ ███████╗              " << RESET << CYAN << "║" << RESET << "\n";
    std::cout << CYAN  << "║" << BOLD << GREEN
              << "    ██╔══██╗██║╚══██╔══╝██╔══██╗██╔════╝              " << RESET << CYAN << "║" << RESET << "\n";
    std::cout << CYAN  << "║" << BOLD << GREEN
              << "    ███████║██║   ██║   ███████║███████╗              " << RESET << CYAN << "║" << RESET << "\n";
    std::cout << CYAN  << "║" << BOLD << GREEN
              << "    ██╔══██║██║   ██║   ██╔══██║╚════██║              " << RESET << CYAN << "║" << RESET << "\n";
    std::cout << CYAN  << "║" << BOLD << GREEN
              << "    ██║  ██║██║   ██║   ██║  ██║███████║              " << RESET << CYAN << "║" << RESET << "\n";
    std::cout << CYAN  << "║" << BOLD << GREEN
              << "    ╚═╝  ╚═╝╚═╝   ╚═╝   ╚═╝  ╚═╝╚══════╝              " << RESET << CYAN << "║" << RESET << "\n";
    std::cout << CYAN  << "║                                                      ║" << RESET << "\n";
    std::cout << CYAN  << "║" << YELLOW
              << "   AI-Powered Terminal Automation System  v1.0        " << RESET << CYAN << "║" << RESET << "\n";
    std::cout << CYAN  << "║" << "   Type " << GREEN << "help" << RESET
              << " for commands or " << GREEN << "exit" << RESET << " to quit           " << CYAN << "║" << RESET << "\n";
    std::cout << CYAN  << "╚══════════════════════════════════════════════════════╝" << RESET << "\n\n";
}

/**
 * @brief Print help text listing supported commands.
 */
static void printHelp() {
    std::cout << "\n" << BOLD << CYAN << "Supported Commands:" << RESET << "\n";
    std::cout << std::string(50, '-') << "\n";

    std::cout << GREEN << "  list files           " << RESET << "→  ls -la\n";
    std::cout << GREEN << "  show current dir     " << RESET << "→  pwd\n";
    std::cout << GREEN << "  create folder <name> " << RESET << "→  mkdir -p <name>\n";
    std::cout << GREEN << "  go inside <name>     " << RESET << "→  cd <name>\n";
    std::cout << GREEN << "  get out              " << RESET << "→  cd ..\n";
    std::cout << GREEN << "  create file <name>   " << RESET << "→  touch <name>\n";
    std::cout << GREEN << "  delete file <name>   " << RESET << "→  rm -i <name>\n";
    std::cout << GREEN << "  delete folder <name> " << RESET << "→  rm -ri <name>\n";
    std::cout << GREEN << "  move file <s> to <d> " << RESET << "→  mv <s> <d>\n";
    std::cout << GREEN << "  copy file <s> to <d> " << RESET << "→  cp <s> <d>\n";
    std::cout << GREEN << "  rename <old> to <new>" << RESET << "→  mv <old> <new>\n";
    std::cout << GREEN << "  find file <name>     " << RESET << "→  find . -name <name>\n";
    std::cout << GREEN << "  read file <name>     " << RESET << "→  cat <name>\n";
    std::cout << GREEN << "  clear                " << RESET << "→  clear the screen\n";
    std::cout << GREEN << "  history              " << RESET << "→  show command history\n";
    std::cout << GREEN << "  help                 " << RESET << "→  show this help\n";
    std::cout << GREEN << "  exit / quit          " << RESET << "→  exit AITAS\n";

    std::cout << std::string(50, '-') << "\n\n";
}

// ---------------------------------------------------------------------------
// Main loop
// ---------------------------------------------------------------------------

int main() {
    CommandMapper mapper;
    Executor      executor;

    printBanner();

    std::string input;

    while (true) {
        // Prompt
        std::cout << BOLD << MAGENTA << "AITAS" << RESET << BOLD << "> " << RESET;

        if (!std::getline(std::cin, input)) break;   // EOF → exit

        input = trim(input);
        if (input.empty()) continue;

        // --- Built-in meta commands ---
        if (input == "exit" || input == "quit" || input == "q") {
            std::cout << YELLOW << "Goodbye! 👋\n" << RESET;
            break;
        }
        if (input == "help") {
            printHelp();
            continue;
        }
        if (input == "history") {
            const auto& hist = executor.getHistory();
            if (hist.empty()) {
                std::cout << YELLOW << "  No commands in history yet.\n" << RESET;
            } else {
                std::cout << BOLD << CYAN << "Command History:\n" << RESET;
                for (size_t i = 0; i < hist.size(); ++i) {
                    std::cout << "  " << (i + 1) << ". " << hist[i] << "\n";
                }
            }
            std::cout << "\n";
            continue;
        }

        // --- Step 1: Parse the natural language input ---
        ParsedCommand parsed = parseInput(input);

        std::string shellCmd;

        if (parsed.valid) {
            // --- Step 2: Map intent → shell command ---
            shellCmd = mapper.mapToShellCommand(parsed);
        }

        // --- Step 3: If built-in parser couldn't handle it, try Python NLP ---
        if (shellCmd.empty()) {
            std::cout << YELLOW << "[INFO] " << RESET
                      << "Trying Python NLP fallback…\n";
            shellCmd = callPythonNLP(input);
        }

        if (shellCmd.empty()) {
            std::cerr << RED << "[ERROR] " << RESET
                      << "Could not understand: \"" << input << "\"\n";

            // Try to suggest a correction
            if (!parsed.intent.empty()) {
                std::string suggestion = mapper.suggestCorrection(parsed.intent);
                if (!suggestion.empty()) {
                    std::cout << YELLOW << "  Did you mean: " << RESET
                              << suggestion << " ?\n";
                }
            }

            std::cout << "  Type " << GREEN << "help" << RESET
                      << " to see available commands.\n\n";
            continue;
        }

        // --- Step 4: Execute the shell command safely ---
        executor.execute(shellCmd);
        std::cout << "\n";
    }

    return 0;
}

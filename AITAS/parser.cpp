/**
 * @file parser.cpp
 * @brief Natural language parser for AITAS.
 *
 * Extracts intent and parameters from free-form user input using
 * keyword matching and simple pattern rules.
 */

#include "parser.h"
#include <algorithm>
#include <sstream>
#include <cctype>

// ---------------------------------------------------------------------------
// Utility helpers
// ---------------------------------------------------------------------------

std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\n\r");
    return s.substr(start, end - start + 1);
}

std::string toLower(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

/**
 * @brief Tokenise a string by whitespace.
 */
static std::vector<std::string> tokenise(const std::string& input) {
    std::vector<std::string> tokens;
    std::istringstream iss(input);
    std::string token;
    while (iss >> token) tokens.push_back(token);
    return tokens;
}

// ---------------------------------------------------------------------------
// Core parser
// ---------------------------------------------------------------------------

ParsedCommand parseInput(const std::string& input) {
    ParsedCommand result;
    result.valid = false;

    std::string cleaned = toLower(trim(input));
    if (cleaned.empty()) return result;

    std::vector<std::string> tokens = tokenise(cleaned);
    if (tokens.empty()) return result;

    // ---- list / show -------------------------------------------------
    if (tokens[0] == "list" || tokens[0] == "ls") {
        if (tokens.size() >= 2 && tokens[1] == "files") {
            result.intent = "list_files";
            result.valid  = true;
        } else {
            // bare "list" → list files
            result.intent = "list_files";
            result.valid  = true;
        }
    }
    else if (tokens[0] == "show" || tokens[0] == "display") {
        if (tokens.size() >= 2 &&
            (tokens[1] == "current" || tokens[1] == "working") ) {
            result.intent = "show_directory";
            result.valid  = true;
        }
        else if (tokens.size() >= 2 && tokens[1] == "files") {
            result.intent = "list_files";
            result.valid  = true;
        }
        else if (tokens.size() >= 2 && tokens[1] == "directory") {
            result.intent = "show_directory";
            result.valid  = true;
        }
        else {
            result.intent = "show_directory";
            result.valid  = true;
        }
    }

    // ---- create / make / mkdir ----------------------------------------
    else if (tokens[0] == "create" || tokens[0] == "make" || tokens[0] == "mkdir") {
        if (tokens.size() >= 3 &&
            (tokens[1] == "folder" || tokens[1] == "directory" || tokens[1] == "dir")) {
            result.intent = "create_folder";
            result.params.push_back(tokens[2]);
            result.valid = true;
        }
        else if (tokens.size() >= 3 && tokens[1] == "file") {
            result.intent = "create_file";
            result.params.push_back(tokens[2]);
            result.valid = true;
        }
        else if (tokens.size() >= 2) {
            // "mkdir project" shortcut
            result.intent = "create_folder";
            result.params.push_back(tokens[1]);
            result.valid = true;
        }
    }

    // ---- delete / remove / rm -----------------------------------------
    else if (tokens[0] == "delete" || tokens[0] == "remove" || tokens[0] == "rm") {
        if (tokens.size() >= 3 &&
            (tokens[1] == "folder" || tokens[1] == "directory" || tokens[1] == "dir")) {
            result.intent = "delete_folder";
            result.params.push_back(tokens[2]);
            result.valid = true;
        }
        else if (tokens.size() >= 3 && tokens[1] == "file") {
            result.intent = "delete_file";
            result.params.push_back(tokens[2]);
            result.valid = true;
        }
        else if (tokens.size() >= 2) {
            result.intent = "delete_file";
            result.params.push_back(tokens[1]);
            result.valid = true;
        }
    }

    // ---- move / mv ----------------------------------------------------
    else if (tokens[0] == "move" || tokens[0] == "mv") {
        // "move file a.txt to docs"  or  "move a.txt docs"
        std::string src, dst;
        if (tokens.size() >= 5 && tokens[1] == "file") {
            src = tokens[2];
            // skip "to" if present
            dst = (tokens[3] == "to") ? tokens[4] : tokens[3];
        } else if (tokens.size() >= 3) {
            src = tokens[1];
            dst = (tokens.size() >= 4 && tokens[2] == "to") ? tokens[3] : tokens[2];
        }
        if (!src.empty() && !dst.empty()) {
            result.intent = "move_file";
            result.params.push_back(src);
            result.params.push_back(dst);
            result.valid = true;
        }
    }

    // ---- copy / cp ----------------------------------------------------
    else if (tokens[0] == "copy" || tokens[0] == "cp") {
        std::string src, dst;
        if (tokens.size() >= 5 && tokens[1] == "file") {
            src = tokens[2];
            dst = (tokens[3] == "to") ? tokens[4] : tokens[3];
        } else if (tokens.size() >= 3) {
            src = tokens[1];
            dst = (tokens.size() >= 4 && tokens[2] == "to") ? tokens[3] : tokens[2];
        }
        if (!src.empty() && !dst.empty()) {
            result.intent = "copy_file";
            result.params.push_back(src);
            result.params.push_back(dst);
            result.valid = true;
        }
    }

    // ---- rename -------------------------------------------------------
    else if (tokens[0] == "rename") {
        std::string src, dst;
        if (tokens.size() >= 5 && tokens[1] == "file") {
            src = tokens[2];
            dst = (tokens[3] == "to") ? tokens[4] : tokens[3];
        } else if (tokens.size() >= 3) {
            src = tokens[1];
            dst = (tokens.size() >= 4 && tokens[2] == "to") ? tokens[3] : tokens[2];
        }
        if (!src.empty() && !dst.empty()) {
            result.intent = "rename_file";
            result.params.push_back(src);
            result.params.push_back(dst);
            result.valid = true;
        }
    }

    // ---- find ---------------------------------------------------------
    else if (tokens[0] == "find" || tokens[0] == "search") {
        if (tokens.size() >= 2) {
            // "find file report.txt" or "find report.txt"
            std::string target = (tokens[1] == "file" && tokens.size() >= 3)
                                     ? tokens[2]
                                     : tokens[1];
            result.intent = "find_file";
            result.params.push_back(target);
            result.valid = true;
        }
    }

    // ---- cat / read / view --------------------------------------------
    else if (tokens[0] == "cat" || tokens[0] == "read" || tokens[0] == "view") {
        if (tokens.size() >= 2) {
            std::string target = (tokens[1] == "file" && tokens.size() >= 3)
                                     ? tokens[2]
                                     : tokens[1];
            result.intent = "read_file";
            result.params.push_back(target);
            result.valid = true;
        }
    }

    // ---- pwd / cd -----------------------------------------------------
    else if (tokens[0] == "pwd") {
        result.intent = "show_directory";
        result.valid  = true;
    }
    else if (tokens[0] == "cd" || tokens[0] == "change" || tokens[0] == "go" || 
             tokens[0] == "enter" || tokens[0] == "inside" || tokens[0] == "back" || 
             tokens[0] == "get" || tokens[0] == "exit" || tokens[0] == "leave") {
        std::string dir;
        
        // Handle "get out", "get out of folder"
        if (tokens[0] == "get" && tokens.size() >= 2 && tokens[1] == "out") {
            dir = "..";
        }
        // Handle "go back"
        else if (tokens[0] == "go" && tokens.size() >= 2 && tokens[1] == "back") {
            dir = "..";
        }
        // Handle "exit folder" or "leave folder"
        else if ((tokens[0] == "exit" || tokens[0] == "leave") && tokens.size() >= 2 && 
                 (tokens[1] == "folder" || tokens[1] == "directory" || tokens[1] == "dir")) {
            dir = "..";
        }
        // Handle "back"
        else if (tokens[0] == "back") {
            dir = "..";
        }
        // Handle "go inside <dir>", "go into <dir>", "go to <dir>"
        else if (tokens[0] == "go" && tokens.size() >= 3 && 
            (tokens[1] == "inside" || tokens[1] == "into" || tokens[1] == "to")) {
            dir = tokens[2];
        }
        // Handle "enter <dir>" or "inside <dir>"
        else if ((tokens[0] == "enter" || tokens[0] == "inside") && tokens.size() >= 2) {
            dir = tokens[1];
        }
        // Handle "change directory to <dir>"
        else if (tokens[0] == "change" && tokens.size() >= 4 &&
            (tokens[1] == "directory" || tokens[1] == "dir") &&
            tokens[2] == "to") {
            dir = tokens[3];
        } 
        // Handle "cd <dir>"
        else if (tokens.size() >= 2) {
            dir = (tokens[1] == "to" && tokens.size() >= 3) ? tokens[2] : tokens[1];
        }
        
        if (!dir.empty()) {
            result.intent = "change_directory";
            result.params.push_back(dir);
            result.valid = true;
        }
    }

    // ---- help ---------------------------------------------------------
    else if (tokens[0] == "help") {
        result.intent = "help";
        result.valid  = true;
    }

    // ---- history ------------------------------------------------------
    else if (tokens[0] == "history") {
        result.intent = "history";
        result.valid  = true;
    }

    // ---- clear --------------------------------------------------------
    else if (tokens[0] == "clear") {
        result.intent = "clear_screen";
        result.valid  = true;
    }

    // ---- exit / quit --------------------------------------------------
    else if (tokens[0] == "exit" || tokens[0] == "quit" || tokens[0] == "q") {
        result.intent = "exit";
        result.valid  = true;
    }

    return result;
}

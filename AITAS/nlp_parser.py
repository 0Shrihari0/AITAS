#!/usr/bin/env python3
"""
nlp_parser.py – Python NLP fallback for AITAS.

Receives a natural language command as a CLI argument and prints the
equivalent shell command to stdout.  Uses regex-based pattern matching
to handle a broad set of common phrasing variations.

Usage:
    python3 nlp_parser.py "create folder data"
    # Output: mkdir data
"""

import sys
import re


# ---------------------------------------------------------------------------
# Pattern Rules  –  (compiled regex, lambda that builds the shell command)
# ---------------------------------------------------------------------------

RULES = [
    # List files
    (re.compile(r"^(list|show|display)\s+(all\s+)?(files|contents?)$", re.I),
     lambda m: "ls -la"),

    # Show current directory
    (re.compile(r"^(show|display|print|get)\s+(the\s+)?(current|working)\s+(directory|dir|folder|path)$", re.I),
     lambda m: "pwd"),

    # pwd shortcut
    (re.compile(r"^(pwd|where am i|what directory)$", re.I),
     lambda m: "pwd"),

    # Create folder
    (re.compile(r"^(create|make|add)\s+(a\s+)?(folder|directory|dir)\s+(?:called\s+|named\s+)?(\S+)$", re.I),
     lambda m: f"mkdir -p {m.group(4)}"),

    # mkdir shortcut
    (re.compile(r"^mkdir\s+(\S+)$", re.I),
     lambda m: f"mkdir -p {m.group(1)}"),

    # Create file
    (re.compile(r"^(create|make|add)\s+(a\s+)?(file)\s+(?:called\s+|named\s+)?(\S+)$", re.I),
     lambda m: f"touch {m.group(4)}"),

    # Delete file
    (re.compile(r"^(delete|remove|erase)\s+(the\s+)?(file)\s+(\S+)$", re.I),
     lambda m: f"rm -i {m.group(4)}"),

    # Delete folder
    (re.compile(r"^(delete|remove|erase)\s+(the\s+)?(folder|directory|dir)\s+(\S+)$", re.I),
     lambda m: f"rm -ri {m.group(4)}"),

    # rm shortcut
    (re.compile(r"^rm\s+(\S+)$", re.I),
     lambda m: f"rm -i {m.group(1)}"),

    # Move file
    (re.compile(r"^(move|mv)\s+(file\s+)?(\S+)\s+to\s+(\S+)$", re.I),
     lambda m: f"mv {m.group(3)} {m.group(4)}"),

    # Copy file
    (re.compile(r"^(copy|cp)\s+(file\s+)?(\S+)\s+to\s+(\S+)$", re.I),
     lambda m: f"cp {m.group(3)} {m.group(4)}"),

    # Rename file
    (re.compile(r"^rename\s+(file\s+)?(\S+)\s+to\s+(\S+)$", re.I),
     lambda m: f"mv {m.group(2)} {m.group(3)}"),

    # Find file
    (re.compile(r"^(find|search|locate)\s+(file\s+)?(\S+)$", re.I),
     lambda m: f'find . -name "{m.group(3)}"'),

    # Read / view file
    (re.compile(r"^(read|view|cat|open|show)\s+(file\s+)?(\S+)$", re.I),
     lambda m: f"cat {m.group(3)}"),

    # Change directory
    (re.compile(r"^(cd|go to|go inside|go into|enter|inside|change\s+(?:directory|dir)\s+to)\s+(\S+)$", re.I),
     lambda m: f"cd {m.group(2)}"),

    # Change directory (backwards)
    (re.compile(r"^(get out|go back|exit folder|leave folder|back)$", re.I),
     lambda m: "cd .."),

    # Clear screen
    (re.compile(r"^clear(\s+screen)?$", re.I),
     lambda m: "clear"),
]


def parse(text: str) -> str:
    """Return the shell command for *text*, or empty string if unrecognised."""
    text = text.strip()
    for pattern, builder in RULES:
        match = pattern.match(text)
        if match:
            return builder(match)
    return ""


# ---------------------------------------------------------------------------
# CLI entry point
# ---------------------------------------------------------------------------

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python3 nlp_parser.py \"<natural language command>\"",
              file=sys.stderr)
        sys.exit(1)

    command = " ".join(sys.argv[1:])
    result = parse(command)
    print(result)  # stdout → consumed by C++

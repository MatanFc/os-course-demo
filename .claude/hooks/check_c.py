#!/usr/bin/env python3
"""PostToolUse hook: after Claude edits or writes a C file, enforce the course rules.

- No forbidden calls: system(), popen(), or running "sh -c".
- The file must compile with the course flags (-Werror).

Exit code 2 sends the message on stderr back to Claude, which then fixes the file.
"""
import json
import os
import re
import subprocess
import sys

COURSE_FLAGS = ["-std=c11", "-Wall", "-Wextra", "-Werror", "-D_POSIX_C_SOURCE=200809L"]
FORBIDDEN = [
    (re.compile(r"\bsystem\s*\("), "system()"),
    (re.compile(r"\bpopen\s*\("), "popen()"),
    (re.compile(r'"(?:/bin/)?sh"\s*,\s*"-c"'), 'running commands through "sh -c"'),
]


def strip_comments(code: str) -> str:
    code = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), code, flags=re.S)
    return re.sub(r"//[^\n]*", "", code)


def main() -> int:
    event = json.load(sys.stdin)
    path = (event.get("tool_input") or {}).get("file_path", "")
    if not path.endswith((".c", ".h")) or not os.path.isfile(path):
        return 0

    with open(path, encoding="utf-8", errors="replace") as f:
        code = strip_comments(f.read())

    problems = []
    for lineno, line in enumerate(code.splitlines(), start=1):
        for pattern, what in FORBIDDEN:
            if pattern.search(line):
                problems.append(f"{path}:{lineno}: uses {what}, which the course forbids (see CLAUDE.md)")

    if path.endswith(".c"):
        result = subprocess.run(
            ["cc", *COURSE_FLAGS, "-fsyntax-only", path],
            capture_output=True, text=True,
        )
        if result.returncode != 0:
            errors = (result.stderr or result.stdout).strip().splitlines()[:20]
            problems.append("Does not compile with the course flags:\n" + "\n".join(errors))

    if problems:
        print("Course rules hook blocked this change:\n" + "\n".join(problems), file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())

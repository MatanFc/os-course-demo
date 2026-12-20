#!/usr/bin/env python3
"""PreToolUse hook: the student-simulator subagent may not look inside the course repo.

A real student never sees solutions, tests, rubrics or other students' work, so the simulator
works only in a temporary copy of the handout. Its instructions already say so; this hook
makes it a guarantee for the file tools (Read, Edit, Write, Glob, Grep).
For Bash it blocks any command that names the repo or its folders. That part is best-effort:
a shell command can reach a file in ways no simple check can follow.

Exit code 2 blocks the tool call and tells the subagent why.
"""
import json
import os
import sys

AGENT = "student-simulator"
BASH_KEYWORDS = ("assignments", "solution", "RUBRIC", "submissions", "grading", "tests/cases", "CLAUDE.md")


def inside(path: str, root: str) -> bool:
    path = os.path.realpath(path)
    root = os.path.realpath(root)
    return path == root or path.startswith(root + os.sep)


def main() -> int:
    event = json.load(sys.stdin)
    if event.get("agent_type") != AGENT:
        return 0

    root = os.environ.get("CLAUDE_PROJECT_DIR") or event.get("cwd") or os.getcwd()
    tool = event.get("tool_name", "")
    args = event.get("tool_input") or {}

    if tool == "Bash":
        command = args.get("command", "")
        named = [k for k in BASH_KEYWORDS if k in command]
        if root in command or os.path.realpath(root) in command:
            named.append(root)
        if named:
            print(f"Blocked: a student can't see {', '.join(named)}. "
                  "Work only in the handout copy you were given.", file=sys.stderr)
            return 2
        return 0

    # Read/Edit/Write use file_path; Glob/Grep use path, which defaults to the current folder.
    target = args.get("file_path") or args.get("path") or event.get("cwd") or os.getcwd()
    if inside(target, root):
        print(f"Blocked: {target} is inside the course repository, which a student can't see. "
              "Work only in the handout copy you were given, using its absolute path.", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())

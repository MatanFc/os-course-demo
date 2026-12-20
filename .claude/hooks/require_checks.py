#!/usr/bin/env python3
"""Stop hook: Claude can't finish while a changed assignment fails its checks.

For every assignment folder with uncommitted changes:
- `make check` (tests under AddressSanitizer + UBSan) must pass;
- no forbidden call may appear in solution/ or handout/ (this also catches files written
  with shell commands, which the edit hook doesn't see).

Exit code 2 keeps Claude working and shows it the reason. To avoid an endless loop, the hook
lets Claude stop after it has blocked 3 times in a row in the same session.
"""
import json
import os
import re
import subprocess
import sys
import tempfile

MAX_BLOCKS = 3
FORBIDDEN = re.compile(r'\b(system|popen)\s*\(|"(?:/bin/)?sh"\s*,\s*"-c"')


def changed_assignments(root: str) -> list:
    out = subprocess.run(
        ["git", "status", "--porcelain", "--untracked-files=all", "--", "assignments"],
        cwd=root, capture_output=True, text=True,
    ).stdout
    folders = set()
    for line in out.splitlines():
        parts = line[3:].strip().strip('"').split("/")
        if len(parts) >= 2 and parts[0] == "assignments":
            folders.add(os.path.join(root, "assignments", parts[1]))
    return sorted(f for f in folders if os.path.isfile(os.path.join(f, "Makefile")))


def forbidden_calls(folder: str) -> list:
    hits = []
    for sub in ("solution", "handout"):
        for dirpath, _, files in os.walk(os.path.join(folder, sub)):
            for name in files:
                if not name.endswith((".c", ".h")):
                    continue
                path = os.path.join(dirpath, name)
                with open(path, encoding="utf-8", errors="replace") as f:
                    for lineno, line in enumerate(f, start=1):
                        code = line.split("//")[0]
                        if FORBIDDEN.search(code):
                            hits.append(f"{os.path.relpath(path, folder)}:{lineno}: {line.strip()}")
    return hits


def main() -> int:
    event = json.load(sys.stdin)
    root = os.environ.get("CLAUDE_PROJECT_DIR") or event.get("cwd") or os.getcwd()

    counter = os.path.join(tempfile.gettempdir(), f"os-course-stop-{event.get('session_id', 'x')}")
    blocks = int(open(counter).read()) if os.path.exists(counter) else 0
    if blocks >= MAX_BLOCKS:
        os.remove(counter)
        return 0

    failures = []
    for folder in changed_assignments(root):
        name = os.path.relpath(folder, root)
        try:
            result = subprocess.run(["make", "-s", "check"], cwd=folder,
                                    capture_output=True, text=True, timeout=240)
            if result.returncode != 0:
                tail = (result.stdout + result.stderr).strip().splitlines()[-25:]
                failures.append(f"{name}: `make check` failed:\n" + "\n".join(tail))
        except subprocess.TimeoutExpired:
            failures.append(f"{name}: `make check` did not finish within 240 seconds")
        hits = forbidden_calls(folder)
        if hits:
            failures.append(f"{name}: forbidden calls (see CLAUDE.md):\n" + "\n".join(hits))

    if not failures:
        if os.path.exists(counter):
            os.remove(counter)
        return 0

    with open(counter, "w") as f:
        f.write(str(blocks + 1))
    print("Not done yet. These checks must pass before you finish:\n\n" + "\n\n".join(failures),
          file=sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main())

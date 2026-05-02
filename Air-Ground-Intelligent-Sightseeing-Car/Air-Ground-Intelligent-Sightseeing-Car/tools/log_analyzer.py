#!/usr/bin/env python3
"""Simple log analyzer for the air-ground sightseeing car demo.

Usage:
    python tools/log_analyzer.py run.log
"""

from __future__ import annotations

import sys
from pathlib import Path


def analyze_log(path: Path) -> None:
    text = path.read_text(encoding="utf-8", errors="ignore")
    lines = text.splitlines()

    state_lines = [line for line in lines if "[StateMachine]" in line]
    safety_lines = [line for line in lines if "[Safety]" in line]
    video_lines = [line for line in lines if "[Video]" in line]

    print("Log Summary")
    print("===========")
    print(f"Total lines: {len(lines)}")
    print(f"State transitions: {len(state_lines)}")
    print(f"Safety warnings: {len(safety_lines)}")
    print(f"Video events: {len(video_lines)}")

    if state_lines:
        print("\nState events:")
        for line in state_lines:
            print(f"- {line}")

    if safety_lines:
        print("\nSafety warnings:")
        for line in safety_lines:
            print(f"- {line}")


def main() -> int:
    if len(sys.argv) != 2:
        print("Usage: python tools/log_analyzer.py <log-file>")
        return 1

    path = Path(sys.argv[1])
    if not path.exists():
        print(f"Log file not found: {path}")
        return 1

    analyze_log(path)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

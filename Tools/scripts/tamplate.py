import os
import sys
from datetime import datetime
from pathlib import Path

LOG = Path(__file__).resolve().parent / "script-input.log"


def main() -> int:
    lines = [
        f"[{datetime.now():%Y-%m-%d %H:%M:%S}] invocation",
        f"  cwd: {os.getcwd()}",
        f"  python: {sys.version.split()[0]}",
        f"  stdin isatty: {sys.stdin.isatty()}",
    ]
    for i, arg in enumerate(sys.argv):
        lines.append(f"  argv[{i}]: {arg!r}")
    with LOG.open("a", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    print(f"probe_input: logged {len(sys.argv)} argv entries to {LOG}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

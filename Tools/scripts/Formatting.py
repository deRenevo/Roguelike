import shutil
import subprocess
import sys
from pathlib import Path

from SortForwardDecls import sort_forward_decloration
from SortMainIncludes import sort_main_includes


def _run_clang_format(file_path: Path) -> None:
    clang_format = shutil.which("clang-format")
    if not clang_format:
        raise FileNotFoundError("clang-format not found.")

    subprocess.run(
        [clang_format, "-i", "--style=file", str(file_path)],
        check=True,
    )


def _custom_fn(raw_path: str) -> int:
    file_path = Path(raw_path).resolve()
    if not file_path.is_file():
        return 1

    _run_clang_format(file_path)

    if file_path.suffix.lower() in {".h", ".hpp", ".cpp", ".hxx"}:
        sort_forward_decloration(str(file_path))
        sort_main_includes(str(file_path))
    else:
        return 1

    return 0

def main() -> int:
    if len(sys.argv) < 2:
        return 1
    return _custom_fn(sys.argv[1])

if __name__ == "__main__":
    sys.exit(main())

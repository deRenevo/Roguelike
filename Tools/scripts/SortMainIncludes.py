from pathlib import Path
import re

INCLUDE_RE = re.compile(r'^[ \t]*#include[ \t]+[<"]([^>"]+)[>"][ \t]*$', re.M)
BASE_RE = re.compile(r'^[ \t]*(?:class|struct)[ \t]+\w+[ \t]*(?:final[ \t]*)?:([^{]+)\{', re.M)
COND_RE = re.compile(r'^[ \t]*#[ \t]*(?:if|ifdef|ifndef|else|elif|endif)\b', re.M)
CLEAN_RE = re.compile(r'\b(?:public|protected|private|virtual)\b|<[^>]*>')
PREFIXES = ("A", "O", "F", "I", "E", "U")


def _strip_prefix(name: str) -> str:
    return name[1:] if len(name) > 1 and name[0] in PREFIXES and name[1].isupper() else name


def sort_main_includes(raw_path: str) -> None:
    path = Path(raw_path)
    original = path.read_text(encoding="utf-8-sig")

    bases = {
        clean
        for m in BASE_RE.finditer(original)
        for part in m.group(1).split(",")
        if (clean := CLEAN_RE.sub("", part).rsplit("::", 1)[-1].strip()).isidentifier()
    }
    matches = list(INCLUDE_RE.finditer(original))
    if not bases or not matches:
        return

    start, end = matches[0].start(), matches[-1].end()
    region = original[start:end]
    if COND_RE.search(region):
        return

    mains, rest = [], []
    for line in region.splitlines():
        m = INCLUDE_RE.match(line)
        stem = Path(m.group(1)).stem if m else ""
        if stem and any(stem == b or _strip_prefix(b).startswith(stem) for b in bases):
            mains.append(line)
        else:
            rest.append(line)

    if not mains:
        return

    rest_block = "\n".join(rest).strip("\n")
    new_region = "\n".join(mains) + (f"\n\n{rest_block}" if rest_block else "")

    updated = original[:start] + new_region + original[end:]
    if updated != original:
        path.write_text(updated, encoding="utf-8-sig")

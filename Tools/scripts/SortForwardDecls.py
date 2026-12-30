from pathlib import Path
import sys
import re

FWD_DECL_RE = re.compile(
    r"^[ \t]*(?:class|struct|enum(?:\s+class|\s+struct)?)\s+[A-Za-z_]\w*(?:\s*:\s*[^;{]+)?\s*;[ \t]*(?://.*)?$",
    re.MULTILINE,
)

target = "#include"

def sort_forward_decloration(raw_path: str):
    path = Path(raw_path)
    original_content = path.read_text(encoding="utf-8-sig")
    content = original_content

    decloration_list = FWD_DECL_RE.findall(content)
    if not decloration_list:
        return

    content = FWD_DECL_RE.sub("", content)

    class_decloration = []
    struct_decloration = []
    enum_decloration = []

    for decl in decloration_list:
        clean_decl = decl.strip()
        if clean_decl.startswith("class "):
            class_decloration.append(clean_decl)
        elif clean_decl.startswith("struct "):
            struct_decloration.append(clean_decl)
        elif clean_decl.startswith("enum "):
            enum_decloration.append(clean_decl)

    groups = []
    if class_decloration:
        groups.append("\n".join(sorted(class_decloration)))
    if struct_decloration:
        groups.append("\n".join(sorted(struct_decloration)))
    if enum_decloration:
        groups.append("\n".join(sorted(enum_decloration)))

    sorted_block = "\n\n\n" + "\n\n".join(groups)

    insert_pos = content.rfind(target)
    if insert_pos != -1:
        line_end = content.find("\n", insert_pos)
        if line_end == -1:
            line_end = len(content)
        content = content[:line_end] + sorted_block + "\n\n\n" + content[line_end:].lstrip("\r\n")

    if content != original_content:
        path.write_text(content, encoding="utf-8-sig")
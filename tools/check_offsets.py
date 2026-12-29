#!/usr/bin/env python3
"""Doi chieu config/offsets_11351.json voi dump.cs (Il2CppDumper) cua FF VN 1.135.1.

Cach dung:
    python3 tools/check_offsets.py /duong/dan/dump.cs
    python3 tools/check_offsets.py dump.cs --json config/offsets_11351.json

Ma thoat: 0 = tat ca khop, 1 = co muc lech, 2 = loi doc file.
Khong can thu vien ngoai (chi stdlib).
"""
import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_CFG = ROOT / "config" / "offsets_11351.json"

RVA_LINE = re.compile(r"// RVA: (0x[0-9A-Fa-f]+)")
PREFIX_LINE = re.compile(r"// (0x[0-9A-Fa-f]+)")
CLASS_LINE = re.compile(
    r"^\s*(?:public|private|internal|protected)?\s*"
    r"(?:static\s+|sealed\s+|abstract\s+)?(?:class|struct)\s+([\w\.`<>]+)"
)
METHOD_LINE = re.compile(r"\b(\w+)\s*\(")


def parse_dump(path: Path):
    """Tra ve (by_rva, fields).

    by_rva: {"5b8fb50": {"class":..., "name":..., "sig":...}}
    fields: {"clazz.off": {"name": field_name, "type": ...}}
    """
    by_rva = {}
    fields = {}
    cls = "?"
    rva = None
    prev_field = None
    with path.open("r", errors="ignore") as fh:
        for raw in fh:
            line = raw.rstrip("\n")
            m = RVA_LINE.search(line)
            if m:
                rva = m.group(1)[2:].lower()
                prev_field = None
                continue

            if "TypeDefIndex" in line:
                cm = CLASS_LINE.match(line)
                if cm:
                    cls = cm.group(1)
                    rva = None
                    prev_field = None
                continue

            # Field: ... // 0xNNN
            pf = PREFIX_LINE.search(line)
            if pf and "// Fields" not in line and "(" not in line.split("//")[0]:
                off = pf.group(1).lower()
                name = line.split("//")[0].strip().rstrip(";")
                fields[f"{cls}|{off}"] = name
                prev_field = None
                continue

            if rva:
                if "(" in line and "{" in line:
                    nm = METHOD_LINE.search(line.split("{")[0])
                    if nm:
                        by_rva[rva] = {
                            "class": cls,
                            "name": nm.group(1),
                            "sig": line.strip()[:160],
                        }
                    rva = None
    return by_rva, fields


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("dump")
    ap.add_argument("--json", default=str(DEFAULT_CFG))
    args = ap.parse_args()

    dump_path = Path(args.dump)
    cfg_path = Path(args.json)
    if not dump_path.is_file():
        print(f"[ERR] khong doc duoc dump: {dump_path}")
        return 2
    if not cfg_path.is_file():
        print(f"[ERR] khong doc duoc config: {cfg_path}")
        return 2

    cfg = json.loads(cfg_path.read_text(encoding="utf-8"))
    by_rva, fields = parse_dump(dump_path)

    ok = bad = 0
    for ent in cfg.get("symbols", []):
        key = ent["new"][2:].lower()
        hit = by_rva.get(key)
        if not hit:
            print(f"[MISS] {ent['name']:26} {ent['new']:12} khong co trong dump")
            bad += 1
            continue
        good = (hit["name"] == ent["method"]) and (hit["class"].split(".")[-1] == ent["class"])
        tag = "OK  " if good else "DIFF"
        if good:
            ok += 1
        else:
            bad += 1
        print(f"[{tag}] {ent['name']:26} {ent['new']:12} {hit['class']}::{hit['name']}")

    alias_entries = cfg.get("monite_aliases", [])
    if alias_entries:
        print("\n--- Monite aliases ---")
    for ent in alias_entries:
        key = ent["new"][2:].lower()
        hit = by_rva.get(key)
        if not hit:
            print(f"[MISS] {ent['name']:26} {ent['new']:12} khong co trong dump")
            bad += 1
            continue
        good = (hit["name"] == ent["method"]) and (hit["class"].split(".")[-1] == ent["class"])
        tag = "OK  " if good else "DIFF"
        if good:
            ok += 1
        else:
            bad += 1
        print(f"[{tag}] {ent['name']:26} {ent['new']:12} {hit['class']}::{hit['name']}")

    for ent in cfg.get("fields", []):
        key = f"{ent.get('owner', '')}|{ent['new'].lower()}" if ent.get("owner") else None
        if key and key in fields:
            print(f"[OK  ] field {ent['name']} {ent['new']} -> {fields[key]}")
            ok += 1
        elif key:
            print(f"[DIFF] field {ent['name']} {ent['new']} khong khop")
            bad += 1

    print(f"\nKet qua: {ok} khop / {bad} lech")
    return 0 if bad == 0 else 1


if __name__ == "__main__":
    sys.exit(main())

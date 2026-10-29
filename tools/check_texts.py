"""Checks that every key a level names has a text: names, intros, bosses, notes, the lines, the hints, the talks'
nodes and answers, the speakers. German is required (it fills the gaps), English is reported where it is missing.

    py -3 tools/check_texts.py
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def keys(lang):
    out = {}
    for path in glob.glob(os.path.join(ROOT, "assets", "text", lang, "*.txt")):
        for line in open(path, encoding="utf-8"):
            m = re.match(r"^([A-Za-z0-9_.\-]+)\s*=\s*(.*)$", line)
            if m:
                out[m.group(1)] = m.group(2)
    return out


def wanted():
    """(level, key) for every text a level needs."""
    out = []
    for path in sorted(glob.glob(os.path.join(ROOT, "assets", "levels", "*.txt"))):
        level = os.path.basename(path)
        section = None
        for line in open(path, encoding="utf-8"):
            t = line.strip()
            if not t or t.startswith("#"):
                continue
            if t.startswith("["):
                section = t
                continue
            f = t.split()
            if section is None:
                if f[0] in ("name", "act", "intro", "bossname", "menutitle") and len(f) > 1:
                    out.append((level, f[1]))
                elif f[0] == "note" and len(f) > 3:
                    out += [(level, f[3]), (level, f[3] + ".title")]
                elif f[0] == "gennote":
                    for k in f[1:]:
                        out += [(level, k), (level, k + ".title")]
            elif section == "[lines]":
                p = [x.strip() for x in t.split("|")]
                out.append((level, p[0]))
                if len(p) > 2 and p[2] != "hero":
                    out.append((level, "speaker." + p[2]))
            elif section == "[hints]":
                out.append((level, t.split("|")[0].strip()))
            elif section == "[talk]":
                p = [x.strip() for x in t.split("|")]
                node, speaker = p[0], p[1]
                events = p[2] if len(p) > 2 else "-"
                if not any(e.startswith("go:") for e in events.split(",")):
                    out.append((level, node))
                out.append((level, "speaker." + speaker))
                for a in (p[3].split() if len(p) > 3 else []):
                    out.append((level, a.split(">")[0]))
    return out


def main():
    de, en = keys("de"), keys("en")
    missing_de = [(l, k) for l, k in wanted() if k not in de and k != "speaker.hero"]
    missing_en = [(l, k) for l, k in wanted() if k in de and k not in en]
    for l, k in sorted(set(missing_de)):
        print("de missing: %-20s %s" % (l, k))
    for l, k in sorted(set(missing_en)):
        print("en missing: %-20s %s" % (l, k))
    print("%d keys, %d missing in German, %d in English" % (len(set(wanted())), len(set(missing_de)),
                                                            len(set(missing_en))))
    return 1 if missing_de else 0


if __name__ == "__main__":
    sys.exit(main())

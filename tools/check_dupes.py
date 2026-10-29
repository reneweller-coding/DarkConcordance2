"""Lists text keys defined in more than one file of a language (the game reads all files into one table: the last
one read wins, so a key used by two places shows one place's text in the other).

    py -3 tools/check_dupes.py
"""
import collections
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
bad = 0
for lang in ("de", "en"):
    seen = collections.defaultdict(set)
    for path in glob.glob(os.path.join(ROOT, "assets", "text", lang, "*.txt")):
        for line in open(path, encoding="utf-8"):
            m = re.match(r"^([A-Za-z0-9_.\-]+)\s*=", line)
            if m:
                seen[m.group(1)].add(os.path.basename(path))
    for key, files in sorted(seen.items()):
        if len(files) > 1:
            print("%s: %-20s %s" % (lang, key, ", ".join(sorted(files))))
            bad += 1
print("%d keys in more than one file" % bad)
sys.exit(1 if bad else 0)

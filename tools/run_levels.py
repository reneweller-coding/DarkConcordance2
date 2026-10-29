"""Plays levels with the autopilot, two at a time below normal priority, each from its own copy of the game (its
own log), silent, and writes one line per run: level, hero, seed, the report (and the deaths' lines).

    py -3 tools/run_levels.py OUT level:hero:herolevel[:seed[:flag,flag]] ...

The pictures of the runs' ends go to work/runs/.
"""
import os
import re
import shutil
import subprocess
import sys
import threading

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = sys.argv[1]
JOBS = [j.split(":") for j in sys.argv[2:]]
WORKERS = int(os.environ.get("RUN_WORKERS", "2"))   # more next to a GPU job crashed the PC (29.10.2026)
lock = threading.Lock()


def worker(k):
    d = os.path.join(ROOT, "work", "runner%d" % k)
    os.makedirs(d, exist_ok=True)
    shutil.copy2(os.path.join(ROOT, "bin", "msvc", "SpaceOpera.exe"), d)
    os.makedirs(os.path.join(ROOT, "work", "runs"), exist_ok=True)
    while True:
        with lock:
            if not JOBS:
                return
            job = JOBS.pop(0)
        level, hero, herolevel = job[0], job[1], job[2]
        seed = job[3] if len(job) > 3 else "1"
        flags = ["--flags", job[4]] if len(job) > 4 else []
        shot = os.path.join(ROOT, "work", "runs", "run_%s_%s_%s.png" % (level, hero, seed))
        cmd = [os.path.join(d, "SpaceOpera.exe"), "--shot", shot, "--level", level + ".txt", "--seed", seed,
               "--herolevel", herolevel, "--loot", "8", "--autoplay", "--report", "--warm", "2700", "--silent",
               "--hero", hero] + flags
        try:
            subprocess.run(cmd, cwd=d, timeout=3600, creationflags=0x00004000, stdout=subprocess.DEVNULL,
                           stderr=subprocess.DEVNULL)
            log = open(os.path.join(d, "spaceopera.log"), encoding="utf-8", errors="replace").read()
            m = re.findall(r"RUN: (.*)", log)
            line = m[-1] if m else "NO REPORT"
            deaths = re.findall(r"DEATH.*", log)
            deaths = re.findall(r"(?:ARCHES|RIDES|CRANES|WINCHES|WINCH|COUNTER|CHARGES|FROZEN|MIRRORS|MIRROR): .*", log) + deaths
        except subprocess.TimeoutExpired:
            line, deaths = "TIMEOUT", []
        with lock:
            with open(OUT, "a", encoding="utf-8") as f:
                f.write("%s %s %s: %s\n" % (level, hero, seed, line))
                for dl in deaths[:8]:
                    f.write("    %s\n" % dl)


threads = [threading.Thread(target=worker, args=(k,)) for k in range(WORKERS)]
for t in threads:
    t.start()
for t in threads:
    t.join()
print("done")

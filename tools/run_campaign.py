"""The campaign test for each hero at once (one process each, below normal priority, muted): the main path played in
order from the prologue, what is gained carried on (main.cpp --campaign). Writes the CAMPAIGN lines per place.

    py -3 tools/run_campaign.py OUT hero:difficulty[:seed[:extra+extra...]] ...
        (difficulty: leicht, normal, schwer, albtraum; an extra is one of the game's options without its dashes,
        name=value or name: coop=hedda, flags=hardcore, savefile=work/end.txt, loadfile=work/end.txt+plus)

The seed (default 0: a new game's) varies the items and the generated places; the run is otherwise the same each time,
so a balance is judged by the mean of several seeds. The extras: a second hero beside the first (coop), one life
(flags=hardcore: the run ends at the first death, FALLEN), the hero at the end kept (savefile; part 3's file beside it)
and carried into a new game+ (loadfile with plus).
"""
import os
import re
import shutil
import subprocess
import sys
import threading

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = sys.argv[1]
JOBS = sys.argv[2:]
lock = threading.Lock()


def play(k, job):
    parts = job.split(":", 3)
    hero, difficulty, seed, extra = [parts[i] if len(parts) > i else d for i, d in enumerate(("", "normal", "0", ""))]
    d = os.path.join(ROOT, "work", "campaign%d" % k)
    os.makedirs(d, exist_ok=True)
    shutil.copy2(os.path.join(ROOT, "bin", "msvc", "SpaceOpera.exe"), d)
    cmd = [os.path.join(d, "SpaceOpera.exe"), "--shot", os.path.join(d, "c.png"), "--campaign", "--autoplay",
           "--warm", "3000", "--mute", "--hero", hero, "--difficulty", difficulty, "--runseed", seed,
           "--level", "p_turm.txt"]
    for e in filter(None, extra.split("+")):
        name, _, value = e.partition("=")
        cmd += ["--" + name] + ([os.path.abspath(value) if name.endswith("file") else value] if value else [])
    try:
        subprocess.run(cmd, cwd=d, timeout=6 * 3600, creationflags=0x00004000, stdout=subprocess.DEVNULL,
                       stderr=subprocess.DEVNULL)
    except subprocess.TimeoutExpired:
        pass
    log = open(os.path.join(d, "spaceopera.log"), encoding="utf-8", errors="replace").read()
    lines = re.findall(r"(?:CAMPAIGN|STALL|FALLEN): (.*)", log)
    with lock:
        with open(OUT, "a", encoding="utf-8") as f:
            for line in lines:
                f.write("%s %s %s run=%s\n" % (hero, difficulty, line, seed))


threads = [threading.Thread(target=play, args=(k, j)) for k, j in enumerate(JOBS)]
for t in threads:
    t.start()
for t in threads:
    t.join()
print("done")

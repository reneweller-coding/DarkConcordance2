"""Prologue, Hedda's side: „Klammer neun". The dockers' hut at berth nine, the dock hall between container stacks,
the platform at the bay where the Gesine Hartmann comes in far too fast, the clamp's control at the east end.
Protocol seven's clearing bots sweep the berth and take Hedda's gang for cargo; at the console the clamp refuses the
hand lever and runs out by itself. Writes assets/levels/p_klammer.txt."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from mapkit import Grid  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
g = Grid(32, 54)

# The hut: lockers, a table, the gang.
g.room(20, 3, 27, 10)
g.put(23, 11, "/")
# The dock hall with its container stacks.
g.room(14, 12, 29, 40)
for r0, c0, r1, c1 in [(16, 16, 18, 19), (16, 24, 18, 27), (22, 16, 25, 18), (22, 30, 25, 33), (16, 32, 18, 35),
                       (27, 22, 29, 26)]:
    g.room(r0, c0, r1, c1, "#")
# The platform at the bay: glass over open space, the clamp's arm reaches out from it.
g.room(7, 12, 13, 48)
g.room(7, 14, 9, 46, "_")
# The clamp's control at the east end.
g.room(10, 41, 21, 50)
g.hline(21, 42, 49, "+")

g.mark({
    # the hut: start, the gang standing together, a locker, a stim
    (23, 6): "P", (21, 4): "J", (22, 4): "J", (26, 5): "J", (20, 9): "&", (27, 9): "H", (20, 3): "A", (27, 3): "A",
    # the hall: clearing bots and drones, dockers hiding, lamps, scrap
    (15, 22): "*", (15, 23): "*", (20, 28): "*", (26, 36): "*", (27, 37): "*", (20, 14): "^", (28, 14): "^",
    (14, 38): "^", (19, 22): "N", (26, 28): "N", (14, 12): "A", (14, 40): "A", (29, 12): "A", (29, 40): "R",
    (21, 24): "S", (29, 30): "H", (24, 38): "C",
    # the platform: drones over the bay, lamps
    (12, 20): "^", (12, 30): "^", (11, 44): "*", (11, 45): "*", (10, 12): "A", (10, 30): "A", (13, 48): "R",
    # the control
    (19, 43): "A", (19, 49): "A", (12, 49): "S",
})
g.trigger("a", [(22, 6), (24, 6), (23, 5), (23, 7)])
g.trigger("b", [(23, 12), (23, 13)])
g.trigger("c", [(13, 22), (13, 23), (13, 24), (13, 25)])
g.trigger("d", [(14, 42), (14, 43), (14, 44)])

HEAD = """# Prolog, Heddas Seite: „Klammer neun“. Die Hütte der Schauerleute an Liegeplatz neun, die Andockhalle zwischen
# Containerstapeln, die Plattform an der Bucht, die Steuerung der Klammer am Ostende. Notfallprotokoll sieben schickt die
# Räumbots über den Liegeplatz; sie halten Heddas Leute für Fracht. An der Steuerung verweigert die Klammer den
# Handbetrieb und fährt von selbst aus: Fremdsteuerung. Weiter: Kasimirs Seite (p_frachter).
# Die Karte schreibt tools/maps/p_klammer.py.
#
#   #  Wand, Containerstapel   .  Boden   _  Glas über der Bucht   +  Steuerpult   /  Tür
#   P  Start   J  Schauerleute (stehen)   N  Schauerleute (sitzen, verstecken sich)   *  Räumbot   ^  Räumdrohne
#   C  Rettungskapsel   H  Stim   S  Schrott   &  Spind   A  Arbeitslicht   R  Notlicht   a-d  Auslöser der Zeilen
"""

KEYS = [
    "name     pk.name",
    "act      act.0",
    "intro    pk.intro",
    "teller   hedda",
    "gravity  8.5",
    "fog      0.003 0.012 0.7 1.4",
    "fogcolor 0.004 0.0035 0.003",
    "ambient  0.1 0.09 0.08 0.055 0.05 0.05",
    "walls    6.0",
    "sky      skysund",
    "ambience yard",
    "music    prolog_klammer",
    "walltex  service hanseplate",
    "floortex service hansefloor",
    "walltex  cargo containers",
    "floortex cargo hansefloor",
    "floortex hull hansefloor",
    "zone     20 3 27 10 bar",
    "zone     14 12 29 40 cargo",
    "zone     7 12 13 48 hull",
    "zone     0 0 31 53 service",
    "elite    11 44",
    "autotalk klammer",
    "route    23 6  23 12  20 14  20 22  20 29  13 30  13 41  15 45  18 46",
]

SECTIONS = [
    ("npcs", [
        "# Name | Zeile Spalte | Aussehen | erster Knoten",
        "klammer | 20 46 | terminal | pk1",
    ]),
    ("talk", [
        "# Knoten | Sprecher | Ereignis | Antwort>Knoten ...",
        "pk1 | klammer | -        | pk1_a>pk2",
        "pk2 | klammer | -        | pk2_a>pk3",
        "pk3 | schirm  | caught   | pk3_a>pk4",
        "pk4 | klammer | -        | pk4_a>pk5",
        "pk5 | schirm  | go:p_frachter |",
    ]),
    ("lines", [
        "# Schlüssel | Auslöser | Sprecher",
        "pk_start   | a | hero",
        "pk_alarm   | a | durchsage",
        "pk_gang    | b | hero",
        "pk_bay     | c | hero",
        "pk_console | d | hero",
        "pk_crew | b | worker",
        "pk_count | c | hero",
        "pk_hand | d | klammer",
        "pk_crew2 | d | worker",
    ]),
    ("hints", [
        "# Schlüssel | Auslöser",
        "h_fire   | b",
        "h_strafe | c",
        "h_bolt   | champion",
        "h_stim   | hurt",
        "h_talk   | d",
    ]),
]

g.write(os.path.join(ROOT, "assets", "levels", "p_klammer.txt"), HEAD, KEYS, SECTIONS)

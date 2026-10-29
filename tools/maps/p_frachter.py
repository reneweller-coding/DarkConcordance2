"""Prologue, Kasimir's side: aboard the Gesine Hartmann. The drive has failed; what is left of the thrusters fires
by itself and tilts the gravity, loose cargo slides. The passengers' deck in the converted hold, the crew gangway,
the engine section where the damage control has sealed bulkhead four with eleven people behind it and a fire. The
cargo handlers in emergency mode are in the way. Kasimir shoots the override open; then the clamp catches the ship.
Writes assets/levels/p_frachter.txt (its end: the choice of the hero, then Sund)."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from mapkit import Grid  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
g = Grid(32, 50)

# The passengers' deck in the converted hold.
g.room(18, 3, 28, 20)
for r0, c0, r1, c1 in [(20, 6, 21, 8), (20, 13, 21, 15), (25, 13, 26, 16)]:
    g.room(r0, c0, r1, c1, "#")
g.put(17, 11, "/")
# Up to the crew gangway.
g.vline(11, 11, 16)
g.room(6, 6, 10, 30)
g.put(8, 31, "/")
g.hline(8, 32, 34)
# The engine section: heat exchangers, steam.
g.room(3, 35, 15, 47)
for r, c in [(6, 38), (6, 39), (10, 38), (10, 39), (6, 43), (10, 43)]:
    g.put(r, c, "F")
# Bulkhead four and the section behind it.
g.put(16, 42, "/")
g.room(17, 37, 24, 46)

g.mark({
    # the passengers' deck: start, people on crates, loose cargo, lamps
    (24, 9): "P", (19, 4): "N", (19, 5): "N", (23, 4): "N", (27, 6): "N", (22, 18): "N", (27, 18): "N",
    (19, 17): "N", (24, 12): "Q", (27, 11): "Q", (19, 10): "Q", (18, 3): "A", (18, 20): "A", (28, 3): "R",
    (28, 20): "A", (28, 15): "H",
    # the gangway: cargo handlers and drones, a locker, a terminal
    (7, 14): "*", (9, 16): "*", (7, 24): "^", (9, 27): "*", (8, 20): "Q", (6, 6): "A", (10, 30): "A", (10, 6): "&",
    (6, 29): "!", (9, 9): "H",
    # the engine section
    (4, 36): "^", (13, 37): "*", (13, 46): "*", (4, 46): "^", (8, 41): "V", (12, 41): "V", (3, 35): "A",
    (15, 47): "R", (15, 35): "C",
    # behind bulkhead four: the shut-in passengers
    (20, 38): "N", (21, 38): "N", (23, 40): "N", (23, 45): "N", (19, 45): "N", (17, 37): "R", (24, 46): "R",
})
g.trigger("a", [(23, 9), (25, 9), (24, 8), (24, 10)])
g.trigger("b", [(16, 11), (15, 11)])
g.trigger("c", [(8, 32), (8, 33)])
g.trigger("d", [(17, 41), (17, 42), (17, 43)])

HEAD = """# Prolog, Kasimirs Seite: an Bord der Gesine Hartmann. Der Antrieb ist ausgefallen; was von den Steuerdüsen übrig
# ist, zündet von selbst und kippt die Schwerkraft, lose Fracht rutscht. Das Passagierdeck im umgebauten Laderaum, der
# Mannschaftsgang, die Maschinensektion: Die Schadenskontrolle hat Schott vier versiegelt, dahinter brennt es, und elf
# Leute sind eingeschlossen. Die Ladeautomaten im Notbetrieb stehen im Weg. Kasimir schießt die Notentriegelung auf;
# dann fängt die Klammer das Schiff. Danach: die Wahl der Figur, dann Sund.
# Die Karte schreibt tools/maps/p_frachter.py.
#
#   #  Wand, Container   .  Boden   /  Tür   F  Wärmetauscher   V  Dampf   Q  lose Fracht
#   P  Start   N  Passagiere   *  Ladeautomat   ^  Löschdrohne   C  Rettungskapsel   H  Stim   &  Spind   !  Terminal
#   A  Arbeitslicht   R  Notlicht   a-d  Auslöser der Zeilen
"""

KEYS = [
    "name     pf.name",
    "act      act.0",
    "intro    pf.intro",
    "teller   kasimir",
    "gravity  6.5",
    "thrust   1",
    "fog      0.004 0.014 0.8 1.6",
    "fogcolor 0.003 0.0022 0.002",
    "ambient  0.07 0.065 0.06 0.04 0.036 0.036",
    "walls    5.0",
    "sky      nebula",
    "ambience ship",
    "music    prolog_frachter",
    "walltex  cargo containers",
    "zone     18 3 28 20 cargo",
    "zone     6 6 10 30 gangway",
    "zone     3 35 15 47 exchanger",
    "zone     17 37 24 46 cargo",
    "zone     0 0 31 49 gangway",
    "lock     16 42 override",
    "note     6 29 note.pf_manifest",
    "elite    13 46",
    "autotalk notsteuerung bootsfrau",
    "route    24 9  17 11  8 11  8 20  8 31  8 34  6 41  4 44  15 42  20 42",
]

SECTIONS = [
    ("npcs", [
        "# Name | Zeile Spalte | Aussehen | erster Knoten | Ereignis:Knoten ...",
        "notsteuerung | 4 44  | terminal | pf1 | override:pf4",
        "bootsfrau    | 22 42 | docker2  | pf10",
    ]),
    ("talk", [
        "# Knoten | Sprecher | Ereignis | Antwort>Knoten ...",
        "pf1  | notsteuerung | -        | pf1_a>pf2",
        "pf2  | notsteuerung | -        | pf2_a>pf3",
        "pf3  | durchsage    | override | pf3_a>-",
        "pf4  | notsteuerung | -        |",
        "pf10 | bootsfrau    | -        | pf10_a>pf11",
        "pf11 | schirm       | caught   | pf11_a>pf12",
        "pf12 | bootsfrau    | -        | pf12_a>pf13",
        "pf13 | bootsfrau    | -        | pf13_a>pf14",
        "pf14 | schirm       | go:choose sund |",
    ]),
    ("lines", [
        "# Schlüssel | Auslöser | Sprecher",
        "pf_start | a | hero",
        "pf_drive | a | durchsage",
        "pf_tilt  | dodge1 | hero",
        "pf_bots  | b | hero",
        "pf_heat  | c | hero",
        "pf_door  | d | hero",
        "pf_kid | b | kind",
        "pf_bag | c | hero",
        "pf_saved | d | durchsage",
        "pf_kid2 | d | kind",
    ]),
    ("hints", [
        "# Schlüssel | Auslöser",
        "h_fire   | b",
        "h_strafe | c",
        "h_stim   | hurt",
        "h_talk   | override",
    ]),
]

g.write(os.path.join(ROOT, "assets", "levels", "p_frachter.txt"), HEAD, KEYS, SECTIONS)

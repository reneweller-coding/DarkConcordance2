"""Prologue, Malin's side: „Die vierte Prüfung" in Sund's tower over the jump point. The inspection cabin at the
dome's west edge (LOTSE's terminal, the fourth inspection as a talk), the alarm, protocol seven's clearing drones in
the data hall and the dome, the control room with the main screen (LOTSE saves the Gesine Hartmann, the probe shows
94 per cent, the terminal goes dark). Writes assets/levels/p_turm.txt."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from mapkit import Grid  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
g = Grid(34, 52)

# The inspection cabin: a window in the floor on its west side, the terminal at the north wall.
g.room(21, 3, 28, 12)
g.room(22, 3, 27, 4, "_")
g.put(25, 13, "/")
g.hline(25, 14, 19)
# The data hall: racks as cover.
g.room(20, 20, 30, 31)
for r, c in [(22, 23), (22, 24), (22, 27), (22, 28), (26, 23), (26, 24), (26, 27), (26, 28), (29, 25), (29, 26)]:
    g.put(r, c, "F")
# North to the dome (two cells wide).
g.room(13, 25, 19, 26)
# The dome: a walkway round a floor of glass over the jump point.
g.room(3, 14, 12, 37)
g.room(5, 19, 10, 32, "_")
g.put(7, 38, "/")
g.hline(7, 39, 41)
# The control room: consoles along the north wall, the main screen.
g.room(2, 42, 13, 49)
g.hline(2, 43, 48, "+")

g.mark({
    # the cabin: start, a stim, a locker
    (24, 8): "P", (28, 11): "H", (28, 5): "&", (21, 5): "A", (21, 11): "A",
    # the data hall: drones and saws, a terminal with the old protocols, lamps
    (24, 30): "^", (28, 21): "^", (30, 30): "*", (20, 30): "*", (20, 21): "!", (30, 21): "A", (20, 25): "A",
    (30, 31): "H",
    # the dome: more of them, a capsule, lamps at the corners, a stim
    (4, 16): "^", (11, 35): "^", (6, 34): "^", (11, 16): "*", (11, 17): "*", (4, 33): "*", (12, 15): "C",
    (3, 14): "A", (3, 37): "A", (12, 37): "A", (12, 14): "R", (12, 36): "H",
    # the control room
    (13, 42): "A", (13, 49): "A", (8, 49): "S",
})
g.trigger("a", [(23, 8), (25, 8), (24, 7), (24, 9)])
g.trigger("b", [(25, 14), (25, 15)])
g.trigger("c", [(13, 25), (13, 26)])
g.trigger("d", [(7, 39), (7, 40)])

HEAD = """# Prolog, Malins Seite: „Die vierte Prüfung“. Der Lotsenturm von Sund über dem Sprungpunkt. Malin prüft LOTSE zum
# vierten Mal (Gespräch am Terminal der Prüfkabine); der Alarm: die Gesine Hartmann treibt mit Antriebsausfall auf
# Klammer neun zu. Notfallprotokoll sieben schickt die Räumdrohnen durch die Leitebene; Malin kämpft sich mit der Sonde
# durch Datenhalle und Kuppel in den Leitstand. Am Hauptschirm rettet LOTSE das Schiff, die Sonde zeigt 94 Prozent,
# und bevor Malin die Abtrennung auslöst, ist das Terminal dunkel. Weiter: Heddas Seite (p_klammer).
# Die Karte schreibt tools/maps/p_turm.py.
#
#   #  Wand   .  Boden   _  Glas (darunter der Sprungpunkt und die Schiffe)   +  Konsolen   /  Tür   F  Rechnerschrank
#   P  Start   ^  Räumdrohne   *  Räumbot   C  Rettungskapsel   H  Stim   S  Schrott   &  Spind   !  Terminal
#   A  Arbeitslicht   R  Notlicht   a-d  Auslöser der Zeilen
"""

KEYS = [
    "name     pt.name",
    "act      act.0",
    "intro    pt.intro",
    "teller   malin",
    "gravity  8.5",
    "fog      0.003 0.012 0.7 1.4",
    "fogcolor 0.0035 0.0035 0.0045",
    "ambient  0.09 0.085 0.08 0.05 0.05 0.06",
    "walls    5.0",
    "sky      skysund",
    "view     harbour",
    "planet   yellowstar 2.6",
    "star     5200 -9000 -16000 2200",
    "ambience servers",
    "music    prolog2",
    "film     prolog2",
    "walltex  bridge hanseplate",
    "floortex bridge hansefloor",
    "walltex  server hanseplate",
    "zone     20 20 30 31 server",
    "zone     3 14 12 37 bridge",
    "zone     0 0 33 51 bridge",
    "lock     25 13 alarm",
    "note     20 21 note.pt_protocol",
    "autotalk lotse lotse2",
    "route    24 8  22 9  25 12  25 18  24 25  18 25  12 25  8 30  7 38  7 41  5 46",
]

SECTIONS = [
    ("npcs", [
        "# Name | Zeile Spalte | Aussehen | erster Knoten | Ereignis:Knoten ...",
        "lotse  | 22 10 | terminal | pt1",
        "lotse2 | 4 46  | terminal | pt19 | alarm:pt20",
    ]),
    ("talk", [
        "# Knoten | Sprecher | Ereignis | Antwort>Knoten ...",
        "pt1  | lotse | -            | pt1_a>pt2",
        "pt2  | lotse | -            | pt2_a>pt3",
        "pt3  | lotse | -            | pt3_a>pt4",
        "pt4  | lotse | -            | pt4_a>pt5",
        "pt5  | lotse | -            | pt5_a>pt6",
        "pt6  | alarm | alarm        | pt6_a>-",
        "pt19 | lotse | -            |",
        "pt20 | lotse | -            | pt20_a>pt21",
        "pt21 | lotse | -            | pt21_a>pt22",
        "pt22 | schirm | -           | pt22_a>pt23",
        "pt23 | sonde | -            | pt23_a>pt24",
        "pt24 | lotse | -            | pt24_a>pt25",
        "pt25 | lotse | -            | pt25_a>pt26",
        "pt26 | schirm | separation  | pt26_a>pt27",
        "pt27 | schirm | go:p_klammer |",
    ]),
    ("lines", [
        "# Schlüssel | Auslöser | Sprecher",
        "pt_start  | a          | hero",
        "pt_proto  | b          | durchsage",
        "pt_drones | b          | hero",
        "pt_dome   | c          | hero",
        "pt_ctrl   | d          | hero",
        "pt_page | a | hero",
        "pt_lotse | c | lotse",
        "pt_alarm | d | alarm",
        "pt_lotse2 | d | lotse",
    ]),
    ("hints", [
        "# Schlüssel | Auslöser",
        "h_talk    | a",
        "h_fire    | b",
        "h_strafe  | c",
        "h_stim    | hurt",
        "h_bolt    | d",
    ]),
]

g.write(os.path.join(ROOT, "assets", "levels", "p_turm.txt"), HEAD, KEYS, SECTIONS)

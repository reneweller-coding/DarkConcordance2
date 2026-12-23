"""Hub of Acts II and III: the Anna Brock, an old union coaster named after Hedda's grandmother. The bridge (LOTSE flies
and follows the sender's identifier found in it), the mess that is too small, the galley where Hedda cooks, the
workshop (Kiri came along), the hold with the lock to the places and the trader on the radio. No fight.
Writes assets/levels/annabrock.txt."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from mapkit import Grid  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
g = Grid(26, 44)

# The bridge in the bow: consoles, a window in the floor onto the world below.
g.room(2, 15, 7, 28)
g.hline(2, 16, 27, "+")
g.room(4, 18, 5, 25, "_")
g.room(8, 21, 9, 22)
# The mess with the galley at its east end.
g.room(10, 11, 16, 33)
g.hline(10, 30, 33, "+")
# The workshop and the hold aft.
g.room(17, 6, 22, 16)
g.room(17, 17, 18, 25)
g.room(17, 26, 22, 39)

g.mark({
    (13, 21): "P",
    # bridge
    (3, 15): "A", (7, 28): "A",
    # mess: lamps
    (10, 11): "A", (16, 11): "A", (16, 33): "A", (11, 32): "V",
    # workshop
    (17, 6): "A", (22, 16): "A", (21, 8): "V",
    # hold: the lock, crates' light
    (21, 37): "O", (17, 39): "A", (22, 26): "R",
})

HEAD = """# Hub von Akt II und III: die Anna Brock, ein alter Küstenfrachter der Gewerkschaft, benannt nach Heddas Großmutter.
# Die Brücke (LOTSE fliegt und folgt der Absenderkennung), die zu kleine Messe, die Kombüse, in der Hedda kocht, die
# Werkstatt (Kiri ist mitgekommen), der Laderaum mit der Schleuse zu den Schauplätzen, der Händler am Funk. Kein Kampf.
# Die Karte schreibt tools/maps/annabrock.py.
#
#   #  Schott   .  Deck   +  Konsolen, Kombüse   _  Fenster im Boden   O  Schleuse   A  Licht   R  Notlicht   V  Dampf
"""

KEYS = [
    "musicafter act2done annabrock2",
    "name      ab.name",
    "act       act.2hub",
    "intro     ab.intro",
    "gravity   7.5",
    "fog       0.002 0.008 0.5 0.9",
    "fogcolor  0.004 0.0034 0.003",
    "ambient   0.1 0.09 0.08 0.05 0.045 0.045",
    "walls     3.6",
    "peaceful  1",
    "sky      skysund",
    "view      planet",
    "ambience  shiphub",
    "music     annabrock", "walltex   cargo containers", "floortex  cargo hansefloor", "walltex   bridge hanseplate", "floortex  bridge hansefloor", "walltex   bar sundpad", "floortex  bar sundlino", "enamelled", "inlay     wood 31 20.05",
    "menutitle nav.title",
    "back      done.hallig",
    "autotalk  lotse",
    "exit      hallig.txt job6",
    "exit      tamar.txt job7",
    "exit      brise.txt job8",
    "exit      lohe.txt job9",
    "exit      geschenk.txt job10",
    "exit      kehr.txt job11",
    "exit      saatstelle.txt job12",
    "exit      hallig2.txt job13",
    "exit      brandt.txt job14",
    "exit      skerra.txt job15",
    "exit      gruenderflotte.txt job16",
    "exit      abwrack.txt job17a",
    "exit      muehle2.txt job17c",
    "zone      2 15 9 28 bridge",
    "zone      10 11 16 33 bar",
    "zone      17 6 22 16 works",
    "zone      0 0 25 43 cargo",
    "route     13 21  8 21  5 21  13 21  19 11  20 30  21 37",
]

SECTIONS = [
    ("npcs", [
        "# Name | Zeile Spalte | Aussehen | erster Knoten | Ereignis:Knoten ...  (das letzte zutreffende zählt)",
        "lotse   | 6 22  | spider   | ab1  | job6:ab3 done.hallig:ab10 job7:ab12 done.tamar:ab20 job8:ab22 "
        "done.brise:ab30 job9:ab32 done.lohe:ab40 job10:ab42 done.geschenk:ab50 job11:ab52 done.kehr:ab60 "
        "job12:ab62 act2done:ab70 job13:ab72 done.hallig2:ab80 job14:ab82 done.brandt:ab90 job15:ab92 "
        "done.skerra:ab100 job16:ab102 done.gruenderflotte:ab110 job17a:ab112 job17c:ab112",
        "kiri2   | 20 11 | kiri     | kb1",
        "funk    | 17 30 | terminal | fu1",
        "hedda   | 11 29 | hedda    | ah1",
        "kasimir | 14 15 | kasimir  | ak1",
        "malin   | 13 26 | malin    | am1",
    ]),
    ("talk", [
        "# Knoten | Sprecher | Ereignis | Antwort>Knoten ...",
        # LOTSE on the bridge: what you call it (the first time), then where the sender's trail leads.
        "ab1  | lotse | -          | ab1_a>ab2a ab1_b>ab2b ab1_c>ab2c",
        "ab2a | lotse | name.ding,job6  | ab2_a>-",
        "ab2b | lotse | name.lotse,job6 | ab2_a>-",
        "ab2c | lotse | name.es,job6    | ab2_a>-",
        "ab3  | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "tl1  | lotse | -          | tl1_a>tl2 comp.bye>-",
        "tl2  | lotse | go:tale_lotse |",
        "ab10 | lotse | -          | ab10_a>ab11",
        "ab11 | lotse | job7       |",
        "ab12 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab20 | lotse | -          | ab20_a>ab21",
        "ab21 | lotse | job8       |",
        "ab22 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab30 | lotse | -          | ab30_a>ab31",
        "ab31 | lotse | job9       |",
        "ab32 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab40 | lotse | -          | ab40_a>ab41",
        "ab41 | lotse | job10      |",
        "ab42 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab50 | lotse | -          | ab50_a>ab51",
        "ab51 | lotse | job11      |",
        "ab52 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab60 | lotse | -          | ab60_a>ab61",
        "ab61 | lotse | job12      |",
        "ab62 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab70 | lotse | -          | ab70_a>ab71",
        "ab71 | lotse | job13      |",
        "ab72 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab80 | lotse | -          | ab80_a>ab81r ab80_b>ab81",
        "ab81 | lotse | job14      |",
        "ab81r | lotse | job14,lotse.respected |",
        "ab82 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab90 | lotse | -          | ab90_a>ab91",
        "ab91 | lotse | job15      |",
        "ab92 | lotse | -          | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab100 | lotse | -         | ab100_a>ab101",
        "ab101 | lotse | job16     |",
        "ab102 | lotse | -         | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        "ab110 | lotse | -         | ab110_a>ab111a?!var.c ab110_a>ab111c?var.c",
        "ab111a | lotse | job17a   |",
        "ab111c | lotse | job17c   |",
        "ab112 | lotse | -         | ab3_a>- tl.ask>tl1?done.hallig&!done.tale_lotse lq.ask>lq1?done.tamar&!talk.lq lwi.ask>lwi1?done.hallig2&!talk.lwi",
        # Kiri's workshop, the trader on the radio.
        "kb1  | kiri2 | -        | ki1_a>kb2 kb1_b>kb3 comp.bye>-",
        "kb2  | kiri2 | workshop |",
        "kb3  | kiri2 | -        | ki1_a>kb2 comp.bye>-",
        "fu1  | funk  | -        | fu1_a>fu2 comp.bye>-",
        "fu2  | funk  | shop     |",
        # The other two of the group in the mess.
        "ah1  | hedda   | - | ah1_a>ah2 th.ask>th1?done.tamar&!done.tale_hedda nm.ask>ahn1?name.ding nm.ask>ahn2?name.es nm.ask>ahn3?name.lotse hj.ask>hj1?done.hallig&!talk.hj hw.ask>hw1?done.lohe&!talk.hw hlr.ask>hlr1?done.brandt&!talk.hlr comp.bye>-",
        "th1  | hedda   | - | th1_a>th2 comp.bye>-",
        "th2  | hedda   | go:tale_hedda |",
        "ahn1 | hedda   | - | comp.bye>-",
        "ahn2 | hedda   | - | comp.bye>-",
        "ahn3 | hedda   | - | comp.bye>-",
        "ah2  | hedda   | - | comp.bye>-",
        "ak1  | kasimir | - | ak1_a>ak2 tk.ask>tk1?done.lohe&!done.tale_kasimir nm.ask>akn1?name.ding nm.ask>akn2?name.es nm.ask>akn3?name.lotse ke.ask>ke1?done.hallig&!talk.ke kc.ask>kc1?done.geschenk&!talk.kc ky.ask>ky1?done.skerra&!talk.ky comp.bye>-",
        "tk1  | kasimir | - | tk1_a>tk2 comp.bye>-",
        "tk2  | kasimir | go:tale_kasimir |",
        "akn1 | kasimir | - | comp.bye>-",
        "akn2 | kasimir | - | comp.bye>-",
        "akn3 | kasimir | - | comp.bye>-",
        "ak2  | kasimir | - | comp.bye>-",
        "am1  | malin   | - | am1_a>am2 mo.ask>mo1?done.hallig&!done.tale_malin nm.ask>amn1?name.ding nm.ask>amn2?name.es nm.ask>amn3?name.lotse mm.ask>mm1?done.hallig&!talk.mm mn.ask>mn1?done.tamar&!talk.mn mt.ask>mt1?done.brandt&!talk.mt comp.bye>-",
        "mo1  | malin   | - | mo1_a>mo2 comp.bye>-",
        "mo2  | malin   | go:tale_malin |",
        "amn1 | malin   | - | comp.bye>-",
        "amn2 | malin   | - | comp.bye>-",
        "amn3 | malin   | - | comp.bye>-",
        "am2  | malin   | - | comp.bye>-",
        "hj1   | hedda   | -       | hj1_a>hj2",
        "hj2   | hedda   | -       | hj2_a>hj3",
        "hj3   | hedda   | -       | hj3_a>hj4",
        "hj4   | hedda   | talk.hj | comp.bye>-",
        "hw1   | hedda   | -       | hw1_a>hw2",
        "hw2   | hedda   | -       | hw2_a>hw3 hw2_b>hw3",
        "hw3   | hedda   | -       | hw3_a>hw4",
        "hw4   | hedda   | talk.hw | comp.bye>-",
        "hlr1   | hedda   | -       | hlr1_a>hlr2 hlr1_b>hlr2 hlr1_c>hlr2",
        "hlr2   | hedda   | -       | hlr2_a>hlr3",
        "hlr3   | hedda   | talk.hlr | comp.bye>-",
        "ke1   | kasimir | -       | ke1_a>ke2",
        "ke2   | kasimir | -       | ke2_a>ke3",
        "ke3   | kasimir | -       | ke3_a>ke4",
        "ke4   | kasimir | talk.ke | comp.bye>-",
        "kc1   | kasimir | -       | kc1_a>kc2",
        "kc2   | kasimir | -       | kc2_a>kc3",
        "kc3   | kasimir | -       | kc3_a>kc4",
        "kc4   | kasimir | talk.kc | comp.bye>-",
        "ky1   | kasimir | -       | ky1_a>ky2",
        "ky2   | kasimir | -       | ky2_a>ky3",
        "ky3   | kasimir | talk.ky | comp.bye>-",
        "mm1   | malin   | -       | mm1_a>mm2",
        "mm2   | malin   | -       | mm2_a>mm3 mm2_b>mm3",
        "mm3   | malin   | -       | mm3_a>mm4",
        "mm4   | malin   | talk.mm | comp.bye>-",
        "mn1   | malin   | -       | mn1_a>mn2",
        "mn2   | malin   | -       | mn2_a>mn3",
        "mn3   | malin   | talk.mn | comp.bye>-",
        "mt1   | malin   | -       | mt1_a>mt2",
        "mt2   | malin   | -       | mt2_a>mt3",
        "mt3   | malin   | talk.mt | comp.bye>-",
        "lq1   | lotse   | -       | lq1_a>lq2",
        "lq2   | lotse   | -       | lq2_a>lq3",
        "lq3   | lotse   | talk.lq | comp.bye>-",
        "lwi1   | lotse   | -       | lwi1_a>lwi2",
        "lwi2   | lotse   | -       | lwi2_a>lwi3",
        "lwi3   | lotse   | talk.lwi | comp.bye>-",
    ]),
    ("lines", [
        "# Schlüssel | Auslöser | Sprecher",
        "ab_start | start | hero",
        "ab_back  | back  | hero",
        "ab_lotse | start | lotse",
    ]),
    ("hints", [
        "# Schlüssel | Auslöser",
        "h_talk         | start",
        "h_exitlocked2  | exitlocked",
        "h_exitlater2   | exitlater",
    ]),
]

g.write(os.path.join(ROOT, "assets", "levels", "annabrock.txt"), HEAD, KEYS, SECTIONS)

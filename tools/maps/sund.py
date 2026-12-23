"""Hub of Act I: the free port of Sund, a ring of rotating habitats round the jump point of a yellow-white star.
„Zur Letzten Schicht" (the bar of the Fringe's emigrants, the board over the counter, Ottla), the plaza before the
Prüfstelle (Tiedemann gives the jobs), the Hafenstraße with stalls and the protection mission's gift stall, Kiri's
workshop, the promenade and the ring tram to the places. No fight. Writes assets/levels/sund.txt."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from mapkit import Grid  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
g = Grid(32, 62)

# „Zur Letzten Schicht": the counter, the board at the north wall, tables (the bar theme lays them).
g.room(2, 2, 10, 19)
g.hline(4, 5, 14, "+")
g.put(11, 10, "/")
# Alleys between the blocks, the plaza before the Prüfstelle (its building to the north, a row of stalls to the south
# with two ways through), the Kontor market in the north-east.
g.room(2, 21, 11, 23)
g.room(7, 24, 10, 41)
g.room(11, 26, 11, 28)
g.room(11, 37, 11, 39)
g.room(2, 43, 11, 45)
g.room(7, 46, 10, 59)
g.room(11, 50, 11, 55)
# The Hafenstraße over the whole width, pennants of the fourteen ports across it.
g.room(12, 2, 16, 59)
# South: an alley down to the promenade (the tram at its west end), Kiri's workshop, the terrace over the harbour.
g.room(17, 10, 21, 12)
g.room(22, 2, 29, 28)
g.room(18, 32, 25, 44)
g.put(17, 38, "/")
g.room(17, 49, 19, 51)
g.room(20, 46, 29, 59)
g.room(23, 50, 27, 57, "_")

g.mark({
    # the bar: Ottla's place behind the counter stays free (her figure), guests, lamps
    (8, 4): "N", (9, 16): "N", (7, 18): "N", (10, 7): "J", (10, 8): "J", (2, 3): "A", (2, 18): "A", (10, 2): "A",
    # the alleys, the plaza, the Kontor market
    (2, 22): "A", (6, 22): "Z", (2, 44): "A", (8, 28): "J", (8, 29): "J", (9, 35): "Z", (7, 24): "A", (7, 41): "A",
    (7, 33): "M", (7, 47): "M", (7, 52): "M", (7, 57): "M", (9, 49): "J", (9, 50): "J", (8, 55): "Z", (10, 59): "A",
    # the street: the start before the bar's door, stalls along the walls, people, lamps
    (13, 11): "P",
    (16, 4): "M", (16, 15): "M", (16, 22): "M", (16, 30): "M", (16, 45): "M", (16, 56): "M", (12, 3): "M",
    (12, 16): "M", (12, 31): "M",
    (14, 6): "Z", (15, 20): "Z", (13, 38): "Z", (15, 47): "Z", (14, 57): "Z", (15, 26): "J", (15, 27): "J",
    (14, 42): "J", (14, 43): "J",
    (12, 2): "A", (12, 24): "A", (16, 36): "A", (12, 59): "A", (16, 59): "A",
    # the promenade: the tram, walkers, people on benches
    (28, 4): "O", (24, 10): "Z", (26, 18): "Z", (23, 24): "J", (23, 25): "J", (27, 26): "N", (22, 2): "A",
    (29, 15): "A", (29, 28): "A",
    # the workshop
    (18, 32): "A", (25, 44): "A", (23, 34): "V",
    # the terrace
    (20, 46): "A", (29, 59): "A", (21, 53): "J",
})
g.trigger("w", [(24, 48), (25, 48), (26, 48)])

HEAD = """# Hub von Akt I: der Freihafen Sund, ein Ring aus rotierenden Habitaten um den Sprungpunkt eines gelbweißen Sterns.
# „Zur Letzten Schicht“ (die Bar der Saum-Auswanderer, die Abbautafel über dem Tresen, Ottla), der Platz vor der
# Prüfstelle (Tiedemann gibt die Aufträge), die Hafenstraße mit Ständen und dem Geschenkstand der Schutzmission, Kiris
# Werkstatt, die Promenade, die Ringbahn zu den Schauplätzen. Kein Kampf: {use} spricht.
# Die Karte schreibt tools/maps/sund.py.
#
#   #  Haus   .  Boden   +  Tresen   _  Glas über den Bahnen des Sprungpunkts   /  Tür   O  Ringbahn
#   N  Leute (sitzen)   J  Leute (stehen beisammen)   Z  Leute (gehen umher)   M  Marktstand
#   A  Licht   V  Dampf   w  Auslöser
#
#   Ottla fragt, wie der Saum ausging, wenn kein Spielstand aus Teil 1 es sagt (var.a, var.b, var.c).
"""

KEYS = [
    "sky      skysund",
    "musicafter done.schauerhalle sund_late",
    "name      sund.name",
    "act       act.1hub",
    "intro     sund.intro",
    "gravity   9.0",
    "fog       0.0008 0.003 0.4 0.75",
    "fogcolor  0.006 0.0055 0.005",
    "ambient   0.16 0.155 0.15 0.08 0.08 0.085",
    "walls     4.2",
    "peaceful  1",
    "skycolor  0.55 0.66 0.85",
    "view      ring",
    "vista     10",
    "sundir    0.35 -1.0 0.25",
    "suncolor  2.3 2.15 1.85",
    "ambience  market",
    "music     sund", "walltex   street sundplate", "walltex   bar sundpad", "floortex  street sunddeck",
    "floortex  bar sundpanel", "floortex  park sundmoss", "bunting   1", "ringstyle city",
    "menutitle tram.title",
    "back      done.lotsenturm",
    "autotalk  tiedemann",
    "exit      lotsenturm.txt job1",
    "exit      speicherstadt.txt job2",
    "exit      schauerhalle.txt job3",
    "exit      spiegelfeld.txt job4",
    "exit      archiv.txt job5",
    "exit      tiefen.txt done.lotsenturm again",
    "board     2 15 5",
    "zone      2 2 10 19 bar",
    "zone      22 2 29 28 park",
    "zone      18 32 25 44 works",
    "zone      0 0 31 61 street",
    "sign      11 9 sign_bar",
    "enamelled",
    "inlay     star 66 18 3.4",
    "inlay     rails 62 29 100",
    "inlay     runner 45 14 18 90",
    "inlay     runner 89 14 18 90",
    "inlay     runner 23 39 9 90",
    "inlay     runner 101 37 6 90",
    "inlay     tub 13 45.0",
    "inlay     growlamp 14.3 44.4",
    "inlay     pipes 13 46.1 3.2",
    "inlay     tub 31 45.0",
    "inlay     growlamp 32.3 44.4",
    "inlay     pipes 31 46.1 3.2",
    "inlay     tub 41 45.0",
    "inlay     growlamp 42.3 44.4",
    "inlay     pipes 41 46.1 3.2",
    "inlay     tub 51 45.0",
    "inlay     growlamp 52.3 44.4",
    "inlay     pipes 51 46.1 3.2",
    "route     13 11  13 30  9 30  13 30  13 11  19 11  28 4",
]

SECTIONS = [
    ("npcs", [
        "# Name | Zeile Spalte | Aussehen | erster Knoten | Ereignis:Knoten ...  (das letzte zutreffende zählt)",
        "ottla2    | 3 9   | ottla     | ot0  | var.a:ot2 var.b:ot2 var.c:ot2",
        "tiedemann | 8 32  | tiedemann | ti1  | job1:ti4 done.lotsenturm:ti10 job2:ti12 done.speicherstadt:ti20 "
        "job3:ti21 done.schauerhalle:ti30 job4:ti31 done.spiegelfeld:ti40 job5:ti41 act1done:ti50",
        "kiri2     | 22 38 | kiri      | ki1",
        "ione2     | 8 52  | ione      | io0  | var.a:io1a var.b:io1b var.c:io1c",
        "gesandter | 13 50 | gesandter | ge1  | gift.1:ge5",
        "hedda     | 7 8   | hedda     | sh1",
        "kasimir   | 6 17  | kasimir   | sk1",
        "malin     | 8 13  | malin     | sm1",
    ]),
    ("talk", [
        "# Knoten | Sprecher | Ereignis | Antwort>Knoten ...",
        # Ottla: how the Fringe ended (when part 1 does not say), then her stims.
        "ot0  | ottla2 | -     | ot0_a>ot0b",
        "ot0b | ottla2 | -     | ot0b_a>ot1a ot0b_b>ot1b ot0b_c>ot1c",
        "ot1a | ottla2 | var.a | ot1_a>ot2",
        "ot1b | ottla2 | var.b | ot1_a>ot2",
        "ot1c | ottla2 | var.c | ot1_a>ot2",
        "ot2  | ottla2 | -     | ot2_a>ot4 oq.ask>oq1?!talk.oq ot2_b>ot3 ot2_c>ot5a?var.a ot2_c>ot5b?var.b ot2_c>ot5c?var.c comp.bye>-",
        "ot3  | ottla2 | -     | ot2_a>ot4 comp.bye>-",
        "ot4  | ottla2 | shop  |",
        "ot5a | ottla2 | -     | ot2_a>ot4 comp.bye>-",
        "ot5b | ottla2 | -     | ot2_a>ot4 comp.bye>-",
        "ot5c | ottla2 | -     | ot2_a>ot4 comp.bye>-",
        # Tiedemann: the first job.
        "ti1  | tiedemann | -    | ti1_a>ti2",
        "ti2  | tiedemann | -    | ti2_a>ti3",
        "ti3  | tiedemann | job1 |",
        "ti4  | tiedemann | -    | ti4_a>- ",
        "ti10 | tiedemann | -    | ti10_a>ti11",
        "ti11 | tiedemann | job2 |",
        "ti12 | tiedemann | -    |",
        "ti20 | tiedemann | -    | ti20_a>ti21",
        "ti21 | tiedemann | job3 |",
        "ti30 | tiedemann | -    | ti30_a>ti31",
        "ti31 | tiedemann | job4 |",
        "ti40 | tiedemann | -    | ti40_a>ti41",
        "ti41 | tiedemann | job5 |",
        "ti50 | tiedemann | -    |",
        # Ione from part 1: with the Prüfstelle (A), the Concordance (B) or the Night Shift (C).
        "io0  | ione2 | - | io0_a>io2 comp.bye>-",
        "io1a | ione2 | - | io0_a>io2 comp.bye>-",
        "io1b | ione2 | - | io0_a>io2 comp.bye>-",
        "io1c | ione2 | - | io0_a>io2 comp.bye>-",
        "io2  | ione2 | - | comp.bye>-",
        # Kiri's workshop.
        "ki1  | kiri2 | -        | ki1_a>ki2 ki1_b>ki3 kq.ask>kq1?!talk.kq comp.bye>-",
        "ki2  | kiri2 | workshop |",
        "ki3  | kiri2 | -        | ki1_a>ki2 comp.bye>-",
        # The gift stall.
        "ge1  | gesandter | -    | ge1_a>ge2 ge1_b>ge3 ge1_c>-",
        "ge2  | gesandter | gift |",
        "ge3  | gesandter | -    | ge1_a>ge2 ge3_b>gq1 ge3_a>-",
        "ge5  | gesandter | -    | ge1_a>ge2 ge1_c>-",
        # The other two of the group at the bar's tables (the one played is not there).
        "sh1  | hedda   | - | sh1_a>sh2 sr.ask>sr1?done.schauerhalle&!talk.sr sl.ask>sl1?done.speicherstadt&!talk.sl comp.bye>-",
        "sh2  | hedda   | - | comp.bye>-",
        "sk1  | kasimir | - | sk1_a>sk2 sg.ask>sg1?done.lotsenturm&!talk.sg sw.ask>sw1?done.speicherstadt&!talk.sw comp.bye>-",
        "sk2  | kasimir | - | comp.bye>-",
        "sm1  | malin   | - | sm1_a>sm2 spz.ask>spz1?done.lotsenturm&!talk.spz sq.ask>sq1?done.spiegelfeld&!talk.sq comp.bye>-",
        "sm2  | malin   | - | comp.bye>-",
        "sl1   | hedda   | -       | sl1_a>sl2",
        "sl2   | hedda   | -       | sl2_a>sl3",
        "sl3   | hedda   | talk.sl | comp.bye>-",
        "sw1   | kasimir | -       | sw1_a>sw2",
        "sw2   | kasimir | -       | sw2_a>sw3",
        "sw3   | kasimir | talk.sw | comp.bye>-",
        "sq1   | malin   | -       | sq1_a>sq2",
        "sq2   | malin   | -       | sq2_a>sq3",
        "sq3   | malin   | talk.sq | comp.bye>-",
        "oq1   | ottla2  | -       | oq1_a>oq2",
        "oq2   | ottla2  | -       | oq2_a>oq3",
        "oq3   | ottla2  | talk.oq | comp.bye>-",
        "kq1   | kiri2   | -       | kq1_a>kq2",
        "kq2   | kiri2   | -       | kq2_a>kq3",
        "kq3   | kiri2   | talk.kq | comp.bye>-",
        "sr1   | hedda   | -       | sr1_a>sr2",
        "sr2   | hedda   | -       | sr2_a>sr3",
        "sr3   | hedda   | talk.sr | comp.bye>-",
        "sg1   | kasimir | -       | sg1_a>sg2",
        "sg2   | kasimir | -       | sg2_a>sg3",
        "sg3   | kasimir | talk.sg | comp.bye>-",
        "spz1   | malin   | -       | spz1_a>spz2",
        "spz2   | malin   | -       | spz2_a>spz3",
        "spz3   | malin   | talk.spz | comp.bye>-",
        "gq1   | gesandter | talk.gq | ge1_a>ge2 comp.bye>-",
    ]),
    ("lines", [
        "# Schlüssel | Auslöser | Sprecher",
        "s_start | start | hero",
        "s_back  | back  | hero",
        "s_view  | w     | hero",
        "s_gift  | gift  | hero",
        "s_pa1 | start | durchsage",
        "s_pa2 | w | durchsage",
        "s_pa3 | back | durchsage",
    ]),
    ("hints", [
        "# Schlüssel | Auslöser",
        "h_talk       | start",
        "h_exitlocked | exitlocked",
        "h_exitlater  | exitlater",
    ]),
]

g.write(os.path.join(ROOT, "assets", "levels", "sund.txt"), HEAD, KEYS, SECTIONS)

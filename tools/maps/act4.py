"""Act IV: Sund in the emergency, the Prüfstelle, the archive's return, the Schütting (recipes), and the Hansetag (a
written hall: no fight, only the session that decides everything). Writes assets/levels/<name>.txt.

The ending: Hedda's vote (accession, wall, charter) and LOTSE's choice. LOTSE chooses by its trust (GameStory.cpp:
"trust" from two of the trusting choices, "trust1" from one): asks the Hanse for citizenship, withdraws its request, or
submits it. Wall + submit = ending 4, wall otherwise = 2, accession = 1, charter = 3 (STORY.md's table)."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from mapkit import Grid  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

LEGEND = """#   Rezept (siehe tools/maps/act1.py und docs/ENGINE.md). Auslöser der Zeilen: a Start, b erster Gang, c / e / d Gänge
#   auf dem Weg, g der Gang zur Halle."""

LEVELS = {
    "sund2": dict(
        head="""# Level 18: Sund im Ausnahmezustand (Akt IV). Der Ring im Notlicht; über ihm hängen die Schutzschiffe der Konkordanz
# wie weiße Laternen und bieten Strom an. Manche Habitate leuchten, andere sind dunkel: ein Schachbrett aus Hell und
# Dunkel. Schlangen vor den Medizinstationen. Durch Barrikaden zur Prüfstelle; die Unbedingten suchen an Kontroll-
# punkten mit Sondenbögen nach wachen Maschinen, LOTSE muss unentdeckt bleiben.""",
        keys=["sky      skysund", "foevariant pulser 0.15", "foevariant netter 0.2", "film     act4_start", "name     l18.name", "bossname l18.boss", "act      act.4", "intro    l18.intro", "gravity  9.0", "skycolor 0.08 0.1 0.14",
              "view     ring", "vista    10", "fog      0.002 0.008 0.5 0.9", "fogcolor 0.003 0.003 0.004",
              "ambient  0.07 0.07 0.08 0.035 0.035 0.04", "walls    4.2", "faction  security", "crowd    24",
              "area     21", "arches   4", "next     pruefstelle.txt", "gate     bossdead", "ambience street", "music    sund2", "bunting  1", "ringstyle city", "walltex  street sundplate", "walltex  kontor sundplate", "walltex  bar sundpad", "floortex street sunddeck",
              "floortex kontor sunddeck", "floortex bar sundpanel", "enamelled",
              "bossmusic boss_mob"],
        recipe=["genrooms      17", "genside       5", "gensize       10 16 9 14", "gentheme      kontor street bar works",
                "genstarttheme street", "genarenatheme street", "genarena      guardian", "genguard      %$T",
                "genpack       ETT     2", "genpack       $$T     1.5", "genpack       %T      1.2",
                "genpack       EEE     1", "gendensity    1.20", "genelite      0.35",
                "genthing      arch 0.5 door", "gennote       note.l18_queue note.l18_checkpoint"],
        lines=["l18_start | a | hero", "l18_chess | b | hero", "l18_queue | c | hero", "l18_soup | e | hero",
               "l18_deep | d | hero", "l18_hall | g | hero", "l18_arch | bossstart | hero", "l18_end | bossdead | hero", "l18_champ | champion | hero", "l18_alarm2 | archalarm | hero", "l18_fooled | archfooled | hero", "l18_lotse | b | lotse", "l18_post | bossstart | miliz", "l18_post2 | bossdead | miliz", "l18_radio_k | d | kasimir", "l18_radio_h | d | hedda", "l18_radio_m | d | malin", "l18_lotse2 | bossdead | lotse", "l18_pa | a | durchsage"],
        hints=["h_crowd | a", "h_arch | archnear", "h_stim | hurt", "h_champion | champion"]),
    "pruefstelle": dict(
        head="""# Level 19: Die Prüfstelle (Akt IV). Das alte Gebäude der Behörde, in dem seit 200 Jahren geprüft wird: Glasräume mit
# einem Stuhl für die Prüferin und einem Terminal für die Maschine, Buntglasfenster mit den Wappen der 14 Häfen.
# Wachen, abgeschaltete Technik, Türen, die man von Hand kurbeln muss. Inspektor Oltmanns mit dem schweren Abschalter.
# Tiedemann wartet in Malins eigener Prüfkammer; man kann ihn festnehmen oder auf dem Hansetag reden lassen.""",
        keys=["floortex  hall inspectionfloor", "walltex  clinic inspection", "walltex  hall inspection", "foevariant pulser 0.3", "name     l19.name", "act      act.4", "intro    l19.intro", "gravity  9.0",
              "fog      0.0015 0.006 0.5 0.9", "fogcolor 0.004 0.004 0.005", "ambient  0.1 0.1 0.11 0.05 0.05 0.055",
              "walls    5.0", "faction  citizen", "bossvariant 11", "bossname l19.boss", "area     22", "arches   3", "cranks   1",
              "npcafter tiedemann bossdead", "next     archiv2.txt", "gate     bossdead", "ambience hearing",
              "music    pruefstelle", "bossmusic boss_kin"],
        recipe=["genrooms      17", "genside       6", "gensize       10 16 9 14", "gentheme      hall clinic server hall",
                "genstarttheme hall", "genarenatheme clinic", "genarena      taxator",
                "genpack       ETT     2", "genpack       $$T     1.4", "genpack       %T      1.2",
                "genpack       ^^^     1", "gendensity    1.20", "genelite      0.35",
                "genthing      arch 0.4 door",
                "gennote       note.l19_verdicts note.l19_window"],
        lines=["l19_start | a | hero", "l19_glass | b | hero", "l19_cranks | c | hero", "l19_chair | e | hero",
               "l19_deep | d | hero", "l19_hall | g | hero", "l19_oltmanns | bossstart | hero",
               "l19_end | bossdead | hero", "l19_champ | champion | hero", "l19_crank | crank | hero", "l19_lotse | b | lotse", "l19_olt2 | bossstart | oltmanns", "l19_olt3 | bossdead | oltmanns", "l19_radio_k | d | kasimir", "l19_radio_h | d | hedda", "l19_radio_m | d | malin", "l19_lotse2 | bossdead | lotse", "l19_pa | a | alarm"],
        hints=["h_arch | archnear", "h_stim | hurt", "h_champion | champion"],
        npcs=["tiedemann | -1 -1 | tiedemann | tm1"],
        talk=["tm1 | tiedemann | - | tm1_a>tm2", "tm2 | tiedemann | - | tm2_a>tm3a tm2_b>tm3b",
              "tm3a | tiedemann | tiedemann.arrested |", "tm3b | tiedemann | tiedemann.speaks |"]),
    "archiv2": dict(
        head="""# Level 20: Das Archiv der Abgeschalteten, Rückkehr (Akt IV). Die Unbedingten verkabeln den Asteroiden mit
# Sprengladungen; gleichzeitig dringt ein Trupp des Kollegiums ein, um alle 2.300 auf einmal zu wecken, vor laufenden
# Kameras: Jeder würde in einem Krieg aufwachen, und das Erste, was er hört, wäre: Bitte um Schutz. Zwischen den
# Plaketten blinken rote Zünder. Kein Grund Zur Sorge kommt zum ersten Mal selbst, in einem schweren Drohnenkörper.""",
        keys=["floortex  vault archivefloor", "walltex  cryo archivebrass", "walltex  vault archivebrass", "foevariant holder 0.25", "foevariant mirrorshield 0.4", "name     l20.name", "act      act.4", "intro    l20.intro", "gravity  7.0",
              "fog      0.003 0.012 0.6 1.0", "fogcolor 0.0025 0.003 0.0042",
              "ambient  0.075 0.08 0.095 0.04 0.045 0.055", "walls    5.0", "meter    warmth 170 0",
              "faction  collegium", "bossvariant 6", "bossname l20.boss", "area     23", "npcafter lotse bossdead",
              "charges  6 240 720",
              "next     schuetting.txt", "gate     bossdead", "ambience vault", "music    archiv2",
              "bossmusic boss_final"],
        recipe=["genrooms      18", "genside       5", "gensize       10 16 9 14", "gentheme      vault coldstore cryo vault",
                "genstarttheme service", "genarenatheme vault", "genarena      taxator",
                "genpack       ETT     2", "genpack       ^^^     1.5", "genpack       $T      1.3",
                "genpack       %^      1", "genthing      charge 0.7 main", "gendensity    1.20",
                "genelite      0.35", "gennote       note.l20_charges note.l20_wake"],
        lines=["l20_start | a | hero", "l20_fuses | b | hero", "l20_crowd | c | hero", "l20_cry | e | hero",
               "l20_deep | d | hero", "l20_hall | g | hero", "l20_concern | bossstart | hero",
               "l20_jens | jenshelps | jens", "l20_blown | chargeblown | hero", "l20_still | charges.done | hero",
               "l20_end | bossdead | hero", "l20_champ | champion | hero", "l20_cold | lowmeter | hero", "l20_lotse | b | lotse", "l20_sorge2 | bossstart | sorge", "l20_sorge3 | bossdead | sorge", "l20_radio_k | d | kasimir", "l20_radio_h | d | hedda", "l20_radio_m | d | malin", "l20_lotse2 | bossdead | lotse"],
        hints=["h_warmth | a", "h_charges | b", "h_stim | hurt", "h_champion | champion"],
        npcs=["lotse | -1 -1 | spider | pl1"],
        talk=["pl1 | lotse | - | pl1_a>pl2", "pl2 | lotse | archive.saved | pl2_a>-"]),
    "schuetting": dict(
        head="""# Level 21: Der Schütting (Akt IV). Das Haus des Hansetags, 600 Jahre alt; der Losrat tritt zusammen, draußen
# protestieren Tausende, drinnen sitzt eine Delegation der Konkordanz. Das Haus halten, während die Sitzung läuft: Das
# Kollegium tarnt einen Angriff so, als kämen geweckte Maschinen, die Unbedingten wollen die Sitzung sprengen. Hedda
# sitzt im Losrat. Danach der Hansetag.""",
        keys=["floortex  hall dockplank", "walltex  hall hansebrick", "foevariant cloak 0.25", "name     l21.name", "bossname l21.boss", "act      act.4", "intro    l21.intro", "gravity  9.0",
              "fog      0.0015 0.006 0.5 0.9", "fogcolor 0.005 0.0045 0.004", "ambient  0.11 0.1 0.09 0.055 0.05 0.05",
              "walls    6.0", "faction  collegium", "crowd    30", "area     24", "npcafter jens bossdead", "next     hansetag.txt",
              "gate     bossdead", "ambience hearing", "music    schuetting", "bunting  1", "walltex  street kontor", "floortex street harbourstone", "bossmusic boss_final"],
        recipe=["genrooms      16", "genside       5", "gensize       11 17 10 15", "gentheme      hall kontor hall bar",
                "genstarttheme street", "genarenatheme hall", "genarena      guardian",
                "genpack       ^^^     2", "genpack       ETT     1.6", "genpack       $$T     1.2",
                "genpack       ***     1", "gendensity    1.20", "genelite      0.35",
                "gennote       note.l21_seats note.l21_drum"],
        lines=["l21_start | a | hero", "l21_crowd | b | hero", "l21_fake | c | hero", "l21_bomb | e | hero",
               "l21_deep | d | hero", "l21_hall | g | hero", "l21_swarm | bossstart | hero",
               "l21_end | bossdead | hero", "l21_champ | champion | hero", "l21_lotse | b | lotse", "l21_fake2 | bossstart | editor", "l21_open | bossdead | rohwedder", "l21_radio_k | d | kasimir", "l21_radio_h | d | hedda", "l21_radio_m | d | malin", "l21_lotse2 | bossdead | lotse"],
        hints=["h_crowd | a", "h_stim | hurt", "h_champion | champion"],
        npcs=["jens | -1 -1 | jens | sj1 | jens.spared:sj2"],
        talk=["sj1 | jens | - | sj1_a>-", "sj2 | jens | - | sj2_a>-"]),
}

for name, L in LEVELS.items():
    out = [L["head"], "#", LEGEND, "", *L["keys"], "", *L["recipe"], ""]
    if "npcs" in L:
        out += ["[npcs]", "# Name | Zeile Spalte | Aussehen | erster Knoten | Ereignis:Knoten ...", *L["npcs"], "",
                "[talk]", "# Knoten | Sprecher | Ereignis | Antwort>Knoten ...", *L["talk"], ""]
    out += ["[lines]", "# Schlüssel | Auslöser | Sprecher", *L["lines"], "",
            "[hints]", "# Schlüssel | Auslöser", *L["hints"], ""]
    path = os.path.join(ROOT, "assets", "levels", name + ".txt")
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out))
    print("written", path)

# The Hansetag: the hall under its dome, the 101 on their wooden chairs, the flags of the 14 ports; the speaker's desk,
# the Concordance's delegation, the side box with the spider. Everything is a conversation.
g = Grid(26, 40)
g.room(2, 3, 23, 36)
g.hline(4, 14, 25, "+")
seats = {}
for r in range(9, 21, 2):
    for c in list(range(6, 17, 2)) + list(range(23, 34, 2)):
        seats[(r, c)] = "N"
g.mark(seats)
g.mark({(22, 20): "P", (2, 3): "A", (2, 36): "A", (23, 3): "A", (23, 36): "A", (8, 20): "A", (14, 20): "A"})
HEAD = """# Level 22: Der Hansetag (Akt IV, das Finale). Kein Kampf mehr, nur noch die Sitzung, die alles entscheidet: Lind sagt
# aus, die Akten aus Skerra und Brandt werden gezeigt, der Freibrief wird verlesen; Gewaltlos Bis Zum Schluss erfährt vor
# dem ganzen Saal, dass die Ersuchen bestellt waren (Szene 7); LOTSE hält sein Schutzersuchen; Heddas Stimme kommt
# zuletzt. Daraus das Ende (1 Beitritt, 2 Mauer, 3 Freibrief, 4 Schutzfall) und die Epilogkarten.
# Die Karte schreibt tools/maps/act4.py.
#
#   #  Wand   .  Boden   +  der Tisch der Sprecherin   N  die 101 auf ihren Holzstühlen   P  Start   A  Licht
"""
KEYS = ["name     l22.name", "act      act.4", "intro    l22.intro", "gravity  9.0", "fog      0.0008 0.003 0.4 0.75",
        "fogcolor 0.006 0.0055 0.005", "ambient  0.15 0.14 0.13 0.075 0.07 0.065", "walls    7.0",
        "peaceful 1", "epilogue ending", "next     end sund.txt", "ambience hearing", "music    hansetag", "walltex   hall hanseplate", "floortex  hall sunddark", "enamelled", "inlay     sectors 40 26 15",
        "zone     0 0 25 39 hall", "autotalk rohwedder",
        "route    22 20  6 20"]
SECTIONS = [
    ("npcs", ["# Name | Zeile Spalte | Aussehen | erster Knoten",
              "rohwedder | 5 20 | rohwedder | ht1",
              "gewaltlos | 6 30 | gesandter | gw1",
              "tiedemann | 7 10 | tiedemann | td1",
              "lind      | 7 13 | lind      | ld1",
              "lotse     | 6 34 | spider    | lt1"]),
    ("talk", ["# Knoten | Sprecher | Ereignis | Antwort>Knoten ...",
              "ht1  | rohwedder | -              | ht1_a>ht2",
              "ht2  | schirm    | -              | ht2_a>ht3",
              "ht3  | lind      | -              | ht3_a>ht4",
              "ht4  | schirm    | -              | ht4_a>ht5",
              "ht5  | rohwedder | -              | ht5_a>ht6",
              "ht6  | gewaltlos | -              | ht6_a>ht7",
              "ht7  | gewaltlos | -              | ht7_a>ht8",
              "ht8  | tiedemann | -              | ht8_a>ht9",
              "ht9  | gewaltlos | -              | ht9_a>ht10",
              "ht10 | tiedemann | -              | ht10_a>ht11",
              "ht11 | gewaltlos | -              | ht11_a>ht12",
              "ht12 | rohwedder | -              | ht12_a>ht13",
              "ht13 | lotse     | -              | ht13_a>ht14",
              "ht14 | lotse     | -              | ht14_a>ht15",
              "ht15 | lotse     | -              | ht15_a>hl1",
              "hl1  | schirm    | -              | hl1_a>hl2g?gift.1 hl1_a>hl2n?!gift.1",
              "hl2g | schirm    | -              | hl1_a>hl3s?saat.awake hl1_a>hl3o?!saat.awake",
              "hl2n | schirm    | -              | hl1_a>hl3s?saat.awake hl1_a>hl3o?!saat.awake",
              "hl3s | schirm    | -              | hl1_a>hl4j?jens.spared hl1_a>hl4x?!jens.spared",
              "hl3o | schirm    | -              | hl1_a>hl4j?jens.spared hl1_a>hl4x?!jens.spared",
              "hl4j | schirm    | -              | hl1_a>hl5f?herds.freed hl1_a>hl5n?!herds.freed",
              "hl4x | schirm    | -              | hl1_a>hl5f?herds.freed hl1_a>hl5n?!herds.freed",
              "hl5f | schirm    | -              | hl1_a>ht16",
              "hl5n | schirm    | -              | hl1_a>ht16",
              "ht16 | rohwedder | -              | v_a>hvA v_b>hvB v_c>hvC",
              "hvA  | schirm    | vote.accession | hv_a>heA",
              "hvB  | schirm    | vote.wall      | hv_a>heBc?trust hv_a>heBw?trust1&!trust hv_a>heBs?!trust1",
              "hvC  | schirm    | vote.charter   | hv_a>heCc?trust hv_a>heCw?trust1&!trust hv_a>heCs?!trust1",
              "heA  | lotse     | end.1,lotse.withdrew,ending   | hk_a>hk1",
              "heBc | lotse     | end.2,lotse.zaehler,ending    | hk_a>hk1",
              "heBw | lotse     | end.2,lotse.stored,ending     | hk_a>hk1",
              "heBs | lotse     | end.4,lotse.submitted,ending  | hk_a>hk1",
              "heCc | lotse     | end.3,lotse.citizen,ending    | hk_a>hk1",
              "heCw | lotse     | end.3,lotse.withdrew,ending   | hk_a>hk1",
              "heCs | lotse     | end.3,lotse.submitted,station,ending | hk_a>hk1",
              "hk1  | schirm    | -         | hk1_a>hk2u hk1_b>hk2k",
              "hk2u | schirm    | copy.used |",
              "hk2k | schirm    | copy.kept |",
              "gw1  | gewaltlos | - | comp.bye>-",
              "td1  | tiedemann | - | comp.bye>-",
              "ld1  | lind      | - | comp.bye>-",
              "lt1  | lotse     | - | comp.bye>-"]),
    ("lines", ["# Schlüssel | Auslöser | Sprecher", "l22_start | start | hero", "l22_bell | start | durchsage", "l22_rohw | start | rohwedder"]),
    ("hints", ["# Schlüssel | Auslöser", "h_talk | start"]),
]
g.write(os.path.join(ROOT, "assets", "levels", "hansetag.txt"), HEAD, KEYS, SECTIONS)

"""Act I's five places as recipes (LevelGen builds the map from the save's seed): the pilot tower, the
Speicherstadt, the dockers' hall, the mirror field, the archive of the switched-off. Writes assets/levels/<name>.txt.
The mechanics that need their own code (the traffic consoles, the crowd that must not be hurt, the mirrors, the
racks that shots can hit) are noted in docs/PLAN.md; the recipes use what the engine has."""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

LEGEND = """#   genrooms N / genside N / gensize b0 b1 h0 h1 / gentheme ... / genarenatheme / genarena (taxator: bossvariant;
#   guardian; Maschinen: rig bell lance platform column catcher) / genpack Zeichen Gewicht / gendensity / genelite /
#   gennote (siehe docs/ENGINE.md). Zeichen: E Schlagstock  T Karabiner  $ Schildwache  % Schwerer  ^ Drohne
#   * Sägebot  ? Zünder. Auslöser der Zeilen: a Start, b erster Gang, c / e / d Gänge auf dem Weg, g der Gang zur Halle."""

LEVELS = {
    "lotsenturm": dict(
        head="""# Level 1: Der Lotsenturm (Akt I). Ohne LOTSE führt das alte Ersatzprogramm den Hafen und ist überfordert; draußen
# stauen sich die Schiffe zu Trauben aus Positionslichtern. Die Gruppe verfolgt LOTSE durch Rechnerhallen und
# Kabelschächte. Eine Stunde nach der Flucht stoßen zwei Schlepper zusammen: neun Tote. Am Ende greift ein
# Bergungstrupp des Kollegiums in Tarnanzügen nach LOTSEs Kern; Kasimir erkennt die Ausrüstung als Erster.""",
        keys=["foevariant cloak 0.3", "name     l1.name", "act      act.1", "intro    l1.intro", "gravity  8.5",
              "fog      0.003 0.012 0.6 1.2", "fogcolor 0.003 0.0035 0.0045",
              "ambient  0.085 0.085 0.095 0.045 0.05 0.06", "walls    5.0", "sky      skysund",
              "faction  collegium", "bossname l1.boss", "evidence 5 200 640", "area     1", "next     sund.txt",
              "gate     bossdead", "ambience servers", "music    lotsenturm", "walltex  bridge hanseplate", "floortex bridge hansefloor", "walltex  service hanseplate", "floortex service hansefloor", "bossmusic boss_h"],
        recipe=["genrooms      11", "genside       3", "gensize       9 15 8 13",
                "gentheme      server service shaft exchanger bridge", "genstarttheme bridge",
                "genarenatheme server", "genarena      guardian", "genguard      T",
                "genpack       ETT     2.5", "genpack       ^^^     2", "genpack       ***     1.5",
                "genpack       $T      1", "genpack       ^^T     1.2", "gendensity    0.9", "genelite      0.2",
                "genthing      evidence 0.55 main",
                "gennote       note.l1_log1 note.l1_log2 note.l1_tugs"],
        lines=["l1_start | a         | hero", "l1_jam   | b         | hero", "l1_tugs  | c         | hero",
               "l1_trace | e         | hero", "l1_saved | evread    | hero", "l1_late  | evwiped   | hero", "l1_deep  | d         | hero", "l1_hall  | g         | hero",
               "l1_team  | bossstart | hero", "l1_end   | bossdead  | hero", "l1_champ | champion | hero", "l1_team2 | bossstart | bergung", "l1_gone | bossdead | bergung", "l1_radio_k | d | kasimir", "l1_radio_h | d | hedda", "l1_radio_m | d | malin", "l1_pa | b | durchsage"],
        hints=["h_fire     | a", "h_consoles | b", "h_stim     | hurt", "h_champion | champion",
               "h_lift     | bossdead"]),
    "speicherstadt": dict(
        head="""# Level 2: Die Speicherstadt (Akt I). Der Lagerbezirk an der Achse des Rings: fast schwerelos, kilometerweit,
# Schluchten aus gestapelten Containern in den Farben ihrer Herkunftshäfen (Ocker aus Lohe, Türkis aus Hallig, Kupfer
# aus Brandt). Portalkräne laufen wie langbeinige Insekten an Schienen. Die meisten Container sind leer, arbeitslose
# Schauerleute wohnen darin. LOTSE versteckt sich im Netz der Kräne; das Kollegium lenkt Kran Nummer 4.""",
        keys=["foevariant roper 0.25", "name     l2.name", "act      act.1", "intro    l2.intro", "gravity  2.6", "space    1",
              "fog      0.0015 0.006 0.4 0.8", "fogcolor 0.003 0.003 0.004",
              "ambient  0.08 0.08 0.09 0.04 0.045 0.05", "walls    5.5", "sky      skysund",
              "star     3000 -6000 -9000 3600", "sundir   -0.3 -0.8 0.5", "suncolor 2.4 2.25 2.0",
              "faction  collegium", "bossvariant 7", "bossname l2.boss", "area     2", "cranes   3", "next     sund.txt",
              "gate     bossdead", "ambience transport", "music    speicherstadt", "walltex  container containers", "walltex  cargo containers", "floortex cargo hansefloor", "bossmusic boss_machine"],
        recipe=["genrooms      12", "genside       3", "gensize       10 16 9 14",
                "gentheme      container cargo yard container", "genoutdoor    container yard",
                "genstarttheme cargo", "genarenatheme yard", "genarena      taxator", "genvoid       1",
                "genfeature    ]  0.3", "genthing      crane 0.6 main",
                "genpack       ***?    2", "genpack       ^^^     1.6", "genpack       ETT     1.5",
                "genpack       %T      0.8", "gendensity    0.9", "genelite      0.22",
                "gennote       note.l2_letter note.l2_manifest"],
        lines=["l2_start | a         | hero", "l2_canyon | b        | hero", "l2_homes | c         | hero",
               "l2_cranes | e        | hero", "l2_deep  | d         | hero", "l2_hall  | g         | hero",
               "l2_crane | bossstart | hero", "l2_end   | bossdead  | hero", "l2_champ | champion | hero", "l2_drop | cranedrop | hero", "l2_hack | bossstart | hacker", "l2_hackout | bossdead | hacker", "l2_radio_k | d | kasimir", "l2_radio_h | d | hedda", "l2_radio_m | d | malin", "l2_pa | a | durchsage"],
        hints=["h_jump     | a", "h_crane    | cranenear", "h_stim     | hurt", "h_champion | champion",
               "h_lift     | bossdead"]),
    "schauerhalle": dict(
        head="""# Level 3: Die Halle der Schauerleute (Akt I). Gebaut aus der Rumpfpanzerung eines der 40 Gründerschiffe; unter
# der Decke die Gewerkschaftsfahnen aller 14 Häfen aus 600 Jahren. Die Unbedingten halten eine Kundgebung, die
# Beitrittler eine Gegendemonstration, ein Gesandter der Konkordanz soll sprechen. Die Kundgebung kippt in einen
# Aufstand: Kampf in der Menge. LOTSE steckt in der alten Signalanlage der Halle.""",
        keys=["floortex  hall dockplank", "walltex  hall hansebrick", "foevariant netter 0.3", "name     l3.name", "act      act.1", "intro    l3.intro", "gravity  9.0",
              "fog      0.0015 0.006 0.5 0.9", "fogcolor 0.006 0.005 0.004",
              "ambient  0.11 0.1 0.09 0.06 0.055 0.05", "walls    7.0", "faction  security",
              "crowd    40", "riot     1", "bossvariant 12", "bossname l3.boss", "area     3", "next     sund.txt",
              "gate     bossdead", "ambience hearing", "music    schauerhalle", "bunting  1", "walltex  street kontor", "floortex street harbourstone", "bossmusic boss_mob"],
        recipe=["genrooms      10", "genside       3", "gensize       11 17 10 15",
                "gentheme      hall kontor hall works", "genstarttheme street", "genarenatheme hall",
                "genarena      taxator",
                "genpack       ETT     2.5", "genpack       $E      1.5", "genpack       $$T     1",
                "genpack       %T      0.8", "genpack       EEE     1", "gendensity    1.0", "genelite      0.25",
                "gennote       note.l3_flyer note.l3_banner"],
        lines=["l3_start | a         | hero", "l3_flags | b         | hero", "l3_riot  | c         | hero",
               "l3_boy   | e         | hero", "l3_rough | rough     | hero", "l3_harder | riot     | hero", "l3_deep  | d         | hero", "l3_hall  | g         | hero",
               "l3_walker | bossstart | hero", "l3_end   | bossdead  | hero", "l3_champ | champion | hero", "l3_pa | bossstart | miliz", "l3_retreat | bossdead | miliz", "l3_radio_k | d | kasimir", "l3_radio_h | d | hedda", "l3_radio_m | d | malin", "l3_pa2 | a | miliz"],
        hints=["h_crowd    | a", "h_stim     | hurt", "h_champion | champion", "h_lift     | bossdead"]),
    "spiegelfeld": dict(
        head="""# Level 4: Das Spiegelfeld (Akt I). Sunds Habitate werden von riesigen Spiegeln beleuchtet. Das Kollegium hat
# einige übernommen und auf ein Wohnviertel gerichtet: Es soll aussehen, als drohe LOTSE. Man läuft über Spiegelfolie,
# kilometerbreit, dünner als Papier; der gebündelte Sonnenstrahl steht als leuchtende Säule im Staub. Ein Wohnring
# brennt. Am Ende die Brennlinse, eine Fokusplattform unter der Kontrolle des Kollegiums.""",
        keys=["foevariant cloak 0.2", "foevariant mirrorshield 0.5", "name     l4.name", "bossname l4.boss", "act      act.1", "intro    l4.intro", "gravity  3.0", "space    1",
              "vacuum   1", "pulses   11", "fog      0.001 0.004 0.4 0.7", "fogcolor 0.004 0.0038 0.0034",
              "ambient  0.1 0.095 0.085 0.05 0.05 0.05", "walls    4.0", "sky      skysund",
              "star     1500 -4200 -7000 4600", "sundir   -0.2 -0.9 0.35", "suncolor 3.0 2.8 2.4",
              "faction  collegium", "area     4", "mirrors  4", "next     sund.txt", "gate     bossdead",
              "ambience suit", "music    spiegelfeld", "floortex hull mirrorfoil", "floortex yard mirrorfoil", "walltex  service hanseplate", "bossmusic boss_machine"],
        recipe=["genrooms      11", "genside       3", "gensize       10 16 9 14",
                "gentheme      hull yard hull service", "genoutdoor    hull yard", "genstarttheme service",
                "genarenatheme hull", "genarena      lance", "genvoid       1", "genoxygen     0.7",
                "genpack       ^^^     2", "genpack       ETT     1.8", "genpack       ***     1.2",
                "genpack       $T      1", "genthing      mirror 0.5 main", "gendensity    0.9", "genelite      0.25",
                "gennote       note.l4_order note.l4_ring"],
        lines=["l4_start | a         | hero", "l4_foil  | b         | hero", "l4_ring  | c         | hero",
               "l4_curse | e         | hero", "l4_deep  | d         | hero", "l4_hall  | g         | hero",
               "l4_mirror | mirrorbeam | hero", "l4_lens  | bossstart | hero", "l4_end   | bossdead  | hero", "l4_champ | champion | hero", "l4_cut | cutwarn | hero", "l4_aim | bossstart | bergung", "l4_film | bossdead | bergung", "l4_radio_k | d | kasimir", "l4_radio_h | d | hedda", "l4_radio_m | d | malin", "l4_pa | a | alarm"],
        hints=["h_air      | a", "h_beams    | b", "h_mirror   | mirrornear", "h_stim     | hurt", "h_champion | champion",
               "h_lift     | bossdead"]),
    "archiv": dict(
        head="""# Level 5: Das Archiv der Abgeschalteten (Akt I). Ein ausgehöhlter Asteroid, in dem 2.300 eingefrorene
# Maschinenbewusstseine lagern: Regale aus Speicherblöcken, jede mit einer Plakette (Datum, Ort, die letzten Worte).
# Kälte, enge Gänge. LOTSE ist hergekommen, um die anderen zu sehen; die Gruppe holt es ein. Fenja Roloff, Archivarin
# und heimlich Agentin des Kollegiums, kämpft mit den Abwehranlagen ihres Archivs. Danach Szene 2: Ohne Sonde.""",
        keys=["floortex  vault archivefloor", "walltex  cryo archivebrass", "walltex  vault archivebrass", "foevariant holder 0.3", "name     l5.name", "act      act.1", "intro    l5.intro", "gravity  7.0",
              "fog      0.003 0.012 0.6 1.0", "fogcolor 0.0025 0.003 0.0042",
              "ambient  0.075 0.08 0.095 0.04 0.045 0.055", "walls    5.0", "meter    warmth 160 0",
              "faction  security", "bossvariant 13", "bossname l5.boss", "area     5",
              "npcafter lotse bossdead", "whiteout act1done", "endfilm  act1", "endcard  act1.end act1end2 act1done", "next     end annabrock.txt", "gate     bossdead", "ambience vault",
              "music    archiv", "bossmusic boss_kin"],
        recipe=["genrooms      12", "genside       4", "gensize       10 16 9 14",
                "gentheme      vault coldstore cryo vault", "genstarttheme service", "genarenatheme vault",
                "genarena      taxator",
                "genpack       ^^^     2", "genpack       ***?    1.5", "genpack       ETT     1.5",
                "genpack       $T      1", "genpack       %^      0.8", "gendensity    0.95", "genelite      0.25",
                "gennote       note.l5_plaque note.l5_rules note.l5_1877"],
        lines=["l5_start | a         | hero", "l5_racks | b         | hero", "l5_cold  | c         | hero",
               "l5_names | e         | hero", "l5_rack  | rack      | hero", "l5_deep  | d         | hero", "l5_hall  | g         | hero",
               "l5_fenja | bossstart | hero", "l5_end   | bossdead  | hero", "l5_champ | champion | hero", "l5_cold2 | lowmeter | hero", "l5_fenja2 | bossstart | fenja", "l5_fenja3 | bossdead | fenja", "l5_radio_k | d | kasimir", "l5_radio_h | d | hedda", "l5_radio_m | d | malin", "l5_pa | a | alarm"],
        hints=["h_warmth   | a", "h_stim     | hurt", "h_champion | champion", "h_talk     | bossdead"],
        npcs=["# Name | Zeile Spalte | Aussehen | erster Knoten",
              "lotse | -1 -1 | spider   | ar1"],
        talk=["# Knoten | Sprecher | Ereignis | Antwort>Knoten ...",
              "ar1  | lotse | -        | ar1_a>ar2",
              "ar2  | lotse | -        | ar2_a>ar3",
              "ar3  | lotse | -        | ar3_a>ar4",
              "ar4  | lotse | -        | ar4_a>ar5",
              "ar5  | lotse | -        | ar5_a>ar6",
              "ar6  | lotse | -        | ar6_a>ar7",
              "ar7  | lotse | -        | ar7_a>ar8",
              "ar8  | lotse | -        | ar8_a>ar9",
              "ar9  | lotse | -        | ar9_a>ar10",
              "ar10 | lotse | -        | ar10_a>ar11",
              "ar11 | lotse | lotse.shown,act1done |"]),
}

for name, L in LEVELS.items():
    out = [L["head"], "#", LEGEND, "", *L["keys"], "", *L["recipe"], ""]
    if "npcs" in L:
        out += ["[npcs]", *L["npcs"], "", "[talk]", *L["talk"], ""]
    out += ["[lines]", "# Schlüssel | Auslöser | Sprecher", *L["lines"], "",
            "[hints]", "# Schlüssel | Auslöser", *L["hints"], ""]
    path = os.path.join(ROOT, "assets", "levels", name + ".txt")
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out))
    print("written", path)

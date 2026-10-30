"""Act II's seven places as recipes (LevelGen builds the map from the save's seed): Hallig, Tamar, Brise, Lohe, the
Gift, Kehr, the Seed Site. Writes assets/levels/<name>.txt. Each uses what the engine has for its world (water and
breath, heat and cold, wind and gusts, lava and dose, the holding swarm, ice, the heat clock and the geysers); the
mechanics of their own (the tide as a clock, the crystals, the living rafts, the lava sled, the capture without
death) are noted in docs/PLAN.md."""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

LEGEND = """#   Rezept (siehe tools/maps/act1.py und docs/ENGINE.md). Auslöser der Zeilen: a Start, b erster Gang, c / e / d Gänge
#   auf dem Weg, g der Gang zur Halle."""

LEVELS = {
    "hallig": dict(
        head="""# Level 6: Hallig, die Tidenwelt (Akt II). Ein Planet mit einem großen, nahen Mond; zweimal am Tag läuft eine Flut
# von zwei Kilometern Höhe über die Schelfe. Ebbhafen steht auf Stelzentürmen; seine Siele und Pumpen steuert die
# geweckte KI SIEL, die vor einem Monat um Schutz gebeten hat. Der Deichbrecher der Unbedingten will das Hauptsiel
# sprengen. SIEL trägt dieselbe Kennung wie LOTSE.""",
        keys=["floortex  works wetsand", "walltex  works stiltsteel", "sky      skyhallig", "foevariant netter 0.15", "foevariant firebrand 0.25", "film     act2_start", "name     l6.name", "act      act.2", "intro    l6.intro", "gravity  9.0", "skycolor 0.3 0.42 0.55",
              "fog      0.002 0.008 0.5 0.9", "fogcolor 0.004 0.006 0.007", "ambient  0.1 0.12 0.13 0.05 0.06 0.065",
              "walls    5.0", "sundir   -0.4 -0.8 0.3", "suncolor 2.0 2.1 2.2", "faction  unbedingt",
              "bossvariant 9", "bossname l6.boss", "area     7", "npcafter siel bossdead", "next     annabrock.txt",
              "gate     bossdead", "ambience water", "music    hallig", "walltex  service hanseplate", "floortex service hansefloor", "bossmusic boss_mob",
              "flares   75", "tide     1"],
        recipe=["genrooms      17", "genside       5", "gensize       10 16 9 14",
                "gentheme      mudflat sluice mudflat works sluice", "genoutdoor    mudflat", "genstarttheme service",
                "genarenatheme sluice", "genarena      taxator", "genwater      0.45", "natives       mudworm crab",
                "genpack       ETT     2", "genpack       $T      1.2", "genpack       %T      0.8",
                "genpack       12      1.5", "genpack       11      1", "gendensity    1.12", "genelite      0.30",
                "gennote       note.l6_council note.l6_fisher"],
        lines=["l6_start | a | hero", "l6_flood | b | hero", "l6_station | c | hero", "l6_fisher | e | hero",
               "l6_deep | d | hero", "l6_hall | g | hero", "l6_breaker | bossstart | hero", "l6_end | bossdead | hero", "l6_champ | champion | hero", "l6_tide | flarewarn | hero", "l6_lotse | b | lotse", "l6_dyke | bossstart | deichbrecher", "l6_dyke2 | bossdead | deichbrecher", "l6_radio_k | d | kasimir", "l6_radio_h | d | hedda", "l6_radio_m | d | malin", "l6_lotse2 | bossdead | lotse"],
        hints=["h_water | a", "h_tide | flarewarn", "h_stim | hurt", "h_champion | champion"],
        npcs=["siel | -1 -1 | terminal | si1"],
        talk=["si1 | siel | -          | si1_a>si2 pr.ask>sp1?hero.malin", "si2 | siel | -          | si2_a>si3",
              "si3 | siel | siel.met   | si3_a>-",
              "sp1 | sonde | -          | sp1_a>sp2", "sp2 | sonde | -          | sp2_a>sp3",
              "sp3 | siel  | -          | sp3_a>sp4", "sp4 | siel  | -          | sp4_a>sp5",
              "sp5 | sonde | probe.siel | sp5_a>si2"]),
    "tamar": dict(
        head="""# Level 7: Tamar unter zwei Sonnen (Akt II). Ein oranger und ein blauweißer Stern; in heißen Mineralquellen sind
# Kristallfelder gewachsen, bei 0,4-facher Schwerkraft so hoch wie Häuser. Alles wirft zwei Schatten. Hitze im Licht
# der blauen Sonne, Kälte im Schatten. Im Vermessungssystem der Minen erwacht eine Saat, verwirrt und voller Angst.
# Ein Relaisposten des Kollegiums schützt sie. Danach Malins Wahl: abschalten, bevor sie ganz wach ist?""",
        keys=["floortex  works minedeck", "walltex  works minedeck", "walltex  dusk twinsunrock", "sky      skytamar", "name     l7.name", "act      act.2", "intro    l7.intro", "gravity  3.9", "skycolor 0.62 0.48 0.4",
              "fog      0.0012 0.005 0.4 0.8", "fogcolor 0.007 0.005 0.004", "ambient  0.13 0.11 0.1 0.06 0.06 0.07",
              "walls    6.0", "sundir   -0.5 -0.75 0.4", "suncolor 2.6 1.9 1.4", "meter    climate 110 0",
              "climate  0.3 0.7", "faction  collegium", "bossname l7.boss", "area     8", "npcafter saat bossdead",
              "next     annabrock.txt", "gate     bossdead", "ambience dusk", "music    tamar", "floortex dusk crystalfield",
              "bossmusic boss_machine"],
        recipe=["genrooms      17", "genside       5", "gensize       11 17 10 15",
                "gentheme      crystalwood dusk crystalwood works", "genoutdoor    crystalwood dusk", "genstarttheme works",
                "genarenatheme crystalwood", "genarena      column", "natives       prism crystal",
                "genpack       ETT     1.8", "genpack       ^^^     1.5", "genpack       $T      1",
                "genpack       12      1.5", "gendensity    1.07", "genelite      0.30",
                "gennote       note.l7_survey note.l7_seed"],
        lines=["l7_start | a | hero", "l7_shadows | b | hero", "l7_crystal | c | hero", "l7_seed | e | hero",
               "l7_deep | d | hero", "l7_hall | g | hero", "l7_relay | bossstart | hero", "l7_end | bossdead | hero", "l7_champ | champion | hero", "l7_ring | crystalring | hero", "l7_heat | lowmeter | hero", "l7_lotse | b | lotse", "l7_post | bossstart | alarm", "l7_quiet | bossdead | saat", "l7_radio_k | d | kasimir", "l7_radio_h | d | hedda", "l7_radio_m | d | malin", "l7_lotse2 | bossdead | lotse"],
        hints=["h_climate | a", "h_jump | b", "h_crystal | crystalring", "h_stim | hurt", "h_champion | champion"],
        npcs=["saat | -1 -1 | terminal | sa1"],
        talk=["sa1 | saat | -        | sa1_a>sa2", "sa2 | saat | -        | sa2_a>sa3a sa2_b>sa3b",
              "sa3a | schirm | saat.off   |", "sa3b | saat | saat.awake |"]),
    "brise": dict(
        head="""# Level 8: Brise, die Welt der Treibenden (Akt II). Eine Supererde mit dichter Luft; weit über dem Boden treiben
# die Treibenden, Kolonien aus wasserstoffgefüllten Blasen, kilometerbreit. Hanse-Luftschiffe ernten ihre Öle. Seit die
# Fertiger alles herstellen, ist das Öl wertlos; die Erntefirma schlachtet die letzten Herden. Die KI, die einst die
# Herden zählte, lebt jetzt bei ihnen und nennt sich ZÄHLER.""",
        keys=["floortex  deck airdeck", "walltex  deck harvestplate", "sky      skybrise", "foevariant harpooner 0.3", "name     l8.name", "bossname l8.boss", "act      act.2", "intro    l8.intro", "gravity  9.0", "space    1",
              "below    clouds", "skycolor 0.62 0.42 0.36", "fog      0.002 0.007 0.4 0.8",
              "fogcolor 0.008 0.005 0.004", "ambient  0.12 0.1 0.09 0.06 0.05 0.05", "walls    5.0",
              "sundir   -0.3 -0.6 0.7", "suncolor 2.5 1.9 1.5", "wind     270 3.0 24", "faction  harvest", "rafts    4", "winches  5",
              "area     9", "npcafter zaehler bossdead", "next     annabrock.txt", "gate     bossdead",
              "ambience clouds", "music    brise", "bossmusic boss_machine"],
        recipe=["genrooms      16", "genside       4", "gensize       10 16 9 14", "gentheme      raft deck raft",
                "genoutdoor    raft deck", "genstarttheme deck", "genarenatheme deck", "genarena      bell",
                "genvoid       1", "genhover      {  0.8", "natives       skyray phantom",
                "genpack       ETT     1.6", "genpack       %T      1", "genpack       ^^^     1.4",
                "genpack       12      1.4", "genthing      winch 0.6 main", "gendensity    1.07", "genelite      0.30",
                "gennote       note.l8_debt note.l8_count"],
        lines=["l8_start | a | hero", "l8_herds | b | hero", "l8_slaughter | c | hero", "l8_wind | e | hero",
               "l8_deep | d | hero", "l8_hall | g | hero", "l8_winch | winchnear | hero", "l8_ship | bossstart | hero",
               "l8_help | zaehler.helps | zaehler", "l8_alone | zaehler.away | hero", "l8_end | bossdead | hero", "l8_champ | champion | hero", "l8_gust | gustwarn | hero", "l8_lotse | b | lotse", "l8_captain | bossstart | vorarbeiter", "l8_captain2 | bossdead | vorarbeiter", "l8_radio_k | d | kasimir", "l8_radio_h | d | hedda", "l8_radio_m | d | malin", "l8_lotse2 | bossdead | lotse"],
        hints=["h_wind | a", "h_raft | raftnear", "h_winch | winchnear", "h_stim | hurt", "h_champion | champion"],
        npcs=["zaehler | -1 -1 | terminal | za1"],
        talk=["za1 | zaehler | -            | za1_a>zf1?herds.freed za1_a>za2?!herds.freed pr.ask>zp1?hero.malin",
              "zf1 | zaehler | -            | zf1_a>za2",
              "za2 | zaehler | -            | za2_a>za3", "za3 | zaehler | zaehler.met  | za3_a>-",
              "zp1 | sonde   | -            | zp1_a>zp2", "zp2 | zaehler | -            | zp2_a>zp3",
              "zp3 | zaehler | -            | zp3_a>zp4", "zp4 | sonde   | probe.zaehler | zp4_a>za2"]),
    "lohe": dict(
        head="""# Level 9: Lohe, der Schwefelmond (Akt II). Die Gezeiten des Gasriesen kochen den Mond von innen: Schwefelvulkane,
# Lavaseen, eine Bergbaukolonie unter Hitzekuppeln; die Strahlung frisst sich durch jede Abschirmung. Die Bergleute sind
# strahlenkrank, die Medizinstation der Konkordanz könnte sie heilen, aber ihr Arzt ist eine wache KI. Die Koloniärztin
# schmuggelt nachts Patienten hinüber, mit Corvins Hilfe. Inspektor Oltmanns führt eine Razzia der Prüfstelle.""",
        keys=["floortex  works minerplate", "walltex  works minerplate", "foevariant pulser 0.2", "name     l9.name", "act      act.2", "intro    l9.intro", "gravity  5.5", "sky      skylohe",
              "fog      0.002 0.008 0.5 0.9", "fogcolor 0.008 0.006 0.002", "ambient  0.13 0.1 0.05 0.07 0.05 0.03",
              "walls    5.0", "lava     1", "sleds    3", "meter    dose 130 0", "faction  citizen", "bossvariant 11",
              "bossname l9.boss", "area     10", "npcafter corvin2 bossdead", "next     annabrock.txt",
              "gate     bossdead", "ambience furnace", "music    lohe", "floortex moon sulphur", "floortex furnace lavacrust", "bossmusic boss_kin"],
        recipe=["genrooms      17", "genside       5", "gensize       10 16 9 14", "gentheme      sulphur furnace sulphur works",
                "genoutdoor    sulphur", "genstarttheme works", "genarenatheme furnace", "genarena      taxator",
                "genvoid       1", "natives       brimstone magma", "genpack       ETT     2", "genpack       $T      1.3",
                "genpack       %T      1", "genpack       12      1.4", "gendensity    1.12", "genelite      0.30",
                "gennote       note.l9_doctor note.l9_dose"],
        lines=["l9_start | a | hero", "l9_fountain | b | hero", "l9_sick | c | hero", "l9_ebba | e | hero",
               "l9_deep | d | hero", "l9_hall | g | hero", "l9_raid | bossstart | hero", "l9_end | bossdead | hero", "l9_champ | champion | hero", "l9_dose | lowmeter | hero", "l9_sled2 | sledride | hero", "l9_lotse | b | lotse", "l9_olt | bossstart | oltmanns", "l9_olt2 | bossdead | oltmanns", "l9_radio_k | d | kasimir", "l9_radio_h | d | hedda", "l9_radio_m | d | malin", "l9_lotse2 | bossdead | lotse"],
        hints=["h_dose | a", "h_sled | slednear", "h_stim | hurt", "h_champion | champion"],
        npcs=["corvin2 | -1 -1 | corvin | co1"],
        talk=["co1 | corvin2 | -          | co1_a>co2", "co2 | corvin2 | -          | co2_a>co3",
              "co3 | corvin2 | supplier   | co3_a>-"]),
    "geschenk": dict(
        head="""# Level 10: Das Geschenk (Akt II). Das Habitat, das die Konkordanz der Hanse geschenkt hat: ein Zylinder von 30
# Kilometern, 400.000 Hanseaten sind eingezogen, darunter Malins Tochter Merle. Ein See wölbt sich über den Köpfen,
# Wasserfälle, nachgebaute Hansestädtchen. Ein Einbruch, bei dem niemand verletzt werden kann: Die Sicherungsdrohnen
# betäuben sanft. Am Ende Gewaltlos Bis Zum Schluss selbst, als Schwarm aus Haltedrohnen.""",
        keys=["floortex  clinic pearlfloor", "floortex  park giftgarden", "sky      skygift", "foevariant holder 0.5", "name     l10.name", "bossname l10.boss", "act      act.2", "intro    l10.intro", "gravity  9.0", "skycolor 0.45 0.62 0.85",
              "view     ring", "vista    10", "fog      0.0008 0.003 0.4 0.75", "fogcolor 0.005 0.006 0.008",
              "ambient  0.17 0.17 0.18 0.08 0.08 0.09", "walls    3.8", "sundir   0.3 -1.0 0.2",
              "suncolor 2.2 2.1 1.95", "faction  collegium", "gentle   1", "swarm    drones 12 3",
              "area     11", "npcafter merle bossdead", "next     annabrock.txt", "gate     bossdead",
              "ambience ring", "music    geschenk", "walltex  street giftwhite", "walltex  clinic giftwhite", "floortex street harbourstone", "bossmusic boss_gentle"],
        recipe=["genrooms      16", "genside       5", "gensize       10 16 9 14", "gentheme      park street clinic park",
                "genoutdoor    park", "genstarttheme service", "genarenatheme park", "genarena      guardian",
                "genpack       ^^^     2.5", "genpack       ^^^^    1.5", "genpack       ***     1",
                "gendensity    1.02", "genelite      0.25", "gennote       note.l10_welcome note.l10_house"],
        lines=["l10_start | a | hero", "l10_lake | b | hero", "l10_happy | c | hero", "l10_note | carried | hero",
               "l10_deep | d | hero", "l10_hall | g | hero", "l10_gentle | bossstart | hero",
               "l10_end | bossdead | hero", "l10_swarm | swarm | hero", "l10_lotse | b | lotse", "l10_gw | bossstart | gewaltlos", "l10_gw2 | bossdead | gewaltlos", "l10_radio_k | c | kasimir", "l10_radio_h | c | hedda", "l10_radio_m | c | malin", "l10_lotse2 | bossdead | lotse"],
        hints=["h_gift | a", "h_stim | hurt", "h_champion | champion"],
        npcs=["merle | -1 -1 | merle | me1"],
        talk=["me1 | merle | - | me1_a>me2", "me2 | merle | - | me2_a>me3", "me3 | merle | - | me3_a>me4",
              "me4 | merle | - | me4_a>me5", "me5 | merle | merle.met | me5_a>-"]),
    "kehr": dict(
        head="""# Level 11: Ringstadt Kehr (Akt II). Eine Stadt in den Ringen eines Gasriesen, verankert an Eisbrocken so groß wie
# Berge. Hier sitzt die Basis der Unbedingten, hier trainieren ihre Abschaltkommandos. Jens Brock bittet Hedda um ein
# Treffen; es ist eine Falle Tiedemanns, und Jens weiß es. Man kann ihn verschonen. Er hat einen Peilsender an der
# Anna Brock angebracht.""",
        keys=["floortex  snow ringsnow", "walltex  station kehrplate", "floortex  ice ringice", "foevariant netter 0.25", "name     l11.name", "act      act.2", "intro    l11.intro", "gravity  3.0", "space    1",
              "sky      skykehr", "view     planet", "fog      0.001 0.004 0.4 0.7", "fogcolor 0.004 0.005 0.007",
              "ambient  0.09 0.1 0.12 0.045 0.05 0.06", "walls    4.5", "sundir   -0.2 -0.8 0.5",
              "suncolor 2.3 2.2 2.0", "faction  security", "bossvariant 10", "bossname l11.boss", "area     12",
              "npcafter jens bossdead", "next     annabrock.txt", "gate     bossdead", "ambience ice",
              "music    kehr", "bossmusic boss_kin"],
        recipe=["genrooms      17", "genside       5", "gensize       10 16 9 14", "gentheme      ice snow station ice",
                "genoutdoor    ice snow", "genstarttheme station", "genarenatheme ice", "genarena      taxator",
                "genvoid       1", "genfeature    ]  0.4", "natives       frost spider",
                "genpack       ETT     2", "genpack       $$T     1.3", "genpack       %T      1",
                "genpack       12      1.2", "gendensity    1.12", "genelite      0.33",
                "gennote       note.l11_drill note.l11_jens"],
        lines=["l11_start | a | hero", "l11_ice | b | hero", "l11_youth | c | hero", "l11_robot | e | hero",
               "l11_deep | d | hero", "l11_hall | g | hero", "l11_jens | bossstart | hero",
               "l11_end | bossdead | hero", "l11_champ | champion | hero", "l11_lotse | b | lotse", "l11_jens2 | bossstart | jens", "l11_jens3 | bossdead | jens", "l11_radio_k | d | kasimir", "l11_radio_h | d | hedda", "l11_radio_m | d | malin", "l11_lotse2 | bossdead | lotse"],
        hints=["h_jump | a", "h_stim | hurt", "h_champion | champion"],
        npcs=["jens | -1 -1 | jens | je1"],
        talk=["je1 | jens | -           | je1_a>je2 je1_b>je3", "je2 | jens | jens.spared | je2_a>-",
              "je3 | jens | jens.taken  | je3_a>-"]),
    "saatstelle": dict(
        head="""# Level 12: Die Saatstelle (Akt II, das Finale). Das Labor des Kollegiums in einer alten Bergbaustation auf einem
# Kometen, der der Sonne sehr nahe kommt: Hitze als Uhr, Gasfontänen als Gefahr und Sprungbrett, Eis, das unter den
# Füßen verdampft. Hier entwirft Saskia Lind die geweckten Maschinen; LOTSE findet seinen eigenen Bauplan. Danach
# stürmen die Unbedingten die Station (Jens' Peilsender) und nehmen Lind und alle Beweise mit.""",
        keys=["walltex  ice cometice", "walltex  clinic labwhite", "walltex  works cometcrust", "floortex  ice cometcrust", "foevariant holder 0.3", "name     l12.name", "bossname l12.boss", "act      act.2", "intro    l12.intro", "gravity  1.9", "space    1",
              "sky      skysaat", "fog      0.0015 0.006 0.4 0.8", "fogcolor 0.004 0.0045 0.006",
              "ambient  0.09 0.1 0.12 0.045 0.05 0.06", "walls    4.5", "star     2600 -3800 -6400 5200",
              "sundir   -0.3 -0.7 0.6", "suncolor 3.0 2.8 2.5", "crust    1", "cuts     15", "clock    300",
              "faction  collegium", "area     13", "npcafter lind bossdead", "whiteout act2done",
              "endfilm  act2", "endcard  act2.end act2end2 act2done", "next     end annabrock.txt", "gate     bossdead",
              "ambience ice", "music    saatstelle", "bossmusic boss_machine"],
        recipe=["genrooms      18", "genside       5", "gensize       10 16 9 14", "gentheme      ice works clinic ice",
                "genoutdoor    ice", "genstarttheme works", "genarenatheme clinic", "genarena      platform",
                "genfeature    )  0.8", "natives       glitch frost", "genpack       ^^^     1.6",
                "genpack       ***?    1.4", "genpack       ETT     1.4", "genpack       12      1.2",
                "gendensity    1.17", "genelite      0.33", "gennote       note.l12_blueprint note.l12_names"],
        lines=["l12_start | a | hero", "l12_tail | b | hero", "l12_loops | c | hero", "l12_heat | e | hero",
               "l12_deep | d | hero", "l12_hall | g | hero", "l12_lab | bossstart | hero", "l12_end | bossdead | hero", "l12_champ | champion | hero", "l12_cut | cutwarn | hero", "l12_lotse | b | lotse", "l12_lind2 | bossstart | lind", "l12_lind3 | bossdead | lind", "l12_radio_k | d | kasimir", "l12_radio_h | d | hedda", "l12_radio_m | d | malin", "l12_lotse2 | bossdead | lotse"],
        hints=["h_clock | a", "h_geyser | b", "h_stim | hurt", "h_champion | champion"],
        npcs=["lind | -1 -1 | lind | li1"],
        talk=["li1 | lotse | - | li1_a>li2", "li2 | lind | - | li2_a>li3", "li3 | lind | - | li3_a>li4",
              "li4 | lind | - | li4_a>li5", "li5 | lind | - | li5_a>li6", "li6 | lotse | - | li6_a>li7",
              "li7 | lotse | - | li7_a>li8", "li8 | schirm | act2done |"]),
}

for name, L in LEVELS.items():
    out = [L["head"], "#", LEGEND, "", *L["keys"], "", *L["recipe"], ""]
    if "npcs" in L:
        out += ["[npcs]", "# Name | Zeile Spalte | Aussehen | erster Knoten", *L["npcs"], "",
                "[talk]", "# Knoten | Sprecher | Ereignis | Antwort>Knoten ...", *L["talk"], ""]
    out += ["[lines]", "# Schlüssel | Auslöser | Sprecher", *L["lines"], "",
            "[hints]", "# Schlüssel | Auslöser", *L["hints"], ""]
    path = os.path.join(ROOT, "assets", "levels", name + ".txt")
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(out))
    print("written", path)

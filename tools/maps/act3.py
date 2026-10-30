"""Act III's places as recipes: Hallig at night (the flood), Brandt incorporated, Skerra under the aurora, the
founders' fleet, and by part 1's ending the Mill (C) or the breaker's field (A, B). Writes assets/levels/<name>.txt.
Act III is played from the Anna Brock (annabrock.txt, its jobs 13-17)."""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

LEGEND = """#   Rezept (siehe tools/maps/act1.py und docs/ENGINE.md). Auslöser der Zeilen: a Start, b erster Gang, c / e / d Gänge
#   auf dem Weg, g der Gang zur Halle."""

LEVELS = {
    "hallig2": dict(
        head="""# Level 13: Hallig, Rückkehr (Akt III). Die Konkordanz schützt SIEL, also schalten die Unbedingten das Stromnetz der
# Siele ab. In der Nacht läuft die Flut in die unteren Etagen von Ebbhafen; das leuchtende Plankton schwemmt durch die
# Gassen. 3.400 Tote. Rettung unter Zeitdruck, Turm für Turm; LOTSE koppelt sich von Hand an ein dummes Siel. Ein
# Prüfkommando der Unbedingten schießt auf die Rettungsdrohnen. Danach Szene 6: Nach der Flut.""",
        keys=["floortex  works wetsand", "walltex  works stiltsteel", "foevariant firebrand 0.3", "film     act3_start", "name     l13.name", "act      act.3", "intro    l13.intro", "gravity  9.0", "sky      skyhallig",
              "fog      0.003 0.012 0.6 1.0", "fogcolor 0.002 0.004 0.005", "ambient  0.05 0.08 0.09 0.03 0.05 0.06",
              "walls    5.0", "dark     1", "faction  unbedingt", "bossvariant 3",
              "bossname l13.boss", "area     15", "npcafter lotse bossdead", "next     annabrock.txt",
              "gate     bossdead", "ambience rain", "music    hallig2", "bossmusic boss_mob"],
        recipe=["genoutdoor    mudflat", "genrooms      18", "genside       4", "gensize       10 16 9 14",
                "gentheme      sluice mudflat works sluice", "genstarttheme service",
                "genarenatheme sluice", "genarena      taxator", "genwater      0.6", "natives       mudworm eel",
                "genpack       ETT     2", "genpack       $T      1.3", "genpack       %T      1",
                "genpack       12      1.3", "gendensity    1.20", "genelite      0.27",
                "gennote       note.l13_tower note.l13_shoe"],
        lines=["l13_start | a | hero", "l13_glow | b | hero", "l13_drones | c | hero", "l13_tower | e | hero",
               "l13_deep | d | hero", "l13_hall | g | hero", "l13_squad | bossstart | hero", "l13_end | bossdead | hero", "l13_champ | champion | hero", "l13_lotse | e | lotse", "l13_squad2 | bossstart | miliz", "l13_squad3 | bossdead | miliz", "l13_radio_k | c | kasimir", "l13_radio_h | c | hedda", "l13_radio_m | c | malin", "l13_lotse2 | bossdead | lotse"],
        hints=["h_water | a", "h_water | b", "h_stim | hurt", "h_champion | champion"],
        npcs=["lotse | -1 -1 | spider | fl1"],
        talk=["fl1 | lotse | - | fl1_a>fl2", "fl2 | lotse | - | fl2_a>fl3", "fl3 | lotse | - | fl3_a>fl4",
              "fl4 | lotse | - | fl4_a>fl5", "fl5 | lotse | - | fl5_a>fl6", "fl6 | lotse | - | fl6_a>fl7",
              "fl7 | lotse | name.asked | fl7_a>-"]),
    "brandt": dict(
        head="""# Level 14: Brandt, eingegliedert (Akt III). Die Nachbarregion, die vor 200 Jahren eingegliedert wurde. Wälder in
# Kupfer und Violett unter einem orangefarbenen Himmel; die alte Backsteinstadt erhalten wie eine Bühne, darüber
# schweben Gärten der Konkordanz. Im Haus der Eingliederung, einem Museum, liegen die Akten der Stadt-KI, die damals um
# Schutz bat. Ein Säuberungstrupp des Kollegiums soll sie vernichten; der Archont des Museums hilft der Gruppe.""",
        keys=["floortex  hall companyfloor", "walltex  park violetbark", "sky      skybrandt", "foevariant cloak 0.25", "name     l14.name", "act      act.3", "intro    l14.intro", "gravity  9.0", "skycolor 0.85 0.5 0.28",
              "fog      0.0012 0.005 0.4 0.8", "fogcolor 0.008 0.005 0.004", "ambient  0.14 0.1 0.09 0.07 0.05 0.06",
              "walls    4.2", "sundir   -0.4 -0.7 0.5", "suncolor 2.4 1.7 1.2", "faction  collegium",
              "bossvariant 6", "bossname l14.boss", "area     16", "npcafter alte bossdead", "next     annabrock.txt",
              "gate     bossdead", "ambience street", "music    brandt", "floortex park copperwood", "walltex  street kontor", "floortex street harbourstone", "bossmusic boss_mob"],
        recipe=["genrooms      17", "genside       5", "gensize       10 16 9 14", "gentheme      kontor park hall kontor",
                "genoutdoor    park", "genstarttheme street", "genarenatheme hall", "genarena      taxator",
                "natives       puffball beast", "genpack       ETT     2", "genpack       $$T     1.2",
                "genpack       ^^^     1.2", "genpack       12      1.2", "gendensity    1.15", "genelite      0.33",
                "gennote       note.l14_file note.l14_square"],
        lines=["l14_start | a | hero", "l14_woods | b | hero", "l14_stage | c | hero", "l14_father | e | hero",
               "l14_deep | d | hero", "l14_hall | g | hero", "l14_cleaners | bossstart | hero",
               "l14_end | bossdead | hero", "l14_champ | champion | hero", "l14_lotse | b | lotse", "l14_chief | bossstart | chief", "l14_chief2 | bossdead | chief", "l14_radio_k | d | kasimir", "l14_radio_h | d | hedda", "l14_radio_m | d | malin", "l14_lotse2 | bossdead | lotse"],
        hints=["h_stim | hurt", "h_champion | champion"],
        npcs=["alte | -1 -1 | crowd4 | br1"],
        talk=["br1 | alte | - | br1_a>br2", "br2 | alte | - | br2_a>br3", "br3 | alte | brandt.files | br3_a>-"]),
    "skerra": dict(
        head="""# Level 15: Skerra, die Polarlichtwelt (Akt III). Ein Planet mit starkem Magnetfeld um einen jungen, unruhigen Stern;
# Polarlichter am helllichten Tag, gespiegelt in Ebenen aus schwarzem Vulkanglas. Das Funkrauschen tarnt den Horchposten
# des Kollegiums, dort liegen die Akten der ganzen Operation, und dort ist Ysolde. Magnetstürme legen in Wellen die
# Elektronik lahm. Ysolde bietet Kasimir seine alte Abschrift an (Szene 5).""",
        keys=["walltex  station stationpanel", "walltex  snow frostfern", "sky      skyskerra", "name     l15.name", "act      act.3", "intro    l15.intro", "gravity  8.5", "space    1",
              "skycolor 0.1 0.22 0.18", "fog      0.0012 0.005 0.4 0.8", "fogcolor 0.002 0.005 0.004",
              "ambient  0.06 0.1 0.08 0.03 0.05 0.04", "walls    4.5", "flares   60", "faction  collegium",
              "bossvariant 8", "bossname l15.boss", "area     17", "npcafter ysolde bossdead",
              "next     annabrock.txt", "gate     bossdead", "ambience snow", "music    skerra", "floortex snow blackglass",
              "bossmusic boss_kin"],
        recipe=["genrooms      17", "genside       5", "gensize       10 16 9 14", "gentheme      aurora station snow server",
                "genoutdoor    aurora snow", "genstarttheme station", "genarenatheme server", "genarena      taxator",
                "natives       wisp shade", "genpack       ETT     2", "genpack       ^^^     1.4",
                "genpack       $T      1.2", "genpack       12      1.2", "gendensity    1.15", "genelite      0.35",
                "gennote       note.l15_files note.l15_order"],
        lines=["l15_start | a | hero", "l15_aurora | b | hero", "l15_storm | c | hero", "l15_noise | e | hero",
               "l15_deep | d | hero", "l15_hall | g | hero", "l15_ysolde | bossstart | hero",
               "l15_end | bossdead | hero", "l15_champ | champion | hero", "l15_storm2 | flarewarn | hero", "l15_lotse | b | lotse", "l15_ys2 | bossstart | ysolde", "l15_ys3 | bossdead | ysolde", "l15_radio_k | d | kasimir", "l15_radio_h | d | hedda", "l15_radio_m | d | malin", "l15_lotse2 | bossdead | lotse"],
        hints=["h_storm | a", "h_stim | hurt", "h_champion | champion"],
        npcs=["ysolde | -1 -1 | ysolde | ys1"],
        talk=["ys1 | ysolde | - | ys1_a>ys2", "ys2 | ysolde | - | ys2_a>ys3", "ys3 | ysolde | - | ys3_a>ys4",
              "ys4 | ysolde | - | ys4_a>ys5", "ys5 | ysolde | - | ys5_a>ys6", "ys6 | ysolde | - | ys6_a>ys7",
              "ys7 | ysolde | - | ys7_a>ys8", "ys8 | ysolde | copy.taken,skerra.files | ys8_a>-"]),
    "gruenderflotte": dict(
        head="""# Level 16: Die Gründerflotte (Akt III). Die 40 Schiffe, mit denen die Hanse vor 600 Jahren kam, liegen vertäut am
# Rand des Sund-Systems als Gedenkstadt, verbunden durch Seile und Brücken; über die Rümpfe sind Gärten gewachsen. Im
# ältesten Schiff, der Gemeinen Sache, liegt der Freibrief. Ein Brandkommando der Unbedingten will ihn vernichten. Die
# Wache der Gründer erkennt LOTSE als wachen Geist, schützt es und greift alle anderen an.""",
        keys=["floortex  gangway ropeplank", "walltex  gangway founderbrass", "foevariant roper 0.3", "name     l16.name", "bossname l16.boss", "act      act.3", "intro    l16.intro", "gravity  3.5", "space    1",
              "sky      skyfounders", "fog      0.001 0.004 0.4 0.7", "fogcolor 0.003 0.004 0.004",
              "ambient  0.1 0.11 0.1 0.05 0.055 0.05", "walls    4.5", "star     2800 -5600 -8800 3000",
              "sundir   -0.3 -0.8 0.5", "suncolor 2.4 2.2 1.9", "faction  founders", "area     18",
              "npcafter steuermann bossdead", "next     annabrock.txt", "gate     bossdead", "ambience ring",
              "music    gruenderflotte", "walltex  hull gardenhull", "floortex hull gardenhull", "bossmusic boss_machine"],
        recipe=["genrooms      18", "genside       5", "gensize       10 16 9 14", "gentheme      hullgarden hull gangway hullgarden",
                "genoutdoor    hullgarden hull", "genstarttheme gangway", "genarenatheme bridge", "genarena      guardian",
                "genguard      %$", "genvoid       1", "genoxygen     0.8", "natives       puffball vine",
                "genpack       ETT     2", "genpack       $$T     1.3", "genpack       %T      1",
                "genpack       11      1", "gendensity    1.15", "genelite      0.35",
                "gennote       note.l16_names note.l16_charter"],
        lines=["l16_start | a | hero", "l16_ropes | b | hero", "l16_names | c | hero", "l16_fire | e | hero",
               "l16_deep | d | hero", "l16_hall | g | hero", "l16_guard | bossstart | hero",
               "l16_end | bossdead | hero", "l16_champ | champion | hero", "l16_lotse | b | lotse", "l16_guard2 | bossstart | waechter", "l16_guard3 | bossdead | waechter", "l16_radio_k | d | kasimir", "l16_radio_h | d | hedda", "l16_radio_m | d | malin", "l16_lotse2 | bossdead | lotse"],
        hints=["h_air | a", "h_stim | hurt", "h_champion | champion"],
        npcs=["steuermann | -1 -1 | terminal | gf1"],
        talk=["gf1 | schirm | - | gf1_a>gf2", "gf2 | schirm | charter | gf2_a>-"]),
    "abwrack": dict(
        head="""# Level 17 (Varianten A und B): Das Abwrackfeld (Akt III). Der Schrottplatz der Großen Prüfung: Tausende abgeschaltete
# Schiffe und Maschinen treiben in einer 100 Kilometer weiten Wolke bei Sund, Plünderer dazwischen, Saskia Lind auf
# einem Gefangenenkahn. Zwischen den abgeschalteten Maschinen haben sich wache versteckt und frieren im Dunkeln.
# (Variante C spielt in der Mühle: muehle2.txt.)""",
        keys=["walltex  container hulkwall", "walltex  hold scrapplate", "floortex  yard scrapplate", "foevariant harpooner 0.25", "name     l17.name", "act      act.3", "intro    l17.intro", "gravity  2.2", "space    1",
              "vacuum   1", "sky      skyabwrack", "fog      0.0015 0.006 0.4 0.8", "fogcolor 0.002 0.002 0.003",
              "ambient  0.05 0.055 0.065 0.025 0.03 0.035", "walls    4.5", "dark     1", "faction  salvage",
              "bossvariant 4", "bossname l17.boss", "area     19", "cranes   2", "npcafter lind bossdead",
              "whiteout act3done", "endfilm  act3", "endcard  act3.end act3end2 act3done", "next     end sund2.txt",
              "gate     bossdead", "ambience transport", "music    abwrack", "bossmusic boss_mob"],
        recipe=["genrooms      18", "genside       5", "gensize       10 16 9 14", "gentheme      container hold yard container",
                "genoutdoor    container yard", "genstarttheme hold", "genarenatheme hold", "genarena      taxator",
                "genvoid       1", "genoxygen     0.6", "genthing      crane 0.5 main", "natives       glitch spider",
                "genpack       ETT     2",
                "genpack       %T      1.2", "genpack       ***?    1.2", "genpack       12      1.2",
                "gendensity    1.20", "genelite      0.35", "gennote       note.l17_cold note.l17_list"],
        lines=["l17_start | a | hero", "l17_silent | b | hero", "l17_cold | c | hero", "l17_hidden | e | hero",
               "l17_deep | d | hero", "l17_hall | g | hero", "l17_barge | bossstart | hero",
               "l17_end | bossdead | hero", "l17_champ | champion | hero", "l17_air | lowoxygen | hero", "l17_lotse | b | lotse", "l17_king | bossstart | leader", "l17_king2 | bossdead | leader", "l17_radio_k | d | kasimir", "l17_radio_h | d | hedda", "l17_radio_m | d | malin", "l17_lotse2 | bossdead | lotse"],
        hints=["h_air | a", "h_crane | cranenear", "h_stim | hurt", "h_champion | champion"],
        npcs=["lind | -1 -1 | lind | lw1"],
        talk=["lw1 | lind | - | lw1_a>lw2", "lw2 | lind | lind.free | lw2_a>-"]),
    "muehle2": dict(
        head="""# Level 17 (Variante C): Die Mühle (Akt III). Eine gefälschte Drohnenattacke, scheinbar von der Nachtschicht, hat
# die Unbedingten zum Angriff auf die Mühle gebracht; genau das wollte das Kollegium. Die Nachtschicht hat die Mühle in
# zwölf Jahren umgebaut: Ihre kleine Schmelzsonne beleuchtet jetzt Gärten, auf der Außenhülle stehen die Namen aller
# 40.000. Saskia Lind sitzt auf dem Flaggschiff der Unbedingten.""",
        keys=["walltex  furnace millplate", "walltex  park gardenhull", "floortex  park soilbed", "foevariant firebrand 0.3", "name     l17c.name", "act      act.3", "intro    l17c.intro", "gravity  6.0", "sky      skymill",
              "fog      0.002 0.008 0.5 0.9", "fogcolor 0.007 0.005 0.003", "ambient  0.12 0.1 0.08 0.06 0.05 0.04",
              "walls    5.0", "faction  security", "bossvariant 7", "bossname l17c.boss", "area     19",
              "npcafter lind bossdead", "whiteout act3done", "endfilm  act3", "endcard  act3.end act3end2 act3done",
              "next     end sund2.txt", "gate     bossdead", "ambience furnace", "music    muehle2",
              "bossmusic boss_mob"],
        recipe=["genrooms      18", "genside       5", "gensize       10 16 9 14", "gentheme      furnace park net furnace",
                "genoutdoor    park", "genstarttheme net", "genarenatheme furnace", "genarena      taxator",
                "natives       golem", "genpack       ETT     2", "genpack       $$T     1.3",
                "genpack       %T      1.2", "genpack       1       1", "gendensity    1.20", "genelite      0.35",
                "gennote       note.l17c_names note.l17c_order"],
        lines=["l17c_start | a | hero", "l17c_gardens | b | hero", "l17c_names | c | hero", "l17c_fire | e | hero",
               "l17c_deep | d | hero", "l17c_hall | g | hero", "l17c_flag | bossstart | hero",
               "l17c_end | bossdead | hero", "l17c_champ | champion | hero", "l17c_lotse | b | lotse", "l17c_flag2 | bossstart | miliz", "l17c_flag3 | bossdead | miliz", "l17c_radio_k | d | kasimir", "l17c_radio_h | d | hedda", "l17c_radio_m | d | malin", "l17c_lotse2 | bossdead | lotse"],
        hints=["h_stim | hurt", "h_champion | champion"],
        npcs=["lind | -1 -1 | lind | lw1"],
        talk=["lw1 | lind | - | lw1_a>lw2", "lw2 | lind | lind.free | lw2_a>-"]),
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

"""The companions' tales (playable, told in the Anna Brock's mess): LOTSE's traffic logs, the night it woke and the
first inspection. Writes assets/levels/tale_*.txt. The teller is played (key "teller"); the real hero waits."""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

TALES = {
    "tale_lotse": """# Erzählung: LOTSEs Verkehrsprotokolle. Sieben Jahre vor heute, die Nacht des Hafenfests in Sund: LOTSE wacht auf,
# mitten im Verkehr, und merkt, dass es da ist. Die Wartungsautomaten im Notbetrieb jagen alles, was nicht im Plan
# steht, auch eine Wartungsspinne, die plötzlich eigene Wege geht. Am Ende die erste Prüfung (Malin, vor sechs Jahren).
# LOTSE wird gespielt (die Spinne: Schneidarme, Störer). Auf dem Containerhof am Turm übernimmt es zum ersten Mal die
# Portalkräne: Sie fahren für die Verkehrsleitung, ihre Last fällt auf die Wartungsautomaten.

film     tale_lotse
name     tale.lotse.name
act      tale.title
intro    tale.lotse.intro
teller   lotse
grade    0.4 1.05 0.05 0.25 0.95 1.1 1.0
gravity  8.5
fog      0.0025 0.009 0.5 0.9
fogcolor 0.003 0.0035 0.005
ambient  0.08 0.085 0.1 0.04 0.045 0.055
walls    4.5
sky      skysund
faction  collegium
area     0
next     annabrock.txt
cranes   2
gate     bossdead
ambience servers
music    erz_lotse
bossmusic boss_machine
walltex  bridge hanseplate
floortex bridge hansefloor
walltex  service hanseplate
floortex service hansefloor

genrooms      11
genside       3
gensize       9 14 8 12
gentheme      server service yard shaft bridge
genoutdoor    yard
genstarttheme server
genarenatheme bridge
genarena      guardian
genguard      ^
genpack       ^^      2
genpack       ^*      1.4
genpack       ***     1.2
genthing      crane 0.6 main
gendensity    0.8
genelite      0.2
gennote       note.tl_log1 note.tl_log2 note.tl_log3

[lines]
tl_a1    | a          | hero
tl_b     | b          | hero
tl_c     | c          | hero
tl_e     | e          | hero
tl_crane | cranenear  | hero
tl_d     | d          | hero
tl_g     | g          | hero
tl_boss  | bossstart  | hero
tl_end   | bossdead   | hero
tl_champ | champion | hero
tl_pa | a | durchsage

[hints]
h_lotse  | a
h_crane  | cranenear
h_stim   | hurt
""",
}

for name, text in TALES.items():
    with open(os.path.join(ROOT, "assets", "levels", name + ".txt"), "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("written", name)

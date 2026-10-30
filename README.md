# DARK CONCORDANCE II – SCHUTZPFLICHT

The second part of the dark space-opera action RPG in the manner of *Baldur's Gate: Dark Alliance*. 18 years after
the Harvest in the Fringe the Concordance turns to the Hanse of the Free Ports: fourteen rich, proud star systems
whose law says that no machine may be awake. An inspector who shuts awake machines down finds one that hid from her
for years, and finds out that someone wakes such machines on purpose: every awake mind that asks for protection is
the Concordance's reason to come.

- Story outline (the user's): [docs/STORY.md](docs/STORY.md)
- Production plan, places, mechanics, state: [docs/PLAN.md](docs/PLAN.md)
- The engine (part 1's README: every level key, every system): [docs/ENGINE.md](docs/ENGINE.md)

## State: 1.0.0 (30.10.2026)

The whole story plays through (see `docs/PLAN.md`): prologue, Sund, Acts I-IV, the Anna Brock, four tales, the
Hansetag and four endings; German and English, voiced, with films and music; balanced on Leicht, Normal and Schwer
against part 1 (`docs/ENGINE.md`, "Balance"); part 1's inventory, second weapon and Steam Deck work taken over. Two at
one screen (a second pad), one life (hardcore), a daily challenge in the Depths, `legacy.txt` for a part 3, the play
log's frame rates and the colour maps as DXT1 (`docs/ENGINE.md`, "The idea list").
The repository is a clone of part 1 (`G:\Tools\Games\SpaceOpera`, remote `teil1`); target, namespace and file names
are part 1's, so engine fixes cherry-pick between the two.

## Build and run

    .\build.ps1                       # Release, the game in bin\msvc
    bin\msvc\SpaceOpera.exe           # the title menu
    .\Deploy\build_release.ps1        # dist\DarkConcordance2-<version>-windows-x64.zip and, through WSL, the Linux archive

Tests (silent, the autopilot plays):

    bin\msvc\SpaceOpera.exe --level lotsenturm.txt --hero hedda --autoplay --report --shot work\x.png --warm 900 --silent
    py -3 tools\run_levels.py work\runs.txt lotsenturm:kasimir:2 archiv:malin:10
    py -3 tools\run_campaign.py work\campaign.txt kasimir:normal:0 hedda:normal:0 malin:normal:0   # hero:difficulty:seed
    py -3 tools\run_campaign.py work\coop.txt hedda:normal:0:coop=malin malin:normal:0:flags=hardcore   # :extras
    py -3 tools\make_dds.py           # the colour and ORM maps as DXT1 (the release script does it too)
    py -3 tools\check_texts.py        # every key a level names has a German and an English text

Written levels are carved by `tools/maps/*.py` (with `tools/mapkit.py`); Act I's places are recipes in
`tools/maps/act1.py`. Portraits: `tools/make_portraits.py` (FLUX.2 locally); bodies: `tools/make_heroes.py` (MPFB in
Blender); voices: `tools/make_voices.py` (Qwen3-TTS locally).

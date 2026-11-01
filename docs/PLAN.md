# Production plan: DARK CONCORDANCE II – SCHUTZPFLICHT

The second part follows the user's story outline (`docs/STORY.md`, 28.10.2026): a prologue told from three sides, four
acts, 22 playable places, two hubs (the free port of Sund, the coaster *Anna Brock*), four endings. It is built on
part 1's engine and keeps everything part 1 learnt (see "What comes over from part 1"); only the content is new.

The repository is a clone of part 1 (`G:\Tools\Games\DarkConcordance`, remote `teil1`): the CMake target, the namespace
`spaceopera` and the file names stay, so fixes travel between the two with `git cherry-pick`. Part 1's levels, texts,
voices and films are gone from the tree (they are in the history); its engine reference is `docs/ENGINE.md` (part 1's
README: every level key, every system) and its plan `docs/PLAN-TEIL1.md`.

## What comes over from part 1

Everything that is not content, unchanged:

- Engine: forward PBR with fog, bloom and shadows; frustum culling (draw calls were the Steam Deck's cost); quality
  levels low/middle/high, `SteamDeck=1` -> 1280x800 low; GPU skinning with Quaternius' clips; MPFB people (heroes,
  NPCs, crowds) with garments; cut-away walls; decals, wall kits, show pieces, breakables (LevelDress).
- Play: Dark Alliance's combat with auto-aim (mouse aim on the PC, the right stick turns the camera), dodge roll for
  all, champions with gifts, leaders and escorts, families of creatures per place in three tiers, damage kinds and
  resistances, ailments, tactics (flanking, cover, ledges), anomalies, the Depths with tiers.
- RPG: items in five rarities on ten sci-fi slots, sockets and modules, sets, uniques with powers, the workshop
  (reroll, upgrade), the sealed crates, the shared stash, the loot filter; skills; hero levels; New Game+, Nightmare,
  carrying a finished hero into a new run.
- Levels: written ASCII maps and generated ones (LevelGen recipes), every level key of part 1 (see `docs/ENGINE.md`).
- Story tools: talks with nodes and conditions (`?flag`, `?!flag`, `&`), events, opening cards, films (AV1/dav1d),
  epilogue cards read by a narrator, the companions at the hub's tables and their playable tales, journal, codex and
  awards, the hidden death counter that people remember.
- Comfort: four save slots, capsule saves, display and control options (bindings, glyphs per device, subtitles size,
  colour vision, shake, HUD scale, minimap), rumble, photo mode, crash reports with the play log, the player's folder.
- Production: German and English everywhere (keys only in code and levels), voices with Qwen3-TTS (designed per figure
  and language, then cloned, checked with Whisper), music from the AudioGenerator (calm/tense layers + fight piece per
  place, boss and stinger pieces), ambiences, FLUX.2 pictures locally, LTX-2.3 films, the manual built from the
  sources, release packages for Windows and Linux, the autopilot and the campaign test.
- Lessons: generated levels need the autopilot's test with every hero; check what is heard and seen, not just numbers;
  people must flee and hide in fights; FLUX needs "fictional patches", "spacecraft in deep space, no water"; the
  autopilot's stalls are often real level bugs.

Local generation only (FLUX.2, Qwen3-TTS, ACE-Step, LTX-2.3); cloud models only after asking the user.

## The heroes on part 1's archetypes

| Hero | Archetype (part 1) | Weapon and ways | New |
|---|---|---|---|
| **Hedda Brock**, the stevedore | melee (Dorra) | hydraulic grabbers in a loading exoskeleton: three blows, the third a slam; braces in the harness (block); throws a cargo crate (special, a blast) | a magnet hook that pulls a foe in (skill), the crate instead of bolts |
| **Kasimir Thal**, the defector | ranged (Corvin) | precision rifle with guided rounds (auto-aim curves a little round cover) | sticky mines (skill), jump jets (the dodge becomes a short jet jump over gaps) |
| **Malin Esser**, the inspector | technique (Ione) | the probe: data harpoons that isolate a machine; machines hit long enough freeze (counted) or are taken over; two old measuring drones fire small arcs | the jam net (screen), the probe test as a small game with machines (questions, pressure test, a percentage that is often wrong) |
| **LOTSE**, Sund's traffic control | drone (Unzu) | a maintenance spider: takes over harbour machines (cranes, bulkheads, tugs, turrets), cutting arms | playable from the end of Act I; never told whether it is awake |

Hero keys in texts and files: `hedda`, `kasimir`, `malin`, `lotse` (lines `<key>.<hero>`, portraits, models).

## The story's mechanics

| Mechanic | How |
|---|---|
| Part 1's ending | read from part 1's saves (`%APPDATA%/DarkConcordance/save*.txt`, the flags `end.a/b/c`); without one, a Saum emigrant in the „Letzte Schicht" tells how it went and the player picks with three answers. The variant is the flag `var.a`, `var.b` or `var.c`; levels, talks and NPCs ask for it |
| The probe | `probe` talk event: the inspection's four steps as a talk with a machine (separation, architecture, behaviour, pressure), the percentage shown; the machine's own answers decide it, not the truth |
| Freezing | machines frozen by Malin's probe are counted (`frozen` in the progress); at the end a memorial wall shows a plaque per frozen machine with its last words |
| What do you call it? | answers set `name.ding`, `name.es`, `name.er`, `name.sie`, `name.lotse`; people react via `?flag`; after scene 6 LOTSE says a wish, respecting it counts to its trust (`trust.lotse`) |
| The gifts | in the hubs the Concordance offers healing, gear, repairs for nothing (`gift` talk event, counted); Kasimir comments, Hedda and the Hanse remember |
| The Losrat | people met on the way (Hallig, Lohe, Brise, Kehr) sit among the 101; how one treated them shifts their votes; Hedda's vote comes last |
| Endings | LOTSE's choice (submit, withdraw, ask the Hanse for citizenship) x Hedda's vote (accession, wall, charter) -> endings 1-4 with their variants (STORY.md table), epilogue cards per figure |
| The companions' tales | after each act in the *Anna Brock*'s mess, playable: Malin's notebook (an old inspection), Hedda's harbour song (her grandfather's strike), Kasimir's letters to Ebba (the patrol ship of part 1's prologue, seen through his scope), LOTSE's traffic logs (seven years of hiding) |

## Places

Every place has a wonder, a wound and its own mechanic (STORY.md has the full text). Level files in
`assets/levels`, texts in `assets/text/<lang>/<level>.txt`.

| # | Place (file) | Mechanic | Boss | State |
|---|---|---|---|---|
| 0a | Prologue: the tower (`p_turm`) | Malin: the fourth inspection as a talk, the alarm, the dome; the probe's tutorial on clearing drones | – | written map, talk (scene 1), autopilot ok |
| 0b | Prologue: clamp nine (`p_klammer`) | Hedda: clearing drones of protocol 7 drive her gang off the clamp, the hand release | – | written map, autopilot ok |
| 0c | Prologue: the *Gesine Hartmann* (`p_frachter`) | Kasimir: the drive fails, the ship tumbles (gravity tilts), damage control seals people in | – | written map, thrust, autopilot ok |
| H1 | Hub: free port Sund (`sund`) | the ring, markets, flags, the Prüfstelle, the „Letzte Schicht" with the board, Ottla and Kiri from part 1, the gifts | – | written map, Ottla asks for part 1's ending, Ione by variant, gifts, jobs 1-5 |
| 1 | Der Lotsenturm (`lotsenturm`) | data halls and cable shafts; traffic consoles: ships rerouted by hand against a clock | Kollegium recovery team in camouflage suits | recipe, autopilot ok (all heroes) |
| 2 | Die Speicherstadt (`speicherstadt`) | weightless container canyons, rails and handholds, gantry cranes as hazard and tool | gantry crane no. 4 | recipe (low g, void, movers), autopilot ok |
| 3 | Die Halle der Schauerleute (`schauerhalle`) | fighting in a crowd: hitting bystanders feeds the riot | a militia enforcer walker | recipe (crowd), autopilot ok |
| 4 | Das Spiegelfeld (`spiegelfeld`) | mirror foil, burning light columns, mirrors turned onto foes | the burning lens | recipe (vacuum, flares, lance), autopilot ok |
| 5 | Das Archiv der Abgeschalteten (`archiv`) | cold, racks of frozen minds (every miss can hit one), scene 2 | Fenja Roloff and the archive's defences | recipe (cold), scene 2, act end, autopilot ok |
| H2 | Hub: the *Anna Brock* (`annabrock`) | mess, workshop, galley; LOTSE flies; the tales | – | written map, LOTSE names (ding/es/LOTSE), jobs 6-17, Kiri, trader |
| 6 | Hallig, the tidal world (`hallig`) | the tide as the clock: mudflats at ebb, climbing or drowning at flood | the dyke breaker | recipe (water), SIEL talk, autopilot ok |
| 7 | Tamar under two suns (`tamar`) | low gravity, crystal towers to topple, heat in the blue sun, cold in shadow; the seed's choice | Kollegium relay post | recipe (climate), the seed's choice, autopilot ok |
| 8 | Brise, the floaters (`brise`) | living swaying rafts, wind, a fall into the haze is death; ZÄHLER | the harvest company's slaughter ship | recipe (wind, clouds, bell), ZÄHLER, autopilot ok |
| 9 | Lohe, the sulphur moon (`lohe`) | lava, sulphur rain, radiation as a clock, a lava sled | Inspector Oltmanns' raid | recipe (lava, dose), Corvin, autopilot ok |
| 10 | Das Geschenk (`geschenk`) | a break-in where nobody can be hurt: holding drones carry intruders out | *Gewaltlos Bis Zum Schluss* as a drone swarm | recipe (swarm), scene 4 (Merle), autopilot ok |
| 11 | Ringstadt Kehr (`kehr`) | tumbling ring ice, militia; Jens can be spared | Jens Brock in a shutdown exoskeleton | recipe (ice, movers), Jens spared or taken, autopilot ok |
| 12 | Die Saatstelle (`saatstelle`) | the comet falls sunward: heat clock, gas fountains as hazard and springboard | the lab's automatons; Lind surrenders | recipe (crust, clock, geysers), scene 3, act end, autopilot ok |
| 13 | Hallig, the return (`hallig2`) | the flood at night: rescue tower by tower against the clock, LOTSE holds a sluice | an Unbedingte squad | recipe (water, dark, pressure), scene 6 |
| 14 | Brandt, incorporated (`brandt`) | copper and violet woods; nobody dies here but the group can | the Kollegium's cleaners; *Wir Erinnern Für Euch* helps | recipe, the old woman |
| 15 | Skerra, the aurora world (`skerra`) | magnetic storms in waves: drones fall, LOTSE hides in shielded boxes | Ysolde's team (by variant) | recipe (flares), scene 5 (the copy) |
| 16 | Die Gründerflotte (`gruenderflotte`) | ropes and bridges between 40 ships, gardens on the hulls | the founders' guard (protects LOTSE) | recipe (void, oxygen), the charter |
| 17 | Die Mühle (C, `muehle2`) or das Abwrackfeld (A, B, `abwrack`) | by variant | flagship / prison barge and looters | two recipes by variant, Lind freed, act end |
| 18 | Sund in the emergency (`sund2`) | the ring dark and lit like a chessboard; probe arches at checkpoints: LOTSE must stay unseen | a checkpoint with a probe arch | recipe (crowd) |
| 19 | Die Prüfstelle (`pruefstelle`) | guards, dead technology, doors cranked by hand | Inspector Oltmanns with the heavy shutdown device | recipe, Tiedemann arrested or speaking |
| 20 | Das Archiv, the return (`archiv2`) | charges to defuse, the Kollegium's waking machine, two sides at once; Jens helps if spared | *Kein Grund Zur Sorge* in a heavy drone body | recipe (cold), plaque no. 1 |
| 21 | Der Schütting (`schuetting`) | holding the house while the Losrat sits; Hedda sits in it | Jens or a swarm of camouflaged drones | recipe (swarm, crowd, pressure), Jens by flag |
| 22 | Der Hansetag (`hansetag`) | no fight: testimony, the turn, LOTSE's choice, Hedda's vote -> the ending | – | written hall, scene 7, the vote, four endings, epilogue cards |

## State after the first night (29.10.2026)

The whole story can be played through: the prologue's three sides (with the harbour view under the tower's dome), the
hero's choice, Sund (blocks, alleys, stalls, pennants of the fourteen ports, Ottla asks for part 1's ending, Ilka on
the board in variant A, Ione by variant, the gift stall), Acts I-IV with their places as recipes (the engine's
mechanics per world), the Anna Brock as the hub of Acts II and III (LOTSE's naming, its wish, the jobs, LOTSE's tale),
the scenes 1-7 of the outline as talks, Malin's probe tests (SIEL 91 %, COUNTER 23 %), the Gift where nobody dies
(the drones carry you out), the dockers' hall where hitting the crowd brings more militia, the archive's racks
counted for the epilogue, the Hansetag's vote, LOTSE's choice by its trust, Kasimir's copy, four endings with their
epilogue cards. German and English for every key (`tools/check_texts.py`, `tools/check_dupes.py`).

Campaign test (all three heroes, Normal, `tools/run_campaign.py`): every place finishes, no stalls; autopilot 84-142
minutes for the whole game (about 4-7 hours of play), few deaths (Acts II-IV too easy for the autopilot, as in part 1).

Made locally: portraits for the cast (FLUX.2; those with a sea harbour painted again), MPFB bodies for the three heroes
and the first people, voices for the prologue, Sund and Act I (Qwen3-TTS; Acts II-IV queued), music cues for every
place (ACE-Step), the Hanse's surfaces (FLUX.2, assigned per level), the prologue's opening film (queued).

Later the same night: the places and the heroes got more of their own. The Hallig tide as a clock (`flares` + `tide`:
a warning with a countdown, then the breakers wash over the open decks of the stilt towers for six seconds, spray
and a blue-green light; under a roof or against a wall one is safe); probe arches at Sund's checkpoints and in the
Prüfstelle (`arches` + `genthing arch <rate> door`: an arch in the way into a room, whoever walks through sets off the
alarm and a militia squad comes, Malin fools them). The crystals of Tamar ring when they break: what stands near is shaken and dazed. Kasimir's guided fire (no spread, round any shield) and sticky
mine (it lies where it lands until an enemy comes near), Hedda's magnet hooks (the upset blow first pulls in what
stands just outside its ring). Guardians' and leaders' "shielded" gift smaller and slower (a ranged hero who has to
cool down never got through it: Kasimir stuck at the Schütting). The bosses by their own names on the bar (machines
too) and in the codex; the codex, the awards, the 70 uniques and the 8 sets with Hanse lore; the foot soldiers named
by faction (militia, Collegium agents, mercenaries, Prüfstelle guards); part 1's variant names, the shop and the
workshop, the place gauges, the machine bosses' parts, the epilogue's heads and the crowd's calls (new for Sund)
back in the texts. The manual (DE/EN, `tools/manual`, PDF in `docs/manual`) and the player's readme for part 2.

Campaign test after all of it (`work/campaign_full4.txt`): 3 x 25 stations finish, no stalls, 0-7 deaths a place.

The morning after (29.10.2026): the living rafts of Brise, the lava sleds of Lohe (Lohe's rooms now stand in a lava
sea, `genvoid`), the gantry cranes of the Speicherstadt and the breakers' yard (Hedda's by name), all in
`src/GameRides.cpp`. Test runs: `work/rides_runs.txt`, `work/rides_runs2.txt`.

Films for the act ends (`endfilm act1..act3` after the whiteout, then the end card with act2end2 / act3end2) and for
the four endings (`end_1..end_4`, before the epilogue cards), five shots each in `tools/films.json`, lines in
films.txt, a voice for the steersman; six music cues added. Generated after the voices (gpu_queue 9).

Part 1's fixes of the same morning came over (aded83a): people's gaits, the shield by IK, meshes over 65,535
vertices thinned (Hedda's Helios armour too, rebuilt), large figures' stride, the arena bull.

While the GPU made the voices: the gaps against the outline closed without the GPU. Malin freezes the machines she
brings down instead of breaking them (a memory block stays, a plaque is counted), and the epilogue gets the memorial
wall (`epi.t.wall`, the plaques listed from no. 2301 with their last words) and the cards for SIEL and COUNTER per
ending. LOTSE takes over the gantry cranes like Hedda; its tale got a container yard with two cranes and a log line.
Brise as the outline wants it: COUNTER "helps or stays out, depending on how the group treats the herds". The
company's harvest winches stand at the decks' edges (`winches 5`); cut loose by half or more, COUNTER's drones take
over the slaughter ship's machines when its fight begins and cut into the ship; COUNTER greets the group for it, and
an airship pilot from Brise votes in the Losrat by it (charter or wall).
Two more of the outline's mechanics: the Prüfstelle's doors are cranked open by hand (`cranks 1`), and in the
archive's return the Unconditionals' charges run on fuses that must be stilled in time; Jens, if spared, has stilled
a third of them from the far rows; the archive comes through whole or scarred (an epilogue card). In the mirror field
steering mirrors turn the next beams onto the enemies (`mirrors 4`). The autopilot works winches, charges and
mirrors near its way. Tested once each with the autopilot (`work/new_mechanics_runs*.txt`).

The expansion (29.10.2026, the user: a sequel should be a little bigger than part 1): 15 films with 126 shots
(part 1: 13 and 103), the eight from before grown (prologue 12 shots, act ends 10, endings 8) and seven new ones (the
starts of Acts II-IV, the four tales), the figures in the scripts as their portraits show them (LOTSE the dog-sized
yellow and white spider), a music cue for each new film; 462 lines in the levels (part 1: 388): each place a
champion line, a companion on the radio (each hero hears one of the other two, written "-" for the rest), the bosses
in their own voices at the start and the end (new voices: Fenja, Oltmanns, the salvage leader, the militia, the Dyke
Breaker, the crane hacker, the founders' guard, the irrigation computer), LOTSE after each fight from Act II on,
announcements, lines for the mechanics; the heroes' own words where the base line was Malin's or two of three had
theirs; conversations: three new topics per companion on the Anna Brock and two for LOTSE, three per companion in
Sund, Ottla, Kiri and the envoy (talk text 1.16 times part 1's). Voices and films come out of gpu_queue 11.
The music grew too (90 pieces planned, part 1: 85): part 2's own stingers and epilogue instead of part 1's, six kinds
of boss fight (machines, militia, people one knows, the gentle fight in the Gift, the finale, the harbour) instead of
one piece for all 26 bosses, the four tales, the Mill, the Depths and two sides of the prologue their own pieces, Sund
and the Anna Brock a second piece later in the story (`musicafter`), a piece for each new film; the epilogue now
preloads part 2's endings (it asked for part 1's end_a..c).
The music as a dark space opera (the user: it must fit a dark space opera with exotic places and follow what
happens): the global style without the harbour folk that coloured every world; the accordion only as the free
harbours' voice (Sund, the dockers' hall, the Anna Brock, the title, the epilogue, Hedda's tale, two endings); each
world its own exotic colour (throat choir and bioluminescent synths on Hallig, bowed glass under two suns on Tamar,
alien flutes over the clouds of Brise, ritual frame drums on Lohe, theremin and radio static under Skerra's aurora,
groaning hulls in the breakers' yard). Dynamic: every place in three layers (calm, an enemy close, two), every fight
in two (the fight, from seven enemies close or near death its fiercest), bosses in two (fight, rage at half health or
near death), a stinger when the first champion steps out. All 91 pieces are made again (the global style changed).

Not yet: balance after the user's play, Sund's photo views for the manual's cover.

## The second expansion: enemies, places, materials (29.10.2026)

The user asked whether part 2 has enough new enemies and places. It had not: the stories, films, voices and music
grew, but the fights and the rooms were part 1's. The same 16 foot soldiers and 13 creature families (part 2's worlds
borrowed crabs, eels, magma crawlers and crystals), the bosses part 1's eight frames under new names, the same 30 room
themes, `LevelDress` unchanged line for line; 13 materials of its own with one variant each (part 1: three), the
mudflat painted and never laid, 11 of 33 places without a material of their own. What comes now:

**Creature families** (`GameFamilies.cpp`, three tiers each, codex, names DE/EN), one for each new world:

| Family | World | How it fights | Weak / tough |
|---|---|---|---|
| `mudworm` (Wattwurm) | Hallig | burrows: a mound of mud that cannot be hit runs at the hero, the worm comes up beside the hero and bites, whips for a few seconds, dives again; the grown ones pull | shock / kinetic |
| `prism` (Prismenfalter) | Tamar, Malin's tale | a glass moth that gathers sunlight: its beam shows as a thin line, then burns along it | kinetic / heat |
| `skyray` (Wolkenrochen) | Brise | glides in circles high up, its shadow marks the dive, then a swoop through the hero and up again | heat / shock |
| `brimstone` (Schwefelkröte) | Lohe | hops and lobs sulphur that leaves corroding pools | kinetic / acid |
| `wisp` (Polarlichtfunke) | Skerra | drifts in twos and threes; the arcs between them hurt whoever crosses; slow orbs; dies in a shock ring | kinetic / shock |
| `puffball` (Sporenbovist) | Gründerflotte, Brandt | rooted; puffs a corroding spore cloud when the hero comes close, spits spores from afar, bursts when it dies | heat / acid |

**Foot soldiers**, eight new kinds (variants of the engine's kinds, a map symbol each, codex, hints):

| Kind | Faction, places | What it does |
|---|---|---|
| holding drone (Haltedrohne) | Collegium: the Gift, the archive's return, the Saatstelle | grips the hero and drags them slowly off; hits or a dodge break the grip; it hurts nobody |
| cloaked agent (Tarnanzug) | Collegium: Lotsenturm, mirror field, Schütting, Kasimir's tale | a shimmer until five metres or a hit; the first blow from the cloak hurts twice |
| mirror shield (Spiegelschild) | Collegium: mirror field, the archive's return | its shield throws shots back from the front; go round it |
| net thrower (Netzwerfer) | militia: the dockers' hall, Kehr, Sund in the emergency, Hallig | a weighted net: the hero crawls for two seconds (a dodge frees them sooner) |
| shutdown agent (Abschalter) | Prüfstelle guards: Prüfstelle, Sund in the emergency, the archive, Lohe | a blue pulse after a long tell; hit, the hero's skills go dark for four seconds |
| harpooner (Harpunier) | the harvest company: Brise, the breakers' yard | a harpoon on a line pulls the hero in, then the gaff |
| fire thrower (Brandstifter) | the Unconditionals: Hallig's return, the Mill, Brandt | lobs bottles that leave burning ground |
| rope dropper (Seilspringer) | the founders' guard: Gründerflotte, Speicherstadt | waits out of sight above and drops on a rope, the landing a blow all round |

**Factions in their own colours**: the militia (patched blue-grey, orange armbands), the harvest company (oilskin
yellow-green), the Unconditionals (black, white paint), the founders' guard (verdigris and brass), the salvagers
(patched hazard yellow); the places' `faction` set by who fights there.

**Bosses in their own bodies** (the frame's ways, their own looks, their own blow, their own help):
the Dyke Breaker (Hallig: mud-black walker in Hallig's turquoise, a pile driver; its stomp sends a surge of water),
Jens Brock in the shutdown exoskeleton (Kehr, the Schütting: the shutdown pulse at each stage), Inspector Oltmanns
with the heavy shutdown device (Lohe, Prüfstelle: a growing ring that shuts the hero's skills), the militia's
enforcer walker (the dockers' hall: plates in militia colours, a net cannon), Fenja Roloff (the archive: a frost-blue
archive frame whose slam freezes the ground).

**Places**: eight new room themes with their own clutter, floor things, things that break, show pieces, wall kits
and crowns (`Level.cpp`, `LevelDress.cpp`), each with its walls and floors:

| Theme | World | What stands there |
|---|---|---|
| `mudflat` | Hallig | wet mud, tidal pools glowing blue-green, stakes and beacon poles, a wrecked boat, mussel beds; dyke stone |
| `sluice` | Hallig | sluice gates, pump houses, stilt sheds, tarred timber and turquoise steel |
| `crystalwood` | Tamar | towers of glass, shards, light in two colours |
| `raft` | Brise | the rafts' living weave, rigging, gas bladders, rope coils, the company's hooks |
| `sulphur` | Lohe | sulphur in yellow, red and green, smoking vents, crystals, mining sleds |
| `aurora` | Skerra | black glass, magnetic masts with coils, shielded boxes, instrument huts |
| `hullgarden` | Gründerflotte | beds of earth on hull plates, greenhouses, verdigris, rope bridges |
| `kontor` | the Hanse (Sund, Brandt, the dockers' hall, the Schütting) | merchant houses, market stalls with awnings, the fourteen ports' flags, painted containers in ochre, turquoise and copper |

**Materials** (FLUX.2 locally after the films): a wall and a floor for each new theme (dyke stone, the mudflat,
tarred timber, glass cliff, bladder, raft weave, sulphur rock, instrument hut, earth bed), and the places without
their own: the archive (cold brass racks), Kehr (glittering ring ice, the ring's plates), the Prüfstelle (white
inspection tiles with gold seams), the Saatstelle (comet crust), the Depths (keel rust), the breakers' yard (scrap
plate), Kasimir's warship (white hull); two variants of every part 2 material (`tools/make_dress.py`), decals of the
Hanse (port crests, chalk prices, nets, guild signs; no lettering).

Order: the plan; the families; the foot soldiers and factions; the bosses; the themes and their dressing; the levels
told what to use, texts DE/EN, codex, manual; built and run once. The GPU's part (materials, variants, decals) and the
autopilot's test of every changed place after the films (a game would stop them).

Done the same evening (code, levels, texts; built without warnings, `docs/ENGINE.md` "The second expansion"): the six
families, the eight foot soldiers by `foevariant` in 20 places, the factions' colours (Hallig and its return the
Unconditionals', Brise the harvest company's, the founders' fleet the founders' guard's, the breakers' yard the
salvagers'), the five frames (Hallig, Kehr, Lohe and the Prüfstelle, the dockers' hall, the archive), the eight themes
in Hallig, Hallig's return, Tamar, Brise, Lohe, Skerra, the founders' fleet, Brandt, Sund in the emergency, the
dockers' hall and the Schütting; 17 new materials and two variants of each part 2 material queued for FLUX after the
films; 137 texts (names, codex). Not yet: painted, played by the autopilot.

Second round (the user: 17 materials are few for places this different): a sky for every world (all 26 places had
shown part 1's nebula or a plain colour), 25 more walls and floors for the places' other themes, two variants each,
20 decals of the new worlds. Also the films went through for part 1's errors: 22 shots showed sea harbours, yachts, a
naval warship, a road with cars, real flags and arms or branded drones; the style's "busy space harbour" brought the
water into every window (FLUX does not heed "no water"), so the style and the shots now say what to show (starships
with engines in docking rings, the black of space, invented emblems). Queues 14-16 paint them again.

Balance (30.10.2026, the user: play every difficulty until it is right; `docs/ENGINE.md` "Balance"): eight rounds of
the campaign test, the last ones over several seeds (`--runseed`, since one run's dice decide too much). Part 2 was
easier than part 1 at first but for one wall (the mud worm in Hallig); now Leicht, Normal and Schwer die about as
often as part 1's heroes, the early places on Schwer no longer walls (the dockers' hall, Hallig, the archive), the
net throwers no longer chain their nets and Fenja's frost no longer holds a fighter at her feet.

Before the release (30.10.2026, the user: fix the open points, then prepare the release): the autopilot dodges the
bosses' stomps and no longer stalls (four causes found and fixed, `docs/ENGINE.md` "Before the release"); Whisper's
41 flagged takes were all false alarms, its check knows names and numbers now; part 2's own icon; version 1.0.0;
`Deploy/build_release.ps1` packs Windows and, through WSL, Linux (its build directory apart from part 1's).

The idea list (30.10.2026, the user: all of it but more subtitle languages; `docs/ENGINE.md` "The idea list"): the
play log keeps each place's loading time and frame rates (for the play test on the Deck); one life (hardcore) with the
fallen on later epilogues' memorial wall; a daily challenge in the Depths; `legacy.txt` with the ending and the great
choices for a part 3; two at one screen (a second pad, one of the other heroes beside the first); the colour and ORM
maps as DXT1 (an eighth of the graphics memory, the packages smaller); no missing files in the log and no GCC warning;
each package started once by the release script. Part 2's fixes went to part 1 too (the autopilot, the bosses' help at
their height, the voice check, the play log's performance, the Quaternius references, the GCC warnings). Found on the
way: stims past the belt's limit (walked over), fixed in both; the autopilot jumping into Lohe's lava, fixed in both.
Open, the user's to decide after the play test: a new game+ on Albtraum is easy (0 deaths in three runs).

## Order of work

1. Repository, identity, this plan, part 1's content out, the heroes renamed in code (done 29.10.2026 night).
2. Portraits of the cast (FLUX.2, `tools/make_portraits.py`), hero texts, the hero choice with four heroes.
3. Part 1's ending read from its saves; the variant choice in the bar without one.
4. The prologue's three sides, the hub Sund, Act I (levels 1-5) with their mechanics, LOTSE playable.
5. The heroes' new ways (crate, magnet hook, sticky mines, jump jets, harpoons, freezing, jam net, the spider).
6. The probe as a small game, the naming, the gifts.
7. Act II (hub *Anna Brock*, levels 6-12), Act III (13-17), Act IV (18-22), the endings and the epilogue.
8. Music per place, ambiences, voices, films, textures for the colourful Hanse, the manual, the release.

## Look

The Hanse is rich and colourful (STORY.md, "Optik"): markets, flags of the 14 ports, painted containers (ochre from
Lohe, turquoise from Hallig, copper from Brandt), double shadows under two suns, sulphur fields in yellow, red and
green, glowing tides, aurorae round the clock, glittering ring ice. The darkness is in the decisions, not the light:
exposure and ambient brighter than part 1's places, more saturated surfaces, sky colours per place.

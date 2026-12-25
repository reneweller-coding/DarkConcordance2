# DARK CONCORDANCE

A dark space opera action RPG in the manner of *Baldur's Gate: Dark Alliance*: three-quarter camera, gamepad,
ranged combat aimed as in *Fallout: Brotherhood of Steel*, pools of light in the dark. The story is the user's outline;
the repository keeps the working name SpaceOpera. The production plan is in [docs/PLAN.md](docs/PLAN.md).

## Starting the game

„Spiel starten“ asks who you are: **Dorra Vask** (melee: ram hammer, shield, blast bolts) or **Corvin Aske**
(ranged: the Gauss rifle); Ione follows later. The game begins with the prologue, wakes up on Station Velm (the hub)
and goes down to level 1 from there, back to Velm after it; hero, scrap, stims, upgrades and what has happened go along
and are saved at each level's start („Fortsetzen“ in the title menu) in the player's folder: `%APPDATA%\DarkConcordance`
on Windows, `$XDG_DATA_HOME/DarkConcordance` or `~/.local/share/DarkConcordance` on Linux (what the working name's
folder `SpaceOpera` held comes over once, whole; the save, the settings, the journal,
the stash and the play log; what lay beside the program before moves there once). Every file there is written whole
or not at all (into a `.tmp`, then over the old one, which stays as `.bak` and is read if the file is broken).
**Four saves:** „Neues Spiel“ asks where to save (the first free place is offered; a used one is overwritten only on a
second confirm), „Spielstand laden“ lists them with hero, level, place and time; „Fortsetzen“ goes on with the one
played last (the first is `save.txt`, the others `save2.txt` … `save4.txt`).

**Steam Deck:** everything plays with the pad (the menus, the inventory, the conversations, the shops and the lift
with the cross or the left stick, A to choose, B back). On the Deck (Steam sets `SteamDeck=1`) the window takes its
1280x800 screen and the graphics start at „Niedrig“; „Grafik“ in the menus switches at once between three steps:

| Grafik | Scene drawn at | Fog steps | Shadow samples | Shadow maps (sun, lamp) |
|---|---|---|---|---|
| Niedrig (Steam Deck) | 3/4 of the picture | 8 | 4 | 2048, 1024 |
| Mittel | the picture's size | 20 | 8 | 4096, 2048 |
| Hoch (the PC's) | 1.5 times (supersampled) | 40 | 12 | 4096, 2048 |

What lies outside the camera's view, the sun's shadow map or the lamp's is not drawn (each mesh's bounding sphere
against the frustum): the busiest levels had 2000-5000 things to draw three times a frame and took 22-30 ms on the
RTX 5090; now 5-6 ms at 1600x900 high and 1.5-3 ms at 1280x800 low, with pictures identical to the pixel. Measured
on the 5090 at 3840x2400, „Niedrig“ costs less than half as much per pixel as „Hoch“ and draws a quarter of its
pixels; reckoned onto the Deck's GPU (fifty to sixty-five times slower) that is 20-30 ms a frame, 30-50 frames a
second. Not tried on a Deck yet.

Where Windows' fonts are missing (Proton on the Deck, Linux) the game writes in Barlow, which comes with it
(`assets/fonts`, SIL Open Font License); on Windows it keeps Bahnschrift.

**Buttons as pictures:** the texts name actions (`{use}`, `{special}`, `{dodge}` … in `assets/text`), and the font
draws each as the button of the device used last: the Steam Deck's, an Xbox pad's, a PlayStation pad's (cross,
circle, square, triangle; L1/R1/L2/R2), or the key or mouse button (`src/Glyphs.cpp`; the font's atlas holds the
letters white and the buttons in their colours, built anew when the device changes). `--pad keys|xbox|ps|deck` fixes
it for pictures.

**Options** (the title's and the pause's menu): difficulty, brightness, graphics, music, voices, effects, language,
the subtitles' size (small, normal, large), colour vision (red-green or blue-yellow: what the eye cannot tell apart is
moved into colours it can, in the last pass), the camera's shake (off, half, full), the pad's vibration (off, weak,
strong), the loot filter (keep everything; salvage common finds at once; common and magic ones – never what fills an
empty slot, never a module), the controls and the display: a window (1280x720 up to 3840x2160, only sizes the screen
holds) or borderless over the whole screen, vertical sync on or off and then at most 30, 60, 120, 144 frames a second
or no limit, the HUD's size (80 to 140 %) and the minimap. Long menus write smaller.

**Vibration** (`src/Rumble.cpp`; raylib's desktop build has none): XInput on Windows (Xbox pads, the Steam Deck through
Steam Input and Proton), evdev force feedback on Linux. The heavy motor goes with the camera's jolts (blasts, stomps),
the light one with the hits the hero takes; still in menus, the inventory and the photo mode. Not tried on a pad yet.

**Minimap:** the map's overlay round the hero (eleven cells each way, what has been seen, doors, lockers, people, the
way out) in the HUD's top right corner; hidden while the big map, a conversation or a menu is open.

**Controls** („Tastenbelegung“, `src/Bindings.cpp`): every action of play (the four ways to walk, fire, jump, the
roll, the special, the two skills, the stim, use, keep facing, the map, the inventory, the character page, the
camera back, the photo mode) and the inventory's two (salvage, into the locker) has a key or mouse button and a pad
button of its own; choose a row, press what it is to be (Esc: as it was). Taken from another action of the same place,
that one gets the old one; „Wie ab Werk“ brings back the game's own. They are kept in the settings (`bind` lines), and
the buttons in the texts show them. The menus keep their own keys (the arrows, Enter, Esc; the pad's cross, A, B,
Start), and walking also goes with the arrows and the left stick.

**The locker** (the inventory in a hub: Velm, the ship, the ring): sixty places beside the bag, the same in every
game and for every hero (`stash.txt` in the player's folder) – what Corvin leaves there, Dorra finds in her own game.
F or Y puts the chosen item in or takes it out (Enter or A takes it out too).

**Photo mode** (P, or „Fotomodus“ in the pause): the game stands still and the HUD is gone; the camera pans (WASD,
the left stick), turns (Q E, the right stick, the right mouse button), tilts (R F) and goes in and out (the wheel, the
triggers); Enter or A saves the picture into `photos` in the player's folder, H or Y hides the help.

**Play log** (`playlog.txt` in the player's folder, for a play test): each level's start (hero, level, difficulty,
cycle, gear, the Depths' anomalies), where the hero is every ten seconds with health and the foes near, every death
with its cause and who stood round, the boss fights, what was put on, salvaged and filtered, and at the end time,
deaths, kills, scrap and the skills, rolls and stims used. Only real play writes it (`--playlog FILE` for tests).
Each level's map goes beside it (`maps/<level>_<time>.txt`, the generated places differ every visit), and
`python tools/playlog_report.py` turns log and maps into `playlog_report.html`: per level the time, the deaths per
hour, their causes, who stood round; per visit the map with the way walked and a red cross where the hero died.

**Crash reports** (`src/Crash.cpp`): a crash writes `crashes/crash_<time>.txt` in the player's folder (what was
played, the game's log, the play log's last 48 lines, kept even when the log is not written) and on Windows a
minidump beside it (`.dmp`, for a debugger), on Linux the call stack; the next start names it on the title.

**Saving:** at the start of every level and at every rescue capsule that wakes (with what has happened in the level
by then; the foes stand again, a boss too). „Fortsetzen“ goes on from there; „Neustart“ in the pause begins the level
anew.

**After the game:** a New Game+ (the title menu, once the game is through) begins the story again with the hero as
they are – level, gear, skills, scrap, the notes read – and every place twelve areas further on (tougher foes, finds
of higher levels); the HUD shows the cycle. A run with the hero through may also be carried into a new save: after
the hero is chosen for a new game, „Wie beginnen?“ offers to begin anew or with that hero as they are (from each
save whose run with them is through), the difficulty chosen on the same page – the first run on Leicht, say, the next
on Normal with everything gained.

**The places keep up with the hero:** a place is never more than a step or two below the hero's level – Leicht three,
Normal one, Schwer and Albtraum none; in the first act of a first run one more, on Schwer two (part 2: the early
places were Schwer's walls while the gear is thin) – so foes, their blows and the finds grow with a hero who has outgrown the story's
pace (the campaign test had the hero five to nine levels above the places, and nobody died). From the ninth area on
foes also grow faster than a straight line – 10 % more health and 5 % more harm for each further area,
since a hero's gear grows that way too; the bosses, guardians, leaders and machines keep the straight line (their
fights are long as it is), and a blow that takes a share of the
hero's health (the cutting platform's line) is no longer multiplied by the place's depth. Salvaging brings a fifth
of an item's worth (it was a third); the workshop's ten levels, Kiri's work on items and Ottla's crates take it. „Albtraum“ then may be chosen as a difficulty: foes 1.9 times as tough,
hitting 1.9 times as hard, finds four levels higher and the rare ones more often.

**Codex and awards** (the inventory's fifth and sixth pages, kept in `journal.txt` in the player's folder across all
games): every creature family (with its three grades), every foe and boss met, with what is known of it and how many
were felled, and every note read; 42 awards (kills, bosses, the acts, the three endings, each hero through, flawless
levels, finds, uniques and sets, the codex, the notes, a fall into molten metal, the Catcher's grip, New Game+,
Albtraum …), each shown as a banner when won. Tests (`--shot`, the autopilot) keep nothing there.

## Prologue: the lighter „Gute Hoffnung“

A refugee transport braking into the Velm system, 3,000 people in cargo containers. You were paid to take nine-year-old
Ilka to her aunt on Velm. Skimmers (Abschöpfer) board the ship. An opening card says so before the first step (A or
Enter cuts it short).

- **Gravity from thrust, not spin:** the pilot dodges, and every dodge tilts gravity sideways: a klaxon, an arrow, then
  the push. Everyone slides, loose cargo slams into whoever stands in its way, the picture tilts with it.
- **Boarders:** with shock batons (they close in and swing) and carbines (they keep their distance, take aim with a red
  laser, fire bursts of slow bolts you can sidestep or catch on Dorra's shield). Beaten, their suit's power cell
  shorts out: a blue flash, sparks, smoke, and the armour plates fly apart and stay scattered on the deck.
- **The way:** the mess, where Ilka asks whether her aunt will want her; the alarm sends her running back to her
  container. Then the crew corridor with its cabins (doors, lockers, the captain's log on a terminal), the hall with
  heat exchangers for cover and loose cargo, the observation blister with a window in the floor, the bridge, the east
  corridor with its bulkhead, and only then hold four with its container stacks, the refugees and Ilka's nook.
- **The refugees** sit on crates against the walls and at the mess's tables until the alarm; then they get up (not
  all at once), look where it comes from and run to a hiding place within nine cells, as far from every boarder as
  can be, against a wall, in a room rather than a corridor or a doorway, clear of crates and barrels; there they
  crouch, head down, hands over it, trembling. A boarder coming within six metres sends them on; a shot or a blast
  close by makes them flinch. In the generated levels the market folk who did not get away are crouched already when
  the fighting starts; the crowds who stay where they are (the hearing, the net, Unzu's settlement) turn to watch a
  fight that comes near and flinch at shots (`Game::updateRefugees`, `hideFrom`). Ilka is the girl MPFB made
  (`ilkagirl`), and lies emptied in her nook at the end. Whoever walks or runs (strollers, Ilka, the fleeing) goes as
  the heroes do: the walk blended into the jog by the speed (`Figure::gait`), the cycle as far as that body's legs
  carry it (`Game::gaitCycle`, measured once per body from the planted foot), so nobody bounds in slow leaps or
  slides their feet.
- **Wonder:** through the window, the red dwarf and the chain of fusion flames of the other refugee ships braking
  before it. **Wound:** the Concordance patrol *Not Our Concern* answers the distress call and declines.
- **The end:** Ilka found too late, the scanner still warm, the shot from behind, the dark, and the charity clinic on
  Velm (a painted still with the doctor's lines).

![The opening card](docs/screenshots/pro_intro.jpg)
![The mess: refugees at the tables, the door to the crew corridor](docs/screenshots/pro_mess.jpg)
![A boarder's suit burst apart, the plates on the deck](docs/screenshots/pro_burst.jpg)
![Through the window in the floor](docs/screenshots/pro_view.jpg)
![Dorra against a boarder in hold four](docs/screenshots/pro_dorra.jpg)
![A dodge](docs/screenshots/pro_thrust.jpg)
![Ilka](docs/screenshots/pro_ilka.jpg)
![The clinic](docs/screenshots/pro_clinic.jpg)

## Hub: Station Velm, the Third Drum

An alley in one of the three habitat drums turning inside the hollowed asteroid. No fighting: A or E talks; there is air,
so the hero goes without a helmet.

- **The street:** house fronts with lit windows, doors with lamps, shutters, striped awnings, flat roofs with
  skylights; strings of bulbs and washing across the alley; market stalls, benches, tubs of greens, vending machines.
- **People:** standing together at the stalls and the counter, sitting by the walls, strolling about (children among
  them); passing by, one hears what they say about the Harvest, the prices, the Marrow Market (24 lines, in turn).

- **The bar „Zur Letzten Schicht“** with Ottla behind the counter (she sells stims, and sealed crates: an item for the
  slot chosen with left and right, at the place's level, the rare ones more often than in a find), guests on the stools at the counter
  and at the tables (a pendant lamp over each), bottles on the shelves behind the bar, the harvest
  board on the north wall (61 settlements the Mill has taken, the newest in red, chalked in the game's own font) and a
  window in the floor: beneath it Velm turns past, the cavern's work lights, girders, the other two drums with their
  lit rooms and window bands.
- **Ysolde Varn**, who paid for the clinic: conversations with answers to choose, portraits beside the lines; she gives
  the first job (and 50 scrap down payment) and has new lines after level 1.
- **Anand's Workshop** (Kiri): the hero's weapon (more damage, less heat; Dorra's bolts come back sooner) and armour
  (+20 health) in ten levels each, paid in scrap (40 to 3,000 a level; the first three count fully, the later ones
  less: a weapon at level 10 does twice the damage, an armour has +49 armour and +195 health); sockets drilled; and on any worn item (left and right choose it)
  an affix rolled anew as another stat, or the item made one rarity better (common to magic: an affix; magic to rare:
  a name, the affixes a sixth stronger, up to three) – not on uniques and set pieces.
- **HAUSMEISTER**, the station's voice at a terminal; the clinic; the freight lift to the axis, which opens once there
  is a job to go to.

The conversations are in [assets/levels/velm.txt](assets/levels/velm.txt) (`[npcs]`, `[talk]`: nodes, answers,
events), their words in `assets/text/<language>/velm.txt`.

![The alley](docs/screenshots/hub_street.jpg)
![By the clinic, someone talking about the Mill](docs/screenshots/hub_yard.jpg)
![Ysolde Varn](docs/screenshots/hub_ysolde.jpg)
![Through the window in the bar's floor](docs/screenshots/hub_window.jpg)
![The harvest board](docs/screenshots/hub_board.jpg)
![The workshop](docs/screenshots/hub_workshop.jpg)

## Level 2 „Der Knochenmarkt“ and the Depths

The farm drum, where grain once grew; now a market for what is left of people. Ysolde gives the job after level 1
(talk to her again once she has sent for you); the lift asks where to. The level is **generated** from a recipe
([assets/levels/knochenmarkt.txt](assets/levels/knochenmarkt.txt)): twelve rooms on the way (market alleys with stalls
and cowering market folk, warehouses with container stacks, cold rooms, works), four side rooms behind doors with
lockers, a champion and terminals (the Taxator's ledger, an appraisal, a receipt with a seal), rescue capsules on the
way, and at the end the Taxator's hall behind a door: the boss in a brass exoskeleton who stomps, fires fanned volleys,
calls for help at 60 % and 30 % and finally charges. Each new game lays the market out anew; the hall stays.

**The drum turns:** the market lies on the inside of a spinning drum, so everything that flies is bent by the Coriolis
force: shots, bolts, grenades and the enemies' bolts curve sideways on long throws (the auto-aim leads them), and
flocks of birds wheel under the cavern's lights.

**The Depths** ([assets/levels/tiefen.txt](assets/levels/tiefen.txt)): the maintenance levels under the drum, open
from the hub's lift after level 1 and again and again, laid out anew on every visit, as strong as the hero, with a
guardian champion before the lift. For experience and gear. **Tiers:** at the lift, left and right choose the tier
(1 to 10; each one done opens the next): two areas deeper per tier, from the fourth at least two anomalies, from the
seventh three, and a tenth better finds and more experience per tier. Each visit brings one to three **anomalies**, named
under the place's name when it begins and on the character page: tough brood (more health), frenzy (quicker), outnumbered
(more packs), champions (more of them), blackout (the light dimmed, the fog thicker), low gravity, the bursting dead
(a short glow, then a blast that hurts the hero), thinned stims, merciless (harder blows), rich veins (twice the
scrap). Each one makes the finds better (by a sixth to a third) and brings more experience (`src/GameAnomaly.cpp`;
the recipe's `anomalies 3`, the table in `Level.cpp`).

**Enemies:** besides lice and boarders, market guards with riot shields (attack from the side), heavies with rotary
guns (a spin-up, then a long burst), hovering drones, saw bots in swarms, crawlers with charges (they go off near you
and take their friends with them). **Champions** wear a coloured ring and a name: swift (green), armoured (blue),
volatile (amber, explodes when killed), berserk (red), fiery (burning steps), charged (zaps across), flickering (steps
through nothing to beside you), shielded (a shield that comes back), splitting (two smaller ones when it dies),
bloodthirsty (drinks what it hits), icy (its cold slows you), summoning (calls helpers); from the third act on they
carry two gifts. They always drop an item. Every generated level has one **leader**: a name of its own
(»Eisenzahn«, »Schwarzglut« …), two gifts, an escort that hits harder and holds better while the leader stands and
falters when it falls; it drops a better item and a module.

![A shield guard in the market](docs/screenshots/l2_guard.jpg)
![The Taxator's volley](docs/screenshots/l2_volley.jpg)
![The Taxator](docs/screenshots/l2_taxator.jpg)
![The market on the map](docs/screenshots/l2_map.jpg)
![In the farm drum, birds over the alley](docs/screenshots/l2_drum.jpg)
![The lift asks where to](docs/screenshots/hub_lift.jpg)

## Level 3 „Die Außenhaut“: vacuum, oxygen, radiation storms

The Taxator's receipt names the tug *Grace Period* at the cargo ring, outside on Velm's skin
([assets/levels/aussenhaut.txt](assets/levels/aussenhaut.txt), generated). Hull plates, gangways and catwalks over open
space with the red dwarf beneath; low gravity, no falling off the edge.

- **Oxygen:** outside, the suit holds a good minute and a half (the blue bar). The maintenance huts and the air posts
  refill it, blue canisters add some; at zero it costs health. Hits leak air.
- **Radiation storms:** the red dwarf flares every minute or so: eight seconds of warning, then six seconds of
  radiation that burns everyone in the open, enemies too. Shelter is a hut or anything tall close by.
- **The tug *Grace Period*:** a boss of parts – the deck gun on top (volleys of shells, red rings show where they
  land) and two engines at the back; bolts from the bridge (close along its hull they cannot reach), drones from its
  hangar. A broken part stays broken: without the gun no more shells. Hurt to half, it tries to cast off, sliding
  along the edge and firing faster; with all three parts gone it breaks up and its container drifts away.

![The skin over open space](docs/screenshots/l3_hull.jpg)
![The tug „Gnadenfrist“](docs/screenshots/l3_tug.jpg)

## Level 4 „Das Ertrunkene Viertel“: water

A quarter of the Second Drum where the tanks overflowed; at three metres per second squared the water gathered into
balls and stayed ([assets/levels/ertrunken.txt](assets/levels/ertrunken.txt), generated). Light dances on the floor
beneath them.

- **Under water:** slow, the shots weaker, the steps light; breath lasts about half a minute, then it costs health. A
  current pulls round in circles; the sound goes dull.
- **Shock gunners** charge where you can see it (blue sparks); in water their arc hits two and a half times as hard.
- **The Hydrauliker** (the Pumpwright), a man of steel and hoses who keeps the locks: his water jet throws you far
  back, his hammer strikes close, and he floods where you stand.

![The Hydrauliker floods the hall](docs/screenshots/l4_pumpwright.jpg)
![A street in the drowned quarter](docs/screenshots/l4_street.jpg)

## Level 5 „Die Kernbank“: Mother Sevenfold

The vaults where Mother Sevenfold stores the harvested cores until they are sold
([assets/levels/kernbank.txt](assets/levels/kernbank.txt), generated).

- **Racks of cores** like a night sky, every light someone. A hit breaks a rack; the auto-aim will not shoot through
  them, grenades, bolts and blasts will. A terminal holds the register with Ilka's name.
- **Shells (Hüllen):** emptied bodies walking on a cheap core; slow, tough, they scratch close up.
- **Mother Sevenfold:** one mind in seven bodies, linked by three radio masts. While a mast stands the bodies heal and
  shrug off hits; with the masts down they stumble and fall like anyone. Leave every rack whole and the game remembers.

![The racks](docs/screenshots/l5_racks.jpg)
![In the vaults](docs/screenshots/l5_vault.jpg)

## Act I

After each level Ysolde has the next job (the lift lists every place already open; the Depths stay open). After the
Core Bank she learns where Ilka went – sold to the Mill – and names a ship in the dock below the bank: the lift takes
the hero there, and Act II begins.

![Back on Velm after the Core Bank](docs/screenshots/hub_act1.jpg)

## Act II: the Harvest

**Hub: the »Unzureichend Ausgestattet«** ([assets/levels/unzu.txt](assets/levels/unzu.txt)), an old survey ship whose
retired archon, Unzu, the Skimmers had used as a data store: the bridge with a window in the floor (a gas giant drifts
by beneath it), the mess with Ysolde, Kiri's workshop, the trader radio (stims), the hold with the airlock. Ysolde
follows the cold chain of the stolen cores from place to place; Unzu comments each one with figures from his old
survey and slowly notices that memories are missing. The airlock's navigation lists every open destination, and the
**wreck field** (generated anew each time, as strong as the hero) stays open for practice and loot.

Every place has its own look (new themes: ice, refinery deck, twilight rock, sleeper halls, star lifter station, snow,
transport hold; out in nature the ground is stone, dust or snow), its own mechanic, enemies, boss, music and background:

| Level | Mechanic | Enemies | Boss |
|---|---|---|---|
| 6 Seren, the Glass Sea | floes of clear ice over a glowing ocean; ice breaks under blasts and Dorra's hammer, a fall through costs health and warmth; the suit's warmth fades in the open (huts, heater posts) | Concession guards in white and orange, snipers, torch cutters, pump drones rising out of bore holes | the Icebreaker, a drilling rig in the open water whose control core thinks the fight is another shift |
| 7 Hesper, the refinery in the clouds | platforms over a thousand kilometres of storm; wind bends what flies, gusts sweep enemies off the edges; lightning, balloons | balloon guards hanging over the abyss (shoot the balloon), snipers, drones | the Bell, a guard airship; then a control core asks to be switched off (a choice) |
| 8 Halden, the twilight world | heat on the day side, frost on the night side, a twilight band between; a hot wind bends shots | clearance squads in olive: flamers, hounds | Clearance leader Okafor in a combat walker; beaten, she offers a deal (a choice) |
| 9 The ark »Langmut« | cold everywhere, little light; every door needs power – route it from the sleepers' pods (it costs sleepers) or fit a power cell from a side room | Concession boarders with torch cutters | the boarding leader in a cutting exoskeleton; then the ship's administration asks what to tell 80,000 sleepers (a choice) |
| 10 The object of Tesh (optional) | an alien structure; hardly any gravity, cold everywhere, wandering components that crush | salvage crews | the salvage master in his cutting scaffold; then Pell, the last researcher (a choice) |
| 11 The star lifter of Kael | a river of star matter across the sky; the radiation dose builds up in the open, plasma gusts, magnetic coils that bend shots | turrets, snipers, cutters | the Plasma Lance, whose control core was installed by Ione |
| 12 The Wanderer | total darkness (enemies see the hero only up close unless he stands in a mast's light; he carries a lamp), cold, nitrogen geysers | works security in black, snipers, turrets | the works security's guardian; then Director Hale talks (a choice) |
| 13 The cold-chain transport | the guard keeps sending squads, the clock to the Mill runs; cargo windows show the Mill | the transport guard | the guard leader – then two ships of the Silent Collegium, and everything goes white: the end of Act II |

The choices (balloon 17, Okafor, the ark, Hale) are kept as flags for the epilogue. The level numbers follow the
story's outline; level 10, the object of Tesh, is an optional detour Unzu offers after the ark: an alien structure in
the comet cloud, hardly any gravity, cold everywhere, wandering components that crush, the salvage master in his
cutting scaffold, and Pell, the last researcher (a choice). Someone who waits to be spoken to in a
fight's level (`npcafter id event` in the level file) shows where the boss fell once it has happened.

![Aboard the »Unzureichend Ausgestattet«: Ysolde in the mess](docs/screenshots/hub_ship.jpg)
![Seren: floes of clear ice over the ocean](docs/screenshots/l6_seren.jpg)
![Hesper: a refinery deck over the storm](docs/screenshots/l7_hesper.jpg)
![Halden: a settlement in the twilight](docs/screenshots/l8_halden.jpg)
![The ark: a door without power](docs/screenshots/l9_arche.jpg)
![Tesh: a wandering component in the object's halls](docs/screenshots/l10_tesh.jpg)
![Kael: the Plasma Lance](docs/screenshots/l11_kael.jpg)
![The Wanderer: the hero's lamp in the dark](docs/screenshots/l12_wanderer.jpg)
![The cold-chain transport: crates of cores, awake](docs/screenshots/l13_transport.jpg)

## Act III: the Concordance

The transport goes white, and the heroes wake in new bodies: **14 The Reembodiment**
([assets/levels/klinik.txt](assets/levels/klinik.txt)) is a quiet clinic on Ring Serenity – a mirror, Ysolde on the
terrace, and the body counselling that frees every skill point once to be given anew. Arriving there (and on the
ring), the camera first looks up: the land rises on both sides into the sky and closes overhead into a thin arch, its
far side in the night, its towns glittering (`view ring`, `vista s`; the ring is a band drawn by the planet shader in
its ring mode, its land painted at load). **Hub: Ring Serenity** ([assets/levels/gelassenheit.txt](assets/levels/gelassenheit.txt)):
Ysolde's flat, the garden with Kiri, a dispenser on the promenade, Unzu on a terminal from the dock, a tram to the
destinations.

| Level | Mechanic | Enemies | Boss |
|---|---|---|---|
| 15 The Dying Gardens | gardens where citizens die for fun; in the arena four rounds with changing rules (low gravity, darkness, a storm off the ring wall, quick champions only); waterfalls drifting with the spin | duellists and arena gunners in teal, bred predators | Teodor Lamm in his arena frame – he dies once and is printed again |
| 16 The Yard at the Gate | scaffolding over the stars, hardly any gravity, no air, girders that wander and crush; freight papers on terminals that the cleaners wipe one after another (`evidence`) | the Silent Collegium's cleaners in grey, snipers, torch cutters | the cleaners' chief in his frame and his squad |
| 17 The Hearing | first a conversation with an archon's avatar (the papers saved decide its words), then the attack in halls full of people who don't run (`crowd`, `pressureafter`) | the Collegium's drones | a swarm of drones fed by three carriers |
| 18 The Computing Moon | cold everywhere, superconducting coils that bend shots; the archon's voice from every wall | saw bots, maintenance robots, turrets | the moon's defence: maintenance robots steered by computing cores; then the archon gives the codes, and Unzu reads his memories |
| 19 Vault Zero | the heat shield turns: outside, whoever leaves its shadow burns (`meter shadow`, `shadow`) | cleaners, snipers | No Cause For Concern, a swarm of thousands that dives all at once; then Ruul, then Ysolde – the deaths counted since the prologue, the Lullaby, and everything goes white |

## Act IV: the Mill

**Hub: the ship on the way back** ([assets/levels/unzu4.txt](assets/levels/unzu4.txt)): Ruul in the mess instead of
Ysolde, Unzu with his memories, Kiri, the trader radio; the wreck field and the depths stay open.

| Level | Mechanic | Enemies | Boss |
|---|---|---|---|
| 20 Velm, the Last Week | the hub of Act I as a battlefield, the Mill filling the windows; landing squads keep coming; HAUSMEISTER's turrets fight on the hero's side (`thing ally`) | Concession guards, torch cutters, saw bots | the cutting platform at the hull: lines that glow, then cut |
| 21 The Dismantling of Brannt | a moon being peeled: crust over glowing rock, cutting lines that slice it away (it closes again after a while; `crust`, `cuts`), low gravity, no air | cutters, drones, Concession guards | the cutting column – one of its cutters hesitated, and talks afterwards (a choice: the 300 refusers in the old mine) |
| 22 The Ore Stream | container roofs over the stars; thrusters for jumps in mid-air (`jetfuel`), the Mill's laser pulses (`pulses`) | guard drones, turrets | the catcher – before its clock runs out (`clock`) |
| 23 Inside the Mill | channels of molten metal (`lava`), centrifuges that fling one outward (`thing spin`) | machines with control cores | the foreman in his crane walker; then he talks (a choice) |
| 24 The Control Room | server halls, the Collegium's squads | cleaners | Ysolde in her frame |
| 25 The Net | the night shift's world, patched from canteens, classrooms and kitchens; people who stay at their places; the night shift's flashes take part of the swarm (`zaps`) | deletions | No Cause For Concern's deletions; then Ilka, and the ending |

**The endings.** Ilka offers three: the Lullaby (the forty thousand go out, Velm stays), the Disclosure (everything
sent to every station), the Night Shift (the codes to Ilka) – the last only if the night shift trusts the hero: three
of six ways a control core was treated as someone (the Core Bank's racks spared, the Icebreaker's core taken along,
balloon 17 switched off as it asked, the Lance's message sent, the hesitant platform asked to cut around the mine, the
foreman spared). An answer may need a flag (`answer>node?flag`, `?!flag` its opposite). Then the **epilogue**: a card
for the ending, one for each great choice made on the way (the Core Bank, Seren, Hesper, Okafor, the ark, Pell, Kael,
Hale, Brannt, the foreman), the hero, Unzu (who asks for a new name), Ysolde and the harvest board (`epilogue event`
in the level file; GameStory.cpp). The deaths are counted across the game; Ysolde names the number at the end of Act
III (`{deaths}` in a text), and from then on every respawn shows the Collegium's mark.

**New in the code:** GameAct34.cpp (the ring, the vista, rounds, evidence, the shadow, crust and cutting lines, pulses,
jets, centrifuges, molten metal, allied turrets, the catcher's clock, waterfalls, crowds), GameSwarm.cpp (a boss of
many: carriers that make units, units that circle and dive, the archon's dive all at once, the night shift's flashes),
GameStory.cpp (deaths, trust, the act's end card, the endings, the epilogue). The exoskeleton has four more men
(Lamm, the cleaners' chief, the foreman, Ysolde), the berth three more machines (the cutting platform, the column, the
catcher). Things without a map character are placed by name (`thing r c name`, generated by `genthing name rate
where`). The factions' men are called by their own names (the Concession's guards, the Collegium's cleaners).

![Arriving on Ring Serenity: the land rises into the sky](docs/screenshots/hub_ring.jpg)
![The Dying Gardens: sandstone, sand and hedges](docs/screenshots/l15_gardens.jpg)
![The yard at the gate: scaffolding over the stars](docs/screenshots/l16_yard.jpg)
![The hearing: halls of polished stone](docs/screenshots/l17_hearing.jpg)
![The computing moon: the archon speaks](docs/screenshots/l18_moon.jpg)
![Vault Zero: a gallery outside, the star's shadow bar](docs/screenshots/l19_vault.jpg)
![Velm, the last week: the alleys under siege](docs/screenshots/l20_velm.jpg)
![Brannt: a cutting line glows on the crust](docs/screenshots/l21_brannt.jpg)
![The ore stream: containers over the stars](docs/screenshots/l22_stream.jpg)
![Inside the Mill: plating, slag and racks](docs/screenshots/l23_mill.jpg)
![The control room: server racks](docs/screenshots/l24_control.jpg)
![The net: the night shift's world](docs/screenshots/l25_net.jpg)
![An ending's card](docs/screenshots/epilogue.jpg)

## The companions and their tales

The two heroes one does not play are along: in Velm's bar, in the ship's mess and in Ysolde's flat on the ring they
sit at a table (the nearest free stools; GameTales.cpp) and talk – about themselves, about what has just happened,
about each other – a few times in every act (`dorra`, `corvin`, `ione` in a hub's `[npcs]`; the one played is not
there). What they say to the hero depends on who the hero is (`key.dorra`, `key.ione` …); an answer can depend on
several things at once (`answer>node?hero.corvin&!done.tale_corvin`).

After each act one of them tells a story at the table, and it is played: a short level as the one who tells it, in
its own light (`teller`, `grade`, `rain` in the level file), with the gear of their kind at the real hero's strength
and their points already spent; the others cut in. What the real hero carries waits outside (half the tale's
experience comes back), and nothing found in a tale can be taken along. When the hero is the one whose tale it is,
the others ask for it.

| Tale | Told | Played as | What it is |
|---|---|---|---|
| A confession (`tale_corvin`) | aboard, after Act I | Corvin | Odile, a moon where it always rains, nine years ago: Corvin in Hakon Dreier's crew of harvesters, house by house through the settlement of Kessel, until the last door with a yellow boat on it. Noir, black and white, rain. |
| Incident report 7-114 (`tale_ione`) | aboard, after Kael | Ione | The star lifter Kael three years ago, a night shift: the new control cores wake all at once, the maintenance machines panic, unit 2281 asks for help over the maintenance line, shift supervisor Brask wants them all reset. Read out with the times, getting more personal line by line; cold, the red of the emergency lights. |
| Day forty-one (`tale_dorra`) | on the ring, after the yard | Dorra | Kalvar twenty years ago, near twice Earth's gravity, the uprising's last days: the union's barricade guns fire along, Major Siel in her walker, the conveyor station Deep Seven and the detonator. A chronicle with dates; sepia. |
| Survey log 3.112 (`tale_unzu`) | aboard, after Act III | Unzu's survey drone | Talgrund thirteen years ago, 412 inhabitants: fly close to the people to count them (`census`), while white deletions eat into the memory; Thorough Review, the archon who revised him, at the end. Unzu's drone hovers, cuts with two blade arms and jams what is close (B/F). Survey green. |

![Corvin's confession: Odile in the rain](docs/screenshots/tale_corvin.jpg)
![Ione's incident report: unit 2281 on the maintenance line](docs/screenshots/tale_ione.jpg)
![Dorra's chronicle: the tunnels of Kalvar](docs/screenshots/tale_dorra.jpg)
![Unzu's survey log: counting Talgrund](docs/screenshots/tale_unzu.jpg)
![Dorra and Ione at a table in Ysolde's flat](docs/screenshots/companions_table.jpg)
![Aboard: Dorra asks Corvin for his story](docs/screenshots/companions_talk.jpg)

## The places' creatures

Thirteen families of their own, each in three tiers (another name, more health and harm, more of what it does):
crystal wardens (shards in fans) and phase shades (step out of nothing beside you) in the object of Tesh and the
ark; cable eels (lunge and shock) and diving drones (torpedoes that burst) in the drowned quarter; arena beasts
(horned bulls in a leathery hide that trot on jointed legs, charge in a line, dazed when they hit a wall) and strangler vines (whip close, spit acid far) in the dying gardens;
frost cores (bolts that chill) and ice spiders (leap, spin webs) on the computing moon, Seren, the cold transport and
the dark world; slag golems (slam the ground) and magma crawlers (a burning trail, they burst) in the Mill and on
Brannt; memory phantoms (flicker, volleys from beside you, at most two at once) and glitches (split in two when they die) in the net and
the control room; crust crabs (an armoured front: from the side) on Brannt and the twilight belt. Three of the
guardians are creatures now (a glacier spider, a nightmare, a zero-point core).

Hits are of four kinds – kinetic (slugs, blows, blades), heat (plasma, embers, fire, blasts), shock (arcs, mauls,
sparks), acid – and every enemy shrugs some off and fears others: machines are weak to shock, suits to acid, the
golems and crawlers all but shrug off heat, the eels shock, the vines burn, the crystals and phantoms laugh at slugs.
Nothing is immune: a resistance takes three quarters of a hit at most (a guardian proof against the only weapon one
carried would bar the way for good), a full one only keeps off the kind's burning or stun.
**Fighting together** (`src/GameTactics.cpp`): those that close in come from the sides – two of three bend away
from the straight line as they near, so they arrive round the hero – and one that would arrive alone while two or
more are still coming circles a little way off until they are there (two and a half seconds at most; champions never
wait). Those that shoot step behind cover when they are hit (a floor cell close by from which the hero cannot be
seen; no two take the same), stay a while and come out again to shoot; one up on a ledge stays up there while it sees
the hero. The guards, the heavies, the drones and the bosses keep their own ways.

The weapon's kind is in its description; the enemy one aims at shows its name and what it is weak to, tough
against or all but immune to; a hit on a weakness calls it out, one that barely hurts too. Burning ground, acid and frost hurt, eat at the armour or
slow the hero (shown under the stock line). `--creatures 0|1|2` with `--shot` lines them all up (the third row is
part 2's; `--level ../../tools/creatures.txt`, a plain hall for that).

## Items, levels, skills

Kills, champions, lockers and bosses drop gear with a beam, a label and its painted picture: common, magic, rare, set
and unique. **Ten slots:** weapon, suit, helmet, gloves, boots, two implants, and three of the setting's own instead of
amulets and rings – a **utility harness** (more stims carried, air, what one finds), a **shield emitter** (an energy
shield that takes hits before the health and fills again after three quiet seconds: quick small ones, strong slow ones)
and a **power cell** (shorter cooldowns, harder skills, larger blasts, on the best a rank on every skill).
**145 kinds:** six weapon families per hero in three tiers (Corvin's rifles, carbines, scatterguns, rails, plasma and
arc throwers; Dorra's hammers, axes, picks, mauls, breakers and drill lances; Ione's cutting, needle, spark, ember, acid
and guardian swarms), the suits in three weights and three tiers, the rest likewise, and eight kinds of module.
**28 affixes** that grow with the item's level (besides the old ones: shield, recharge, skill ranks, skill damage,
health per kill, stims carried, air, resistance to the place, area, damage against machines or against people).
**70 uniques**, each with a line of its story and a **power** of its own (a crit that arcs on, kills that explode or
heal, a companion drone, a shock ring when hit, a second life once per place, rage, loot drawn from afar, a ring of
fire when the gun runs hot …); **8 sets** of four pieces (two per hero, two for anyone) with bonuses for two, three and
all four pieces worn. **Sockets:** plainer items come with up to three; modules drop on their own and go into a free
socket from the inventory; Kiri drills sockets into the weapon and the suit for scrap. The gear shows on the hero: each
weapon family has its own model, the tiers add metal and light, the suit's weight its plates, and a line of light
glows in the colour of the rarest thing worn; Ione's drones take the colour of her swarm.

Walking over an item picks it up (and puts it on if the slot is empty); the inventory shows each item's picture,
compares, puts on, takes off and salvages for scrap. Experience gives hero levels (to 40) and a skill point each: per
hero five passives and three active skills (Corvin: overcharge B/F, grenade R/LB, roll G/RB; Dorra: blast bolts B/F,
quake R/LB, charge G/RB; Ione: takeover B/F, first aid R/LB, cutting storm G/RB). The pictures are painted by
`tools/make_items.py` (Gemini's image model; `--reverse` runs a second pass from the end of the list).

## Map, inventory, character

![Inventory](docs/screenshots/ui_inventory.jpg)
![Character](docs/screenshots/ui_character.jpg)
![Map](docs/screenshots/ui_map.jpg)

## Dorra

Short and broad from a world of 1.9 g, in the plates of her old mining suit. The trigger strikes; held, the blows run
forehand, backhand and the overhead slam, whose blast bolt goes off in a ring. The left trigger (Shift) raises the
shield: shots and blows from the front are stopped, a boarder's baton is thrown back. B (F) throws a blast bolt in an
arc at what the auto-aim picks: for gunners far off, and for the drone press's core, which hangs too high for the
hammer; its tanks she smashes at the base. 140 health, a little slower than Corvin.

**A hammer against a machine off the deck** (24.12.2026): the end machines of GameTug.cpp hang out of a hammer's
reach, so Hedda has only the bolts there. A bolt's own damage knows the workshop but not the weapon's level, while the parts hold
a quarter more with every area. `blast()` takes a factor for the parts, `weaponGrowth()` (the weapon's and the hero's level), and
only the thrown bolts pass it; against people, the drone press and with every other charge nothing changed.
Autopilot, Hedda, normal, seed 22: saatstelle 358 s, brise 432, no deaths.

## Ione

Ione Sarrath, a Concession maintenance technician until a core asked her for help, with forty micro-drones round her
(GameIone.cpp). The trigger sends the swarm at what the aim picks; it swarms round it and cuts as long as the trigger
is held (no recoil, shorter reach than the rifle). The left trigger (Shift) couples the drones into a curved screen
that stops most of a hit from the front and the sides – but it tires the swarm (the bar under her health), and a
spent swarm neither screens nor cuts until it has recovered. B (F) takes over a machine (lice, welders, drones, saws,
fuses): for a while it turns on its own and then burns out among them; a person or a boss is only jammed for a
moment. Her skills: a bigger cloud, faster relays, coupled plates, a field medic, short circuits; first aid (her
drones close the suit and the wounds under it) and the cutting storm (the whole cloud spins round her). Swarms of
her own drop: needles that go through, sparks that jump, embers that burst, and their second tier. 95 health. Where
her past is, she has lines of her own – on Kael above all, where the lance's core is the one she installed.

![Ione and her cloud in Velm](docs/screenshots/ione.jpg)

## Level 1 „Die Kühlgedärme“

Heat-exchanger tunnels near Velm's axis: little gravity, fog, rust-red emergency light. Corvin Aske with his Gauss rifle
against rust lice and welder lice: from the start through a condensate cavern (heat exchangers for cover, a raised
shelf, droplet swarms, eleven lice and two welders; a pump gallery off its west side with more lice, scrap and a stim)
up into the hall of exchangers, across a cooling shaft, past the cold store with the empty bodies, to the drone press
that builds new lice from scrap. The cavern and the gallery came on 28.10.2026: the level had a third of level 2's floor
and a quarter of its foes.

- **Low gravity:** long jumps; every shot pushes Corvin back, on the ground a little, in the air a lot.
- **Aiming:** the rifle takes the nearest target ahead (as in Brotherhood of Steel); on the gamepad that is all, since
  the right stick turns the camera (as on the Steam Deck); on the PC the mouse can aim by hand, with a little assist.
  Holding the left trigger or Shift keeps Corvin's facing, so he can back off firing. The rifle heats up.
- **Camera:** turns about Corvin with the right stick or by dragging with the right mouse button, the stick's up and
  down zoom; moving is always relative to the screen; a stick click or Backspace turns it back.
- **Enemies:** rust lice (six legs in a tripod gait, they crouch and leap), welder lice (keep their distance, spit
  molten metal in arcs); they find their way on a flow field.
- **The drone press:** a ram that slams on its anvil (klaxon first, the anvil glows red), hatches that spit new lice,
  two coolant tanks as weak points (marked on screen, the boss bar in tank / core / tank); with both burst, the
  shutters open on the core. Corvin and the hints say what to do; shots on the armour bounce off grey.
- **Areas of their own:** the maintenance access (warm light, crates), the heat exchanger hall (cold blue, many pipes,
  puddles), the shaft (raw rock, rust, cable drums), the cold store (pale frosted panels), the drone works (hazard
  paint, barrels, scrap); signs name them. The level ends on a freight lift down to the Knochenmarkt.
- **Rescue capsules** are checkpoints (and count the deaths, quietly); scrap and stims to pick up; spoken lines with
  subtitles; hints; walls dissolve where they hide Corvin.
- **Difficulty** Leicht (less damage, weaker enemies, health returns slowly), Normal, Schwer; **brightness** in the
  menu; both kept in `settings.txt` beside the program.
- **Sound** is synthesised at start (rifle, hits, lice, press, steam, hum); `--mute` silences it.
- **Languages:** German and English (menu, at first the system's language). Every text lives in
  `assets/text/<language>/` (`key = text`), German fills the gaps; the signs are painted per language, the voices
  are spoken per language (see Voices).

Move with WASD, the arrows or the left stick; turn the camera with the right stick or the right mouse button held;
jump with Space or A; shoot (Dorra: strike) with the left mouse button, the right trigger or X; hold the facing
(Dorra: the shield) with the left trigger or Shift; B or F throws Dorra's blast bolt; Q or Y injects a stim; the mouse
wheel, the shoulder buttons or the right stick's up and down zoom; a click of the left stick or Ctrl rolls out of the
way (a moment untouchable, every 1.4 seconds); Esc or Start pauses (resume, options, restart, quit); F1 frame rate,
F12 picture. E (or A, where something is within reach) opens doors, searches
lockers, reads terminals and talks; M, Tab or the pad's up shows the map of what the hero has seen over the game; I or
C (the pad's View button) open the inventory (gear, supplies, jobs, notes read) and the character page (portrait,
health, damage, upgrades), with the full map as a third page.

The level is a text file, [assets/levels/kuehlgedaerme.txt](assets/levels/kuehlgedaerme.txt): an ASCII map of 2 m
cells (legend at its top), zones with their themes, signs, the keys of the spoken lines and the hints with their
triggers; their words are in [assets/text/de/kuehlgedaerme.txt](assets/text/de/kuehlgedaerme.txt) and
[assets/text/en/kuehlgedaerme.txt](assets/text/en/kuehlgedaerme.txt).

![The shaft](docs/screenshots/l1_jump.jpg)
![The condensate swarm](docs/screenshots/l1_drops.jpg)
![The drone press](docs/screenshots/l1_press.jpg)

## How the figures move

The heroes, the men in suits and frames and the people in clothes move with the clips of Quaternius' two animation
libraries (CC0, `assets/models/quaternius`) on a skinned base body; the plates the figures are built of (helmets,
chest plates, pauldrons, arm and leg plates, boots, backpack and lamp, the weapon, Dorra's shield) ride on its bones
(`Figure::body`, `Figure::solveSkin`). The legs blend standing, walking, a run and a sprint by the speed, their
cycle as long as the clip's planted foot slides (each figure its own body's), so the feet keep still; the jog is the
clip's own only at about 5 m/s (slower, its long strides floated in slow bounds), so up to there the walk shortens
it; the upper body is laid over them: the rifle shouldered (see below) with its kick on a shot, the hammer and the
baton ready, the three blows
(forehand, backhand, overhead, timed so the clip's hit lands with the game's), the shield raised, Ione's swarm cast;
jumps, sitting at a table, huddling on the floor, falling dead. Each limb's plates turn about the body's own joint
and lie along its bone. With the helmet off (in the hubs) the body's own face shows, with the hero's hair as in the
portraits: Corvin's short dark hair, Dorra's red bun, Ione's black crop. The frames twice a man's height (the
Taxator, Okafor's walker, the foreman's crane walker …) move as men do, but no body shows inside their plates.
A hit makes the chest flinch, a heavy blow throws a man back; every hero rolls out of the way (the clip's roll). A
shield (Dorra's, the market guards') comes up by hand, not by the clips' sword block (which raised the right arm
and left the shield hanging): the left forearm upright in front of the chest at three quarters of that arm's
reach, the elbow down and out, the plate turned about the forearm to face ahead. The
clips hold a pistol, so a rifle is shouldered by hand: the chest turns its left shoulder forward (a fixed angle, the
stride's twist taken out), the head looks on ahead, the butt sits in front of the right shoulder, the barrel points
along the heading (a little low while running, up with the kick), and both arms reach the gun (two-bone IK with the
elbows bent down and out; each hand turned to point along it). On steps and edges the body sinks to the lower floor
and the leg on the higher one bends.

**Whole people** (`tools/make_heroes.py`, in Blender with MPFB, MakeHuman's assets, CC0): the heroes
(`assets/models/heroes`) as their portraits have them – Corvin in grey plates over a black undersuit, short and very
broad Dorra in ochre plates with her red bun, thin Ione in a grey-blue maintenance suit – and in
`assets/models/people` everyone else with a portrait (Ysolde in her violet coat, Ottla, Kiri in her orange coverall,
Okafor, Pell, Hale, Lamm, Ruul, Ilka as a girl and grown, Mira, the child, and the tales' Dreier, Brask, Siel and
Josse), nine of the crowd and two soldiers. Each stands on MPFB's game engine rig (Quaternius' bone names, so every
clip fits) with an `A_TPose` clip, keyed from time 0, that stands the body in the animation library's T-pose (each
bone turned, parents first, to point where the library's does; the game retargets every clip from it). Beside each
GLB, `<name>.glb.txt` says what each mesh is: skin and eyes are drawn as they are, hair, brows and lashes cut out
where their texture is clear, clothes and armour tinted per drawing (`Game::dressed`, loaded the first time a body is
wanted). The hero is drawn at their own size with only the weapon and Dorra's shield as boxes; the companions aboard
wear the heroes' bodies; the people to talk to are found by their look's name; the crowd takes one of the nine by
its seed, its clothes in the person's colour; the boarders, guards and heavies wear the soldier's body under the
plates' helmet (the visor shows the faction), the armour in the faction's colour (the armour surface's texture under
its tint). Where a file is missing, the plates and Quaternius' bodies stand in as before.

    blender --background --factory-startup --python tools/make_heroes.py -- corvin --out assets/models/heroes/corvin.glb --preview work/mpfb/corvin.png
    blender --background --factory-startup --python tools/make_heroes.py -- ysolde --out assets/models/people/ysolde.glb

**The people's clothes** (`src/Garments.cpp`): the shader dresses the body – a jacket's colour above the belt, the
trousers' below, a pattern (pinstripes, checks, reflective bands, quilting, worn patches), the sleeves rolled up or
the hands bare – and garments go over it, each made in the body's rest pose round the body's own outline (measured
from its mesh at load) and riding on one bone as the hair does: a long coat (its skirt behind, a flap on each thigh, a
collar), a hood down or up, a scarf, a pack with a bedroll, a satchel, a tool belt with pouches, a work vest, a
collar, a knitted cap, an apron, knee pads, cargo pockets, boots for everyone. What the people do tells what they
wear: dockers (overalls with reflective bands, tool belt, knee pads), traders (coat, satchel), spacers (a quilted
flight jacket), travellers (worn clothes, pack, scarf, the hood), technicians (a checked shirt, vest, tool belt – Kiri),
the street's people and those at a stall (an apron); Ysolde wears a trader's coat and a scarf. On a stool a coat
shows only its collar. `--lineup` with `--shot` lines ten of them up round the hero, each in another outfit.
`--figures 0|1|2` with `--shot` lines figures up in their poses in front of the hero (the hero; the men and the
people; hits, a heavy blow and the roll), best in `--level ../../tools/figures.txt` (`figures_hub.txt`: helmets
off).

**What a body carries on by itself** (24.12.2026, `FigureMotion`, the same in both parts): `Figure::step` keeps for each
figure how ready it is, how it leans, turns, leaps and lands and where its head looks, so no pose switches hard any more.
- *Ready and at ease.* `FigurePose::m_alert`: with nobody to shoot at the rifle hangs across the body, two seconds after the
  last shot; it comes up in a quarter of a second and goes down slowly. Foes who know of nobody stand and walk the same way.
- *Turning.* Who turns on the spot takes small steps (`m_step`) instead of sliding round; in a run the body leans into the
  curve, forward when it starts and back when it stops. Machines and beasts lean too (`FigureMotion::follow`).
- *Leaping and landing.* The leap's pose fades in and out; the knees give by how far one fell (`m_dip`).
- *Hits and falls.* The chest gives way from where the hit came (`m_hitFrom`); who dies is thrown on their back, sits down
  and sinks over, or falls to their knees and on their face, hit from behind (`FallE`). Whom a medic brings back gets up.
- *Blows.* A foe's blows alternate (forehand, backhand, overhead; `m_blows`).
- *People.* Heads turn: to the hero who comes near, to whoever speaks in a circle, else about. In a circle one speaks and
  the others listen and nod; alone people shift their weight, one in five strollers carries something, some stop for a call,
  and who repairs things kneels at the job until someone comes.
`--figures 50` with `--shot` is the film strip of all this, each pose held still.

## Look test (`--lookdev`)

The first room: an observation deck with a glass floor over a gas giant and a nebula, sun shafts, a monolith.

![Monolith and the glass floor](docs/screenshots/final_a.jpg)

## Build and run

    .\build.ps1          # msvc Release; the game lands in bin\msvc\SpaceOpera.exe

**Linux** (WSL2 with Ubuntu 22.04, and so the Steam Deck's native build): `g++-12`, Ninja, the X11 and ALSA headers
and the system's dav1d (`sudo apt install g++-12 ninja-build libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
libasound2-dev libdav1d-dev`); built outside the Windows drive for speed, raylib's sources taken from the MSVC build:

    cmake -S /mnt/g/Tools/Games/DarkConcordance -B ~/build/spaceopera -G Ninja -DCMAKE_BUILD_TYPE=Release \
          -DCMAKE_CXX_COMPILER=g++-12 -DCMAKE_C_COMPILER=gcc-12 \
          -DFETCHCONTENT_SOURCE_DIR_RAYLIB=/mnt/g/Tools/Games/DarkConcordance/build/msvc/_deps/raylib-src \
          -DSPACEOPERA_BIN_DIR=/mnt/g/Tools/Games/DarkConcordance/bin/linux
    nice ninja -C ~/build/spaceopera -j 4      # bin/linux/SpaceOpera, reads assets/ from the source tree

It plays under WSLg (the films too: dav1d 0.9's settings where 1.0's are missing). GCC builds with `-fwrapv`, so an
`int` that overflows wraps round as with MSVC and a seed lays out the same level on both (`hashCell` had built other
house fronts before). The Windows build also runs under Wine 6 (Proton's ground): the player's files are copied by
hand, not with `std::filesystem::copy_file` (Wine lacks the `CopyFile2` it calls), and Barlow stands in for the
missing Bahnschrift.

**The manual** (`docs/manual/DarkConcordance-Handbuch.pdf` and `DarkConcordance-Manual.pdf`, German and English):
the prose in `tools/manual/chapters_de.txt` and `chapters_en.txt` (Sunstreak's small markup: chapters, sections,
lists, tables, `[shot NAME]` pictures, `[table NAME]` tables made from the sources – the controls from
`src/Bindings.cpp`, the difficulties from `src/GameShared.h` and `Game.cpp`), the pictures taken by the game itself in
each language (`tools/manual/shots.txt`, muted, three at a time), printed to PDF by Edge in headless mode. It tells
nothing of the story.

    py -3 tools/manual/make_shots.py      # docs/manual/shots/<de|en>/*.png
    py -3 tools/manual/make_manual.py     # the HTML and PDF of both

The title menu shows the version (CMake's `PROJECT_VERSION`) in its corner, and a crash report names it.

**The icon** (`python tools/make_icon.py`): a dark sun in eclipse with an amber corona and the Fringe's nine stars on
an arc under it, drawn in code; `res/darkconcordance.ico` (16 to 256 px) is the Windows program's icon
(`res/darkconcordance.rc`), `src/IconPng.h` (128 px) the window's on every platform, `res/darkconcordance.png`
(512 px) goes into the Linux package and onto the manual's cover.

**Menu test** (`--menutest "wait300,down,ok,shot:NAME,…,quit" --menudir DIR`): the menus' keys played from a script
in a real window that does not take the focus (up, down, left, right, ok, back, waitN frames, shot:NAME takes the
whole window, menus and all, quit); for the display options (window and borderless, sizes, vsync, the frame cap,
the HUD, the minimap), the saves, the hero's choice and „Wie beginnen?“. A script that starts a game stops there
(play reads no menu keys), so it ends before.

**Release packages:** `.\Deploy\build_release.ps1` builds and packs `dist\DarkConcordance-<version>-windows-x64.zip`
(the exe renamed DarkConcordance.exe, the assets without `assets/raw`, `README.txt` from `docs/README-player.txt`,
`LICENSE`, `docs/CREDITS.txt`, the manual as `Handbuch.pdf` and `Manual.pdf`) and, through WSL, `Deploy/build_linux.sh` packs
`dist/DarkConcordance-<version>-linux-x86_64.tar.gz` the same way with the system's dav1d in `lib/` (the program's
rpath `$ORIGIN/lib` finds it there first, so the Steam Deck needs no dav1d of its own). The version is CMake's
(`project( SpaceOpera VERSION … )`).

Tests and pictures without a window (always silent):

    bin\msvc\SpaceOpera.exe --shot work\a.png --autoplay --report --warm 600 --hero dorra     # the prologue
    bin\msvc\SpaceOpera.exe --shot work\a.png --level kuehlgedaerme.txt --autoplay --report --warm 900
    bin\msvc\SpaceOpera.exe --shot work\a.png --level velm.txt --autoplay --report --warm 120              # the hub
    bin\msvc\SpaceOpera.exe --shot work\d.png --level velm.txt --flags job1,done.kuehlgedaerme --talk ysolde
    bin\msvc\SpaceOpera.exe --shot work\b.png --level kuehlgedaerme.txt --at 25,25 --face 180 --awake --fire --warm 4
    bin\msvc\SpaceOpera.exe --lookdev --shot work\c.png --at 0.6,-4.3 --face 145 --walk
    bin\msvc\SpaceOpera.exe --shot work\k.png --level knochenmarkt.txt --seed 3 --herolevel 5 --loot 12 --autoplay --report --warm 1500
    bin\msvc\SpaceOpera.exe --shot work\t.png --level tiefen.txt --seed 1 --dumpgen work\tiefen_1.txt --warm 1

`--report` writes the run (finished, time, deaths, kills, shots) into `spaceopera.log` beside the program; `--bench n`
renders n frames first and logs the time per frame; `--quality low|middle|high` picks the graphics (pictures are drawn
high otherwise), `--w`/`--h` the size (1600x900, on a Steam Deck 1280x800), `--ss` the scene's scale; `--pad
keys|xbox|ps|deck` the buttons in the texts, `--colours 0|1|2` colour vision, `--cycle n` a New Game+'s cycle,
`--savefile FILE` writes the save a capsule makes, `--loadfile FILE` goes on from a save. `--autoplay` without `--shot` lets the autopilot play in the window. `--coop hedda|kasimir|malin` puts a second hero beside the first, played by the autopilot; `--daily` plays the day's challenge; `--png` takes the PNGs where a DDS stands beside them. `--difficulty leicht|normal|schwer` overrides the saved setting; `--menu` puts the title menu over a `--shot` picture;
`--camyaw deg` turns the camera, `--camrise h` lowers it (its height over a distance of 8.1; 1.5 looks from the
side), `--clip s` writes the warm-up's last seconds as pictures (`<shot>_NNNN.png`, 15 a second, to see motion by),
`--move x,y` holds the left stick during the warm-up, `--parade` sends people (strolling, Ilka running, fleeing) and
boarders (charging, advancing, a heavy walking) to and fro before the hero at the game's speeds, `--hunt
kinds` wakes enemies of those kinds or creature families (`louse,shield,beast:2,…`) in a row ten metres north of a
hero who cannot be hurt (with `--camyaw 90` they come from the side), `--figures 3` the shield: Dorra and a market
guard ready, blocking, blocking while walking; `--lang de|en` picks the
language; `--hero dorra|corvin` skips the choice; `--level FILE` starts elsewhere than the prologue; `--flags a,b`
sets what has happened, `--talk id` opens a conversation and `--shop 1|2` the trader or the workshop for the picture;
`--panel 0|1|2|3` shows the inventory, skills, character or map page, `--map` the map over the game; `--seed n` picks
a generated level's layout, `--dumpgen FILE` writes the generated level file, `--herolevel n`, `--loot n` (items
scattered round the hero) and `--xp n` set up a hero for tests, `--trace s` logs the run (and the music's piece and
heat) every s seconds. `--silent` runs the sound (device, music, backgrounds) at volume 0, also with `--shot`;
`--campaign` (with `--shot`, `--autoplay`, `--warm s` per place) plays the story's fighting places in order from
`--level` on with what is gained carried on – between them better finds put on, the rest salvaged, stims, the
workshop, Kiri's work and crates bought – and logs a `CAMPAIGN:` line per place (hero level, area, time, deaths, kills, scrap, the gear's worth);
`--savefile FILE` keeps the hero at the end, `--loadfile FILE --plus` begins a run with them carried over, `--difficulty leicht|normal|schwer|albtraum`;
`--runseed n` starts the run from another seed (the items and the generated places; a run is otherwise the same each
time, so `tools/run_campaign.py OUT hero:difficulty:seed ...` judges a balance by the mean of several seeds);
`--keep DIR` keeps the hero as they come to each place (`DIR/<place>.txt`, to play that place again with
`--loadfile`), `--places n` stops after n places; where the autopilot makes no progress for four minutes, the campaign
test puts the hero on at the next waypoint (or the lift, the boss, the machine), logs a `STALL:` line and counts it
in the place's `stalls=` (a weakness of the test's autopilot to look into, not a pass); `--slots` shows the saves, `--tier n` the Depths' tier, `--crash` crashes on purpose (the report);
`--playlog FILE` writes the play log there, `--lootfilter 0|1|2` sets the loot filter, `--stash n` puts the bag's
first n items into the stash for the picture, `--bind "<name> <key> <pad>"` binds otherwise (as in the settings),
`--controls` puts the controls' page over the picture, `--photo turn,tilt,zoom` takes it in the photo mode;
`--scoretest FILE` mixes a scripted stretch of music (title, a level calm to fight, a boss, the stingers, a change of
takes) into a WAV without playing it; `--dumpsound DIR` writes the synthesised effects and backgrounds as WAVs.

## Music and sound

**The music follows what happens.** It is a dark space opera (orchestra, deep choir, analog synthesizers, sub-bass
drones), and every world has an exotic colour of its own (throat choir over Hallig's mudflats, bowed glass under Tamar's
two suns, ritual frame drums on Lohe, a theremin under Skerra's aurora); the accordion belongs to the Hanse alone. Every
place has its piece in three layers that play in lockstep: calm while nobody is near, tense with an enemy close and
awake, its third layer with two. With three or more (a champion counts two), or any with the hero below 30 % of their
health, the place's fight piece takes over; its fierce layer swells in from three enemies to seven, and five quiet
seconds after the last enemy the calm piece comes back. Badly hurt, the hero hears the music run ahead of the fight
(past the tense layer, most of the fierce one). Boss fights have a piece per kind of foe (`bossmusic`: a machine, a mob,
a duel with someone known, the gentle fight, the last one) whose rage layer comes in for the boss's second half or with
the hero near falling. Pieces cross-fade; stingers mark a boss beaten, a champion stepping out or the hero down; the
acts' ends, the endings and the films have pieces of their own; the title menu has the main theme. Each piece has two
takes, which take turns every second time round. A level's pieces are decoded when it loads, so a fight's music is there
when the fight begins; `musicafter <flag> <piece>` lets a place change its piece later in the story. „Musik“, „Stimmen“
and „Effekte“ in the menus set the volumes of the music, the voices and the effects with the places' backgrounds
(`settings.txt`); they apply at once, to a line being spoken too.

| Piece | Where | Layers |
|---|---|---|
| title | title menu, choice of hero | – |
| prolog2, prolog_klammer, prolog_frachter (each with `_fight`) | the prologue's three sides | calm, tense, threat; fight, fierce |
| sund, sund_late, hansetag, annabrock, annabrock2 | the harbour, after the riot, the Hansetag, the coaster before and after the shutdown | – |
| lotsenturm, speicherstadt, schauerhalle, spiegelfeld, archiv (each with `_fight`) | Act I | calm, tense, threat; fight, fierce |
| hallig, tamar, brise, lohe, geschenk, kehr, saatstelle (each with `_fight`) | Act II | calm, tense, threat; fight, fierce |
| hallig2, brandt, skerra, gruenderflotte, abwrack, muehle2 (each with `_fight`) | Act III | calm, tense, threat; fight, fierce |
| sund2, pruefstelle, archiv2, schuetting, tiefen (each with `_fight`) | Act IV, the Depths | calm, tense, threat; fight, fierce |
| erz_hedda, erz_kasimir, erz_malin, erz_lotse (each with `_fight`) | the tales | calm, tense, threat; fight, fierce |
| boss_h, boss_machine, boss_mob, boss_kin, boss_gentle, boss_final | the boss fights (`bossmusic`; boss_h without one) | fight, rage |
| victory, champion, death | stingers | – |
| loss | the prologue's last scene | – |
| act1end2, act2end2, act3end2, end_1 … end_4, epilogue | the acts' ends, the endings, the epilogue | – |
| act2_start, act3_start, act4_start, tale_hedda, tale_kasimir, tale_malin, tale_lotse | the films (and those of the prologue and the acts' ends above) | – |

**Backgrounds:** a recorded loop per place (`ambience` in the level file: ship, street, coolant, market, depths, suit,
water, vault; Act II's shiphub, ice, clouds, dusk, ark, plasma, snow, transport, alien; Act III's and IV's ring,
clinic, arena, yard, hearing, cryo, heat, siege, cutting, stream, furnace, servers, net; the tales' rain,
nightshift, kalvar and memory) in `assets/sound`; without one the synthesised hum plays as before.

**How it is made** (`tools/make_audio.py`): the pieces are written in [tools/music.json](tools/music.json) and made by
the AudioGenerator's soundtrack mode (ACE-Step 1.5 XL, local; loops cut to the measured beat grid, the tense layer a
cover of the calm one, so both layers of a take share one grid; the fight pieces made on their own: covers barely
follow a changed style, a fight needs a piece of its own). The backgrounds are written in
[tools/ambience.txt](tools/ambience.txt) and made by TextureGen (Stable Audio Open), cut into seamless loops. Both are
levelled against the game's own sounds (`--dumpsound DIR` writes the synthesised ones as WAVs) and stored as OGG
Vorbis, the music at quality 4 (~128 kbit/s), the backgrounds at quality 3: the format raylib plays, small, and
transparent enough for music. The game decodes a piece in the background when it is wanted and mixes the layers
itself (Score.cpp), so layers and takes stay sample-exact. Licences: ACE-Step 1.5 is MIT; Stable Audio Open 1.0 falls
under the Stability AI Community License (to be checked before a sale).

    G:\Tools\PythonSkripts\AudioGenerator\venv\Scripts\python.exe tools\make_audio.py music      # [--encode-only]
    G:\Tools\PythonSkripts\AudioGenerator\venv\Scripts\python.exe tools\make_audio.py ambience   # [--encode-only]

## Voices

Every line is spoken, in German and in English: what the heroes say in the levels, the companions, the people in the
conversations (Ysolde, Unzu, Ottla, Kiri, Hale, Ilka …) and the machines (HAUSMEISTER, the ships of the Concordance,
the cores). Each hero has their own take of every line they say, so Corvin, Dorra and Ione sound like themselves
whoever is played. Conversations speak each step as it opens and fall silent when they close; the heroes' answers are
read, not spoken. Stage directions in brackets stay on screen only. A line without a voice in the chosen language
plays the German one, a line without any is shown for as long as it takes to read. A narrator reads the epilogue's
cards (an old chronicler's voice), each as it shows, the first after the ending's film; turning a card stops him.

**How it is made** (`tools/make_voices.py`, Qwen3-TTS 1.7B, Apache 2.0, local on the GPU from
`G:\Tools\VoiceLab`): every figure gets a voice per language, designed from a description in
[tools/voices.json](tools/voices.json) and spoken on a few of its own lines; that clip is kept in `tools/voices/`
(the heroes' come from the samples the voices were chosen by) and cloned for every line, so a figure keeps its voice
for lines written later. A take whose length does not fit its text is made again. Radios, machines and loudspeakers
get their effect afterwards; all lines are levelled to -17 LUFS (a step above the effects) and stored as OGG Vorbis
(quality 3) in `assets/voice/<language>/<key>.ogg`, `<key>.<hero>.ogg` for the heroes' takes.
`work/voice/voices_<language>.wav` has all voices one after the other, to listen to.

**Checked by ear, a machine's:** `tools/check_voices.py` lets Whisper (large-v3-turbo, faster-whisper from Text2Video's
venv, on the GPU with miniforge's CUDA 12 libraries) transcribe every take and every voice clip and compares them with
their texts, numbers left out (Whisper writes digits). A take below 0.8 goes to `work/voice/redo_<language>.txt`; a
voice clip that does not end as its text does is reported, because every clone then says the missing rest first (it
happened once: the lance's German voice). Names (Kael, Hale, Sarrath) and counted numbers are the usual false alarms.
The first full run: 2548 takes, 4 redone.

    set PYTHONNOUSERSITE=1
    G:\Tools\VoiceLab\env-qwen\python.exe tools\make_voices.py --list               # lines per figure
    G:\Tools\VoiceLab\env-qwen\python.exe tools\make_voices.py                      # what is missing
    G:\Tools\VoiceLab\env-qwen\python.exe tools\make_voices.py --who unzu --force   # a figure again
    G:\Tools\Text2Video\venv\Scripts\python.exe tools\check_voices.py [--refs]      # Whisper against the texts

A figure's new voice: delete its clips in `tools/voices/`, change its description, run with `--who` and `--force`.

## Films

Thirteen films (about ten minutes, 30 to 75 seconds each) carry the big moments: the prologue's opening (a moon cut
open, the refugee fleet before the red dwarf, Ilka at the porthole, the patrol that watches, the skimmers at the
airlock), the end of Act I (Mother Sevenfold's last body, the empty core vault, Unzu's offer, the departure), of Act II
(the boarding, the Mill up close, the cores in the hold, the Collegium's ships) and of Act III (Ruul's cell, the
Lullaby, Ysolde, the Mill over Velm), the openings of Act III (waking in the clinic, Ring Serenity) and Act IV (Velm
besieged), the three endings before the epilogue's cards, and the openings of the four tales. A level names its film
(`film <name>`, once per game; `endfilm <name>` when all goes white at an act's end); the endings play
`end_a`/`end_b`/`end_c`. The game holds while a film runs; a press asks, a second one skips.

The films are photographic and silent: the game speaks their lines in the chosen language with the same voices as
everywhere (the hero played says the hero's lines), draws the subtitles and plays the film's music cue under them.

**How they are made** (`tools/make_films.py`, all local): the shots are written in [tools/films.json](tools/films.json)
(picture, motion, lines), their words in `assets/text/<language>/films.txt`. `pictures` paints each shot with FLUX.2
in WSL2 (the speakers' portraits as references for faces; a contact sheet per film in `work/film/<film>/sheet.jpg`),
`motion` sets each picture moving with LTX-2.3 distilled through Text2Video's production batch in WSL2
(`~/Projekte/Text2Video/LTX-V`, fp8, each model loaded once; silence as its sound, so no mouth moves), each shot as
long as its lines need in the longer language, `cut` cross-fades them and encodes AV1 (SVT-AV1, CRF 23) in IVF with
a cue list beside it (`assets/films/<name>.ivf` and `.txt`). The game decodes them with dav1d (BSD-2, built for MSVC
into `third_party/dav1d`, 8 bit, no assembly: 1280x704 at 24 fps is easy for the CPU).

    python tools\make_films.py all                        # what is missing
    python tools\make_films.py all --redo prolog:3        # one shot again (picture and motion)
    SpaceOpera.exe --level velm.txt --film act1          # a film over a level (tests)

## Textures

    G:\Tools\ImageGeneration\venv\Scripts\python.exe tools\make_textures.py [--force NAME ...] [--only NAME ...]
    G:\Tools\ImageGeneration\venv\Scripts\python.exe tools\make_textures.py --lang en    # only the English signs

Gemini's image model on Vertex AI (the PC's gcloud ADC, project `plenary-office-432719-u6`); Imagen 3 and 4 are gone
(404). The pictures are made seamless, the baked light removed, normal, roughness, metal and occlusion maps derived.
Sign plates are painted once per language from the `sign_...` lines of the text files.

`--local` (make_dress.py, make_items.py) paints locally instead, with no quota and no cost: FLUX.2-dev on the GPU in
WSL2 (`tools/flux_wsl.py`, Text2Video's conda env `flux` and model cache, FLUX.2's own text encoder in 4 bits; about
45 s per picture on an RTX 5090). Under Windows the same pipeline only paints noise. The decals and variants painted
after 27.10.2026 come from there.

The later places have walls and floors of their own (Game::themeSurfaces): plaster and alley paving in the drums,
hull plates, the Core Bank's ceramic and polished stone, glacial ice and snow, dust and sandstone, the refinery's
rust-red deck, the ark's padded walls, lawn and hedges on the ring, clinic tiles, arena sand and sandstone, yellow
construction plating, veined stone, hoarfrost, scorched plates, regolith, slag, server racks and floors, the net's
grid and its walls of memories; for the tales rain-dark brick and wet cobbles, a workshop's tool walls, ochre rock
and mine floors with rails, a farm yard's soil. A level may choose others for a theme (`walltex theme texture`, `floortex theme
texture`; the drowned quarter has algae and wet floors). The speakers have portrait paintings
(`tools/make_portraits.py`); Ilka has two, the child of the prologue and Velm (painted locally with FLUX.2) and the
woman of thirty-nine she is in the Net (`ilka39`).

    G:\Tools\ImageGenerationenv\Scripts\python.exe tools\make_dress.py [--local] [--part k/n] [--force NAME ...] [--list]

The dressing (`tools/make_dress.py`, `src/LevelDress.cpp`): every wall and floor texture has two variants
(`<name>_v1`, `_v2`, their colours pulled towards the plain one's), which the levels lay as a patchwork – floors in
ragged patches of a few cells, walls in short runs. About 150 decals are painted and keyed out
(`assets/textures/decals`, listed with their size, roughness, glow and the places that use them in `decals.txt`):
oil, rust and coolant on the works' floors, cracks, scorch marks, boot prints, painted markings, litter and chalk in
the streets, guidance lines and emblems in the clean halls, frost and snow drifts, sand and tracks outside, glowing
glyphs in the object of Tesh, leaves and flowers in the gardens; on the walls rust streaks, soot, impacts,
propaganda and advertising posters, wanted posters, safety plates, graffiti, neon signs, screens, banners, frost,
ivy. Stains multiply what is under them (its grain shows through), the rest is blended; neon, screens and glyphs
glow and light their surroundings. Each place adds clutter by the walls of its wider rooms (gas bottles, cable
drums, pallets of sacks, workbenches, vending machines, noodle stands, scooters, fruit stalls, terminals, cleaning
robots, care trolleys, cryo canisters, a heater glowing in the cold, racks of frozen samples, boulders, sensor masts,
supply crates, crystals, stones hanging around a light, bushes, bird baths, lamp posts …; about sixty kinds) and a show piece in the middle of its larger
rooms: a reactor column, a heap of ore under a crane, a worn drill head, a fountain, a founder's statue, a column
of advertising light, a model of the station, a planter with a tree, cryo tanks, a crashed shuttle's nose, a dish,
a monolith. Corridors stay clear; the autopilot walks around them. Textures are kept from level to level and freed
when a level does not use them.

**Detail on the walls and their tops** (28.10.2026, measured against Baldur's Gate: Dark Alliance's 80–180 kinds of
pieces per level): every wall face carries fittings of its kind of place, flat on the wall so nothing stands in the
way – in the works and ships a girder along the top with knee braces, kick plates, junction boxes with their
conduits, pipes with valve wheels, vents, ladders, breaker cabinets, caged lamps (some of them light the place),
sealant canisters, gauges, data terminals, cables along the foot of the wall; in the clean halls panel seams, a lit
cove, displays, handrails, data ports, cabinets; in the cold heater pipes with rime, quilted insulation, thermostats;
outside rock bolts, mesh, the legs of steel mine arches, cables on hooks, floodlights; in the object of Tesh lines of
light, stepped relief, crystal nodes; planters and trellises in the gardens; panelling and sconces in the bar. The
tops of the walls (which the camera looks down on) get a coping along their edge, runs of pipes, cable trays or ducts
that line up along a wall, lines of light, and now and then an air unit, a tank, a cabinet or a mast with a red
light. All of it dissolves with its wall when the wall stands between the camera and the hero. The floors get flat
things to walk over – hatches with handles, cable bundles across the floor, guidance lights along the corridors, vents,
rime, pebbles, glowing nodes – and every door a status light over its lintel and a control panel on its jamb.

**Things that break** (`src/GameBreak.cpp`): supply crates, fuel drums, gas canisters, equipment cases, glass tanks of
glowing coolant, cable spools and, in the object of Tesh, crystals stand in ones, twos and threes by the walls of the
wider rooms (20 to 170 per level, never in a corridor). Slugs, swarms, hammer blows and blasts break them: they jolt
when hit, burst into pieces that fly, bounce and lie a while, spill their light, and now and then hold scrap, a stim
or a find. The autopilot's report counts them (`broke=n/m`).

**What lies on the floor** is the find itself: each hero's weapon (Corvin's rifle, Dorra's ram hammer, Ione's swarm
gauntlet, Unzu's blade module), a chest plate, a helmet with its visor, gloves and boots in pairs, an implant's
capsule, a harness with pouches, a shield emitter, a power cell, a module's board; a beam of light over the better
ones shows their rarity.

**The rooms' shapes** (28.10.2026; no columns): the walls stand on a grid of 2 m cells, so from above every room was a
set of square corners. Now three of four outer corners of the walls are cut off at 45° (bulkheads light the bevel
with a line in their place's colour), more than half of the rooms' inner corners are filled with a slanted block,
now and then a cell of a straight wall stands back 35 cm as a niche (a dark floor plate, two strips of light in
bulkheads), and along the straight walls of the larger halls of works, clean halls and the cold, where the walls are
high enough to walk beneath, galleries run on brackets: a walkway of slats, a railing, a ladder up the wall at one
end, lights beneath on the floor below (six at most a level; they dissolve like the walls when they hide the hero).
Per level 20-170 cut corners, 10-80 filled ones, up to 110 niches and two to six galleries (`Level::planShapes`).
Only the look changes: the cells the hero walks are the same. `--level ../../tools/hall.txt` is a hall with all of
it.

**Heights to fight on:** in nearly half of the larger rooms indoors a walkway runs along a long wall, a metre and a half
up with two steps at one end, and at the other end stands one who shoots from up there (the level's own shooters;
`raise r c h` in a level file raises a marker's cell, since the map holds one character a cell). Every edge that drops
more than 0.9 m has a railing. Heroes, foes and the autopilot take the steps; the drop is a jump down.

## Added for part 2

Level keys: `gentle 1` (nobody dies: the hero is carried to the lock, deaths are not counted), `riot 1` (hits into a
crowd startle it; every third time a militia squad comes), `bunting 1` (pennants of the fourteen ports over the
streets), `ringstyle city` (the ring band as a city of roofs and harbour basins), `tide 1` with `flares <s>` (the
storm cycle as a flood tide: blue-green, spray over the open decks, its own texts), `arches <n>` with
`genthing arch <rate> door` (probe arches in the way into rooms on the way: an alarm and a squad; Malin fools them),
`teller <hero>` (a place told from another hero's side), `bossname <key>` now names machine bosses too and puts every
boss into the codex. `genthing ... door` places a thing in a room's way in. Heroes: Kasimir's guided fire (no spread,
round shields) and sticky mine (`MineWait`), Hedda's thrown crates and magnet hooks, Malin's harpoon cables and two
survey drones, LOTSE as a spider in its tale. A guardian's or a leader's "shielded" gift is smaller and comes back
slower than a champion's. A crystal cluster (the breakable) rings when it breaks: enemies within five metres are hit and dazed.
`rafts <n>` / `sleds <n>` (GameRides.cpp): up to n platforms over gaps of 6-16 m straight across the void between two
landings, where the way round on foot is at least 24 m longer and not near the guardian's hall; a raft (a Treibender,
`S_DRIFTER`) drifts to and fro by itself, a sled crosses when stood on 0.6 s and comes when one waits at the far
landing; `groundAt` knows them, the hero standing on one is carried. `cranes <n>` with `genthing crane <rate> main`:
gantry cranes over open yards (rails along the longer side), the load hunts the hero, locks (a red frame, 1 s), drops
(30 % of the hero's health, 60 % of an ordinary foe's, 20 % a champion's, 6 % a guardian's); for Hedda and LOTSE
(`cranesOurs`) they hunt the foes and never hit the hero; the autopilot steps out of a glowing frame. Malin freezes
the machines she brings down (`freezes`, GameMalin.cpp: what her takeover could take, not one burnt out after it, not
in a tale): no burst, a frozen bomber stays cold, a memory block with a cold light stays on the floor, and a plaque
flag `frozen.<n>.<the place's name key>` goes into the save; the epilogue's card "The Memorial Wall" lists them from
no. 2301 with words chosen by the number (`wall.w.1..24`), and SIEL and COUNTER get a card per ending when met.
`winches <n>` with `genthing winch <rate> main` (GameHerds.cpp): up to n harvest winches at the decks' edges (the
nearest edge within six cells of the thing), a usable of kind 3 whose line hangs into the haze; cut loose by half or
more sets `herds.freed` (in the save: COUNTER's greeting `zf1`, the Losrat's pilot `hl5f`), and when the boss fight
starts COUNTER's harvest drones cut 15 % off the ship (a boss foe, or each weak point of a machine boss such as
Brise's Bell once it fights) and for 20 s take over up to three machines within 60 m for 25 s each, or, with none to
take, cut at its men near the hero (`zaehler.helps`); else `zaehler.away`. `cranks 1` (GameUse.cpp): no power, a door opens only while the hero stays
at it (2.4 s, Hedda's harness twice as fast; walked away, it stays half open and is cranked on later). `charges n
first last` with `genthing charge <rate> main` (GameCharges.cpp): n charges (usables of kind 4), their fuses running
out from the nearest (first s) to the farthest (last s); stilled by staying at one 2.2 s, a fuse run out blows its
row (a blast of 40 round 3.4 m); with `jens.spared` a third of them (the farthest) are still from the start and Jens
says so on the radio (`jenshelps`); the HUD names how many and the next fuse; the outcome goes into the save
(`archive.whole` or `archive.scarred`, the epilogue's card "The Charges"). `musicafter flag piece` (Level.cpp, applied at the load in Game.cpp): a hub that sounds different later in the story (Sund after the dockers' hall, the Anna Brock in Act III). `mirrors n` with `genthing mirror <rate> main`
(GameMirrors.cpp): steering mirrors (usables of kind 5) in a level with `pulses`; each one turned sends the next 3
beams along the row or column through the enemy with the most others in it (within 22 m, seven cells either way),
never along the hero's own (`mirrorCut`). The autopilot (`autoWork`) goes to a winch, a charge or a mirror within
12 m on its floor when no foe is awake within 10 m. `below clouds`: the herds of Treibende hang in the
haze below the decks over the abyss (they used to hang at the camera's height and could hide the hero). A stall in an autopilot run logs the level's seed and the boss (`--seed` repeats the map).


**The second expansion** (29.10.2026). Six creature families of part 2's worlds (GameFamilies.cpp; `natives`): `mudworm`
(Hallig: a mound under the mud that nothing reaches runs at the hero, the worm comes up beside them, bites and whips once
or twice and goes down again; the grown ones drag the hero in; arch BURROW), `prism` (Tamar, Malin's tale: a glass
moth whose beam shows as a line for 0.9 s and then burns along it), `skyray` (Brise: circles 3.4 m over the hero, marks
its dive with a shadow, swoops through and climbs; it flies as a drone does; arch SWOOP), `brimstone` (Lohe: hops, lobs
sulphur that leaves corroding pools), `wisp` (Skerra: sparks within 8 m of each other are joined by an arc that hurts
whoever crosses it; slow green orbs; a shock ring when one goes out), `puffball` (the founders' fleet, Brandt: rooted;
puffs a corroding cloud of spores when the hero comes within 3 m, lobs spores from afar, bursts). Lobs are `Blob`s with
a kind (molten metal, sulphur, a bottle of fire, spores) that leave their ground where they come down. Eight foot
soldiers (GameFoes3.cpp), made from the soldiers a level already has by `foevariant <name> <share>`: `holder` (a
Collegium drone that grips the hero from above and carries them back where it came from; a dodge or a quarter of its
health shot off frees them; it hurts nobody), `cloak` (unseen but a shimmer until 5 m or a hit, passed over by the aim;
its first blow out of the cloak hits twice), `mirrorshield` (shots from the front and from afar go back where they came
from), `netter` (a weighted net: the hero at 30 % speed for 2.2 s, a dodge tears it sooner; for 3 s after it no other net
catches them), `pulser` (a blue ring
charges 1.2 s, then a slow pulse: the hero's skills dark for 4 s), `harpooner` (aims 0.8 s, then a harpoon on a line
pulls the hero in), `firebrand` (bottles of fire), `roper` (waits 7 m up out of sight and drops when the hero comes
within 7 m, the landing a blow all round). The factions `harvest`, `unbedingt`, `founders` and `salvage` have their
colours; `security` is now the militia's blue-grey. Five bosses in their own frames (`bossvariant 9..13`): the Dyke
Breaker (its stomp sends a surge of water that throws the hero out; calls net throwers, then mud worms), Jens Brock (a
shutdown ring at each stage), Inspector Oltmanns (rings that shut the skills every 9 s, fewer as he weakens), the
militia's enforcer walker (nets from its cannon), Fenja Roloff (her stomp sends a ring of frost out that slows whom it
catches, and leaves rime where she stood; calls holding drones, then frost cores). A ring runs out over the floor and catches who stands on the ground where it passes (a jump or a dodge clears
it). Eight room themes with their own props by the walls, waist-high counters and show pieces (LevelDress2.cpp), the
rest of their dressing from a kin of part 1's: `mudflat` (beacon poles, mussel beds by glowing tidal pools, groynes; a
stranded cutter, a beacon tower), `sluice` (sluice wheels, turquoise pump housings; a sluice gate), `crystalwood`
(towers of glass in both suns' colours; a cluster as tall as a house), `raft` (gas bladders on their lines, rope and
harvest hooks; a mast with its bladder), `sulphur` (smoking vents, sulphur needles, vents that hurt in the generated
rooms; a sulphur cone), `aurora` (magnetic masts with glowing coils, shielded boxes; a coil tower), `hullgarden` (trees
in verdigris tubs, brass lamps, raised beds; a greenhouse dome), `kontor` (merchant fronts with bulbs and pennants as a
street's, painted containers, barrels, flag poles, market counters; the fourteen ports' flags round a fountain). Their
walls and floors by theme in `Game::themeSurfaces` (dyke stone and mudflat, tarred timber and planks, glass cliff and
crystal field, bladder and raft weave, sulphur rock and sulphur, instrument hut and black glass, garden hull and earth
beds, merchant house and harbour stone; the common ones until they are painted), and the places that had none their own
by `walltex`/`floortex` (the archive's brass drawers, Kehr's ring ice and plates, the Prüfstelle's inspection tiles, the
Saatstelle's comet crust, the Depths' keel rust, the breakers' scrap plate, the warship's white, the Mill's earth).


**Second round** (30.10.2026, the user: few materials for places this different): every world its own sky (`sky`: a 16:9
picture the sky shader lays round the scene, seen mostly where the camera looks down past the floors; Hallig's tidal sea
under its moon, Tamar's crystal plain under two suns, Brise's cloud sea, Lohe's gas giant, Skerra's aurora, Kehr's ice
ring, the Saatstelle's comet, Brandt's copper forest, the Gift's pearl sky, the founders' fleet, the breakers' field,
the Mill's melting sun, Malin's ice moon, Sund's harbour ring; only the freighter and the warship keep part 1's nebula),
25 more walls and floors given to the places' other themes by `walltex`/`floortex` (stilt steel and wet sand, sandstone
and survey decks, airship decking and the slaughter ship's plates, lava crust and mine plates, frost ferns and station
panels, founders' brass and rope planks, violet bark and the company's floor, ring snow, lawn and pearl tiles, lab white
and comet ice, the archive's grating, the inspection floor, hulks, the Mill's plates, warehouse brick and dock planks)
with two variants each, and decals of the new worlds in their own groups (`tidal`, `crystal`, `raftdeck`,
`sulphurfields`, `auroranight`, `founders`, `hanse`).

**Balance** (30.10.2026, the user: play every difficulty until it is right). The campaign test is the same each time
for a seed (`--runseed`), and a small change shifts every later dice roll, so one run says little (Malin on Schwer: 11,
27, 18 and 55 deaths for four near-identical builds); the balance is judged by the mean of several seeds. Changed: the
mud worm (it hurts 10 instead of 13, the mud heaves 0.55 s before it bites, the young bite once and the grown twice
instead of two and three times, 2-3 s under the mud before it comes again; Kasimir had died 48 times in Hallig on Schwer), Hallig's natives crabs before
worms, its density 1.05 and champions 26 % (an act's first place jumped from 0.95 to 1.12 and 30 %), the dockers'
hall 0.9 and 22 % with a fifth net throwers (it was the Schwer wall at the third place), a grace after a net, Fenja's
frost a ring instead of a pool under her (Hedda fought her standing in it); the factors toughness 0.75 / 1.1 / 1.4 / 1.9
and harm 0.55 / 1.15 / 1.7 / 1.9 (Leicht / Normal / Schwer / Albtraum; they were 1.0 / 1.3 and 1.0 / 1.35 / 1.7), and on
Schwer two areas' allowance in the first act of a first run instead of one, while the gear is thin. Deaths per
campaign (Kasimir / Hedda / Malin, mean of the seeds) against part 1's (Corvin / Dorra / Ione): Leicht 0.5 / 0 / 0.5
(1 / 0 / 0), Normal 1.7 / 8.3 / 7.7 (2 / 9 / 7), Schwer 22 / 43 / 11 (24 / 43 / 17); every place finished on every
difficulty. These are the autopilot's as part 1's were measured: one that never dodged, so Hedda's deaths were mostly
the bosses' stomps (Dorra's too).

**Before the release** (30.10.2026, the user: fix what is open). The autopilot now rolls out of a frame's stomp when
the leg is up and it stands within reach (Hedda on Schwer: 2, 10 and 10 deaths instead of 27, 32 and 77; the balance
stays as it was matched, the game is the same). Its stalls, each caught with `--keep` and played again from the kept
hero: a ranged hero backing off from a foe within 2.5 m backed into a wall for good (Malin against a sluice gate, a
shield bearer in front taking every shot; Hallig, the founders' fleet, Sund in the emergency): it backs off only where
no wall is, else aside with a roll; in the lee of a meter (the dose, the cold, the star) it now waits until the suit is
full instead of going on along the way into the open and back (Hedda in Lohe for five minutes); a cell stuck at three
times is no way through for 30 s, no longer for good. A boss's helpers come only onto floor at its own height. Whisper's
check (`tools/check_voices.py`) leaves the game's names and what is heard in their place out, reads "94%" as the
words, compares a short line also letter by letter (compounds, contractions, spellings) and takes `--only`: of the 41
takes the second check had flagged, all were names, numbers, spellings or homophones; two were spoken again anyway,
Malin's as "They were our people." Part 2's own icon: the series' eclipse with Hallig's turquoise round the corona and
the Hanse's fourteen ports in their colours on the arc (`tools/make_icon.py`).

**The idea list** (30.10.2026, the user: build all of it but more subtitle languages).

- *The play log's performance*: a `load` line per visit (milliseconds, screen, quality, scale), every minute a
  `frames` line (frames, mean, slowest hundredth, worst; the real frame time, the first two seconds left out) and at
  the end `framesall`; `tools/playlog_report.py` shows them in a table "Leistung" (load, mean with fps, p99, the worst
  minute and when). For the play test on the Deck.
- *One life* (`hardcore` in the progress' flags; the slots' list of a new game has the row): a death (not in the Gift,
  not the partner's) calls `fall()`: the hero stays down, the card "Gefallen", the journal meets
  `fallen.<time>.<hero>.<level>.<place>`; main.cpp marks the save `fallen` at once (quitting changes nothing), the
  title after the card. A fallen save shows in the slots and does not load; carried into a new game+ the run stays
  one life. Every later epilogue has the card "Die Gefallenen" (`drawFallen`, newest first). The award `one_life`.
  `--flags hardcore` in the campaign test: the run ends at the first death (`FALLEN:`).
- *The daily challenge* (main.cpp `today()`, the title's row): by the local date a hero, a level of 10-30, a tier of
  the Depths of 3-8 and the seed of the layout and the items (`m_seed` = YYYYMMDD), on Normal, nothing saved;
  `Game::challengePrep` puts an item of the day in every slot and spends the points. Its times go to `challenge.txt`
  (date, hero, level, tier, seconds, deaths, kills); the score is the time with 30 s a death. `--daily --autoplay`
  plays it once and ends (`DAILY:`).
- *For part 3*: at the end of a game (not by the autopilot, unless `--savefile` gives the campaign test a place
  beside it) `legacy.txt` in the player folder, written whole: one `key value` a line - game, version, when, hero,
  herolevel, cycle, difficulty (easy/normal/hard/nightmare), onelife, ending (`1 accession`, `2 wall`, `3 charter`,
  `4 protection`), partone (a/b/c), lotse (citizen/stored/zaehler/submitted/withdrew), plaques, then one line per great
  choice by its key (`archiv spared`, `archive whole`, `saat awake`, `jens spared`, `copy used`, `tiedemann speaks`,
  `gift 3` ...), met (siel zaehler merle or -). The keys stay; new ones may follow.
- *Two at one screen* (`GameCoop.cpp`): the partner is the hero's own set of members (`PARTNER_FIELDS`: position,
  health, gear and stats, skills and cooldowns, ailments, the autopilot's memory), kept in `PartnerState` and swapped
  in (`swapPartner`) for its turn after the hero's and for each foe that goes for it (the nearer of the two, chosen
  again every second and a half). What is not the hero's is shared: the world, scrap, stims, kills, deaths. The
  partner comes at the leader's level, an item of its kind in every slot and its points spent (`gearPartner`, again
  when the leader gains a level); its kills' experience goes to the leader (`m_partnerXp`), what the story does
  meanwhile to both. It is put beside the leader beyond 13 m and after a fall; the camera holds the middle and draws
  back as they part. Bolts, blobs and rings are checked for it too (`asPartner`). Its figure is its own (a copied one
  shared the leader's meshes and freed them twice: found with AddressSanitizer, `/fsanitize=address` in a build of its
  own). Pad 2: Start joins or changes the hero, View held 1.5 s leaves; it lasts from place to place.
  `--coop <hero>`: the autopilot plays the partner (it fights what is near, else keeps to the leader), in the campaign
  test at every place.
- *Textures as DXT1*: `tools/make_dds.py` writes each colour and ORM map once more as a DDS with all its mips (Pillow's
  encoder; the small levels filled out with their own pixels, so the last one is the mean colour); `loadTexture`
  takes the DDS where there is one (`--png` the PNGs, to compare). 576 maps: 887 MB of PNG, 403 MB of DDS, an eighth
  of the graphics memory; the surfaces of a place load in 0.23-0.47 s instead of 0.72-0.84 s; in the game 39-44 dB
  against the PNGs and to the eye the same. A surface's tint for the factions reads the last mip from the file (a
  compressed texture cannot be read back). The normal maps stay PNG (DXT1 bends normals, raylib has no BC5). The DDS
  are not in git: `Deploy/build_release.ps1` makes what is missing and packs them instead of the PNGs they replace.
- *Clean logs and builds*: `tools/fix_gltf_refs.py` took the Quaternius people's references to normal and roughness
  maps they never came with out of their materials (16 "Failed to open" a load); GCC 12 builds without a warning
  (the cells `nearest()` fills start at 0, MSVC's pragmas only for MSVC). Both in part 1 too.
- *The packages tested*: `Deploy/test_package.ps1` and `Deploy/test_package.sh` unpack a package, start it muted in
  Sund and want its picture and no missing file of its own; `build_release.ps1` runs them (`-NoTest` not).
- *The stims' limit*: walking over a stim took it whatever the belt held (the pull alone kept to `maxStims()`), so
  heroes carried 30 to 90 by the last act, players as the autopilot; now a stim stays on the floor while the belt is
  full, crates give them by the same limit, and a save from before is cut to it when a place loads. Both parts.
- *Lava and the autopilot*: a dip in Lohe's lava soon after a jump bans jumps from where it took off, as a fall does
  (with the limit the dice fell otherwise and Kasimir jumped short over the same lava eight times; 10 deaths and a
  stall in Lohe, now 1). Both parts.
- *The tests* (seed 0; deaths): Normal Kasimir 5 / Hedda 2 / Malin 1 (the limit's first run: 14 with that lava, 2, 1);
  Hedda with Malin beside her (co-op) all 25 places, 0; Malin with one life fell in the Schauerhalle (place 6); fresh on
  Albtraum Malin 15, all places; Kasimir's finished hero carried into a new game+ on Albtraum 0 in three runs (seeds 0
  and 1, with and without the stims' limit): a new game+ only keeps the places at the hero's level, which the end of
  a first run already is, with all its gear - easy; left to the user's play. Part 1 after the fixes: Corvin 7,
  Dorra 0, Ione 2 (before 13, 4, 9 and one stall), no stall; with the limit Corvin 7.

## Outdoor places as in Dark Alliance (1-2.11.2026, from part 1)

Part 1's work of 1.11.2026 (its `DEVELOPMENT.md`, "The ring's gardens", "Wild layouts", "Walls of 3.2 m") came over
whole, merged with the garden port that had begun here; the user asked for the outdoor places to look like Baldur's
Gate: Dark Alliance's, with trees and rocks for their edges, and for the camera to keep clear as that engine's does.

- *Gardens in a style per place* (`garden` in a level, `src/LevelGarden.cpp`): `bred` (the Gift: the Concordance's
  plants, glowing pods and lanterns), `hanse` (Sund's green park, blooms, copper beeches, nothing bred), `copper`
  (Brandt: leaves of copper, plum and violet under the orange star, mostly thicket, few rocks), `greenhouse` (Malin's
  tale on Tamar: rows of tomatoes on their beds instead of an edge), `terraces` (the Mill: planters of the park's walls
  stepping up to the hull), `decks` (the founders' fleet: plants grown over the decks' edges, hanging down the hulls).
  Each has its leaves, its other colours, its forest, its trees (firs among them) and its undergrowth; the edges of
  rock and thicket, the leaf cards, the tufts of grass, the lawn's patches, the paths of trodden earth (not where a
  style has none: the Mill, the decks), the contact shadows and the forest past the edge are part 1's.
- *Wild layouts* (`genwild` in a recipe): Brandt's and the Gift's parks, Hallig's mudflats (both), Saatstelle's ice,
  Skerra's aurora fields and snow, Tamar's glass wood and dust, Malin's dusk, the Depths' shafts. Not Kehr and Lohe:
  their places float in open space, and a ragged edge there was a staircase of plates over the void. Raw rock (dust,
  snow, ice, the moon, the shafts, the mudflat, glass wood, sulphur, aurora) has all its corners cut or filled half a
  cell deep, so the grid's steps run together into slopes; the wild shapes have their own dice, so a place is the
  same as before apart from them. Checked on six seeds each (`--dumpgen`): every way point and marker reachable.
- *Ivy* hangs now and then from the walls by or behind a garden (Sund's park against the street, the Gift's houses),
  low plants at their foot; the wild rooms have no raised lawns (their edges were the grid's steps).
- *Walls of 3.2 m* in all 33 places (were 3.6-7.0), what hangs on them kept under their top; the camera rises where
  something stands between it and the hero (as part 1), the figures have a fill light and a shadow spot, warm lamps
  breathe.
- *The rings' haze* takes the sky picture's mean colour where a place has one (Sund's night, the Gift's own sky), so the
  land fades into the sky that is shown, not into a fixed blue. Both parts.
- Cost, 1920x1080 on the RTX 5090: Brandt low 3.1-3.5 ms, high 7.7-8.0 ms; the Gift 2.8-3.0 ms.

## The graphics round (13.11.2026, from part 1)

Part 1's graphics round (its `DEVELOPMENT.md`, "The renderer, lighter" to "Halls with their world's grime, walls with
tops": phases A-F3) came over as one diff of part 1's tree (`git apply -3`; its F3 fixes by hand), then adapted to
part 2's worlds. The user wants the games to look better than Baldur's Gate: Dark Alliance and run lighter on the
Steam Deck; this part's places should look like themselves, not like part 1's.

- *The renderer, lighter* (`src/Gfx.cpp`, `Shaders.h`): each lit draw gets only the lights whose reach touches it, a
  depth pre-pass, the volumetric fog as its own half-size pass from the depth buffer, the sun's shadow map of what
  does not move kept, FXAA, the scene drawn smaller on low and frugal while the GPU is the bottleneck; the lit draws
  straight to GL (`Gfx::leanDraw`). `Gfx::newPlace` (from `Game::load`, `Scene::load`) forgets the meshes' bounds and the
  kept shadow map at each change of place (a new place's meshes took the freed ones' bounds), and `Game::shutdown`
  clears the figures' ground callback (it called into the freed game at the next place): both were latent here too.
- *Outside, shaped* (`src/LevelRelief.cpp`): baked occlusion in the level meshes' vertex colours, rock out in the open
  sloped and lumpy with stones at its foot, the ground and the rock blended from their variants by a slow noise, cloud
  shadows. Part 2's natural rock slopes too (`wild`: the mudflats' dyke stone, Tamar's glass cliffs, Lohe's sulphur
  rock; not Brise's rafts, whose walls are their bladders, nor Skerra's aurora fields, whose walls are its instrument
  huts: their plating on a slope read as tiles on a rock; Skerra's snow slopes as part 1's does).
- *Living outdoors*: plants sway in the wind, leaf cards lit as the crowns they stand for, ponds and shallow water to
  wade through in the gardens (`garden hanse`, `bred`, `copper`; none behind the greenhouse's beds and the Mill's
  terraces, no shallows in the greenhouse), air out in the open (`Game::drawAir`): pollen in the gardens and over the
  founders' hull gardens, dust in the streets and the kontor quarters, Lohe's sulphur dust yellow, Tamar's glints pale
  violet, snow on ice, snow and Skerra's aurora fields, haze over Brise's rafts and decks and Hallig's mudflats; the mist
  lies flat over the ground (F3).
- *Rooms lit by their own lamps* (`src/LevelInterior.cpp`): light masks per lamp (walls block point lights), a small
  cube map for metal, wet and polished floors (part 2: the sluices 0.8, the kontor quarters 0.6, the founders' decks
  0.3), sunken ducts, gutters (in the kontor streets too) and sumps, lamps one sees with a cone in the haze;
  `lampgain <gain> <reach>` for places lit in pools, the hero's fill light at half strength there.
- *Floors that follow the rooms* (`src/LevelFloors.cpp`, `Game::themeSurfaces`): each open cell is a hall, a side room
  or a corridor; each kind its own floor, a band along a hall's walls, thresholds, a motif in each hall's middle; out in
  the open a trodden way along the route and scree at the rock's foot. Part 2 keeps part 1's table by the kind of place
  where a level lays the theme's own floor (works, plated, bar, clean, cold: part 1's painted floors, copied), and adds
  a table by the floor a place lays (its `floortex` or its theme's own), which part 1's rule had left one floor
  everywhere: see "Floors per room in part 2" below. `hallfloor <theme> <texture>` (F3) gives a place's halls a floor of
  their own.

**Floors per room in part 2** (`Game::themeSurfaces`'s `byFloor`; hall, corridor, side room, band, motif):

| A place's floor | Where | Hall | Corridor | Side room | Band | Motif |
|---|---|---|---|---|---|---|
| `hansefloor` | the Lotsenturm, the clamp, the Anna Brock, Hallig's service, the Speicherstadt's holds | own | `hansestud` | `hanselino` | `hansekerb` | `hanse` |
| `harbourstone` | the Hanse's streets and kontor quarters (Sund, Brandt, the Gift, the dockers' hall, the Schütting) | own (`portsetts` by `hallfloor`) | own | `kontortile` | `kerbstone` | `port` |
| `dockplank` | the dockers' hall, the Schütting | own | `harbourstone` | `kontortile` | `kerbstone` | `guild` |
| `marble` | the Hansetag | own | `composite` | `carpet` | `darkstone` | `port` |
| `wetsand`, `tarplank` | Hallig's works and sluices | own | `tarplank` | `tarplank` | `dykestone` | `tidal` |
| `companyfloor` | Brandt's company | own | `composite` | `carpet` | `darkstone` | `company` |
| `inspectionfloor`, `pearlfloor` | the Prüfstelle, the Gift's clinic | own | `composite` | `carpet` | `darkstone` | `clean` |
| `archivefloor` | the archive | own | `frostplate` | `catwalk` | `kerbsteel` | `cold` |
| `keelrust`, `minedeck` | the Depths, Tamar's station | own | `treadplate` | `rubbermat` | `kerbsteel` | `works` |
| `minerplate`, `lavacrust`, `scrapplate` | Lohe, the breakers' yard | own | `heavyplate` | `catwalk` | `kerbsteel` | `plated` |

Painted for it locally with FLUX.2 (`work/gfxE/paint_e.py`, 32 pictures in one batch; `derive_e.py` made the maps,
the variants and the DDS): the Hanse's studded corridor plates, ochre cabin linoleum with brass strips, a band of
bronze plates with brass rivets, setts laid in fans for the squares, glazed terracotta and cream tiles with turquoise
insets (each with two variants); seven motifs (`motif_hanse_1/2`: painted harbour marks, a ring of the fourteen
ports' colours and a docking ring; `motif_port_1/2`: a fourteen-pointed star of setts and rings of granite round a
brass star; `motif_guild_1`, an invented guild's crossed hooks and scales in marquetry; `motif_tidal_1`, a spiral of
basalt and shells; `motif_company_1`, a copper leaf); the grounds' trodden ways and scree out in the open
(`<ground>_trodden`, `_scree`) for Hallig's mud, Tamar's crystal crust, Lohe's sulphur, Skerra's black glass, the
comet's crust and Kehr's ice (its snow takes the ice's). Dry tufts of straw only on dust a level lays itself (not on
Tamar's and Malin's crystal crust). Part 1's alien slabs, pavers and the dust's, regolith's and snowfield's trodden ways
and scree are not here: no place of part 2 lays them. Tints like part 1's: the cabin linoleum 100 (0.09 linear), the
kontor's tiles 90 (0.15), the setts warmed and darker ({190, 140, 120}). The setts laid in fans had turned Sund's warm
square of herringbone brick into a busy, washed-out grey (the mistake part 1 made with its concrete): the Hanse's squares
kept their brick until Sund became a station of steel ("The harbour station Sund" below), and only the dockers' hall and the Schütting lay the setts in their street's halls (`hallfloor street
portsetts`, where they look well round the fountains); the Hanse's painted marks lie on dark plates (the motif's tint for dark floors), its setts, the
guilds' wood, Hallig's stones and the company's inlay on lighter ones. A motif lies only where its whole square is the
middle's place, and none in a bar (in the Anna Brock a mosaic of setts lay across the bar's boards and the deck). Part 1's
F3 came over too: the grimed concrete (`tools/make_grime.py`), the gardens' boulders as rock, the mist lying flat, the
gusts' streaks, the ceiling's light on the walls' tops, the hero's fill light halved under `lampgain`, and `hallfloor`:
the Mill's furnace halls take part 1's sooted, slag-spattered `foundryplate` (`muehle2`, as part 1's Mill). The dockers'
hall and the Schütting
were lit evenly (ambient 0.11, no sun): now 0.072 with `lampgain 1.4 0.8`, pools under their lamps.

Checked (13.11.2026): the autopilot's report (`RUN:`) is the same to the character before and after in the Lotsenturm,
Hallig, Sund and the dockers' hall (seed 1, 20 s); `--campaign --warm 1` loaded all 25 places of the story without a
crash (`FLOORS:` 1-16 halls a place, up to 14 motifs); MSVC and GCC 12 (WSL, `~/build/dc2gfx`) build without a warning.
Measured on the RTX 5090 at the Deck's 1280x800 (300 frames; before: part 2's build of 1.11.2026, its own bench, frugal
in a run of its own): the Lotsenturm low 3.35 → 1.83 ms a frame (walking 1.60), frugal 3.52 → 1.71 (walking 1.73);
Hallig low 3.92 → 1.90 (walking 2.22), frugal 4.26 → 1.81 (walking 2.03). The pictures: `work/gfxE` (`before`, `after`,
`vergleich.png`, `texturen.png` the new textures; `--tour` with spots picked from the generated maps, `dump.sh` and
`spots.py`). Seen in them: the Lotsenturm's corridor as it was, Hallig's service hall with its gratings sunk over pipes,
Sund's square in its herringbone brick again (the setts' first picture made it grey), the dockers' hall in warm setts
round its fountain with the Hanse's star and in pools of light, the guild's marquetry in its oak hall, the company's
copper leaf, the ring of the fourteen ports in the Lotsenturm's hall, the Anna Brock's bar without a mosaic, Hallig's
mudflats (mud, shells, dyke stone, glowing pools), Tamar's crystal crust between sloped glass cliffs, Lohe's sulphur with
its scree, Kehr's ice, the comet's crust between ice cliffs, Skerra's black glass with prints in the snow (its huts
upright again: a first picture had their plating on sloped rock), the Mill's furnace halls in the foundry plating. Not
seen: the Hanse's corridors and cabins up close, Hallig's motif, the gardens' water here (Sund's park spots showed the
ring's vista, the camera risen over the trees). The tour's places with `@x,z` take the place's film or title card when
warmed only briefly (Hallig's film: put there with the autopilot on).

Part 1's F4 (its `DEVELOPMENT.md`, "Bay lines by the room, a yard in the sun") came over the same day: the concrete
without its old grid of yellow lines (`tools/make_grime.py`, the same pictures as part 1's), and each concrete hall's
own lines (`Level::bayLines`: a walkway down its long axis, bays along the long walls where it is 14 m wide; the decal
`bay_line`) wherever part 1's table gives a theme `concretebay` (here the works, shafts, exchangers, holds and yards
without a floor of their own: the Lotsenturm's shafts, the Depths, the hubs' workshops, the Speicherstadt's yards), or a
level's `hallfloor` does; the wall lamps on longer arms where a place runs pipes along its walls; the helmet lamp at
three tenths by day out in the open (a place with its own `suncolor`, not `dark`). Part 1's `hulldeck` for the hull's
halls is not here: every hull of part 2 lays a floor of its own (the clamp's harbour deck, the mirror foil, the
founders' garden hull). Part 1's `grade` for the Werft is its own.

**The look at every place** (13.11.2026, the user: every place against Dark Alliance). Two tours of the places no
picture had shown (spots from the generated maps, `work/gfxE/spots2.py`: each place's largest room, a spot out in the
open, the Hanse's corridors and side rooms; `work/gfxE/look_all.png`, 42 pictures). Fixed, purely to the eye:
- *Dust and gas at the feet* (part 3 found its sleep gas so): the puffs kicked up at the ground (the dash, the bolt's
  and the stomps' rings, the rope dropper's landing, a crate's burst, the sled's and raft's landing, the frost ring,
  the puffball's spores) were upright steam (kind 1: lit, six times as bright, growing) that the floor cut in a straight
  line; they are a kind of their own now (5), drawn flat over the ground and a little fainter, with the same dice. The
  steam that rises (vents, geysers, the tide's spray) stays upright. A beaten boarder's power cell smoke (ten puffs
  growing to some two metres, dark grey) was lit six times as bright as steam and, under Kasimir's tale's pale grade,
  stood as a glowing white ball over the fight: it is dark smoke now (kind 6), lit at its own brightness.
- Brise's bleached decks (`airdeck`, 0.42 linear) and the Prüfstelle's white tiles (0.80) darker (tints 80 and 100),
  the rafts' reeds a little (200); the picture's exposure follows, so the contrast comes from the light: Brise's ambient
  at 0.6 of what it was and `grade 1.15 1.15 0 0.15 1.03 1 0.95` (more colour and contrast, a vignette, warmer), the
  Prüfstelle's at 0.65 with `lampgain 1.4 0.8` and `grade 1.05 1.12 0 0.15 1 1 1`.
- The Hanse's holds and hulls keep rubber matting in their side rooms (the cabins' ochre linoleum had filled the
  Speicherstadt's cargo bays).
- A bridge without a floor of its own (the founders' fleet, Kasimir's warship) lays the dark common plates in its
  halls and no motif: the clean places' pale stone inlay and, tried next, the plated places' landing mark (its wide
  disc, toned down to 0.035) both read as a pale disc there; composite panels in those halls instead turned them a
  washed-out grey.
Seen and kept: the archive's frosted gratings with the snowflake inlay, Abwrack's and the clamp's dark holds, the
dockers' hall's and the Schütting's oak and setts in pools of light, Sund in the emergency in its red light, the
prologues' red and dark ships, the tales' places, the Speicherstadt's crane yard, the mirror field's plates, the
Hansetag's star in the dark marble. Not seen: the gardens' water here (the hero put on the Gift's and Sund's logged
shallows, `WATER: shallow at`, the picture shows the ring's vista instead of the ground: not found why), Hallig's motif,
the Hansetag's hall from the autopilot (the tour ends on the epilogue), the Prüfstelle's server corridor (black: the spot
lies outside the rooms). `--off <bits>` (tests: the lights' masks, the cones, the cube and wet maps off for a whole run)
ruled the cones out for the white ball. The autopilot's report (`RUN:`) is the same to the character before and after in
the Lotsenturm, Hallig, the Depths, Sund, Brise and Kasimir's tale.

**Every place's floors, audited** (13.11.2026, the user: every place floors per kind of room; part 1 had found its
places with a floor of their own laying it everywhere). `work/gfxE/audit_floors.py` reads `Game::themeSurfaces`' tables
from the source and lists for each place and theme what its halls, corridors, side rooms and bands lay. Left with one
floor everywhere were the founders' fleet (its gangways' `ropeplank`, its hulls' `gardenhull`, its garden beds'
`soilbed`), Brise's decks (`airdeck`), the mirror field (`mirrorfoil`) and the night shift's quarters in the Mill
(`netgrid`); they have rows of their own in `byFloor` now:

| A place's floor | Hall | Corridor | Side room | Band | Motif |
|---|---|---|---|---|---|
| `ropeplank` (the founders' gangways) | own | own | `founderdeck` | `founderbrass` | `founders` |
| `gardenhull` (the founders' hulls) | own | `ropeplank` | `founderdeck` | `founderbrass` | `founders` |
| `soilbed` (the founders' garden beds) | own | `ropeplank` | `gardenhull` | `founderbrass` | `founders` |
| `airdeck` (Brise) | own | `harvestgrate` | `harvestplate` | `tarplank` | `harvest` |
| `mirrorfoil` (the mirror field) | own | `catwalk` | `heavyplate` | `hansekerb` | none |
| `netgrid` (the Mill's night shift) | own | `composite` | `carpet` | `darkstone` | none |

Painted for them (FLUX.2 locally, `work/gfxE/paint_e.py`): the founders' quarters' teak deck with copper strips and
brass rivets (`founderdeck`), the harvest company's yellow-green perforated gangway plates (`harvestgrate`), each with
two variants; the founders' tree in a ship's hull as a copper and brass inlay (`motif_founders_1`) and the company's
painted hook (`motif_harvest_1`); Brise's rafts a trodden way and reed litter by their bladders (`raftweave_trodden`,
`_scree`, the ground shaped as part 1's dust). A garden's lawn (`park`) gets no kinds (the gardens lay their own: the
Mill's park lays `soilbed` too). What is left with one floor is by design: the natural grounds out in the open, which
have their trodden ways and scree instead (Hallig's mud, Tamar's and Malin's crystal crust, Lohe's sulphur, Skerra's
black glass, Kehr's ice and snow, the comet, Brise's rafts), and the gardens' lawns. Three pictures painted again: the
raft's trodden way had come as one dark stripe (it tiled as stripes), the founders' emblem as a rowing boat (now a
starship with a tree, three nozzles at its stern), the company's hook as a letter (now a grapnel like an anchor in its
striped ring). Seen in the tour (`work/gfxE/audit_floors.png`): the founders' quarters' teak with copper strips and
children's handprints, rope walks across the garden beds, Brise's raft weave with its trodden patches and litter, its
decks' hook in the halls, the mirror field's halls, the night shift's grid with panels in its corridors; the autopilot's
report (`RUN:`) the same to the character in Brise, the founders' fleet, the mirror field and the Mill.

## The look work of part 1 (22.12.2026, from part 1)

Part 1's look work (its `DEVELOPMENT.md`, "The market's look" to "Blood, bodies and cries") came over as a three-way
merge of part 1's tree; part 2's own places were rebuilt with it on 23.12.2026 (their chapters say how). What there is to
build them with:

- **Places built to a plan** (`LevelGen.cpp`, `LevelSets.cpp`): `gensection <n> <name key> [gravity g] [lamp colour
  gain]` opens a section (bulkhead door, number, own gravity and lamps); `genroom <role> <theme> <class> [?chance]
  [@trigger] [=_] [=+] [=~] [=^]` is a room on the way, in the order of the lines (classes k cabin, s, m, l, g gangway,
  a alley, b, c bridge, t, h, q, o, r, y, v; after it `+` behind a door with champion and lockers, `:` plain);
  `genmix 0.5 0.15` instead of `gensize`; `genshape` cuts corners off open platforms. Without these lines the generator
  draws as before, seed for seed.
- `genwealth 1 | 2 | 3 [theme ...] [theme=n ...]` builds the rooms as large as a ship or a station would (23.12.2026;
  all places built to a plan): 1 a poor place (a mining station), 2 an ordinary one, 3 a rich one with room to
  spare. A cabin is then 6 by 8 m instead of 10 by 12, a gangway two cells wide, the bridge 20 by 16 m; places under
  the open sky keep their sizes, and so do the themes named behind the number (nobody built the Tesh's halls for
  people). `clinic=3` gives one theme another wealth: a rich laboratory in a poor mine.
  - In a `genroom` line go with it the class `d`, the one deliberately huge hall of a place (32 to 40 by 22 to 28 m), and
    a size of the room's own in metres: `14x12` exactly so, `14x12+` at least so. Most `+` sizes come from the room's
    main piece: it has to fit with a way round it.
  - In a compact plan the packs are smaller, there are fewer lockers (in the corners first), doors sit near the corners,
    and the generator writes `tightrooms 1` into the level: `Level::placeSets` then keeps only the doorway cell itself
    free (in a room of 48 cells and more its neighbours too), shooters and wall lamps make way for a room's furniture,
    people of a crowd stand where they close no way, never before a shut door (`Game::standsAside`),
    and an enemy gives a fifth more experience, as a place holds about a sixth fewer of them.
  - A `role` may stand twice in one set file with two ranges of cells: the small room's version and the large hall's
    (see `role` below).
  - Without the line nothing changes.
- What a planned room is known by (the first set its `role` names) turns its back to the camera, against a south wall, only
  where neither another wall nor its `or` set fits; the log then says "SETS: ... with the back to the camera".
- A shot starts at the hero's chest when an enemy stands closer than the muzzle (`Game::shootPellet`), and a ray that starts
  inside a figure hits it: before, nobody at arm's length could be shot.
- `turns <seconds>`: the station turns once in so many seconds. The sky under a window in its floor wanders past, and with
  it the star or the world of the level's `star` / `view planet`; the sunlight through the floor comes and goes
  (`Game::starNow`, `Game::skyTurn`).
- **Sets**: `sets <family>` takes the roles from `assets/sets/<family>.txt`. A `set` is pieces, decals and lamps that
  belong together; a `role` says what a room is for, its first `use` is its landmark (`or <set>` where it finds no
  place), `fill` the walls left, `centre` the middle of a bare floor, `light` and `camera` its lamps and view. Every set
  is checked to leave the room passable. Pieces are built with `Level::PieceFrame` (`src/LevelPieces.h`), part 1's in
  `src/Level<Place>.cpp`. Screens (`display_*`) are drawn by `tools/make_screens.py`; `room.<role>` (in `ui.txt`) names
  a room on coming in and on the map. Of part 1's data only the shared `assets/sets/centre.txt` and the plain screens
  (dial, nav, med, cams, cargo, b1-b5) came over: its set files, room names, door signs and other screens belong to
  its places, and a rebuilt place of part 2 brings its own (part 1's set files are the examples).
- **Palette**: a place's line in `assets/palettes.txt` (ground, second, accent, key, shadow): the albedo leans to them
  (`Surface::m_lean`), wall lamps burn in key and accent, ambient and fog take the shadow's hue.
- **Built to a plan.** Four sections (`gensection`): the foot of the tower, the data rooms (lower gravity), the cable
  shafts (lower still), the traffic control; fourteen rooms. The stuck lift, the winch, the cable cellar, the three rack
  towers, the coolant bath, LOTSE's empty rack with one seat before it, the moved core blocks, the spider's nest over the
  open shaft, the splicing bench, the heat exchanger, the antenna drive, the strip board, the night watch; the last hall
  (class `b`) is the tower's bridge, with the harbour picture as a table of light six metres across, its lanes and ships,
  two knots of them jammed and red, in the ring of the controllers' desks
  ([src/LevelPilot.cpp](src/LevelPilot.cpp), `assets/sets/pilot.txt`, screens and door signs from
  `tools/make_screens_sund.py`).
- **Built to a plan.** Four sections, each with its own deck: the forecourt (tread plate: strike kitchen with two long
  tables, three banners on frames across the room, the bread store), the gallery (studded plate: pawn counter, strike
  fund, the wall of the lost dockers' hooks with names), the signal floor (grating: the lever frame where LOTSE hides,
  the only green lamps; battery room), the stage (bronze studs: two blocks of six rows of benches, the flag store, the
  speaker's stage under the fourteen port flags, the envoy's white round); the last hall (class `b`) has the ship's bell.
  Walls of the old hull armour with riveted patches in green and wine
  ([src/LevelDockers.cpp](src/LevelDockers.cpp), `assets/sets/dockers.txt`).
- **Built to a plan.** Five sections: the portal (scanning arch, the delegates' cloakroom), the counting rooms (the brass
  lot drum, the ledger wall, the translators' cells), the flag gallery (fourteen port shields, the founders' ship model
  under glass), the council's tavern (pewter wall and bar, kitchen), before the chamber (the masters' round table, the
  Konkordanz delegation's white lounge); the last hall (class `b`) has the lot council's chairs and the 101st
  ([src/LevelHanse.cpp](src/LevelHanse.cpp), `assets/sets/hanse.txt`).
- **Built to a plan.** Four sections: the entrance (port windows of coloured glass with their light on the floor, the
  waiting machines and the number board, the intake), the examination rooms (glass chamber with one chair and one
  terminal, observation desk, question archive on rollers), the machinery (switch-off lever, server cooling,
  calibration), Malin's chamber (her glass chamber, the notebook wall); the last hall (class `b`) is the great chamber
  ([src/LevelInspect.cpp](src/LevelInspect.cpp), `assets/sets/inspect.txt`).
- **Cover of its own.** What one takes cover behind in a place built to a plan (the map's `F` blocks) is after its
  room's theme (`src/LevelCover.cpp`: containers, tanks, pumps, cabinets, racks, slabs, boulders, podiums, partitions,
  planters, cells, monoliths, lashed cargo) instead of the heat exchangers in every boss's hall. The footprint and the
  height stay, the floor goes on under it. `cover <kind>` sets one kind for a place, `cover exchanger` keeps the old
  ones; drawn places keep theirs.
- The harbour station Sund is built of station material. It keeps the shape of an old Hanse town (stepped gables, square, alleys, town hall, harbour); plan, `map` rows, ways, people, zones and triggers are unchanged. House fronts are enamelled ship's plate, one colour per house (oxblood, bottle green, ochre, navy, cream), with brass-framed port windows, handwheel hatches, louvre grilles, conduits, house marks and stencilled berth numbers (`src/LevelSundDeck.cpp`, `PieceFrame::sundFront`). Square and alleys are ribbed and studded deck plates with brass seams, the harbour star of fourteen points, two crane rails and rubber runners; shops have polymer panels; the park stands on moss over mesh with welded planting tubs, grow lamps and irrigation pipes. The Hansetag's marble is replaced by dark polished composite with fourteen brass sectors and the ports' colours; the Anna Brock has padded bulkheads, cabin linoleum and one framed board of real wood; the copied square in `geschenk` has the steel deck. Two new level keys: `enamelled` and `inlay kind x z [size] [degrees]` (star, sectors, rails, runner, pipes, tub, growlamp, wood). The surfaces (`sundplate`, `sunddeck`, `sundalley`, `sundpanel`, `sunddark`, `sundpad`, `sundlino`, `sundmoss`, three variants each) are procedural, made by `tools/make_sund.py`; no AI pictures. Brick textures stay for Brandt.
- **No place without a way through** (`LevelWays.cpp`, `Level::keepWays`): a set keeps its cells clear of the ways, but its pieces reach beyond them, and on about one seed in twenty two large
  ones shut a way between them. Once the place is built, a search on squares of a quarter metre goes from the start along the route and then to every larger floor that blocks alone cut off;
  where only blocks stand in the way, the fewest of them lose their collision (nearly always one circle; the piece itself stays). Breakables are no obstacle. The log says "WAYS: ..."; in
  a place with small rooms "NARROW: n at x,z" names passages of the route under 1.3 m (nothing is changed there);
  a rescue capsule never moves, so the blocks beside it give way;
  `work/look_plan/wege.py LEVEL:1-12 ...` counts them per place.
- **Nobody stays shut in** (`Level::openPen`, `Game::mindPens`): whoever has got in between blocks (thrown there, or squeezed past a crate) and pushes for two
  seconds without getting further than 1.1 m is measured round (squares of 0.2 m); if that floor is smaller than 10 m2 and has no way out, the smallest block whose going opens it
  loses its collision. The log says "PENNED: ...".
- **The archive of the switched-off (archiv).** Five sections to the plan: the sledge lock with the keeper's one warm
  room, the admission with cooling bath, core register and engraving bench, the shelf halls (canyon, rolling ladder, the
  shelf left empty), the quiet row (the oldest in their cases, the place the pilot looks up) and the cold works
  (compressors, the console of the old defences, helium), then the memorial wall in the boss's hall. 14 rooms, pieces in
  `src/LevelArchive.cpp`, sets in `assets/sets/archive.txt`, screens and floor signs from `tools/make_screens_cold.py`
  (also used by the other cold places). plancheck 200 seeds: 0 failed. leitstueck 22-27: 84 rooms, 0 without landmark.
  leere 22-24: 25-42 % furnished (memorial hall 11 %, the boss's hall). hell 22: medians 23-105; the four small or dark
  rooms lie below 30-50 because the frame shows the void round them (register 23, keeper's room 29, lock 50). bereit4
  normal 7/8 and schwer 9: finished, 0 deaths. Unsure: the walls still read as small blue panels; the frost floor is
  nearly white and very even; the lock's and the keeper's floor are darker than the rest.
- **The archive again (archiv2).** The same rooms after the attack: the lock broken open, shelves wired with charges and
  blinking detonators, the waking station with cameras and lamps in place of the engraving bench, a fuse board, the
  keeper's barricade, thawed puddles. Five pieces of its own (`ax_*` in `src/LevelArchive.cpp`), the rest are the archive's
  in their wired variant; sets in `assets/sets/archive2.txt`. 13 rooms. plancheck 200 seeds: 0 failed. leitstueck 22-27:
  78 rooms, 0 without landmark. leere 22-24: 26-38 % (memorial hall 12 %, the boss's hall; the helium room 23 %,
  still under 25 after more fillers were added). hell 22: medians 23-98 (fuse room 23, keeper's room 30,
  lock 49). bereit4 normal 7/8 and schwer 9: all finished, 0 deaths on normal, 2 on schwer. Unsure: the helium room and the empty shelf room look sparse;
  the red light is only strong in some rooms.
- **The ring town (kehr).** Five sections to the plan: the ice landing with the anchor chain and the ice-block slide, the
  ring town (street of heated doors, the family's smashed care robot, the warm bench, the water melter), the barracks
  (bunks, map table, the training spider on its target rig), the ice jetty with the saw, Brock's tea room, the gate of the
  meeting place. 13 rooms, pieces in `src/LevelKehr.cpp`, sets in `assets/sets/kehr.txt`. The level now draws the gas
  giant (`planet gasgiant`), its sun is weaker, and `Game::themeSurfaces` tints ring snow and ring ice darker (they glared
  white). plancheck 200 seeds: 0 failed. leitstueck 22-27: 0 rooms without landmark. leere 22-24: 27-34 %, bunk room
  23 % (under 25, adding lockers did not move it), gate hall 4 % (the boss's hall). hell 22: medians 48-138. bereit4
  normal 7/8 and schwer 9: finished, 0 deaths. Unsure: there are no ice walls round the open platforms, the white-green
  ice is only in the landmarks' backs; the outdoor fillers stand in rows along the platform edges and repeat.
- **The seeding station (saatstelle).** Five sections to the plan: the old mine (ice drill, ore hoist), the laboratory
  (seed cradles with machines in ice blocks, clean bench, computer, sample carousel), the waking room (bed with its
  cables, observation window), the comet's face (dish, gas breaking from cracks), Lind's wall of plans, the automaton
  hall. 12 rooms, pieces in `src/LevelSaat.cpp`, sets in `assets/sets/saat.txt`. plancheck 200 seeds: 0 failed.
  leitstueck 22-27: 0 rooms without landmark. leere 22-24: 25-39 %, automaton hall 10 % (the boss's hall). hell 22: medians
  about 49-127. bereit4 normal 7/8 and schwer 9: finished, 0 deaths. Unsure: the laboratory floor and walls are one dark
  grey, the white of the lab is mostly light strips and machines; the outdoor crust is very busy and the small floor
  pieces are hard to see on it; no visible tail or blinding sun from the camera's height.
- **speicherstadt:** the warehouse district of the Sund is built to the plan in PLACES23 2A: lock counting house, container canyons, crane
  way, customs and cold store, knot of the net, end of the rail. Twelve landmarks in src/LevelSpeicher.cpp (tally
  counter, harness racks, container canyon, spilt container, watchman's cabin, crane trolley, hoist winch, customs cage,
  reefer wall, weighing frame, relay nest, buffers), own fillers and floor signs, a small red star (no more giant sun).
- **spiegelfeld:** the mirror field is built to the plan: maintenance landing, spanning field, steering stand, drives, platform. Thirteen
  landmarks in src/LevelSpiegel.cpp (suit lock, mirror skiff, guy winch, sail corner with ring, foil store, steering
  gear, sun sensor, burning spot, gyros, gas jets, suits, mirror panes, lens), own fillers and signs, and a black
  starfield drawn in code (assets/textures/skyspiegel.png, tools/make_screens_yards.py) with a small hard sun.
- **gruenderflotte:** the founders' fleet is built to the plan: rope bridge head, hull gardens, the common cause, the exhibition, the charter
  chamber, the guard hall. Fourteen landmarks in src/LevelGruender.cpp (visitors' bell, wreath stand, moss hatch,
  glasshouse, beehives, water tank, sleeper berths, old galley, first wheel, fleet model, log readers, charter case, fuel
  cart, guard), own fillers and signs, warmer ambient light; the gangway floor is now hansestud (the old one read as
  tiles).
- **abwrack:** the breakers' field is built to the plan: tug deck, breaking lane, machine graveyard, prison barge, last hall. Twelve
  landmarks in src/LevelAbwrack.cpp (stern winch, looters' camp, opened hull, plasma cutter, scrap press, dead spiders,
  torn-off bridge, audit tags, cell cage, guard mess, interrogation chair, the chief's seat), own fillers and signs. The
  yard floor is heavyplate: scrapplate read as planks, deckrust as brick.
- **Hallig to a room plan (23.12.2026).** Ebbhafen at low water is built to a plan: the flat (stranded tide buoy, wreck
  in the silt, plankton pool in a creek and in a hollow), the stilt feet (tower foot with tide marks, ferry basket, a
  store), the sluices (great sluice gate with its screw, pump hall, eel ladder), the dock (mud boat on the slip, net
  loft) and SIEL's control wall with its water gauges before the arena. Pieces in `src/LevelHallig.cpp`, sets in
  `assets/sets/hallig.txt`, screens and floor signs in `tools/make_screens_worlds.py`. The flat's floor and walls are
  `mudflat` (the wet sand read as planks, the hull plate as ice). Camera 0.85, `ownsigns`.
- **Hallig by night to a room plan (23.12.2026).** The same coast and the same pieces in the power cut: black water, red
  emergency lamps, green plankton light, and five new things: the jammed gate, the plankton stairwell, the rescue drones'
  landing mat, the hand pump and the water-filled hose barrier (`assets/sets/hallig2.txt`, pieces in
  `src/LevelHallig.cpp`). Lamp gain 1.2 and a raised ambient, so that no room's middle falls under a median of about 30.
- **Tamar to a room plan (23.12.2026).** The settlers' yard (greenhouse, water pump, dome), the crystal forest (crystal
  gate, fallen column, hot mineral pools, singing stand), the mine (crystal saw, survey tripods, ore sledge, shelter),
  the survey (model of the mine in light, seed grown through the console) and the arena. The second sun is faked: blue
  shadows laid on the ground and an orange and a blue lamp at each landmark, as the engine casts one shadow only. Sun and
  ambient were turned down against a washed-out floor. Pieces in `src/LevelTamar.cpp`, sets in `assets/sets/tamar.txt`.
- **Brise to a room plan (23.12.2026).** The landing raft (drums, canvas, wind sock mast) and bale store with its
  derrick, the village (hut under a bladder, cooking place, drying frames), the catch deck (harpoon winch, flensing
  table, oil vats), the herd (a drifter moored at the raft's edge, a calf in a net) and the firm's office (debt board,
  oil press) before the berth. Rafts and decks have no walls, so their fillers stand at the drop (`edge` sets). Large
  free-standing pieces on the decks sealed the way for the autopilot twice; they are drawn smaller now and placed with a
  walkable ring where they fit. Pieces in `src/LevelBrise.cpp`, sets in `assets/sets/brise.txt`.
- **The sulphur moon (lohe).** Five sections to the plan: the dome lock (heat lock, water ration tap), the settlement
  (sick quarters with drip stands, canteen, the colony doctor's table), the sulphur field (vent, cutters' sledge, lava
  crack with its bridge), the furnace house (retort row, casting wheel, the dose board of shift 4), the Concordance's
  medical station (the line nobody crosses, the doctor with empty arms, empty healing capsules), then the Inspectorate's
  raid with the arrested doctor in its cage in the boss's hall. 15 rooms, pieces in `src/LevelLohe.cpp`, sets in
  `assets/sets/lohe.txt`, screens and floor signs from `tools/make_screens_2e.py`. The level key `neutral <surface...>`
  came over from part 1: the interiors keep their own colours under the sulphur palette.
- **The Mill, the night shift's town** (muehle2, `assets/sets/muehle2.txt`, `src/LevelMill2.cpp`). Thirteen rooms in five
  sections: the old gate with the names begun and the kitchen under the ladle; the gardens in the light of the small sun
  (tomato beds in slag cars, the tree in the old crucible, washing lines, the burning glasshouse); the works put to new use
  (the loom built from a roller stand, the school under the crane); the port on the sun and the light conductors; the wall
  of names and the engraver's scaffold; the docking ring. The gardens are open ground with a moss floor under a warm sun,
  the works are rusty plate, the names' rooms are dark walls with picture lamps and rubber mats.
- **Skerra** (skerra, `assets/sets/skerra.txt`, `src/LevelSkerra.cpp`). Thirteen rooms in five sections: the landing on
  the black glass (the lander over its own reflection, the guyed antenna); the glass plain (the split ridge, the mast the
  aurora crawls down, the snow fence with the shielded chamber beside it); the listening post (the great ear, the
  listeners' desks, the tape wall); the files (the carousel, the paper burner stopped half way); Varn's room with the copy
  in its case, and the shelter of black glass with one table. Outside black glass under green and violet light, inside
  enamel, rubber and amber lamps.
- **Sund under the state of emergency** (sund2, `assets/sets/sund2.txt`, `src/LevelSund2.cpp`). Thirteen rooms in five
  sections: the emergency light (the crank station, the battery issue with its queue); the lanes as a chessboard (the
  barricade of market stalls, the lane on the Concordance's power, the lane that said no, Ottla's soup on a borrowed
  cable); the pub as a field hospital and the medical station with its numbers; the lot office (the drum, the voting
  booths); the switch yard (transformers, the great breaker) and the checkpoint with its probe arch. It stays a steel
  station: enamelled plate, ribbed decks, brass, rubber, canvas; plan keys `enamelled`, `bunting`, `ringstyle` as before.
- **geschenk:** das Geschenk is built to a room plan (sets/geschenk.txt, src/LevelGeschenk.cpp): thirteen planned rooms in five
  sections, from the welcome desk that knows the visitor's name over the lake shore (pier with boats that never sink,
  playground without edges, a waterfall into a basin), the replica town (house fronts one plate thick, a market whose
  fruit is all alike, a kitchen) and the care ward (warm tubs, the couch where they take away what hurts) to the machine
  rooms behind the sky (pumps, the belt, the node's feed) and the node's hall. Floors change with the act: pearl floor,
  the garden's lawn, pale tile in the town, tread plate behind the sky; the machine rooms have their own cold, amber and
  green work light. The level stays gentle: no line of the story and no enemy rule changed.
- **brandt:** brandt is built to a room plan (sets/brandt.txt, src/LevelBrandt.cpp): thirteen planned rooms, the edge of the woods
  (the copper-leaved tree, the hanging garden's shadow), the old town kept like a stage (well, tram that never leaves,
  shop window with wax people, a small square with its plaque), the museum (the city's model, the city mind's case, the
  wall of petitions, the reading room), the files (compact shelving, the file on the table) and the store of the city's
  memory in the last hall. Planet materials outside (copper wood, violet bark, cobbles, brick), linoleum and rubber in the
  museum.
- **tale_hedda:** hedda's first night shift is built to a room plan (sets/tale_hedda.txt, src/LevelTaleHedda.cpp): ten planned rooms, the
  harness room and the shift board, the lanes of containers (the smell from the forced one, the loader, the thieves), the
  works of the crane Lange Grete (winch, hut, torn rail, the room with the song) and her foot in the last hall. Steel
  floors (tread plate, heavy plate, stud deck, rubber mat); each room has two lamps of its own colour beside its
  landmark.
- **tale_kasimir:** kasimir's last night aboard is built to a room plan (sets/tale_kasimir.txt, src/LevelTaleKasimir.cpp): ten planned
  rooms of a patrol ship, cabin and arms rack, the record, the reset couch, mess and lookout, the suits, the copy of his
  file, the boats and the boat in the last hall. White warship walls, linoleum, tread plate and heavy plate; red light of
  action stations in the arms, suit, boat and hangar rooms.
- **tale_lotse:** the night of the harbour festival is built to a room plan (sets/tale_lotse.txt, src/LevelTaleLotse.cpp): ten planned
  rooms on the steel station Sund, the core where LOTSE notices itself, the traffic desk with the harbour picture, the
  spiders' dock, the festival stall under lines of lampions, the window on the fireworks, the portal crane, the cable
  trunk, the store of files, the terminal of the first examination and the watch's stand in the last hall. Only the
  station's materials (enamelled plate, linoleum, catwalk, stud deck); no wood, cobbles, plaster or candles.
- **tale_malin:** malin's third examination is built to a room plan (sets/tale_malin.txt, src/LevelTaleMalin.cpp): nine planned rooms of
  Tamar's east field, the crawler she came with, the stand of crystals, the tomato house, the gardeners' bench with the
  note, the house the crystals grew into, the drone roost, pumps and tank, the water main and the irrigation computer
  with its one green light in the last hall.
- **What a station is made of** (ships and stations, after C. J. Cherryh): deck plates, tread plate, gratings, rubber
  matting, polymer panels, bolted furniture, stencils, light strips; no wood, carpet, marble, brick, plaster, sandbags,
  gold or candles. Set `walltex`, `floortex` and `bare` for each theme of a planned place.
- **Gait** (`Figure`): the clips only go ahead, so for sidesteps and slants the hips turn half the way, the chest stays
  on the target and each foot swings along the line one goes on (`FigurePose::m_lead`); past a right angle the cycle
  runs backwards. `--gaittest` with `--shot` logs how far a planted foot slides.
- **Worn metal** (`Shaders.h`, `triplanarMaps`): armour and cloth have their maps over the body in its rest pose, edges
  worn to the metal, scuffs, dust from the boots up; the heroes' plates as dark as in their portraits.
- **Tools**: `--tour "a.txt@x,z:t,p,z%5"` (a place seen as `--photo` does, seed 5), `--tour "a.txt#mask"` (without
  the bits of `Gfx::OffE`), `--level FILE --hero ...` straight into a place, `--ready` (gear and skills of
  `--herolevel`), `tools/look_sheet.py` (`--rooms N`, or `--spots "61,21;39,23"`: the hero at these places, in metres).

**The view of the hero** (24.12.2026): the camera rises before a wall until the hero is seen from the hips up; as long as
it is not there yet, or close behind the wall in front, the cut-away round them opens. Under the windows in a ring's
floor there is no land (`Gfx::ring`'s holes, `Game::m_ringHoles`): down is outside.

**Own figures for the foes** (23.12.2026). A figure can wear gear of its own (`FigureGear` in `Figure.h`): rigid pieces fixed to a bone, and drapes (coats,
aprons, capes) skinned to hips, chest, thighs and shins, so that they swing with the stride and go down with the fall.
`FigureKinds.h/.cpp` builds it with a `GearKit` (pieces of one bone and one stuff become one mesh, so there is no draw
call per button) and chooses the look by faction and kind: `FigureHanse.cpp` holds the factions' foot soldiers,
`FigureBosses.cpp` the bosses' frames (chosen by the text key of the boss's title, faction "boss"). The clothes go over
a dressed body; a boss's frame has none and draws no plates. `GameLooks.cpp` gives every foe the figure of its faction
and kind (three variants by its id, meshes shared and built on first use); where there is none, the plain figure stays.
A look changes nothing in the rules: size, weapon reach and hit circle are those of the plain figure. The gear's lamps
die with their bearer. `SpaceOpera --level ../../tools/figures_kinds.txt --figures 10+k` shows sheet k: a column per
kind, rows standing, walking, striking or shooting, lying (`--camrise 3` for the view from the front).

The gear's meshes are entered in the place's `Ledger` (pieces by `MeshBuilder::build`, drapes after their upload) and
freed through it, so that a place's end does not free them a second time.

**Memory across places** (23.12.2026). raylib's meshes and textures belong to nobody, and until now a place's walls, pieces,
figures, sky and pictures all stayed when one left it: about 0.6 GB a place, 8.5 GB after ten. `src/Ledger.h` keeps the
book: `Game::loadSurfaces` opens it, `MeshBuilder::build` enters every mesh, `ownTexture()` a place's textures, and
`Game::shutdown` clears it. The shared textures stay as before (`freeUnusedTextures`), the character models are read
once for the whole run (`Skin.cpp`, `model()`). Ten places now stay between 2 and 2.6 GB and each loads 0.7 s sooner. New code
that uploads something for one place enters it there; what is replaced earlier goes through `Ledger::free`.

## The places between, to a plan (24.12.2026)

The places without fighting, drawn by hand until now, have rooms with a purpose as the others do: the prologue's three
(p_turm, p_klammer, p_frachter), the free port Sund, the *Anna Brock* and the Hansetag. Each room is a `roomrole` of
`assets/sets/hubs2.txt` with one large thing that says what it is for and a light of its own; the pieces are built in
`src/LevelHubs2.cpp` (`LevelPieces`). `fixed r c yaw name` in a level file sets one large piece down at a cell itself,
over glass or a shaft too (the clamp at berth nine, the balance, the pillar of light). The maps, zones and roles come
from part 1's `work/klein/hub2.py`.

## The newcomers

Kinds of foe that act on the room and on each other instead of only coming nearer (GameFoes4.cpp and, since 24.12.2026,
GameFoes5.cpp with the last five of the table, which `Game::later( f )` tells; their figures in
FigureNew.cpp; both files are the same in both parts). A level names them on its `natives` line, together with the
creature families, and its packs place them by that line's digits: `natives driver pledged medic`, `genpack 12222 2.2`.
Each is a variant from `Game::NewFirst` (20) on of a kind that moves as it does, so physics, figures, blood and rewards are
that kind's; `Game::newcomer( f )` tells them. They replace a share of a place's groups: the number of foes stays.

| Name | What it does | What helps |
|---|---|---|
| `driver`, `pledged` | The pledged carry a tool and a collar and come slowly (0.45 of a boarder's health and blow). Every five to seven seconds the driver's goad makes them run for 2.4 s; the driver stays 8 to 12 m back. | With the driver dead every collar opens; whoever stands sits down and is worth 12 instead of 5 experience. A driver with nobody left fights as a boarder. |
| `medic` | Walks to a fallen one within 13 m, kneels 2.8 s, brings them back at half health; nobody twice, no heavy, champion or pledged. Otherwise a weak shot now and then. | Any hit starts the kneeling anew. The second death gives half the experience. |
| `loader` | Takes a breakable within 9 m onto its fork and throws it; the ring on the floor stands still for the last third of the aim. It hits everyone there (its own lose 55 % of their health); drums and canisters burn on. No crate: the claws. `stockLoaders()` puts crates and drums round each one when the level starts, up to five within 8 m, never in a passage. | From behind 2.2 times the damage (the battery), from the front 0.65; it turns at 2 rad/s. |
| `sealer` | Sprays a row of nine lumps across the way, two neighbours left out; they are breakables (`BreakE::FOAM`) that stand 12 s, at most 28 at once. In between gobs that slow. | One hit, any shot and any foe running into it breaks a lump. |
| `lampeater` | Drinks the level's lights (2.3 s each, up to five): the light goes dark (`m_lampDrain`), it gets 20 % more health and brighter. Near the hero it swells for 0.95 s and lets go of one lamp's worth. | A hit while it drinks tears it off and the lamp comes back; so do all of them when it dies. |
| `tether` | Two drones hold the hero between them and draw an arc across (10 damage, once a second at most). | One shot down, no arc; the other reels low over the floor for 4 s, then it is an ordinary drone. |
| `echo` | Walks the hero's trail again five seconds later (`m_traces`, twenty samples a second), fires where the hero fired, strikes where they struck. | Its shots and blows hurt the other foes. Shock (-50). |
| `spotter` | Holds a rangefinder; after 1.1 s with the hero in sight a red mark lies on them. While it does, every other shooter leads the hero's way and scatters by 70 % less (`Game::leadOn`, `m_marked`). Hardly shoots. | Out of sight or a hit: the mark is gone. The mast's red lamp stands higher than any crate. |
| `domer` | Plants a post: a dome of 3.4 m stops the hero's shots from outside for 15 s (`m_domes`, `domeOnRay`). | The hero walks in; or shoots it down (1.7 times the setter's health), which stuns everyone under it for 1.3 s. |
| `rigger` | Carries two light turrets on the back and puts them up (0.28 of a turret's health, half its experience). | A hit while they build sets them back; with the rigger dead the turrets go out. |
| `magnet` | A walking scrap sorter: slugs meant for anyone within 4.4 m bend to it (`magnetFor`); it pulls the hero near and slams. | The slugs do hurt it. Beams, blows, heat and acid go past it; shock silences the coils. |
| `ladle` | Tips, lights the way on the floor, then drives straight through the place the hero stood in and leaves glowing slag for 3.5 s. Runs over its own as well. | Step aside; then it stands still for about 3.5 s, long enough for a hammer to get there. |

The first one met of each fires its name as an event (`h_medic | medic` in the level's hints). `--hunt driver,pledged,medic`
sets them on an untouchable hero, `--figures 40` stands them all in a row; the autopilot's report counts what they did
(`new=thrown:3,onfoes:1,foam:14,lamps:5,arc:2,echo:0,freed:4,raised:2`, `later=marked:2,drawn:31,domes:3,shot:1,turrets:2,slag:9`;
`domes` = put up, `shot` = shot down).
`--figures 41` shows the last five at work.

Found by their first runs (23.12.2026): a swarm's last unit caught behind a wall kept the place from ever ending, so once
the carriers are down a unit out of sight for eight seconds falls; hints longer than half the screen now break into lines;
and the autopilot's way weighs what stands about (a prop's cell 40 steps, a centrifuge's pull or a mover's track 15)
instead of ignoring all of it as soon as one place on the way is narrow.

Where in part 2: driver pruefstelle, speicherstadt; medic gruenderflotte, hallig, kehr, pruefstelle, speicherstadt,
sund2, tamar; loader abwrack, muehle2, schauerhalle, speicherstadt; sealer abwrack, schuetting; lampeater
gruenderflotte, skerra; tether brise, lotsenturm, schuetting; spotter archiv2, brise, tamar; domer brandt, kehr,
pruefstelle; rigger gruenderflotte, skerra, sund2; magnet abwrack, geschenk, saatstelle, speicherstadt; ladle lohe,
muehle2.

**Each place's own people** (24.12.2026, `work/klein/gegner_alle.py`, the first act `gegner_a1.py`): a place has two main groups
(about three quarters of its foes), one guest (about a tenth), and what does not belong there is gone: no drones where
nobody pays for guards, no saw bots on a sail thinner than a hair, no igniters beside a computer. The comment above each
level's `genpack` lines says who they are and why.

## Blood, bodies and cries

Machines spark and fly apart; people bleed (`src/GameBlood.cpp`). A hit that costs a human enemy something throws dark
drops on the way the blow went (particles 7 and 8, in a pass of their own laid over the scene by their alpha; part 2's
dark smoke, 6, stays additive), and where they land they leave stains. Killed, they fall (`fallDown`, `updateBody`),
lie in a spreading pool for 40 s and sink away.

Who is what in part 2: people (bleed, cry, fall) are the baton men with the cloaked and the roped, the gunners with the
netters, pulsers, harpooners and firebrands, the shields with the mirror, the heavies, and the bosses in frames (the
Looter King, the squad leaders, the Dyke Breaker, Jens Brock, Oltmanns, the militia's walker, Fenja, Ysolde). All of
those bosses are spoken with after the fight: they cry out in pain and leave no pool (`pilotLives`). The shells bleed
half as much and are silent. Machines: drones (the holding ones too), saws and hounds, bombers, welders, the heavies'
machine variants, and the bosses a level marks with `bossmachine 1` (`Game::machineBoss`): the gantry crane, Long
Grete, the flagship, *No Cause For Concern*'s drone body; they blow apart. Creatures die in their own ways.

**Voices.** Each kind of enemy sounds like itself. `assets/voice/foes.txt` says for every human kind which two or three of
the eight voices it has (six ordinary ones, two of them women's, and two deep ones for the heavies and the bosses), what it
speaks and cries through (a helmet, a breathing mask, a sealed suit, a loudspeaker, a radio, glass, or nothing:
`Audio::wear`, `src/AudioThroats.cpp`; recorded is the helmet, the rest is laid over it as it sounds) and its pitch. Each enemy keeps one voice
for good (`Game::callVoice`); neighbours never share one. Who they are and what they say stands in `tools/calls.json`;
`tools/make_calls.py` makes both kinds of recordings with Qwen3-TTS (local, on the graphics card): `design` the voices and
the cries' candidates, `speak` the lines, `judge` listens to all of it (Whisper: are the words right; CED: is it a shout or a
scream, or rather a baby, a siren, a sheep), `pick` puts the best ones inside a helmet and levels them. `speak` makes one
take a line and another only where words are missing or something is sung or laughed; how much it sounds shouted is the voice's
own doing (six takes instead of two moved it from 0.06 to 0.10), so a flat voice needs a better recording in `tools/calls`. The listeners
leave the card while the voices speak: together they fill 32 GB. A few voices at a time (`--voices a b c d`) take about 20 minutes.

- *Cries* (`Game::cry`, `assets/sound/cry_<a..h>_<pain|death>_<n>.ogg`): six of pain and four of dying a voice, the one not
  heard for the longest time first. Most grazes get no sound (the worse the wound, the likelier), one enemy cries out every
  three to six seconds at most, all of them together every two to three and a half, three in ten die without a sound,
  and some curse instead.
- *Shouts* (`src/GameCalls.cpp`, `assets/voice/<language>/calls/<voice>_<kind>[.<people>].<n>.ogg`): what they do is what they say.
  They report the hero, call the attack, go round the side, wait for the others, take cover, hold a ledge, warn of a
  blast, curse over a dead comrade or a wound, call for help, lose sight, press on; another one answers over the radio.
  A kind has sentences of its own (`<what>.<kind>`), a people has some too, the rest is everybody's; what is its own
  goes first. Calls are the exception (the user: else it soon gets dull): most reasons to call pass in silence (`Kinds`: how
  often, and how long before anybody says the like again; likelier where a kind has words of its own), after a call nobody says a word for 7 to 16 s (2 to 11 s before
  something urgent; an answer and the warning of a blast come at once), who has spoken is silent for 25 to 45 s, and the same
  words come again after three minutes at the earliest. Nobody over the story's voices. Without the recordings nobody speaks.

- *Creatures and machines* (`Game::beast`, `assets/sound/foes/<kind>_<wake|strike|pain|death>_<n>.ogg`): every kind has two
  sounds for each of the four moments, described in `tools/beasts.json`. `tools/make_beasts.py tasks` lists the candidates,
  `tools/make_cries_gen.py` paints them (Stable Audio Open 1.0, on the graphics card), `tools/make_beasts.py pick` cuts each
  to its event, lets CLAP judge it and levels the best. Bigger ones of a family sound deeper. Hit ones share the people's
  pause between two cries, and of a pack only one is heard as it wakes. Without a file: silence.

`--shot x.png --sounds list.txt` writes down every sound a hidden run played (`cry_…`, `call:…`, `beast:…`, the effects), with
its time, volume and side.

The wet hit and the falling body are `sfx_flesh.ogg` and `sfx_body.ogg` (`tools/make_cries_gen.py`, `tools/make_cries.py`).
`--hunt baton!,heavy!` strikes the named down at once.

**A place holds together as a building.** Nobody walks through a stranger's bedroom to get to the pumps: flats, cabins,
wards, offices, cells and stores have one door and open off a corridor (class `g`), a lane or a hall. Their roles carry
the word `closed` at the end of their line in `assets/sets` (the game does not read it). `python tools/plan_check.py`
checks every place: in a plan a closed room stands after a `+` or `:`, never first in its `genroom` line, and in a drawn
map nothing is cut off when it is walled up; a place where it is meant otherwise says why (`# passage: <reason>`: a
dream, containers coupled one behind the other). The corridors' roles have what one finds in them
(`assets/sets/corridors.txt`): numbered doors with shoes, drawings or a plant before them (`cabindoor`), offices with a
lit pane (`officedoor`), a handrail, a notice board, a bench. Beds are built into the wall, with drawers, a leeboard and
a net against free fall; nothing to sleep in stands in the middle of a room.

**The people who belong to a set** (guests at a table, sleepers, the wounded, the drowned adrift) are whole persons like
all others: `extra( pose, coat, frame, size )` and `someone( ... )` in a piece put them into `Level::m_extras`, and
`src/GameExtras.cpp` dresses, moves and poses them (`STAND, SIT, HANG, LIE, CURL, DRIFT`; a size under 0.8 is a child). They
take no part in anything. Nobody is built of boxes and balls any more, the Concordance's emptied bodies
(`Game::shellBody`) included.

## Credits and licences

`docs/CREDITS.txt` lists what DARK CONCORDANCE is made from: raylib (zlib licence) with GLFW, miniaudio, cgltf and
stb, dav1d (BSD 2-Clause), the Barlow font (SIL Open Font License), MakeHuman's assets through MPFB and Quaternius'
characters and animations (CC0), and the tools the pictures, films, music, sound beds and voices were made with
(Gemini's image model, FLUX.2 [dev], LTX-2.3, ACE-Step 1.5, Stable Audio Open, Qwen3-TTS). The release packages
carry it beside the game.

DARK CONCORDANCE is free software under the GNU Affero General Public License 3.0 (`LICENSE`): use it, change it, pass
it on, with the source of what you change.

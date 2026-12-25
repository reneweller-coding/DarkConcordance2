"""Generates the look test's textures with Gemini's image model (Vertex AI, the PC's gcloud ADC) and derives the maps the
renderer reads. (Imagen 3 and 4 are gone from Vertex: 404.)

    G:\\Tools\\ImageGeneration\\venv\\Scripts\\python.exe tools\\make_textures.py [--force NAME ...] [--only NAME ...]
        [--lang CODE ...]

Each picture is asked for once and kept in assets/raw/<name>.jpg (the source; --force asks again). From it:
  tiles     <name>_albedo.png  seamless (opposite edges cross-faded), baked light removed
            <name>_normal.png  OpenGL convention (green up), from the luminance as a height field
            <name>_orm.png     R ambient occlusion, G roughness, B metallic
  pictures  <name>.png         as generated (sky, planet, screens)
  signs     <name>.<lang>.png  one per language: every "sign_... = TOP | BOTTOM" in assets/text/<lang>/*.txt
                               (--lang makes only the signs of these languages; --force sign_k7 asks again)
"""
import argparse
import os
import sys

import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RAW = os.path.join(ROOT, "assets", "raw")
OUT = os.path.join(ROOT, "assets", "textures")
TEXT = os.path.join(ROOT, "assets", "text")
PROJECT = "plenary-office-432719-u6"
LOCATIONS = ["global", "us-central1"]
MODELS = ["gemini-3-pro-image", "gemini-3.1-flash-image"]
IMAGE_SIZE = "2K"   # make_items.py and make_dress.py ask for 1K (their pictures end up small)

FLAT = ("flat uniform lighting, no shadows, no perspective, no text, no logos, "
        "photorealistic PBR material scan, highly detailed")

SIGN = ("A weathered industrial sign plate on a space station wall, flat straight front view filling the whole frame, "
        "dark grey painted steel with a rivet in each corner, large white stencilled block letters reading exactly "
        "\"{}\", below them a smaller line reading exactly \"{}\", a yellow and black hazard stripe along the bottom "
        "edge, scratches, grime and rust streaks, no other text, no logos, no wall around it")

# name: (kind, aspect, prompt, metallic, roughness, normal strength)
TEXTURES = {
    # Part 2: the Hanse of the Free Ports is rich and colourful (docs/STORY.md, "Optik"); its places choose these with
    # "walltex"/"floortex" (painted locally: --local).
    "hanseplate": ("tile", "1:1",
                   "Seamless tileable texture, orthographic front view of a clean well-kept space harbour wall: large "
                   "enamelled steel panels in deep teal and cream, a thin red stripe, neat rows of rivets, small "
                   "stencilled berth markings without legible text, light wear at the edges, " + FLAT,
                   0.55, 0.45, 2.5),
    "hansefloor": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of a clean space harbour deck: blue-grey "
                   "anti-slip steel plates with fine diamond tread, bright yellow edge markings, polished walkways, "
                   "light scuffs, " + FLAT,
                   0.7, 0.5, 2.5),
    "harbourstone": ("tile", "1:1",
                     "Seamless tileable texture, top-down orthographic view of a lively harbour street inside a space "
                     "habitat: warm reddish brick and granite cobblestones in a herringbone pattern, a brass drain "
                     "grating, chalk marks, a few flower petals, " + FLAT,
                     0.0, 0.75, 3.0),
    "kontor": ("tile", "1:1",
               "Seamless tileable texture, orthographic front view of a merchant house facade in a rich space port: red "
               "brick with white painted window frames and green shutters, brass plaques without text, flower boxes, "
               + FLAT,
               0.0, 0.8, 3.0),
    "containers": ("tile", "1:1",
                   "Seamless tileable texture, orthographic front view of a wall of stacked shipping containers in "
                   "ochre, turquoise and copper paint, corrugated steel, corner castings, faded stencils without text, "
                   "rust at the seams, " + FLAT,
                   0.6, 0.6, 3.0),
    "mirrorfoil": ("tile", "1:1",
                   "Seamless tileable texture, top-down view of a vast thin reflective mirror foil in space, silver "
                   "with faint gold sheen, gentle wrinkles and seams, tiny reflected stars, " + FLAT,
                   1.0, 0.08, 1.0),
    "sulphur": ("tile", "1:1",
                "Seamless tileable texture, top-down orthographic view of the crust of a sulphur moon: crusted yellow, "
                "orange and white sulphur, red and black patches, cracked, small crystals, " + FLAT,
                0.0, 0.85, 3.0),
    "mudflat": ("tile", "1:1",
                "Seamless tileable texture, top-down orthographic view of wet tidal mudflats: dark glistening mud with "
                "rippled sand, shallow puddles with faint blue-green glowing plankton, small shells, " + FLAT,
                0.0, 0.35, 2.5),
    "crystalfield": ("tile", "1:1",
                     "Seamless tileable texture, top-down orthographic view of ground of pale mineral crust with small "
                     "translucent crystals in violet, amber and cyan, hot spring deposits, " + FLAT,
                     0.0, 0.4, 3.0),
    "copperwood": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of a forest floor of an alien world: fallen "
                   "copper-coloured and violet leaves, moss in rust tones, small twigs, " + FLAT,
                   0.0, 0.85, 2.5),
    "blackglass": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of a plain of black volcanic glass, smooth "
                   "obsidian with conchoidal fractures, faint green and violet reflections of aurora light, " + FLAT,
                   0.0, 0.15, 2.5),
    "gardenhull": ("tile", "1:1",
                   "Seamless tileable texture, orthographic view of an ancient spaceship hull overgrown by a garden: "
                   "weathered bronze-grey hull plates with moss, small flowers and creeping vines in the seams, "
                   "children's painted handprints, " + FLAT,
                   0.4, 0.7, 3.0),
    "giftwhite": ("tile", "1:1",
                  "Seamless tileable texture, orthographic front view of a flawless white and pale gold wall panel of "
                  "a perfect gift habitat, soft rounded seams, a delicate leaf pattern inlaid, spotless, " + FLAT,
                  0.2, 0.3, 1.5),
    # The second expansion: the new places' walls and floors and the places that had none of their own.
    "dykestone": ("tile", "1:1",
           "Seamless tileable texture, flat orthographic front view of a sea dyke's stone face filling the whole frame: big grey-green basalt blocks fitted tightly in even courses, white salt tide lines, barnacles and dark seaweed in some joints, no grass, no sky, no horizon, "
           + FLAT,
           0.0, 0.8, 3.5),
    "sluicewood": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of a sluice house wall: tarred black timber planks bolted to turquoise painted steel frames, rust at the bolts, salt crust, '
           + FLAT,
           0.3, 0.7, 3.0),
    "tarplank": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of a jetty deck of tarred dark planks, galvanised nails, wet patches, a few small shells and sand in the gaps, '
           + FLAT,
           0.1, 0.65, 3.0),
    "glasscliff": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of a cliff of fused glassy rock on an alien world, translucent amber and lilac layers, embedded crystals catching light, '
           + FLAT,
           0.0, 0.25, 3.0),
    "bladder": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of the living skin of a giant floating raft creature: taut translucent pink-beige membrane with fine veins, lashed with hemp ropes, '
           + FLAT,
           0.0, 0.45, 2.0),
    "raftweave": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of the deck of a living floating raft: a thick woven mat of pale reeds and fibrous tendrils, some still green, damp, '
           + FLAT,
           0.0, 0.8, 3.0),
    "sulphurrock": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of a cliff on a sulphur moon: layered rock crusted in bright yellow, orange and white sulphur, red streaks, small crystals, '
           + FLAT,
           0.0, 0.85, 3.5),
    "magnethut": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of the wall of a polar research hut: insulated orange and grey composite panels, frost at the seams, a small heater grille, cable clips, '
           + FLAT,
           0.2, 0.6, 2.5),
    "soilbed": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of dark garden soil in beds laid on old hull plates, small seedlings in rows, straw mulch, a brass irrigation pipe, '
           + FLAT,
           0.0, 0.9, 3.0),
    "archivebrass": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of an archive wall of countless small brass-framed drawers with frosted glass fronts, faint blue light behind the glass, rime on the metal, '
           + FLAT,
           0.7, 0.4, 2.5),
    "ringice": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of glittering ice of a ring world, clear blue ice with trapped bubbles and fine cracks, a dusting of sparkling frost, '
           + FLAT,
           0.0, 0.15, 2.0),
    "kehrplate": ("tile", "1:1",
           "Seamless tileable texture, orthographic front view of an old ring town's wall: riveted steel plates painted faded red and cream, frost in the seams, a bolted street number plate without text, "
           + FLAT,
           0.6, 0.55, 3.0),
    "inspection": ("tile", "1:1",
           'Seamless tileable texture, flat orthographic front view of a wall of glossy white square ceramic tiles filling the whole frame, thin gold grout lines in a perfect grid, faint even sheen, no room, no perspective, no lamps, '
           + FLAT,
           0.2, 0.15, 1.5),
    "cometcrust": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of the crust of a comet: black dusty ice, pale frost fans, small pits venting, tiny glittering grains, '
           + FLAT,
           0.0, 0.7, 3.0),
    "keelrust": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of the keel rooms of an old space harbour: heavy rusted ribs and plates, flaking paint in old harbour colours, dripping condensation, '
           + FLAT,
           0.7, 0.75, 3.5),
    "scrapplate": ("tile", "1:1",
           "Seamless tileable texture, top-down orthographic view of a ship-breaking yard's floor: cut steel plates of different colours laid side by side, torch cut edges, scattered bolts, oil, "
           + FLAT,
           0.75, 0.65, 3.5),
    "warshipwhite": ("tile", "1:1",
           'Seamless tileable texture, flat orthographic front view of clean white composite wall panels filling the whole frame, soft grey seams in a regular grid, small flush bolts, a thin blue stripe across, no corridor, no perspective, no lamps, '
           + FLAT,
           0.3, 0.3, 1.5),
    # The second expansion, second round: a sky for every world, more walls and floors.
    "skyhallig": ("picture", "16:9",
           'Seen from high above at dusk: a vast dark blue-green tidal sea filling the whole frame, long lines of surf and white foam, glints of glowing blue-green plankton, banks of mist, the reflection of a huge pale moon on the water, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skytamar": ("picture", "16:9",
           'Seen from high above: a plain of giant crystal towers and steaming mineral springs in an amber haze filling the whole frame, lit by two suns, one orange and one blue-white, every tower casting two shadows, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skybrise": ("picture", "16:9",
           'Seen from above: an endless sea of sunlit pink and gold clouds filling the whole frame, towering cloud columns, deep blue gaps, a few tiny floating rafts far away, warm haze, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skylohe": ("picture", "16:9",
           'Deep space filling the whole frame: a huge invented gas giant filling half of it, swirling bands of ochre, sulphur yellow and deep teal with a long white storm streak, no red spot, a thin yellow glow on its rim, a black starry sky, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skyskerra": ("picture", "16:9",
           'A black night sky filling the whole frame with rippling curtains of green, violet and red aurora, dense stars, faint reflections on a plain of black glass far below, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skykehr": ("picture", "16:9",
           'Deep space filling the whole frame: a glittering ring of ice fragments arcing across the black, a pale blue planet, sunlight sparkling on the ice, stars, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skysaat": ("picture", "16:9",
           "Deep space filling the whole frame: a blazing sun very close, a comet's long white and blue tail streaming across the black, glittering dust, stars, cinematic, photorealistic, no text",
           0.0, 0.0, 0.0),
    "skybrandt": ("picture", "16:9",
           'Seen from above at evening: a dense forest canopy of copper-coloured and violet trees filling the whole frame, wisps of mist, two small moons reflected in a winding river, warm light, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skygift": ("picture", "16:9",
           'Inside a vast habitat cylinder: a soft pearl-white sky filling the whole frame with gentle bands of golden light, perfect gardens curving up into the haze, dreamy and too perfect, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skyfounders": ("picture", "16:9",
           'Deep space filling the whole frame: forty ancient generation ships drifting close together, gardens glowing green on their hulls, ropes of light between them, a distant red nebula, stars, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skyabwrack": ("picture", "16:9",
           'Deep space filling the whole frame: a field of broken ship hulks and debris drifting in the black, a dim red dwarf star, sparks of cutting torches far away, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skymill": ("picture", "16:9",
           'Deep space filling the whole frame: a huge melting orange sun very close, plasma streamers and flares, glowing debris, the black of space at the edges, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skymalin": ("picture", "16:9",
           'The black sky of an icy moon filling the whole frame: a huge ringed gas giant in pale blue and cream, stars, frost glittering on a white plain far below, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "skysund": ("picture", "16:9",
           'Deep space filling the whole frame from edge to edge, black vacuum with sharp stars and faint dust also along the whole bottom of the picture: a colossal wheel shaped space station of dark steel with thousands of tiny warm windows floats free in the vacuum, slightly tilted, seen whole from far away in the middle of the picture, starry black space visible between its spokes and underneath it, long curved queues of blunt boxy cargo starships made of containers and fuel tanks with small navigation lights and blue engine glow drift towards it from all sides, a warm yellow star, a teal and gold nebula far behind, hard sunlight, crisp and clear without haze, cinematic, photorealistic, no text',
           0.0, 0.0, 0.0),
    "wetsand": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of wet sand of a tidal flat, ripples, shallow puddles reflecting, small shells and worm holes, '
           + FLAT,
           0.0, 0.35, 2.5),
    "stiltsteel": ("tile", "1:1",
           'Seamless tileable texture, flat orthographic front view of riveted steel plates filling the whole frame, painted turquoise above and white below, salt crust, small barnacles along the lower seams, rust runs, no towers, no structures, '
           + FLAT,
           0.6, 0.55, 3.0),
    "twinsunrock": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of a warm sandstone cliff of an alien world, layers in ochre and rose, small embedded crystals glinting violet, '
           + FLAT,
           0.0, 0.8, 3.5),
    "minedeck": ("tile", "1:1",
           "Seamless tileable texture, top-down orthographic view of a mining survey station's deck: sand-coloured composite plates, dust in the seams, worn orange guide stripes, "
           + FLAT,
           0.4, 0.6, 2.5),
    "airdeck": ("tile", "1:1",
           "Seamless tileable texture, top-down orthographic view of an airship's deck of bleached timber boards with brass fittings, rope burns, tie-down rings, "
           + FLAT,
           0.1, 0.65, 3.0),
    "harvestplate": ("tile", "1:1",
           "Seamless tileable texture, orthographic front view of a harvest company's slaughter ship wall: dull green-yellow steel plates, hooks rails, stains, heavy bolts, "
           + FLAT,
           0.7, 0.6, 3.5),
    "lavacrust": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of cooled black basalt crust on a lava field with glowing orange cracks and sulphur-yellow rims, '
           + FLAT,
           0.0, 0.85, 3.5),
    "minerplate": ("tile", "1:1",
           "Seamless tileable texture, orthographic front view of a sulphur mine's wall: steel plates stained yellow and orange by sulphur fumes, pitted, a small vent grille, "
           + FLAT,
           0.6, 0.7, 3.0),
    "frostfern": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of dark rock covered in delicate white frost ferns and rime, faint green reflections of aurora, '
           + FLAT,
           0.0, 0.5, 2.5),
    "stationpanel": ("tile", "1:1",
           "Seamless tileable texture, orthographic front view of a polar research station's wall: dark grey insulated panels, orange safety trim, frost at the seams, cable clips, "
           + FLAT,
           0.5, 0.55, 2.5),
    "founderbrass": ("tile", "1:1",
           "Seamless tileable texture, orthographic front view of an ancient generation ship's corridor wall: aged brass and bronze panels with green patina, engraved vine patterns, rivets, "
           + FLAT,
           0.8, 0.45, 3.0),
    "ropeplank": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of a walkway of old wooden planks lashed with thick ropes over a steel grate, '
           + FLAT,
           0.2, 0.7, 3.0),
    "violetbark": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of the bark of a huge alien tree, deep violet and copper ridges, moss and small glowing fungi, '
           + FLAT,
           0.0, 0.8, 3.5),
    "companyfloor": ("tile", "1:1",
           "Seamless tileable texture, top-down orthographic view of a corporation's polished floor: grey-green stone slabs with copper inlaid lines, spotless, "
           + FLAT,
           0.2, 0.2, 1.5),
    "ringsnow": ("tile", "1:1",
           "Seamless tileable texture, top-down orthographic view of packed snow on a ring town's street, footprints, sparkling ice crystals, a few cobbles showing, "
           + FLAT,
           0.0, 0.6, 2.0),
    "giftgarden": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of a perfect lawn of fine bright green grass with tiny white flowers, every blade alike, '
           + FLAT,
           0.0, 0.8, 2.0),
    "pearlfloor": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of a floor of pearly white tiles with a faint golden sheen, soft rounded seams, '
           + FLAT,
           0.2, 0.2, 1.5),
    "labwhite": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of a research laboratory wall: white panels, small hatches, frosted glass strips, clinical, '
           + FLAT,
           0.3, 0.3, 1.5),
    "cometice": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of a cliff of dirty comet ice, layers of black dust and clear blue ice, frost crystals, '
           + FLAT,
           0.0, 0.3, 3.0),
    "archivefloor": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of a frosted steel grating floor in a cold archive, rime on the bars, faint blue light from below, '
           + FLAT,
           0.85, 0.45, 3.0),
    "inspectionfloor": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of polished black stone floor slabs with thin gold inlaid lines in a perfect grid, '
           + FLAT,
           0.3, 0.15, 1.5),
    "hulkwall": ("tile", "1:1",
           "Seamless tileable texture, flat orthographic front view of a ship's inner hull wall filling the whole frame: vertical steel ribs in a row, torn grey insulation between them, old paint layers, torch-cut edges, no perspective, "
           + FLAT,
           0.7, 0.7, 3.5),
    "millplate": ("tile", "1:1",
           "Seamless tileable texture, orthographic front view of the dark plates of a mind mill's interior with thin seams glowing amber, ominous, heavy, "
           + FLAT,
           0.75, 0.5, 3.0),
    "hansebrick": ("tile", "1:1",
           'Seamless tileable texture, orthographic front view of an old harbour warehouse wall of dark red brick with white painted loading door frames and iron hooks, '
           + FLAT,
           0.0, 0.8, 3.0),
    "dockplank": ("tile", "1:1",
           'Seamless tileable texture, top-down orthographic view of a warehouse floor of heavy worn oak planks with iron straps, chalk marks without letters, '
           + FLAT,
           0.1, 0.7, 3.0),
    "floor": ("tile", "1:1",
              "Seamless tileable texture, top-down orthographic view of worn industrial spaceship deck plating: large "
              "square riveted dark steel floor plates with a diamond-tread anti-slip pattern, narrow seams between the "
              "plates, grime, oil stains, scratches, chipped faded yellow paint along a few plate edges, " + FLAT,
              0.85, 0.55, 3.0),
    "wall": ("tile", "1:1",
             "Seamless tileable texture, orthographic front view of a sci-fi space station bulkhead wall: modular dark "
             "gunmetal panels with deep recessed seams, small ventilation grilles, rows of bolts, rust streaks and "
             "grime running down, " + FLAT,
             0.75, 0.6, 3.5),
    "metal": ("tile", "1:1",
              "Seamless tileable texture, dark brushed steel plate with fine scratches, weld seams, worn edges and "
              "light grime, " + FLAT,
              1.0, 0.4, 1.5),
    "hazard": ("tile", "1:1",
               "Seamless tileable texture, worn diagonal black and yellow hazard stripes painted on scratched steel, "
               "chipped paint showing bare metal, grime, " + FLAT,
               0.5, 0.6, 2.0),
    "pipes": ("tile", "1:1",
              "Seamless tileable texture, orthographic front view of a bundle of thick horizontal industrial pipes and "
              "conduits with clamps, flanges and small valves on a dark metal wall, grime, " + FLAT,
              0.9, 0.5, 5.0),
    "crate": ("tile", "1:1",
              "Seamless tileable texture, chipped and scratched faded orange industrial paint on steel, dents, scuffs, "
              "exposed bare metal at the scratches, grime, " + FLAT,
              0.4, 0.55, 2.5),
    "armor": ("tile", "1:1",
              "Seamless tileable texture, scuffed dark grey ceramic composite armor plating with fine panel lines, "
              "worn edges, small scratches and dust, " + FLAT,
              0.3, 0.45, 2.0),
    "obsidian": ("tile", "1:1",
                 "Seamless tileable texture, polished black obsidian stone with deeply carved alien glyphs and "
                 "geometric runes, subtle violet sheen, " + FLAT,
                 0.0, 0.15, 4.0),
    "rock": ("tile", "1:1",
             "Seamless tileable texture, orthographic front view of rough nickel-iron asteroid rock face cut by "
             "mining tools, dark grey with metallic glints, drill marks, cracks, frost in the crevices, " + FLAT,
             0.35, 0.75, 4.0),
    "grate": ("tile", "1:1",
              "Seamless tileable texture, top-down orthographic view of a rusty industrial steel floor grating with "
              "deep dark gaps between the bars, heavy corrosion, condensation droplets, grime, " + FLAT,
              0.8, 0.6, 5.0),
    "rust": ("tile", "1:1",
             "Seamless tileable texture, heavily rusted and pitted steel plating with flaking orange-brown rust, "
             "patches of old yellow paint, scratches, oily grime, " + FLAT,
             0.5, 0.7, 2.5),
    # The prologue's ship: container walls, refugees' clothes, the red dwarf, and the clinic of the last scene.
    "container": ("tile", "1:1",
                  "Seamless tileable texture, orthographic front view of the corrugated steel wall of a shipping "
                  "container, evenly spaced vertical trapezoid ribs, faded light grey paint, scratches, dents, rust "
                  "streaks running down, grime, " + FLAT,
                  0.6, 0.55, 4.0),
    "fabric": ("tile", "1:1",
               "Seamless tileable texture, worn quilted thermal fabric of a padded jacket, light grey, stitched quilting "
               "pattern, stains, frayed seams, close-up, " + FLAT,
               0.0, 0.85, 2.0),
    "reddwarf": ("picture", "16:9",
                 "Equirectangular texture map of the surface of a red dwarf star filling the whole frame as a flat "
                 "projection, deep red and orange plasma granulation cells, dark sunspot groups, bright faculae, "
                 "glowing filaments, highly detailed, no sphere, no space background, no text",
                 0.0, 0.0, 0.0),
    "clinic": ("picture", "16:9",
               "Cinematic still, a poor charity clinic inside a rotating space station habitat, a cramped ward with "
               "patched curtains between worn cots, salvaged medical machines with small amber screens, a round "
               "window showing stars and the curve of the habitat, dim warm light, dust in the air, exhaustion and "
               "kindness, painterly realism, no people, no text",
               0.0, 0.0, 0.0),
    "screen": ("picture", "16:9",
               "Retro-futuristic spaceship computer terminal screen filling the whole frame, amber and cyan vector "
               "graphics, orbital diagrams, waveform readouts, warning glyphs, dark background, glowing CRT phosphor, "
               "scanlines, flat front view, no bezel",
               0.0, 0.0, 0.0),
    "nebula": ("picture", "16:9",
               "Deep space vista filling the whole frame, a vast violet and teal nebula with dark dust lanes, dense "
               "starfield, a few bright blue stars, a distant spiral galaxy, awe-inspiring, cinematic, photorealistic "
               "astrophotography, no planets, no text",
               0.0, 0.0, 0.0),
    # The later places' walls and floors (Game::loadSurfaces maps them to themes; a level may choose its own).
    # Act I: the drum's alleys, the hull, the Core Bank, the drowned quarter.
    "plaster": ("tile", "1:1",
                "Seamless tileable texture, orthographic front view of a weathered house facade inside a space habitat: "
                "cracked and patched plaster in faded ochre and grey, water stains running down, soot, small repaired "
                "patches of sheet metal, " + FLAT,
                0.0, 0.85, 3.0),
    "streetfloor": ("tile", "1:1",
                    "Seamless tileable texture, top-down orthographic view of a worn street in a space habitat: "
                    "patched concrete slabs and steel plates, narrow drain channels, grime, oil stains, chewing gum "
                    "spots, scuffs, " + FLAT,
                    0.2, 0.8, 2.5),
    "hullplate": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of a space station's outer hull: large light "
                  "grey heat-resistant ceramic plates in a grid, stencilled tiny markings without legible text, "
                  "micrometeorite pits, scorch marks, " + FLAT,
                  0.3, 0.6, 2.5),
    "vaultwall": ("tile", "1:1",
                  "Seamless tileable texture, orthographic front view of a clean bank vault wall: smooth pale ivory "
                  "ceramic panels with soft rounded seams, small recessed status slots, faint fingerprints, " + FLAT,
                  0.1, 0.35, 1.5),
    "vaultfloor": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of a polished pale grey stone floor with "
                   "thin inlaid brass lines forming large squares, faint reflections, scuffs, " + FLAT,
                   0.2, 0.2, 1.2),
    "algae": ("tile", "1:1",
              "Seamless tileable texture, orthographic front view of a wall that was under water for years: corroded "
              "steel panels covered in green and brown algae, mineral crusts, white salt lines, wet sheen, " + FLAT,
              0.3, 0.55, 3.5),
    "wetfloor": ("tile", "1:1",
                 "Seamless tileable texture, top-down orthographic view of a flooded metal floor drying out: puddles, "
                 "silt, green slime in the seams of the plates, rust blooms, wet reflections, " + FLAT,
                 0.5, 0.35, 2.5),
    # Act II: ice, snow, dust and desert rock, the refinery's deck, the ark's sleeper halls.
    "iceblock": ("tile", "1:1",
                 "Seamless tileable texture, orthographic front view of a wall of rough glacial blue ice with pressure "
                 "cracks, trapped bubbles and white frost in the crevices, " + FLAT,
                 0.0, 0.25, 3.0),
    "snowfield": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of wind-packed snow with fine ripples and "
                  "sastrugi, bluish shadows in the hollows, no footprints, " + FLAT,
                  0.0, 0.8, 2.0),
    "dust": ("tile", "1:1",
             "Seamless tileable texture, top-down orthographic view of dry ochre desert dust with small pebbles, "
             "fine cracks and wind ripples, " + FLAT,
             0.0, 0.9, 2.5),
    "dustrock": ("tile", "1:1",
                 "Seamless tileable texture, orthographic front view of a weathered red-brown sandstone cliff face with "
                 "horizontal strata, wind-carved hollows, dust, " + FLAT,
                 0.0, 0.85, 4.0),
    "deckrust": ("tile", "1:1",
                 "Seamless tileable texture, top-down orthographic view of a refinery deck: rust-red painted steel "
                 "plates with raised rivets, worn walkways showing bare metal, chemical stains, " + FLAT,
                 0.7, 0.6, 3.0),
    "podwall": ("tile", "1:1",
                "Seamless tileable texture, orthographic front view of an old colony ship's sleeper hall wall: white "
                "padded panels yellowed by centuries, soft quilted seams, small blue status lenses, frost in the "
                "corners, " + FLAT,
                0.1, 0.6, 2.0),
    # Act III: the ring's gardens, the clinic, the arena, the gate's yard, the hearing, the computing moon, the prison.
    "grass": ("tile", "1:1",
              "Seamless tileable texture, top-down orthographic view of a lush trimmed lawn, short green grass with a "
              "little clover and a few small daisies, " + FLAT,
              0.0, 0.9, 2.0),
    "hedge": ("tile", "1:1",
              "Seamless tileable texture, orthographic front view of a dense neatly trimmed boxwood hedge, small dark "
              "green leaves, " + FLAT,
              0.0, 0.9, 4.0),
    "tiles": ("tile", "1:1",
              "Seamless tileable texture, clean white ceramic tiles of a modern clinic with thin pale grey grout, a "
              "subtle pearly sheen, almost no wear, " + FLAT,
              0.0, 0.25, 1.5),
    "sand": ("tile", "1:1",
             "Seamless tileable texture, top-down orthographic view of fine golden arena sand, raked, with footprints "
             "and drag marks, " + FLAT,
             0.0, 0.95, 2.5),
    "sandstone": ("tile", "1:1",
                  "Seamless tileable texture, orthographic front view of an arena wall of large carved sandstone "
                  "blocks, weathered edges, faint red pigment left in the carvings, " + FLAT,
                  0.0, 0.85, 4.0),
    "yellowplate": ("tile", "1:1",
                    "Seamless tileable texture, yellow painted construction plating of a giant space structure, "
                    "scratched, stencilled grid lines without text, welding seams, grey primer showing through, " + FLAT,
                    0.6, 0.5, 3.0),
    "marble": ("tile", "1:1",
               "Seamless tileable texture, top-down orthographic view of polished dark grey veined stone floor slabs "
               "cut from an asteroid, thin seams, white veins, " + FLAT,
               0.0, 0.15, 1.5),
    "frost": ("tile", "1:1",
              "Seamless tileable texture, pale blue metal panels covered in white hoarfrost and feathery ice crystals, "
              "seams between the panels, " + FLAT,
              0.5, 0.6, 3.0),
    "scorched": ("tile", "1:1",
                 "Seamless tileable texture, heat-scorched blackened steel plates with rainbow temper colours, soot, "
                 "blistered paint and warped seams, " + FLAT,
                 0.8, 0.55, 3.0),
    # Act IV: Brannt being peeled, the Mill's furnace, its control room, the night shift's world.
    "regolith": ("tile", "1:1",
                 "Seamless tileable texture, top-down orthographic view of grey lunar regolith dust with small rocks, "
                 "tiny craters and boot-free undisturbed surface, " + FLAT,
                 0.0, 0.95, 3.0),
    "slag": ("tile", "1:1",
             "Seamless tileable texture, orthographic front view of a wall of dark volcanic slag and cooled metal with "
             "thin glowing orange veins in the cracks, " + FLAT,
             0.2, 0.85, 4.0),
    "serverfloor": ("tile", "1:1",
                    "Seamless tileable texture, top-down orthographic view of dark grey raised data centre floor tiles, "
                    "every other tile a perforated vent panel, " + FLAT,
                    0.6, 0.5, 2.0),
    "serverwall": ("tile", "1:1",
                   "Seamless tileable texture, orthographic front view of dark server rack fronts with rows of tiny "
                   "green and blue indicator lights, cable bundles, ventilation mesh, " + FLAT,
                   0.6, 0.5, 3.0),
    "netgrid": ("tile", "1:1",
                "Seamless tileable texture, a dark blue-black floor with a faint glowing cyan grid of thin lines, soft "
                "digital noise and a few flickering cells, " + FLAT,
                0.1, 0.4, 1.0),
    "netwall": ("tile", "1:1",
                "Seamless tileable texture, a pale dreamlike wall of softly glowing translucent panels, faded "
                "photographs of kitchens and classrooms dissolving into light, abstract, no text, no faces, " + FLAT,
                0.0, 0.5, 1.0),
    "brick": ("tile", "1:1",
              "Seamless tileable texture, orthographic front view of a rain-soaked brick tenement wall on a poor "
              "mining moon: dark wet red-brown bricks, streaks of water and soot, a few patched bricks, drainpipe "
              "rust stains, " + FLAT,
              0.0, 0.7, 2.5),
    "wetcobble": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of wet dark cobblestones in a narrow alley at "
                  "night, shallow puddles reflecting faint cold light, grime in the gaps, " + FLAT,
                  0.1, 0.35, 2.5),
    "toolwall": ("tile", "1:1",
                 "Seamless tileable texture, orthographic front view of an industrial maintenance workshop wall: grey "
                 "perforated pegboard panels with hanging tools, cable reels, small labelled drawers without legible "
                 "text, scuffed paint, " + FLAT,
                 0.5, 0.6, 2.5),
    "ochrerock": ("tile", "1:1",
                  "Seamless tileable texture, orthographic front view of a mine tunnel wall on a heavy mining world: "
                  "ochre and rust coloured rock, heavy dark timber and steel supports, drill marks, ore dust, " + FLAT,
                  0.0, 0.9, 2.5),
    "minefloor": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of a mine floor: packed ochre ore dust, rusty "
                  "narrow rail tracks, boot prints, scattered rock chips, " + FLAT,
                  0.1, 0.85, 2.5),
    "farmsoil": ("tile", "1:1",
                 "Seamless tileable texture, top-down orthographic view of a small frontier farm yard: trampled dark "
                 "soil, tufts of pale grass, wooden planks laid as a path, a few puddles, " + FLAT,
                 0.0, 0.85, 2.5),
    "gasgiant": ("picture", "16:9",
                 "Equirectangular texture map of a gas giant's cloud tops filling the whole frame as a flat projection, "
                 "horizontal turbulent cloud bands in ochre, rust, cream and deep teal, swirling vortex storms, highly "
                 "detailed, no sphere, no stars, no space background, no text",
                 0.0, 0.0, 0.0),
    # The floors per room kind (Game::themeSurfaces: a corridor, a hall and a side room each their own floor), the
    # bands along the halls' walls, and the ground out in the open at the rock's foot and along the ways. Painted
    # locally (FLUX.2, --local).
    "treadplate": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of a worn steel diamond tread plate floor in a "
                   "ship's corridor: a dense regular pattern of small raised diamond ridges, scuffed bare metal along "
                   "the walking line, dark grime in the pattern, a few oil smears, " + FLAT,
                   0.9, 0.5, 3.5),
    "concretebay": ("tile", "1:1",
                    "Seamless tileable texture, flat top-down orthographic view straight down onto the poured "
                    "concrete floor of a large industrial hall: smooth grey sealed concrete in large square slabs "
                    "with straight saw-cut joints, worn painted yellow lines along some of the joints, faint tyre "
                    "marks, oil stains, " + FLAT,
                    0.0, 0.7, 2.0),
    "rubbermat": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of black ribbed rubber floor matting in a "
                  "workshop: long straight parallel raised ribs, dusty and scuffed, a seam between two mats, " + FLAT,
                  0.0, 0.85, 3.0),
    "heavyplate": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of heavy riveted steel deck plates of a "
                   "foundry: large dark grey plates with rows of round rivet heads along their seams, soot, blue and "
                   "brown heat discolouration, scraped walking paths, " + FLAT,
                   0.85, 0.55, 3.0),
    "catwalk": ("tile", "1:1",
                "Seamless tileable texture, top-down orthographic view of a steel grating catwalk floor: a regular "
                "rectangular mesh of flat steel bars with dark depth between them, grey paint worn to bare metal, "
                "grime, " + FLAT,
                0.8, 0.55, 4.5),
    "terrazzo": ("tile", "1:1",
                 "Seamless tileable texture, top-down orthographic view of an old terrazzo floor in a small shop: "
                 "polished speckled stone chips in cream, rust and grey set in pale cement, a few hairline cracks, "
                 "scuffs, " + FLAT,
                 0.0, 0.35, 1.2),
    "woodboards": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of worn wooden floorboards in an old bar: "
                   "long narrow dark brown planks all running in one direction, scuffed varnish, dark gaps between "
                   "the boards, nail heads, old drink stains, " + FLAT,
                   0.0, 0.55, 2.5),
    "composite": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of a clean spaceship corridor floor of light "
                  "grey composite panels: large rectangular panels with thin dark seams, a subtle anti-slip texture, "
                  "small recessed fixing points, light scuffs, " + FLAT,
                  0.2, 0.45, 1.5),
    "carpet": ("tile", "1:1",
               "Seamless tileable texture, top-down orthographic view of office carpet tiles in muted blue-grey and "
               "slate, square tiles laid with their pile in alternating directions, a few worn and stained spots, "
               + FLAT,
               0.0, 0.95, 1.5),
    "frostplate": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of a cold-store floor: pale grey insulated "
                   "steel floor panels with rounded seams, white frost and thin ice in the seams and corners, scuffed "
                   "tracks, " + FLAT,
                   0.5, 0.5, 2.5),
    "kerbsteel": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of thick dark brushed steel plating with "
                  "rows of countersunk bolts, worn smooth by boots, light scratches, " + FLAT,
                  0.9, 0.45, 2.0),
    "kerbstone": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of dark grey granite with a rough flamed "
                  "surface and fine black and white speckles, " + FLAT,
                  0.0, 0.7, 2.0),
    "darkstone": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of polished black stone with fine "
                  "gold-coloured flecks and faint grey veins, " + FLAT,
                  0.0, 0.2, 1.0),
    # Part 2's own (13.11.2026, the graphics round's phase E): the Hanse's decks and streets get floors of their own
    # per kind of room, and its worlds' grounds out in the open a trodden way and scree at the rock's foot. The
    # generic floors above come from part 1 (works, plated, bar, clean, cold); painted locally (FLUX.2, --local).
    "hansestud": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of the corridor deck of a merchant space "
                  "harbour: dark blue-grey steel plates with a raised round-button anti-slip pattern, small brass drain "
                  "holes along the plate seams, the paint worn to bare steel where people walk, " + FLAT,
                  0.85, 0.5, 3.0),
    "hanselino": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of the floor of a merchant ship's cabin: warm "
                  "ochre linoleum in large square tiles with thin brass divider strips between them, scuffed, a few "
                  "faded spots, " + FLAT,
                  0.1, 0.55, 1.2),
    "hansekerb": ("tile", "1:1",
                  "Seamless tileable texture, top-down orthographic view of thick bronze-coloured steel deck plating "
                  "with rows of round brass rivet heads, polished smooth by boots, light scratches, green verdigris in "
                  "the seams, " + FLAT,
                  0.9, 0.4, 2.0),
    "portsetts": ("tile", "1:1",
                  "Seamless tileable texture, flat top-down orthographic view straight down onto the market square of a "
                  "free port inside a space habitat: grey and rust-red granite setts laid in overlapping fan-shaped "
                  "arcs, worn smooth by many feet, dark grime in the joints, " + FLAT,
                  0.0, 0.75, 3.0),
    "kontortile": ("tile", "1:1",
                   "Seamless tileable texture, top-down orthographic view of a merchant house's floor of glazed ceramic "
                   "tiles: a checkerboard of large terracotta and cream tiles with small turquoise square insets at "
                   "their corners, worn glaze, faint scuffs, " + FLAT,
                   0.0, 0.4, 1.5),
    "mudflat_trodden": ("tile", "1:1",
                        "Seamless tileable texture, flat top-down orthographic view straight down onto a trampled path "
                        "over wet tidal mud: dark grey-brown mud pressed flat and glistening, many overlapping boot "
                        "prints pointing every way with a little water in them, a few crushed white shells, evenly "
                        "spread all over, " + FLAT,
                        0.0, 0.4, 2.5),
    "mudflat_scree": ("tile", "1:1",
                      "Seamless tileable texture, flat top-down orthographic view straight down onto broken dark basalt "
                      "blocks and rubble of many sizes, black mussel shells and coarse gravel scattered evenly and "
                      "randomly over wet dark mud, " + FLAT,
                      0.0, 0.5, 3.5),
    "crystalfield_trodden": ("tile", "1:1",
                             "Seamless tileable texture, flat top-down orthographic view straight down onto a trampled "
                             "path over pale mineral crust: the crust crushed to fine pale powder and pressed flat by "
                             "many overlapping boot prints pointing every way, tiny broken violet and amber crystal "
                             "grains, evenly spread all over, " + FLAT,
                             0.0, 0.55, 2.5),
    "crystalfield_scree": ("tile", "1:1",
                           "Seamless tileable texture, flat top-down orthographic view straight down onto sharp shards "
                           "of translucent glass and broken crystal in violet, amber and cyan of many sizes scattered "
                           "evenly and randomly over pale mineral crust, " + FLAT,
                           0.0, 0.35, 3.5),
    "sulphur_trodden": ("tile", "1:1",
                        "Seamless tileable texture, flat top-down orthographic view straight down onto a trampled path "
                        "over the crust of a sulphur moon: yellow and orange sulphur crust crushed to pale yellow "
                        "powder and pressed flat by many overlapping boot prints pointing every way, evenly spread all "
                        "over, " + FLAT,
                        0.0, 0.85, 2.5),
    "sulphur_scree": ("tile", "1:1",
                      "Seamless tileable texture, flat top-down orthographic view straight down onto angular chunks of "
                      "yellow, orange and reddish-brown sulphur rock and grey volcanic gravel of many sizes scattered "
                      "evenly and randomly over cracked yellow sulphur crust, " + FLAT,
                      0.0, 0.85, 4.0),
    "blackglass_trodden": ("tile", "1:1",
                           "Seamless tileable texture, flat top-down orthographic view straight down onto a trodden "
                           "path over a plain of black volcanic glass: the smooth black obsidian scratched and dulled, "
                           "fine grey grit and trampled snow in many overlapping boot prints pointing every way, evenly "
                           "spread all over, " + FLAT,
                           0.0, 0.4, 2.0),
    "blackglass_scree": ("tile", "1:1",
                         "Seamless tileable texture, flat top-down orthographic view straight down onto sharp black "
                         "obsidian shards and broken volcanic glass of many sizes with faint green glints, scattered "
                         "evenly and randomly over dark gravel with a little snow, " + FLAT,
                         0.0, 0.2, 3.5),
    "cometcrust_trodden": ("tile", "1:1",
                           "Seamless tileable texture, flat top-down orthographic view straight down onto a trampled "
                           "path over the crust of a comet: black dusty ice pressed flat, scuffed and trampled, a few "
                           "faint overlapping boot prints scattered irregularly and pointing every way, pale frost "
                           "showing in the scuffs, " 
                           + FLAT,
                           0.0, 0.75, 2.5),
    "cometcrust_scree": ("tile", "1:1",
                         "Seamless tileable texture, flat top-down orthographic view straight down onto chunks of dirty "
                         "grey and black comet ice and dark porous rock of many sizes with white frost on them, "
                         "scattered evenly and randomly over black dust, " + FLAT,
                         0.0, 0.7, 4.0),
    "ringice_trodden": ("tile", "1:1",
                        "Seamless tileable texture, flat top-down orthographic view straight down onto a trodden town "
                        "path on ice: packed snow and grey slush pressed by many overlapping boot prints pointing every "
                        "way, dark grit strewn for grip, patches of clear blue ice showing through, evenly spread all "
                        "over, " + FLAT,
                        0.0, 0.5, 2.5),
    "ringice_scree": ("tile", "1:1",
                      "Seamless tileable texture, flat top-down orthographic view straight down onto broken chunks of "
                      "clear blue ice and white ice blocks of many sizes with frozen grey gravel, scattered evenly and "
                      "randomly over packed snow, " + FLAT,
                      0.0, 0.3, 3.5),
    # The audit of every place's floors (13.11.2026): the founders' fleet's and Brise's decks get floors per kind of room
    # of their own, Brise's rafts a trodden way and litter by their bladders.
    "founderdeck": ("tile", "1:1",
                    "Seamless tileable texture, top-down orthographic view of the deck of an ancient generation ship's "
                    "living quarters: worn dark teak planks with inlaid strips of green-patinated copper and rows of "
                    "small brass rivets, a few faded children's painted handprints, " + FLAT,
                    0.3, 0.6, 2.5),
    "harvestgrate": ("tile", "1:1",
                     "Seamless tileable texture, top-down orthographic view of an airship gangway deck of perforated "
                     "steel plates painted dull oilskin yellow-green, the paint worn to bare metal along the walking "
                     "line, brass rivets, rope scuffs, " + FLAT,
                     0.75, 0.55, 3.0),
    "raftweave_trodden": ("tile", "1:1",
                          "Seamless tileable texture, flat top-down orthographic view straight down onto a trampled "
                          "path over the deck of a living floating raft: the woven mat of pale reeds pressed flat and "
                          "a little darker all over, many faint overlapping foot marks pointing every way, broken "
                          "fibres, small damp patches, evenly spread all over, no stripe, no band, " + FLAT,
                          0.0, 0.8, 2.5),
    "raftweave_scree": ("tile", "1:1",
                        "Seamless tileable texture, flat top-down orthographic view straight down onto loose litter on "
                        "a woven reed raft deck: torn reed stalks, frayed rope ends, small coils of fibre and dry "
                        "leaves scattered evenly and randomly over the pale woven mat, " + FLAT,
                        0.0, 0.85, 3.5),
}

# Pictures made from another's instead of painted (part 1 greyed its snow's scree into the lunar one); none here yet.
DERIVED = {}


def derive_raw( name ):
    """A DERIVED picture from its source's (assets/raw): the ground's white brought down to the regolith's grey, the
    rocks kept dark, a trace of warmth. Returns whether it was made."""
    src = os.path.join( RAW, DERIVED[name] + ".jpg" )
    if not os.path.exists( src ):
        return False
    img = np.asarray( Image.open( src ).convert( "RGB" ), dtype=np.float64 ) / 255.0
    lum = img @ np.array( [0.2126, 0.7152, 0.0722] )
    grey = 0.06 + lum * 0.56
    out = np.stack( [grey * 1.03, grey * 1.0, grey * 0.97], axis=-1 )
    Image.fromarray( ( np.clip( out, 0, 1 ) * 255 + 0.5 ).astype( np.uint8 ) ).save(
        os.path.join( RAW, name + ".jpg" ), quality=95 )
    return True


def token():
    """An access token from the PC's application default credentials."""
    import google.auth
    import google.auth.transport.requests
    creds, _ = google.auth.default( scopes=["https://www.googleapis.com/auth/cloud-platform"] )
    creds.refresh( google.auth.transport.requests.Request() )
    return creds.token


def signs( languages ):
    """The sign plates per language: {(name, lang): (top, bottom)} from assets/text/<lang>/*.txt."""
    out = {}
    for lang in sorted( os.listdir( TEXT ) ):
        folder = os.path.join( TEXT, lang )
        if not os.path.isdir( folder ) or (languages and lang not in languages):
            continue
        for file in sorted( os.listdir( folder ) ):
            if not file.endswith( ".txt" ):
                continue
            with open( os.path.join( folder, file ), encoding="utf-8-sig" ) as f:
                for line in f:
                    key, eq, value = line.strip().partition( "=" )
                    key = key.strip()
                    if eq and key.startswith( "sign_" ) and not line.lstrip().startswith( "#" ):
                        top, _, bottom = value.partition( "|" )
                        out[(key, lang)] = (top.strip(), bottom.strip())
    return out


# Local painting (FLUX.2-dev on the GPU in WSL2, tools/flux_wsl.py in Text2Video's conda env "flux"): no quota,
# no cost.
WSL_PYTHON = "~/miniconda3/envs/flux/bin/python"
FLUX_SIZES = { "1:1": ( 1024, 1024 ), "3:4": ( 896, 1152 ), "4:3": ( 1152, 896 ), "16:9": ( 1344, 768 ),
               "9:16": ( 768, 1344 ), "21:9": ( 1536, 640 ) }


def paint_local( jobs, tag ):
    """Paints [(raw path, aspect, prompt[, seed]), ...] locally in one batch (the model loads once); returns how many
    exist."""
    import json
    import subprocess
    jobs = [j for j in jobs if not os.path.exists( j[0] )]
    if not jobs:
        return 0
    tasks = []
    for job in jobs:
        path, aspect, prompt = job[:3]
        w, h = FLUX_SIZES.get( aspect, ( 1024, 1024 ) )
        tasks.append( { "prompt": prompt, "out": path.replace( "\\", "/" ), "width": w, "height": h,
                        "seed": job[3] if len( job ) > 3 else 1, "steps": 24 } )
    work = os.path.join( ROOT, "work", "flux" )
    os.makedirs( work, exist_ok=True )
    spec = os.path.join( work, tag + ".json" )
    with open( spec, "w", encoding="utf-8" ) as f:
        json.dump( tasks, f, indent=1 )
    def linux( p ):
        p = os.path.abspath( p ).replace( "\\", "/" )
        return "/mnt/%s%s" % ( p[0].lower(), p[2:] )
    subprocess.run( ["wsl.exe", "-d", "Ubuntu-22.04", "--", "bash", "-lc",
                     "cd /tmp && nice -n 10 %s %s %s" % ( WSL_PYTHON, linux( os.path.join( ROOT, "tools", "flux_wsl.py" ) ),
                                                          linux( spec ) )], check=False )
    return sum( 1 for job in jobs if os.path.exists( job[0] ) )


def generate( name, aspect, prompt ):
    """Asks the Gemini image model for one picture and keeps it in assets/raw/<name>.png; returns its path."""
    import base64
    import io
    import json
    import urllib.request
    path = os.path.join( RAW, name + ".jpg" )
    body = json.dumps( {
        "contents": [{ "role": "user", "parts": [{ "text": prompt }] }],
        "generationConfig": { "responseModalities": ["IMAGE"],
                              "imageConfig": { "aspectRatio": aspect, "imageSize": IMAGE_SIZE } },
    } ).encode()
    import time
    last = None
    # Too many requests (429) passes: then all models and places again, after a growing pause.
    for attempt in range( 5 ):
        if attempt:
            print( f"  {name}: waiting {30 * attempt} s" )
            time.sleep( 30 * attempt )
        for model_id in MODELS:
            for location in LOCATIONS:
                host = "aiplatform.googleapis.com" if location == "global" else f"{location}-aiplatform.googleapis.com"
                url = (f"https://{host}/v1/projects/{PROJECT}/locations/{location}/publishers/google/models/"
                       f"{model_id}:generateContent")
                req = urllib.request.Request( url, data=body, method="POST", headers={
                    "Authorization": "Bearer " + token(), "Content-Type": "application/json" } )
                try:
                    with urllib.request.urlopen( req, timeout=300 ) as resp:
                        answer = json.load( resp )
                    for part in answer["candidates"][0]["content"]["parts"]:
                        if "inlineData" in part:
                            data = base64.b64decode( part["inlineData"]["data"] )
                            Image.open( io.BytesIO( data ) ).convert( "RGB" ).save( path, quality=95 )
                            print( f"  {name}: {model_id} ({location})" )
                            return path
                    last = "no picture in the answer"
                except Exception as e:  # the next location or model
                    last = e
                    print( f"  {name}: {model_id} ({location}) failed: {str( e )[:160]}" )
    raise RuntimeError( f"{name}: no model answered ({last})" )


def blur( a, sigma ):
    """Gaussian blur with wrap-around (the tiles repeat), per channel, via the FFT."""
    h, w = a.shape[:2]
    fy = np.fft.fftfreq( h )[:, None]
    fx = np.fft.rfftfreq( w )[None, :]
    kernel = np.exp( -2.0 * (np.pi * sigma) ** 2 * (fx * fx + fy * fy) )
    if a.ndim == 2:
        return np.fft.irfft2( np.fft.rfft2( a ) * kernel, s=(h, w) )
    return np.stack( [np.fft.irfft2( np.fft.rfft2( a[..., c] ) * kernel, s=(h, w) ) for c in range( a.shape[2] )],
                     axis=-1 )


def seamless( a, band ):
    """Cross-fades each edge's last `band` pixels into the opposite edge and crops them: the result tiles."""
    def axis0( x ):
        n = x.shape[0]
        t = np.linspace( 0.0, 1.0, band, endpoint=False )[:, None, None]
        out = x[: n - band].copy()
        out[:band] = x[n - band:] * (1.0 - t) + x[:band] * t
        return out
    a = axis0( a )
    return np.swapaxes( axis0( np.swapaxes( a, 0, 1 ) ), 0, 1 )


def tile_maps( name, raw, metallic, roughness, strength ):
    """Albedo, normal and ORM maps of one tile."""
    img = np.asarray( Image.open( raw ).convert( "RGB" ), dtype=np.float64 ) / 255.0
    img = seamless( img, img.shape[0] // 8 )
    img = np.asarray( Image.fromarray( (img * 255).astype( np.uint8 ) ).resize( (1024, 1024), Image.LANCZOS ),
                      dtype=np.float64 ) / 255.0
    # Baked light: divide by the very large scale and bring back the mean.
    lum = img @ np.array( [0.2126, 0.7152, 0.0722] )
    low = blur( lum, 96.0 )
    albedo = np.clip( img * (lum.mean() / np.maximum( low, 0.02 ))[..., None], 0.0, 1.0 )
    # Height: the luminance with its large scale removed; the normal from its slopes.
    height = lum - blur( lum, 48.0 )
    height = blur( height, 1.0 )
    height /= max( np.abs( height ).max(), 1e-6 )
    dx = (np.roll( height, -1, axis=1 ) - np.roll( height, 1, axis=1 )) * 0.5
    dy = (np.roll( height, -1, axis=0 ) - np.roll( height, 1, axis=0 )) * 0.5
    n = np.stack( [-dx * strength, dy * strength, np.ones_like( height )], axis=-1 )
    n /= np.linalg.norm( n, axis=-1, keepdims=True )
    # Cavities darken (ambient occlusion) and roughen; saturated paint is no metal.
    cavity = np.clip( (blur( height, 6.0 ) - height) * 2.5, 0.0, 1.0 )
    ao = 1.0 - 0.7 * cavity
    sat = albedo.max( axis=-1 ) - albedo.min( axis=-1 )
    rough = np.clip( roughness + 0.35 * cavity + 0.25 * (0.5 - albedo.mean( axis=-1 )), 0.05, 1.0 )
    metal = np.clip( metallic * (1.0 - 2.0 * sat), 0.0, 1.0 )
    save = lambda arr, suffix: Image.fromarray( (np.clip( arr, 0, 1 ) * 255 + 0.5).astype( np.uint8 ) ).save(
        os.path.join( OUT, f"{name}_{suffix}.png" ) )
    save( albedo, "albedo" )
    save( n * 0.5 + 0.5, "normal" )
    save( np.stack( [ao, rough, metal], axis=-1 ), "orm" )


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument( "--force", nargs="*", default=[], help="ask Imagen again for these" )
    ap.add_argument( "--only", nargs="*", default=None, help="only these textures" )
    ap.add_argument( "--lang", nargs="*", default=None, help="signs only in these languages" )
    ap.add_argument( "--local", action="store_true", help="paint the missing pictures locally (FLUX.2), no cloud" )
    args = ap.parse_args()
    os.makedirs( RAW, exist_ok=True )
    os.makedirs( OUT, exist_ok=True )
    if args.local:
        for name in args.force:
            raw = os.path.join( RAW, name + ".jpg" )
            if os.path.exists( raw ):
                os.remove( raw )
        jobs = [( os.path.join( RAW, name + ".jpg" ), aspect, prompt )
                for name, ( kind, aspect, prompt, *_ ) in TEXTURES.items()
                if ( not args.only or name in args.only ) and name not in DERIVED
                and not os.path.exists( os.path.join( RAW, name + ".jpg" ) )]
        paint_local( jobs, "textures" )
    for name, (kind, aspect, prompt, metallic, roughness, strength) in TEXTURES.items():
        if (args.only and name not in args.only) or args.lang is not None:
            continue
        raw = os.path.join( RAW, name + ".jpg" )
        if name in DERIVED and ( not os.path.exists( raw ) or name in args.force ):
            derive_raw( name )
        if args.local and not os.path.exists( raw ):
            print( f"{name}: not painted" )   # a local run never goes on to the cloud
            continue
        if name not in DERIVED and ( not os.path.exists( raw ) or ( name in args.force and not args.local ) ):
            generate( name, aspect, prompt )   # (--local painted them above)
        if not os.path.exists( raw ):
            continue
        if kind == "tile":
            tile_maps( name, raw, metallic, roughness, strength )
        else:
            Image.open( raw ).convert( "RGB" ).save( os.path.join( OUT, name + ".png" ) )
        print( f"{name}: done" )
    # The signs, in every language (the story's world speaks each player's language).
    for (name, lang), (top, bottom) in signs( args.lang ).items():
        if args.only and name not in args.only:
            continue
        local = f"{name}.{lang}"
        raw = os.path.join( RAW, local + ".jpg" )
        if not os.path.exists( raw ) or name in args.force:
            generate( local, "21:9", SIGN.format( top, bottom ) )
        Image.open( raw ).convert( "RGB" ).save( os.path.join( OUT, local + ".png" ) )
        print( f"{local}: done" )
    return 0


if __name__ == "__main__":
    sys.exit( main() )

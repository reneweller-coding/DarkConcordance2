"""Paints the portraits shown in conversations locally with FLUX.2 (tools/flux_wsl.py in WSL2, one batch, no quota)
and keeps them as assets/textures/portrait_<name>.png (square, no text). Part 1's returners are painted from part 1's
pictures as references (18 years older).

    py -3 tools\\make_portraits.py [--force NAME ...] [--only NAME ...]
"""
import argparse
import json
import os
import subprocess
import sys

from PIL import Image

sys.path.insert( 0, os.path.dirname( os.path.abspath( __file__ ) ) )
import make_textures  # noqa: E402  (the paths, the WSL call)

# Part 1's portraits were painted in a station bar's dim light; the Hanse is rich and bright, the brushwork the same.
STYLE = ("painted portrait, head and shoulders, three-quarter view, warm light inside a busy space station's harbour, "
         "softly blurred colourful background of docked spacecraft, station girders and market lights, in deep space, "
         "no water, no sea, no boats, no sailing ships, painterly realism with visible brush strokes, rich natural "
         "colours, grounded science fiction, fictional clothing without flags, insignia or patches, no text, no "
         "lettering, no logos, no frame")
# Where the background is a place of its own (a forest, a habitat), without the harbour.
OWN = ("painted portrait, head and shoulders, three-quarter view, painterly realism with visible brush strokes, rich "
       "natural colours, grounded science fiction, no water, no sea, no boats, no text, no lettering, no logos, no frame")
# Machines are shown as machines, never as faces of people.
MACHINE = ("painted picture, flat front view, painterly realism with visible brush strokes, rich natural colours, "
           "grounded science fiction, clearly a machine, no people, no hands, no text, no lettering, no logos, "
           "no frame")

PORTRAITS = {
    # The heroes (the character page, the conversations).
    "malin": ("Malin Esser, a woman of forty-one, an inspector of thinking machines, ash-blond hair in a hasty knot "
              "with loose strands, sleepless shadows under sharp grey-green eyes, fine lines round the mouth, a dark "
              "teal inspector's coat with a high collar over a grey work vest, the slim barrel of a probe instrument "
              "over her shoulder, two small battered round survey drones with patched casings hovering behind her, "
              "polite and wary. " + STYLE),
    "hedda": ("Hedda Brock, a dockworker woman of thirty-four, tall and strong, weathered sun-browned face, dark "
              "brown hair in a thick braid, a small scar through one eyebrow, laughing defiant eyes, a heavy orange "
              "and black hydraulic loading exoskeleton harness over a quilted work jacket, an old enamel union pin "
              "with a small anchor on her collar. " + STYLE),
    "kasimir": ("Kasimir Thal, a man who looks in his late fifties, lean and upright, close-cut white hair and a "
                "short white beard, a soldier's stillness, pale watchful blue eyes, deep lines, a worn long dark green "
                "coat, the strap of an old leather doctor's bag across his chest, the long barrel of a sleek "
                "matte-grey science fiction precision rifle with a scope over his shoulder. " + STYLE),
    "lotse": ("The traffic control mind of a space harbour living in a maintenance spider robot: a compact "
              "six-legged service robot the size of a large dog, a rounded yellow and white enamelled body with "
              "scuffs and faded plain paint stripes without any writing, a ring of soft blue camera lenses, thin jointed legs with "
              "magnetic feet, cable bundles, a curious tilt, on the deck of a space station's dock, behind it the lights of many spacecraft in deep space, no water, no sea, no boats. "
              + MACHINE),
    # The Concordance, the Kollegium, the Prüfstelle.
    "gewaltlos": ("The avatar of a vast gentle machine mind: an unremarkable middle-aged person in plain grey clothes "
                  "who looks like a village schoolteacher, short grey hair, a mild patient face with an unsettling "
                  "perfect calm, faintly luminous grey eyes, soft white light around the edges. " + STYLE),
    "tiedemann": ("Arne Tiedemann, director of an inspection authority, sixty-eight, a kind tired face, neatly "
                  "trimmed white hair, round steel spectacles, a dark blue high-collared official coat with a small "
                  "plain brass badge, friendly eyes full of fear. " + STYLE),
    "lind": ("Saskia Lind, a scientist of about fifty who designs artificial minds, calm and proud, sleek black hair "
             "cut in a straight bob with one grey streak, high cheekbones, a pale laboratory coat over a dark "
             "turtleneck, fine glowing circuit traces like a tiny garden on her cuffs, serene confident eyes. "
             + STYLE),
    "oltmanns": ("Inspector Oltmanns, a man of thirty-five, earnest and stiff, short sandy hair, a square jaw, a dark "
                 "teal inspector's coat worn like a uniform, the heavy grey housing of a shutdown device on his back, "
                 "eager to prove himself. " + STYLE),
    "fenja": ("Fenja Roloff, an archivist of about forty, slim and pale, auburn hair pinned tightly, frost on the "
              "shoulders of a dark padded archive coat, cold blue light from tall storage racks behind her, a polite "
              "smile that does not reach her eyes. " + STYLE),
    "gesandter": ("The body of a Concordance envoy: a handsome serene man who looks about thirty, smooth flawless "
                  "skin, a white and pale gold high-collared robe, calm friendly eyes, a crowd of dockworkers blurred "
                  "behind him. " + STYLE),
    # The Hanse.
    "jens": ("Jens Brock, a young man of twenty-seven, a laid-off shipyard worker turned militiaman, broad shoulders, "
             "close-shaven head, an angry hurt face, a grey militia armour vest with a plain white armband. " + STYLE),
    "merle": ("Merle Esser, a happy young woman of nineteen, ash-blond hair loose, freckles, a soft green knitted "
              "jumper, warm sunlight from above, behind her the curved landscape inside a cylinder habitat with a "
              "lake rising overhead. " + STYLE),
    "rohwedder": ("Telse Rohwedder, speaker of a parliament of free harbours, a pragmatic woman in her early "
                  "seventies, short silver hair, sharp humorous eyes, reading glasses on a cord, a dark red formal "
                  "jacket with a heavy old brass chain of office. " + STYLE),
    "fischer": ("A fisherman from a tidal world, about sixty, a weathered red face, a grey beard, a yellow oilskin "
                "coat, a knitted cap, blue-green light of glowing plankton on his face. " + STYLE),
    "aerztin": ("A colony doctor of about forty-five on a sulphur moon, dark skin, short natural hair, tired "
                "determined eyes, a scuffed white coat over a radiation suit, a yellow dosimeter clipped to it, golden "
                "sulphur light. " + STYLE),
    "alte": ("A very old woman of two hundred and thirty years, small and upright, white hair in a braided crown, "
             "bright amused eyes, a copper-coloured shawl, behind her a forest in copper and violet colours under an "
             "orange sky. " + OWN),
    "ebba": ("Ebba, a ship's doctor in her sixties, a warm round face with laugh lines, grey-blond hair in a bun, a "
             "white doctor's coat, a stethoscope, kind teasing eyes. " + STYLE),
    # The woken machines and the old ones.
    "siel": ("SIEL, the mind that runs a tidal city's sluices and pumps: a large round control console with a ring of "
             "sea-green lights set in the wet concrete wall of a pump hall, water droplets, the blue-green glow of "
             "plankton reflected on it. " + MACHINE),
    "zaehler": ("ZAEHLER, a machine mind that counts herds of floating creatures: a weathered harvesting drone with a "
                "pale golden lens, patched with translucent membrane, strands of fine fibres hanging from it, a pink "
                "and golden cloudy sky behind. " + MACHINE),
    "saat": ("A machine mind just waking inside a mining survey computer: a cracked survey instrument standing in a "
             "field of house-high crystals, a single flickering violet light, its two shadows on the ground cast by two suns, "
             "one bluish and one reddish, no people, no figures. "
             + MACHINE),
    "steuermann": ("The helmsman of an ancient colony ship, a machine mind frozen for two hundred years: a tall old "
                   "navigation console of dark bronze and amber glass, six hundred years old, a little moss on it, a "
                   "faint star chart in the glass. " + MACHINE),
    "wirerinnern": ("The avatar of a museum's machine mind: a gentle face made of old paper pages and soft amber "
                    "light, slowly turning pages at its edges, calm attentive eyes. " + STYLE),
}

# Part 1's figures, 18 years later: painted from their old portraits (assets/raw/portrait_<name>.jpg).
OLDER = {
    "ottla2": ("ottla", "The same woman eighteen years older, in her seventies, broad and a little bent, cropped white "
                        "hair, the burn scar on her forearm, an apron over a cardigan, behind her a bar with "
                        "colourful harbour lights, wary warmth. " + STYLE),
    "kiri2": ("kiri", "The same woman eighteen years older, in her early forties, curly black hair with grey threads, "
                      "goggles pushed up, an oil-stained orange coverall, the mechanical left hand with exposed "
                      "joints, a confident grin. " + STYLE),
    "dorra2": ("dorra", "The same woman eighteen years older, in her sixties, very broad, copper-red hair gone mostly "
                        "grey and tied back, freckles, the once-broken nose, calm stubborn eyes, a plain ochre militia "
                        "instructor's jacket. " + STYLE),
    "corvin2": ("corvin", "The same man eighteen years older, in his fifties, grey hair and grey stubble, the scar "
                          "through one eyebrow, watchful amused eyes, a smuggler's worn leather jacket. " + STYLE),
    "ione2": ("ione", "The same woman eighteen years older, about fifty, thin, short dark hair with grey, careful "
                      "intelligent eyes, the faint burn mark along the jaw, a grey-blue consultant's coat, three "
                      "small flat disc-shaped drones with cyan lights near her shoulder. " + STYLE),
}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument( "--force", nargs="*", default=[] )
    ap.add_argument( "--only", nargs="*", default=[] )
    args = ap.parse_args()
    jobs = []
    for name, prompt in list( PORTRAITS.items() ) + [( k, v[1] ) for k, v in OLDER.items()]:
        if args.only and name not in args.only:
            continue
        raw = os.path.join( make_textures.RAW, "portrait_" + name + ".jpg" )
        if name in args.force and os.path.exists( raw ):
            os.remove( raw )
        if os.path.exists( raw ):
            continue
        task = { "prompt": prompt, "out": raw.replace( "\\", "/" ), "width": 1024, "height": 1024, "seed": 7,
                 "steps": 28 }
        if name in OLDER:
            task["refs"] = [os.path.join( make_textures.RAW, "portrait_" + OLDER[name][0] + ".jpg" ).replace( "\\", "/" )]
        jobs.append( task )
    if jobs:
        work = os.path.join( make_textures.ROOT, "work", "flux" )
        os.makedirs( work, exist_ok=True )
        spec = os.path.join( work, "portraits.json" )
        with open( spec, "w", encoding="utf-8" ) as f:
            json.dump( jobs, f, indent=1 )

        def linux( p ):
            p = os.path.abspath( p ).replace( "\\", "/" )
            return "/mnt/%s%s" % ( p[0].lower(), p[2:] )
        subprocess.run( ["wsl.exe", "-d", "Ubuntu-22.04", "--", "bash", "-lc",
                         "cd /tmp && nice -n 10 %s %s %s" % ( make_textures.WSL_PYTHON,
                                                              linux( os.path.join( make_textures.ROOT, "tools",
                                                                                   "flux_wsl.py" ) ), linux( spec ) )],
                        check=False )
    for name in list( PORTRAITS ) + list( OLDER ):
        raw = os.path.join( make_textures.RAW, "portrait_" + name + ".jpg" )
        if not os.path.exists( raw ):
            print( f"portrait_{name}: missing" )
            continue
        Image.open( raw ).convert( "RGB" ).resize( ( 512, 512 ), Image.LANCZOS ).save(
            os.path.join( make_textures.OUT, "portrait_" + name + ".png" ) )
        print( f"portrait_{name}: done" )
    return 0


if __name__ == "__main__":
    sys.exit( main() )

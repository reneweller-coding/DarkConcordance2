"""The screens and door signs of Lohe, the second Mill, Skerra and Sund under the state of emergency, drawn with
make_screens.py's tools (no picture model). Only its own entries in decals.txt are touched.

Usage: python tools/make_screens_2e.py
"""
import math
import os
import random

from PIL import Image

from make_screens import ( AMBER, CYAN, DECALS, DIM, GREEN, PALE, RED, Screen, sign )
from make_screens_cold import box, disc, line, ring

MINE = []
IVORY, OCHRE, CORAL, BLUE, TEAL, LIME = ( ( 236, 232, 214 ), ( 236, 180, 72 ), ( 232, 96, 72 ), ( 160, 210, 236 ),
                                          ( 120, 216, 208 ), ( 176, 224, 110 ) )


def keep( s, name, shine, corner=8 ):
    s.save( name, corner=corner )
    MINE.append( ( name, shine ) )


def signs( table ):
    for role, draw, k in table:
        sign( role, draw, k )
        MINE.append( ( "sign_" + role, 0.0 ) )


# ---- Lohe -----------------------------------------------------------------------------------------------------------

def water():
    """The ration clock at the tap: what is left of the day's litres."""
    s = Screen( 320, 250, 0 )
    s.ring( 110, 125, 86, line=CYAN, width=8 )
    for i in range( 24 ):
        a = i / 24 * 6.283
        if i < 7:
            s.line( [( 110 + 44 * math.sin( a ), 125 - 44 * math.cos( a ) ),
                     ( 110 + 78 * math.sin( a ), 125 - 78 * math.cos( a ) )], CYAN, 9 )
    s.text( 110, 125, "1,5", PALE, 38, mid=True )
    s.bars( 214, 50, 306, 200, 4, DIM, AMBER )
    keep( s, "display_lo_water", 1.1 )


def pulse():
    s = Screen( 320, 210, 32 )
    pts = [( 8, 90 ), ( 90, 90 ), ( 108, 40 ), ( 130, 130 ), ( 150, 90 ), ( 226, 90 ), ( 240, 68 ), ( 256, 90 ), ( 312, 90 )]
    s.line( pts, GREEN, 6 )
    s.text( 20, 148, "38,9", AMBER, 44 )
    keep( s, "display_lo_pulse", 1.3 )


def names():
    """Tonight's three: a name, an age, a tick still open."""
    s = Screen( 320, 244, 0, back=( 224, 220, 204 ) )
    ink = ( 40, 44, 56 )
    for i, t in enumerate( ( "Mattis  14", "Greta   61", "Jon     33" ) ):
        s.text( 24, 34 + i * 62, t, ink, 34 )
        s.box( 262, 34 + i * 62, 292, 64 + i * 62, line=ink, width=4 )
    s.line( [( 24, 224 ), ( 296, 224 )], ( 180, 52, 40 ), 6 )
    keep( s, "display_lo_names", 0.5, corner=3 )


def border():
    """The Concordance's notice at its line: whom the station may not treat."""
    s = Screen( 480, 260, 0, back=( 232, 240, 244 ) )
    blue, red = ( 40, 96, 150 ), ( 190, 52, 44 )
    s.ring( 108, 130, 80, line=red, width=16 )
    s.line( [( 52, 74 ), ( 164, 186 )], red, 16 )
    s.ring( 108, 98, 20, fill=blue )
    s.box( 84, 122, 132, 188, fill=blue, r=16 )
    s.rows( 224, 46, 450, 210, 6, blue )
    keep( s, "display_lo_border", 0.6, corner=6 )


def dose():
    """Shift 4: forty miners' cumulative doses against the limit, thirty-one over it."""
    s = Screen( 768, 450, 0 )
    rng = random.Random( 4 )
    order = list( range( 40 ) )
    rng.shuffle( order )
    over = set( order[:31] )
    for i in range( 40 ):
        x = 18 + i * 18.4
        h = 210 + rng.random() * 170 if i in over else 60 + rng.random() * 100
        s.box( x, 420 - h, x + 12, 420, fill=RED if i in over else GREEN )
    s.line( [( 8, 232 ), ( 760, 232 )], PALE, 5 )
    s.text( 24, 16, "4", PALE, 54 )
    s.text( 640, 16, "31/40", RED, 46 )
    keep( s, "display_lo_dose", 1.0 )


def ward():
    """A Concordance monitor: everything ready, no one in it."""
    s = Screen( 320, 210, 0, back=( 6, 26, 40 ) )
    for i in range( 3 ):
        s.line( [( 16, 50 + i * 52 ), ( 304, 50 + i * 52 )], DIM, 4 )
    s.ring( 160, 102, 50, line=PALE, width=7 )
    s.box( 150, 70, 170, 134, fill=PALE )
    s.box( 128, 92, 192, 112, fill=PALE )
    keep( s, "display_lo_ward", 1.2 )


def lohe_signs():
    def door( d ):
        ring( d, 256, 256, 160, 34 )
        for a in range( 3 ):
            c, s = math.cos( a * 1.047 ), math.sin( a * 1.047 )
            line( d, [( 256 - 120 * c, 256 - 120 * s ), ( 256 + 120 * c, 256 + 120 * s )], 24 )

    def drop( d ):
        d.polygon( [( 256, 90 ), ( 168, 290 ), ( 344, 290 )], fill=255 )
        disc( d, 256, 310, 92 )

    def bed( d ):
        box( d, 90, 300, 430, 360 )
        box( d, 90, 220, 130, 420 )
        disc( d, 180, 270, 36 )
        line( d, [( 380, 90 ), ( 380, 300 )], 22 )
        box( d, 350, 90, 410, 170 )

    def pot( d ):
        d.pieslice( ( 126, 150, 386, 420 ), 0, 180, fill=255 )
        line( d, [( 90, 280 ), ( 422, 280 )], 34 )
        for x in ( 196, 256, 316 ):
            line( d, [( x, 110 ), ( x + 20, 160 ), ( x, 210 )], 20 )

    def cross( d ):
        box( d, 216, 110, 296, 402 )
        box( d, 110, 216, 402, 296 )

    def vent( d ):
        d.polygon( [( 90, 420 ), ( 200, 230 ), ( 312, 230 ), ( 422, 420 )], fill=255 )
        for x, y, r in ( ( 240, 180, 34 ), ( 292, 134, 44 ), ( 216, 96, 36 ) ):
            disc( d, x, y, r )

    def sledge( d ):
        line( d, [( 80, 380 ), ( 390, 380 ), ( 440, 320 )], 30 )
        for x, y in ( ( 110, 260 ), ( 210, 260 ), ( 310, 260 ), ( 160, 160 ), ( 260, 160 ) ):
            box( d, x, y, x + 84, y + 84 )

    def crack( d ):
        line( d, [( 70, 200 ), ( 160, 270 ), ( 250, 210 ), ( 350, 300 ), ( 440, 240 )], 40 )
        box( d, 216, 90, 236, 420 )
        box( d, 296, 90, 316, 420 )

    def retorts( d ):
        for x in ( 130, 256, 382 ):
            ring( d, x, 290, 58, 30 )
            line( d, [( x, 220 ), ( x, 140 )], 24 )
        line( d, [( 90, 130 ), ( 422, 130 )], 30 )

    def wheel( d ):
        ring( d, 256, 256, 150, 30 )
        for i in range( 8 ):
            a = i * 0.785
            disc( d, 256 + 100 * math.cos( a ), 256 + 100 * math.sin( a ), 26 )

    def badge( d ):
        disc( d, 256, 256, 40 )
        for i in range( 3 ):
            a = i * 120 - 120
            d.pieslice( ( 100, 100, 412, 412 ), a, a + 60, fill=255 )
        disc( d, 256, 256, 70, 0 )
        disc( d, 256, 256, 40 )

    def border_( d ):
        for x in ( 90, 176, 262, 348 ):
            d.polygon( [( x, 296 ), ( x + 50, 296 ), ( x + 84, 236 ), ( x + 34, 236 )], fill=255 )
        for x in ( 130, 382 ):
            box( d, x - 24, 110, x + 24, 210 )
            disc( d, x, 100, 34 )

    def arms( d ):
        line( d, [( 90, 130 ), ( 422, 130 )], 30 )
        for x, b in ( ( 140, 1 ), ( 372, -1 ) ):
            line( d, [( x, 140 ), ( x - 40 * b, 260 ), ( x + 30 * b, 340 )], 28 )
            ring( d, x + 36 * b, 370, 30, 18 )
        box( d, 190, 390, 322, 430 )

    def capsules( d ):
        for x in ( 90, 216, 342 ):
            d.rounded_rectangle( ( x, 120, x + 80, 400 ), 40, fill=255 )

    def raid( d ):
        ring( d, 256, 256, 150, 30 )
        for x in ( 196, 256, 316 ):
            line( d, [( x, 116 ), ( x, 396 )], 22 )

    signs( ( ( "lo_schleuse", door, OCHRE ), ( "lo_wasser", drop, BLUE ), ( "lo_lager", bed, IVORY ),
             ( "lo_kantine", pot, OCHRE ), ( "lo_arzt", cross, LIME ), ( "lo_schlot", vent, OCHRE ),
             ( "lo_schlitten", sledge, IVORY ), ( "lo_riss", crack, CORAL ), ( "lo_retorten", retorts, CORAL ),
             ( "lo_giess", wheel, OCHRE ), ( "lo_dosis", badge, CORAL ), ( "lo_linie", border_, CORAL ),
             ( "lo_klinik", arms, BLUE ), ( "lo_kapseln", capsules, BLUE ), ( "lo_razzia", raid, CORAL ) ) )


def lohe():
    water()
    pulse()
    names()
    border()
    dose()
    ward()
    lohe_signs()


PLACES = [lohe]


def main():
    for place in PLACES:
        place()
    path = os.path.join( DECALS, "decals.txt" )
    names_ = { n for n, _ in MINE }
    with open( path, encoding="utf-8" ) as f:
        old = [l for l in f.read().splitlines() if not ( l.startswith( "decal " ) and l.split()[1] in names_ )]
    for name, shine in MINE:
        w, h = Image.open( os.path.join( DECALS, name + ".png" ) ).size
        shines = name.startswith( "display_" )
        old.append( "decal %s floor 1.00 %.3f 1.60 %.2f %.1f a 0.60 0.60 0.60" %
                    ( name, h / w, 0.25 if shines else 0.7, shine if shines else 0.0 ) )
    with open( path, "w", encoding="utf-8", newline="\n" ) as f:
        f.write( "\n".join( old ) + "\n" )
    print( len( MINE ), "screens and signs" )


if __name__ == "__main__":
    main()

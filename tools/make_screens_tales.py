"""The screens and floor signs of the Gift, of Brandt and of the four tales, drawn with make_screens.py's tools (no
picture model). Only its own entries in decals.txt are touched.

Usage: python tools/make_screens_tales.py
"""
import math
import os
import random

from PIL import Image

from make_screens import ( AMBER, CYAN, DECALS, DIM, GREEN, PALE, RED, Screen, poly, sign )

SCREENS, SIGNS = [], []
CREAM, PEARL, ROSE, ICE, BRASS, LEAF = ( 236, 232, 214 ), ( 232, 240, 240 ), ( 236, 130, 190 ), ( 170, 220, 240 ), ( 232, 186, 90 ), ( 150, 214, 130 )


def keep( s, name, shine, corner=8 ):
    s.save( name, corner=corner )
    SCREENS.append( ( name, shine ) )


def marks( role, k, *shapes ):
    """A floor sign from simple shapes: ("e", box, width) ring or disc (width 0), ("r", box, width), ("l", points, width),
    ("p", points)."""
    def draw( d ):
        for kind, data, *w in shapes:
            width = w[0] if w else 0
            if kind == "e":
                d.ellipse( data, outline=255 if width else None, width=width or 1, fill=None if width else 255 )
            elif kind == "r":
                d.rectangle( data, outline=255 if width else None, width=width or 1, fill=None if width else 255 )
            elif kind == "l":
                d.line( data, fill=255, width=width, joint="curve" )
            else:
                poly( d, data )
    sign( role, draw, k )
    SIGNS.append( "sign_" + role )


# ---- the Gift ---------------------------------------------------------------------------------------------------------

def gift():
    s = Screen( 448, 160, 0, back=( 226, 236, 236 ) )
    ink, rose = ( 40, 96, 104 ), ( 190, 52, 126 )
    s.ring( 64, 62, 30, line=rose, width=5 )
    s.line( [( 24, 140 ), ( 34, 112 ), ( 64, 100 ), ( 94, 112 ), ( 104, 140 )], rose, 5 )
    s.text( 130, 28, "Willkommen, Malin.", ink, 30 )
    s.rows( 130, 80, 424, 140, 3, ink )
    keep( s, "display_gs_name", 0.7 )
    s = Screen( 288, 200, 0, back=( 232, 238, 232 ) )
    s.text( 20, 14, "M. E.", ( 40, 96, 104 ), 30 )
    s.ring( 236, 40, 22, line=( 70, 150, 90 ), width=4 )
    s.line( [( 225, 40 ), ( 234, 50 ), ( 248, 30 )], ( 70, 150, 90 ), 4 )
    s.rows( 20, 70, 268, 130, 3, ( 70, 90, 96 ) )
    s.box( 20, 146, 128, 182, line=( 190, 52, 126 ), width=3, r=8 )
    s.box( 150, 146, 268, 182, fill=( 190, 52, 126 ), r=8 )
    keep( s, "display_gs_haus", 0.5 )
    marks( "gs_empfang", PEARL, ( "e", ( 196, 96, 316, 216 ), 26 ), ( "l", [( 130, 400 ), ( 160, 290 ), ( 256, 250 ), ( 352, 290 ), ( 382, 400 )], 30 ) )
    marks( "gs_steg", ICE, ( "p", [( 100, 300 ), ( 412, 300 ), ( 350, 390 ), ( 162, 390 )] ), ( "p", [( 256, 100 ), ( 256, 270 ), ( 372, 270 )] ), ( "l", [( 96, 430 ), ( 180, 412 ), ( 256, 430 ), ( 332, 412 ), ( 416, 430 )], 20 ) )
    marks( "gs_spiel", ROSE, ( "e", ( 120, 120, 250, 250 ) ), ( "e", ( 262, 236, 392, 366 ), 28 ), ( "l", [( 110, 390 ), ( 400, 390 )], 34 ) )
    marks( "gs_fall", ICE, ( "l", [( 176, 390 ), ( 176, 140 )], 30 ), ( "l", [( 256, 390 ), ( 256, 140 )], 30 ), ( "l", [( 336, 390 ), ( 336, 140 )], 30 ), ( "p", [( 140, 170 ), ( 256, 70 ), ( 372, 170 )] ) )
    marks( "gs_fronten", CREAM, ( "p", [( 96, 250 ), ( 256, 100 ), ( 416, 250 )] ), ( "r", ( 130, 250, 382, 410 ), 28 ), ( "l", [( 130, 410 ), ( 382, 250 )], 22 ) )
    marks( "gs_markt", ROSE, ( "e", ( 116, 270, 226, 380 ) ), ( "e", ( 286, 270, 396, 380 ) ), ( "e", ( 200, 130, 312, 242 ) ), ( "l", [( 256, 130 ), ( 286, 90 )], 18 ) )
    marks( "gs_kueche", BRASS, ( "p", [( 160, 390 ), ( 190, 210 ), ( 322, 210 ), ( 352, 390 )] ), ( "l", [( 200, 190 ), ( 214, 130 ), ( 298, 130 ), ( 312, 190 )], 24 ), ( "l", [( 340, 260 ), ( 420, 190 )], 30 ) )
    marks( "gs_wannen", ICE, ( "p", [( 96, 280 ), ( 416, 280 ), ( 372, 390 ), ( 140, 390 )] ), ( "l", [( 190, 240 ), ( 170, 190 ), ( 196, 130 )], 22 ), ( "l", [( 300, 240 ), ( 280, 190 ), ( 306, 130 )], 22 ) )
    marks( "gs_ruhe", ROSE, ( "e", ( 116, 116, 396, 396 ), 30 ), ( "e", ( 216, 216, 296, 296 ) ) )
    marks( "gs_pumpen", AMBER, ( "e", ( 140, 140, 372, 372 ), 36 ), ( "l", [( 256, 96 ), ( 256, 416 )], 28 ), ( "l", [( 96, 256 ), ( 416, 256 )], 28 ) )
    marks( "gs_band", AMBER, ( "r", ( 70, 220, 442, 300 ) ), ( "l", [( 140, 180 ), ( 110, 110 )], 24 ), ( "l", [( 256, 180 ), ( 256, 100 )], 24 ), ( "l", [( 372, 180 ), ( 402, 110 )], 24 ), ( "l", [( 100, 370 ), ( 412, 370 )], 20 ) )
    marks( "gs_knoten", LEAF, ( "r", ( 110, 110, 190, 400 ), 24 ), ( "r", ( 216, 110, 296, 400 ), 24 ), ( "r", ( 322, 110, 402, 400 ), 24 ) )
    marks( "gs_halle", RED, ( "p", [( 256, 70 ), ( 330, 420 ), ( 182, 420 )] ), ( "e", ( 70, 220, 140, 290 ) ), ( "e", ( 372, 220, 442, 290 ) ) )


def main():
    gift()
    path = os.path.join( DECALS, "decals.txt" )
    mine = [n for n, _ in SCREENS] + SIGNS
    with open( path, encoding="utf-8" ) as f:
        old = [l for l in f.read().splitlines() if not ( l.startswith( "decal " ) and l.split()[1] in mine )]
    for name, shine in SCREENS:
        w, h = Image.open( os.path.join( DECALS, name + ".png" ) ).size
        old.append( "decal %s floor 1.00 %.3f 1.60 0.25 %.1f a 0.60 0.60 0.60" % ( name, h / w, shine ) )
    for name in SIGNS:
        old.append( "decal %s floor 1.00 1.000 1.60 0.70 0.0 a 0.60 0.60 0.60" % name )
    with open( path, "w", encoding="utf-8", newline="\n" ) as f:
        f.write( "\n".join( old ) + "\n" )
    print( len( SCREENS ), "screens", len( SIGNS ), "signs" )


if __name__ == "__main__":
    main()

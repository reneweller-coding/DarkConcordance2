"""The screens and door signs of Sund's houses (the traffic tower, the dockers' hall, the Schuetting, the testing
office), drawn with make_screens.py's tools (no picture model). Only its own entries in decals.txt are touched.

Usage: python tools/make_screens_sund.py
"""
import math
import os
import random

from PIL import Image

from make_screens import ( AMBER, BACK, CYAN, DECALS, DIM, GREEN, PALE, RED, Screen, poly, sign )

MINE = []


def keep( s, name, shine, corner=8 ):
    s.save( name, corner=corner )
    MINE.append( ( name, shine ) )


def floors():
    """The lift's board: five decks, the cabin stuck between two."""
    s = Screen( 192, 160, 0 )
    for i in range( 5 ):
        s.box( 24, 14 + i * 28, 90, 34 + i * 28, line=DIM, width=2 )
        s.text( 112, 16 + i * 28, str( 5 - i ), PALE if i != 2 else RED, 18 )
    s.box( 28, 82, 86, 104, fill=RED )
    poly( s.d, [( 300, 120 ), ( 330, 180 ), ( 270, 180 )], fill=AMBER )
    keep( s, "display_lt_floors", 1.4 )


def lotse():
    """The terminal before the empty rack: a cursor, a line that ends."""
    s = Screen( 384, 200, 0 )
    s.rows( 20, 20, 300, 100, 3, DIM )
    s.line( [( 20, 150 ), ( 150, 150 )], CYAN, 4 )
    s.box( 156, 136, 176, 164, fill=PALE )
    s.ring( 330, 60, 30, line=CYAN, width=3 )
    s.line( [( 300, 90 ), ( 360, 30 )], RED, 4 )
    keep( s, "display_lt_lotse", 1.0 )


def moves():
    """The order of the move: blocks in rows with arrows, most of them ticked."""
    s = Screen( 512, 176, 0 )
    for r in range( 3 ):
        for c in range( 9 ):
            x, y = 20 + c * 54, 16 + r * 54
            done = r < 2 or c < 4
            s.box( x, y, x + 36, y + 36, fill=( 24, 92, 66 ) if done else None, line=GREEN if done else DIM, width=2 )
            if done:
                s.line( [( x + 8, y + 19 ), ( x + 16, y + 27 ), ( x + 29, y + 9 )], PALE, 4 )
    keep( s, "display_lt_moves", 0.6 )


def report():
    """A printed report: heading, lines, a red stamp."""
    s = Screen( 280, 200, 0, back=( 214, 204, 178 ) )
    s.box( 18, 16, 200, 34, fill=( 50, 46, 40 ) )
    for i in range( 9 ):
        s.box( 18, 50 + i * 15, 262 - ( i * 37 ) % 90, 57 + i * 15, fill=( 90, 84, 72 ) )
    s.ring( 214, 150, 34, line=( 176, 46, 34 ), width=6 )
    keep( s, "display_lt_report", 0.15, corner=2 )


def harbour():
    """The roads of Sund: the ring, the piers, the lanes, and where the lights have jammed."""
    s = Screen( 1024, 304, 38 )
    rng = random.Random( 7 )
    s.ring( 512, 560, 420, line=PALE, width=7 )
    s.ring( 512, 560, 384, line=DIM, width=3 )
    for i in range( 14 ):
        a = math.radians( 236 + i * 5.2 )
        x0, y0 = 512 + 420 * math.cos( a ), 560 + 420 * math.sin( a )
        x1, y1 = 512 + 462 * math.cos( a ), 560 + 462 * math.sin( a )
        s.line( [( x0, y0 ), ( x1, y1 )], CYAN, 6 )
    lanes = [( ( 0, 60 ), ( 235, 110 ) ), ( ( 40, 280 ), ( 225, 130 ) ), ( ( 1024, 40 ), ( 800, 160 ) ),
             ( ( 620, 0 ), ( 560, 96 ) ), ( ( 1000, 270 ), ( 815, 180 ) )]
    for ( a, b ) in lanes:
        for i in range( 0, 24, 2 ):
            s.line( [( a[0] + ( b[0] - a[0] ) * i / 24, a[1] + ( b[1] - a[1] ) * i / 24 ),
                     ( a[0] + ( b[0] - a[0] ) * ( i + 1 ) / 24, a[1] + ( b[1] - a[1] ) * ( i + 1 ) / 24 )], AMBER, 2 )
    for ( cx, cy ) in ( ( 232, 120 ), ( 563, 93 ), ( 806, 165 ) ):
        s.ring( cx, cy, 52, line=RED, width=3 )
        for i in range( 34 ):
            x, y = cx + rng.gauss( 0, 19 ), cy + rng.gauss( 0, 14 )
            s.ring( x, y, 4, fill=RED if i % 3 else AMBER )
    for i in range( 40 ):
        x, y = rng.uniform( 30, 990 ), rng.uniform( 20, 150 )
        s.ring( x, y, 3, fill=GREEN if i % 4 else PALE )
    s.rows( 24, 20, 150, 90, 6, DIM )
    s.rows( 890, 200, 1004, 280, 6, DIM )
    s.box( 4, 4, 1019, 299, line=CYAN, width=3, r=8 )
    keep( s, "display_lt_hafen", 1.5 )


def panes():
    """Out of a window of the tower: space, the ring's pier, the lights of those who wait."""
    s = Screen( 256, 320, 0, back=( 4, 7, 14 ) )
    rng = random.Random( 19 )
    for i in range( 120 ):
        x, y = rng.uniform( 0, 256 ), rng.uniform( 0, 320 )
        s.ring( x, y, 0.8, fill=( 120, 130, 150 ) )
    for c in range( 3 ):
        cx, cy = rng.uniform( 50, 200 ), 50 + c * 75
        for i in range( 16 ):
            s.ring( cx + rng.gauss( 0, 22 ), cy + rng.gauss( 0, 12 ), 2.6,
                    fill=( RED, GREEN, PALE, AMBER )[i % 4] )
    s.d.polygon( [( 0, 560 ), ( 512, 500 ), ( 512, 640 ), ( 0, 640 )], fill=( 26, 40, 48 ) )
    for i in range( 9 ):
        s.box( 10 + i * 28, 286 - i * 3, 22 + i * 28, 292 - i * 3, fill=AMBER )
    keep( s, "display_lt_fenster", 1.1, corner=4 )


def icon_signs():
    """A stencil before each door: what lies behind it."""
    ivory, ochre, red, blue, green = ( 232, 226, 204 ), ( 232, 184, 84 ), ( 222, 92, 70 ), ( 130, 190, 224 ), ( 140, 204, 150 )

    def line( d, pts, w=30 ):
        d.line( pts, fill=255, width=w, joint="curve" )

    def box( d, x0, y0, x1, y1, w=0 ):
        if w:
            d.rectangle( ( x0, y0, x1, y1 ), outline=255, width=w )
        else:
            d.rectangle( ( x0, y0, x1, y1 ), fill=255 )

    def disc( d, x, y, r, w=0 ):
        if w:
            d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )
        else:
            d.ellipse( ( x - r, y - r, x + r, y + r ), fill=255 )

    def lift( d ):
        box( d, 150, 90, 362, 420, 28 )
        poly( d, [( 256, 140 ), ( 320, 240 ), ( 192, 240 )] )
        poly( d, [( 256, 380 ), ( 320, 280 ), ( 192, 280 )] )

    def winch( d ):
        disc( d, 256, 256, 160, 36 )
        disc( d, 256, 256, 50 )
        for a in range( 0, 360, 60 ):
            line( d, [( 256, 256 ), ( 256 + 150 * math.cos( math.radians( a ) ), 256 + 150 * math.sin( math.radians( a ) ) )], 24 )

    def cables( d ):
        for k in range( 3 ):
            line( d, [( 80, 150 + k * 100 ), ( 200, 190 + k * 100 ), ( 310, 120 + k * 100 ), ( 432, 160 + k * 100 )], 34 )

    def racks( d ):
        for x in ( 90, 214, 338 ):
            for k in range( 5 ):
                box( d, x, 100 + k * 66, x + 84, 144 + k * 66 )

    def bath( d ):
        line( d, [( 90, 220 ), ( 110, 420 ), ( 402, 420 ), ( 422, 220 )] )
        for x in ( 160, 256, 352 ):
            box( d, x - 26, 130, x + 26, 340 )

    def seat( d ):
        box( d, 200, 100, 312, 290 )
        box( d, 150, 290, 362, 340 )
        box( d, 236, 340, 276, 420 )
        for x in ( 100, 412 ):
            line( d, [( x, 110 ), ( x, 360 )], 22 )

    def moved( d ):
        for x, y in ( ( 90, 300 ), ( 200, 300 ), ( 310, 300 ), ( 145, 190 ), ( 255, 190 ) ):
            box( d, x, y, x + 96, y + 96 )
        line( d, [( 130, 130 ), ( 370, 130 )] )
        poly( d, [( 430, 130 ), ( 360, 80 ), ( 360, 180 )] )

    def web( d ):
        for a in range( 0, 360, 45 ):
            line( d, [( 256, 256 ), ( 256 + 180 * math.cos( math.radians( a ) ), 256 + 180 * math.sin( math.radians( a ) ) )], 18 )
        disc( d, 256, 256, 60 )
        disc( d, 256, 256, 130, 16 )

    def splice( d ):
        for y in ( 140, 200, 312, 372 ):
            line( d, [( 80, y ), ( 180, y ), ( 256, 256 )], 22 )
        line( d, [( 256, 256 ), ( 432, 256 )], 50 )

    def heat( d ):
        for x in range( 110, 420, 50 ):
            box( d, x, 150, x + 22, 390 )
        line( d, [( 80, 110 ), ( 432, 110 )] )
        line( d, [( 80, 420 ), ( 432, 420 )] )

    def antenna( d ):
        line( d, [( 256, 250 ), ( 256, 430 )], 36 )
        d.arc( ( 130, 70, 382, 320 ), 20, 160, fill=255, width=36 )
        disc( d, 256, 170, 30 )
        line( d, [( 160, 430 ), ( 352, 430 )] )

    def strips( d ):
        for k in range( 5 ):
            box( d, 100, 100 + k * 66, 160, 140 + k * 66 )
            box( d, 184, 100 + k * 66, 412 - ( k % 3 ) * 40, 140 + k * 66 )

    def night( d ):
        d.pieslice( ( 110, 100, 390, 380 ), 50, 310, fill=255 )
        d.ellipse( ( 200, 70, 440, 310 ), fill=0 )

    def roads( d ):
        d.arc( ( 60, 250, 452, 640 ), 200, 340, fill=255, width=40 )
        for x, y in ( ( 140, 160 ), ( 180, 120 ), ( 210, 175 ), ( 320, 190 ), ( 355, 140 ), ( 385, 200 ), ( 260, 95 ) ):
            disc( d, x, y, 24 )

    def gallery( d ):
        for i in range( 3 ):
            poly( d, [( 80 + i * 126, 130 ), ( 176 + i * 126, 130 ), ( 160 + i * 126, 320 ), ( 96 + i * 126, 320 )] )
        line( d, [( 80, 390 ), ( 432, 390 )], 40 )

    for role, draw, k in ( ( "turmfuss", lift, ivory ), ( "windenraum", winch, ochre ), ( "kabelkeller", cables, ochre ),
                           ( "rechnertuerme", racks, blue ), ( "kuehlraum", bath, blue ), ( "lotsenplatz", seat, ivory ),
                           ( "kernlager", moved, green ), ( "spinnenschacht", web, blue ), ( "spleisserei", splice, ochre ),
                           ( "waermetausch", heat, red ), ( "sendeantrieb", antenna, red ), ( "streifenraum", strips, ochre ),
                           ( "nachtwache", night, ivory ), ( "hafenbild", roads, blue ), ( "turmkanzel", gallery, green ) ):
        sign( role, draw, k )
        MINE.append( ( "sign_" + role, 0.0 ) )


def main():
    floors()
    lotse()
    moves()
    report()
    harbour()
    panes()
    icon_signs()
    path = os.path.join( DECALS, "decals.txt" )
    names = { n for n, _ in MINE }
    with open( path, encoding="utf-8" ) as f:
        old = [l for l in f.read().splitlines() if not ( l.startswith( "decal " ) and l.split()[1] in names )]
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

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


def tariff():
    """The pawn's rates: a tool drawn, a price in strokes."""
    s = Screen( 320, 190, 0, back=( 206, 196, 162 ) )
    ink = ( 44, 40, 34 )
    for i in range( 4 ):
        y = 26 + i * 40
        s.ring( 34, y, 13, line=ink, width=4 )
        s.line( [( 44, y + 8 ), ( 70, y + 16 )], ink, 4 )
        for k in range( 3 + i * 2 ):
            s.line( [( 110 + k * 16 + ( k // 5 ) * 8, y - 12 ), ( 110 + k * 16 + ( k // 5 ) * 8, y + 12 )], ink, 4 )
        s.box( 278, y - 10, 300, y + 10, fill=( 140, 40, 44 ) )
    keep( s, "display_sh_tariff", 0.2, corner=2 )


def tally():
    """The strike fund's board: days struck, coin by coin."""
    s = Screen( 480, 280, 0, back=( 26, 40, 34 ) )
    chalk = ( 224, 226, 214 )
    rng = random.Random( 5 )
    for r in range( 5 ):
        for g in range( 1 + ( r * 3 + 4 ) % 7 ):
            x, y = 40 + g * 62, 34 + r * 52
            for k in range( 4 ):
                s.line( [( x + k * 10 + rng.uniform( -2, 2 ), y - 16 ), ( x + k * 10, y + 16 )], chalk, 3 )
            s.line( [( x - 8, y + 10 ), ( x + 40, y - 10 )], chalk, 3 )
    s.box( 420, 20, 460, 260, line=( 196, 152, 76 ), width=3 )
    s.box( 426, 150, 454, 254, fill=( 176, 54, 44 ) )
    keep( s, "display_sh_tally", 0.25, corner=2 )


def signals():
    """The hall's track of lamps: the lanes to the clamps, most of them dark, one asking."""
    s = Screen( 1024, 200, 40, back=( 20, 34, 30 ) )
    cream = ( 210, 200, 170 )
    for y in ( 56, 100, 144 ):
        s.line( [( 40, y ), ( 984, y )], cream, 4 )
    for a, b in ( ( ( 200, 56 ), ( 290, 100 ) ), ( ( 430, 100 ), ( 520, 144 ) ), ( ( 640, 100 ), ( 730, 56 ) ) ):
        s.line( [a, b], cream, 4 )
    rng = random.Random( 11 )
    for x in range( 80, 980, 72 ):
        for y in ( 56, 100, 144 ):
            q = rng.random()
            s.ring( x, y, 11, fill=RED if q > 0.86 else AMBER if q > 0.7 else ( 60, 70, 60 ), line=cream, width=2 )
    s.ring( 872, 100, 22, line=GREEN, width=5 )
    s.ring( 872, 100, 10, fill=GREEN )
    keep( s, "display_sh_signal", 1.0 )


def docker_signs():
    ivory, ochre, red, blue, green = ( 232, 226, 204 ), ( 232, 184, 84 ), ( 222, 92, 70 ), ( 130, 190, 224 ), ( 140, 204, 150 )

    def line( d, pts, w=30 ):
        d.line( pts, fill=255, width=w, joint="curve" )

    def box( d, x0, y0, x1, y1 ):
        d.rectangle( ( x0, y0, x1, y1 ), fill=255 )

    def disc( d, x, y, r ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=255 )

    def pot( d ):
        d.pieslice( ( 110, 140, 402, 430 ), 0, 180, fill=255 )
        box( d, 90, 260, 422, 290 )
        for x in ( 196, 256, 316 ):
            line( d, [( x, 220 ), ( x - 20, 170 ), ( x + 10, 110 )], 22 )

    def banner( d ):
        line( d, [( 110, 90 ), ( 110, 430 )] )
        line( d, [( 402, 90 ), ( 402, 430 )] )
        box( d, 110, 130, 402, 270 )

    def bread( d ):
        d.pieslice( ( 90, 170, 422, 430 ), 180, 360, fill=255 )
        box( d, 90, 300, 422, 370 )

    def pawn( d ):
        for x, y in ( ( 186, 130 ), ( 326, 130 ), ( 256, 240 ) ):
            disc( d, x, y, 58 )
        line( d, [( 120, 390 ), ( 392, 390 )], 36 )

    def hook( d ):
        line( d, [( 280, 90 ), ( 280, 310 )], 40 )
        d.arc( ( 140, 230, 300, 420 ), 0, 180, fill=255, width=40 )
        line( d, [( 160, 325 ), ( 160, 270 )], 40 )

    def safe( d ):
        d.rectangle( ( 100, 110, 412, 410 ), outline=255, width=34 )
        d.ellipse( ( 196, 200, 316, 320 ), outline=255, width=28 )

    def lever( d ):
        for i, x in enumerate( ( 140, 256, 372 ) ):
            line( d, [( x, 400 ), ( x + ( 50 if i == 1 else -30 ), 150 )] )
            disc( d, x + ( 50 if i == 1 else -30 ), 140, 34 )
        line( d, [( 90, 420 ), ( 422, 420 )] )

    def cells( d ):
        for x in ( 90, 214, 338 ):
            box( d, x, 180, x + 84, 410 )
            box( d, x + 24, 130, x + 60, 180 )

    def benches( d ):
        for y in ( 130, 230, 330 ):
            box( d, 80, y, 232, y + 44 )
            box( d, 280, y, 432, y + 44 )

    def flags( d ):
        for x in ( 110, 240, 370 ):
            line( d, [( x, 90 ), ( x, 430 )], 20 )
            d.polygon( [( x, 100 ), ( x + 90, 140 ), ( x, 190 )], fill=255 )

    def rostrum( d ):
        d.polygon( [( 180, 220 ), ( 332, 220 ), ( 310, 380 ), ( 202, 380 )], fill=255 )
        box( d, 90, 390, 422, 430 )
        disc( d, 256, 140, 46 )

    def chair( d ):
        box( d, 190, 80, 322, 300 )
        box( d, 140, 300, 372, 350 )
        d.polygon( [( 226, 350 ), ( 286, 350 ), ( 330, 440 ), ( 182, 440 )], fill=255 )

    def bell( d ):
        d.pieslice( ( 150, 100, 362, 340 ), 180, 360, fill=255 )
        d.polygon( [( 150, 218 ), ( 362, 218 ), ( 430, 360 ), ( 82, 360 )], fill=255 )
        disc( d, 256, 400, 40 )

    for role, draw, k in ( ( "suppenplatz", pot, ochre ), ( "transparente", banner, red ), ( "brotlager", bread, ochre ),
                           ( "pfandleihe", pawn, ochre ), ( "hakenwand", hook, ivory ), ( "streikkasse", safe, green ),
                           ( "signalboden", lever, green ), ( "batterieraum", cells, blue ), ( "bankreihen", benches, ivory ),
                           ( "fahnenkammer", flags, red ), ( "rednerbuehne", rostrum, red ), ( "gesandter", chair, blue ),
                           ( "glockenhalle", bell, ochre ) ):
        sign( role, draw, k )
        MINE.append( ( "sign_" + role, 0.0 ) )


def paper( name, w, h, rows, seed, stamp=None ):
    """A written page: lines of ink on cream."""
    s = Screen( w, h, 0, back=( 212, 200, 166 ) )
    rng = random.Random( seed )
    ink = ( 54, 46, 38 )
    for i in range( rows ):
        x, y = 16, 18 + i * ( h - 30 ) / rows
        while x < w - 30:
            long = rng.randint( 10, 34 )
            s.box( x, y, min( x + long, w - 16 ), y + 4, fill=ink )
            x += long + 7
    if stamp:
        s.ring( w - 46, h - 46, 26, line=stamp, width=5 )
    keep( s, name, 0.12, corner=2 )


def lots():
    """The hundred and one: a field of seats, those drawn filled."""
    s = Screen( 660, 210, 0, back=( 24, 48, 40 ) )
    rng = random.Random( 101 )
    for i in range( 100 ):
        x, y = 30 + ( i % 20 ) * 31, 26 + ( i // 20 ) * 36
        s.ring( x, y, 9, line=( 206, 180, 110 ), width=2, fill=( 214, 196, 150 ) if rng.random() < 0.7 else None )
    s.ring( 638, 170, 14, fill=( 236, 180, 60 ), line=( 240, 230, 200 ), width=3 )
    keep( s, "display_sg_lots", 0.45, corner=2 )


def plate( name, text, w, h, size ):
    s = Screen( w, h, 0, back=( 168, 132, 66 ) )
    s.box( 5, 5, w - 6, h - 6, line=( 60, 44, 24 ), width=3 )
    s.text( w / 2, h / 2, text, ( 48, 34, 18 ), size, mid=True )
    keep( s, name, 0.2, corner=3 )


def hanse_signs():
    ivory, ochre, red, blue, green = ( 232, 226, 204 ), ( 232, 184, 84 ), ( 222, 92, 70 ), ( 130, 190, 224 ), ( 140, 204, 150 )

    def line( d, pts, w=30 ):
        d.line( pts, fill=255, width=w, joint="curve" )

    def box( d, x0, y0, x1, y1 ):
        d.rectangle( ( x0, y0, x1, y1 ), fill=255 )

    def disc( d, x, y, r ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=255 )

    def arch( d ):
        d.arc( ( 130, 90, 382, 350 ), 180, 360, fill=255, width=44 )
        box( d, 130, 220, 174, 430 )
        box( d, 338, 220, 382, 430 )

    def coat( d ):
        d.arc( ( 220, 80, 300, 170 ), 140, 90, fill=255, width=24 )
        d.polygon( [( 256, 160 ), ( 420, 280 ), ( 360, 300 ), ( 390, 430 ), ( 122, 430 ), ( 152, 300 ), ( 92, 280 )], fill=255 )

    def drum( d ):
        d.ellipse( ( 110, 100, 402, 392 ), outline=255, width=34 )
        for x, y in ( ( 200, 300 ), ( 260, 320 ), ( 320, 296 ), ( 240, 260 ) ):
            disc( d, x, y, 28 )
        line( d, [( 100, 430 ), ( 412, 430 )] )

    def book( d ):
        d.polygon( [( 90, 140 ), ( 246, 170 ), ( 246, 410 ), ( 90, 380 )], fill=255 )
        d.polygon( [( 422, 140 ), ( 266, 170 ), ( 266, 410 ), ( 422, 380 )], fill=255 )

    def tube( d ):
        line( d, [( 110, 160 ), ( 250, 160 ), ( 250, 350 ), ( 380, 350 )], 44 )
        disc( d, 110, 160, 50 )
        disc( d, 390, 350, 62 )

    def shields( d ):
        for x, y in ( ( 90, 110 ), ( 270, 110 ), ( 90, 280 ), ( 270, 280 ) ):
            d.polygon( [( x, y ), ( x + 140, y ), ( x + 140, y + 80 ), ( x + 70, y + 140 ), ( x, y + 80 )], fill=255 )

    def ship( d ):
        box( d, 80, 236, 380, 276 )
        for x in ( 120, 190, 260 ):
            box( d, x, 190, x + 46, 322 )
        d.ellipse( ( 340, 120, 420, 392 ), outline=255, width=26 )

    def jug( d ):
        d.polygon( [( 180, 120 ), ( 310, 120 ), ( 340, 420 ), ( 150, 420 )], fill=255 )
        d.arc( ( 280, 170, 420, 330 ), 270, 90, fill=255, width=34 )

    def ladle( d ):
        d.pieslice( ( 90, 250, 290, 430 ), 0, 180, fill=255 )
        line( d, [( 260, 340 ), ( 420, 110 )], 36 )

    def table( d ):
        d.ellipse( ( 150, 150, 362, 362 ), outline=255, width=36 )
        for a in range( 0, 360, 60 ):
            disc( d, 256 + 170 * math.cos( math.radians( a ) ), 256 + 170 * math.sin( math.radians( a ) ), 30 )

    def oval( d ):
        d.ellipse( ( 80, 170, 432, 342 ), outline=255, width=30 )
        disc( d, 256, 256, 34 )

    def chair( d ):
        box( d, 170, 80, 206, 430 )
        box( d, 170, 270, 350, 306 )
        box( d, 314, 270, 350, 430 )
        box( d, 170, 90, 260, 180 )

    for role, draw, k in ( ( "portal", arch, ivory ), ( "garderobe", coat, ochre ), ( "lotskammer", drum, ochre ),
                           ( "kontor", book, green ), ( "dolmetschzellen", tube, blue ), ( "schildgang", shields, red ),
                           ( "modellsaal", ship, ivory ), ( "wirtschaft", jug, ochre ), ( "kueche", ladle, ivory ),
                           ( "meisterrunde", table, green ), ( "delegation", oval, blue ), ( "ratssaal", chair, ochre ) ):
        sign( role, draw, k )
        MINE.append( ( "sign_" + role, 0.0 ) )


def question():
    """The terminal in a glass chamber: the question, the answer coming."""
    s = Screen( 360, 260, 0, back=( 6, 16, 28 ) )
    s.rows( 20, 24, 340, 100, 3, CYAN )
    for i in range( 18 ):
        s.box( 20 + i * 18, 140 - ( i * 7 ) % 23, 32 + i * 18, 170, fill=DIM )
    s.rows( 20, 196, 260, 220, 1, AMBER )
    s.box( 270, 196, 290, 220, fill=PALE )
    keep( s, "display_ps_question", 1.2 )


def dark():
    """Malin's terminal: put out, one line left: 94 %."""
    s = Screen( 360, 260, 0, back=( 4, 8, 12 ) )
    s.text( 180, 120, "94 %", ( 140, 230, 180 ), 64, mid=True )
    s.line( [( 60, 180 ), ( 300, 180 )], DIM, 3 )
    keep( s, "display_ps_dark", 0.9 )


def number():
    s = Screen( 480, 136, 0, back=( 12, 14, 18 ) )
    s.text( 150, 68, "418", AMBER, 80, mid=True )
    poly( s.d, [( 540, 100 ), ( 660, 136 ), ( 540, 172 )], fill=AMBER )
    s.text( 400, 68, "7", PALE, 80, mid=True )
    keep( s, "display_ps_number", 1.4 )


def inspect_signs():
    ivory, ochre, red, blue, green = ( 232, 226, 204 ), ( 232, 184, 84 ), ( 222, 92, 70 ), ( 130, 190, 224 ), ( 140, 204, 150 )

    def line( d, pts, w=30 ):
        d.line( pts, fill=255, width=w, joint="curve" )

    def box( d, x0, y0, x1, y1 ):
        d.rectangle( ( x0, y0, x1, y1 ), fill=255 )

    def disc( d, x, y, r ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=255 )

    def lancets( d ):
        for x in ( 90, 214, 338 ):
            d.pieslice( ( x, 90, x + 84, 200 ), 180, 360, fill=255 )
            box( d, x, 145, x + 84, 420 )

    def queue( d ):
        for x in ( 130, 256, 382 ):
            disc( d, x, 220, 52 )
        line( d, [( 80, 310 ), ( 432, 310 )] )
        line( d, [( 120, 310 ), ( 120, 420 )] )
        line( d, [( 392, 310 ), ( 392, 420 )] )

    def stamp( d ):
        disc( d, 256, 140, 60 )
        box( d, 226, 180, 286, 310 )
        box( d, 130, 310, 382, 380 )
        line( d, [( 100, 430 ), ( 412, 430 )] )

    def glass( d ):
        d.rectangle( ( 90, 90, 422, 422 ), outline=255, width=30 )
        box( d, 270, 180, 300, 320 )
        box( d, 270, 300, 370, 330 )
        box( d, 130, 200, 200, 260 )

    def eye( d ):
        d.arc( ( 80, 160, 432, 460 ), 210, 330, fill=255, width=34 )
        d.arc( ( 80, 52, 432, 352 ), 30, 150, fill=255, width=34 )
        disc( d, 256, 256, 58 )

    def cards( d ):
        for y in ( 110, 230, 350 ):
            d.rectangle( ( 100, y, 412, y + 90 ), outline=255, width=26 )
            box( d, 226, y + 30, 286, y + 56 )

    def lever( d ):
        line( d, [( 180, 400 ), ( 330, 130 )], 44 )
        disc( d, 340, 120, 46 )
        box( d, 110, 390, 402, 440 )

    def frost( d ):
        for a in range( 0, 180, 60 ):
            c, s = math.cos( math.radians( a ) ), math.sin( math.radians( a ) )
            line( d, [( 256 - 170 * c, 256 - 170 * s ), ( 256 + 170 * c, 256 + 170 * s )], 34 )
        disc( d, 256, 256, 50 )

    def scales( d ):
        line( d, [( 90, 150 ), ( 422, 150 )] )
        line( d, [( 256, 150 ), ( 256, 420 )] )
        for x in ( 110, 402 ):
            d.pieslice( ( x - 70, 190, x + 70, 330 ), 0, 180, fill=255 )
        box( d, 170, 400, 342, 436 )

    def lamp( d ):
        d.pieslice( ( 130, 110, 382, 370 ), 180, 360, fill=255 )
        line( d, [( 256, 240 ), ( 256, 420 )] )
        line( d, [( 170, 420 ), ( 342, 420 )] )

    def notes( d ):
        for x in ( 100, 180, 260, 340 ):
            box( d, x, 120 + ( x % 3 ) * 20, x + 56, 400 )

    def chamber( d ):
        d.polygon( [( 256, 70 ), ( 440, 180 ), ( 440, 420 ), ( 72, 420 ), ( 72, 180 )], outline=255, width=30 )
        box( d, 160, 290, 352, 340 )

    for role, draw, k in ( ( "wartehalle", lancets, red ), ( "wartenummern", queue, ochre ), ( "annahme", stamp, ivory ),
                           ( "pruefkammer", glass, blue ), ( "beobachtung", eye, blue ), ( "fragenarchiv", cards, ivory ),
                           ( "abschaltraum", lever, red ), ( "kuehlung", frost, blue ), ( "eichwerkstatt", scales, ochre ),
                           ( "malinkammer", lamp, green ), ( "notizwand", notes, green ), ( "grossekammer", chamber, ivory ) ):
        sign( role, draw, k )
        MINE.append( ( "sign_" + role, 0.0 ) )


def name_plates():
    """A strip of name plates, four of them: what stands under the hooks."""
    s = Screen( 768, 48, 0, back=( 26, 20, 16 ) )
    for i, n in enumerate( ( "I. ROOS  2391", "P. HAAS  2444", "M. DUNKER  2502", "A. SIEM  2519" ) ):
        x = 6 + i * 192
        s.box( x, 4, x + 178, 43, fill=( 214, 200, 160 ) )
        s.text( x + 89, 24, n, ( 40, 30, 20 ), 21, mid=True )
    keep( s, "display_sh_names", 0.35, corner=1 )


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

    def gallery( d ):
        for i in range( 3 ):
            poly( d, [( 80 + i * 126, 130 ), ( 176 + i * 126, 130 ), ( 160 + i * 126, 320 ), ( 96 + i * 126, 320 )] )
        line( d, [( 80, 390 ), ( 432, 390 )], 40 )

    for role, draw, k in ( ( "turmfuss", lift, ivory ), ( "windenraum", winch, ochre ), ( "kabelkeller", cables, ochre ),
                           ( "rechnertuerme", racks, blue ), ( "kuehlraum", bath, blue ), ( "lotsenplatz", seat, ivory ),
                           ( "kernlager", moved, green ), ( "spinnenschacht", web, blue ), ( "spleisserei", splice, ochre ),
                           ( "waermetausch", heat, red ), ( "sendeantrieb", antenna, red ), ( "streifenraum", strips, ochre ),
                           ( "nachtwache", night, ivory ), ( "turmkanzel", gallery, green ) ):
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
    tariff()
    tally()
    signals()
    docker_signs()
    paper( "display_sg_list", 260, 190, 11, 3, ( 30, 110, 70 ) )
    paper( "display_sg_page", 300, 180, 10, 8 )
    lots()
    plate( "display_sg_plate", "ANNA ROSE  ·  I", 300, 80, 28 )
    plate( "display_sg_101", "101", 128, 100, 48 )
    name_plates()
    hanse_signs()
    question()
    dark()
    number()
    paper( "display_ps_page", 260, 180, 10, 31, ( 160, 40, 40 ) )
    plate( "display_ps_motto", "WIR PRÜFEN, DAMIT WIR FREI BLEIBEN", 960, 80, 30 )
    inspect_signs()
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

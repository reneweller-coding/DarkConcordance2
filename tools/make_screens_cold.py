"""The screens and door signs of the cold places (the archive, its return, the ring town Kehr, the seeding station),
drawn with make_screens.py's tools (no picture model). Only its own entries in decals.txt are touched.

Usage: python tools/make_screens_cold.py
"""
import math
import os
import random

from PIL import Image

from make_screens import ( AMBER, CYAN, DECALS, DIM, GREEN, PALE, RED, Screen, poly, sign )

MINE = []


def keep( s, name, shine, corner=8 ):
    s.save( name, corner=corner )
    MINE.append( ( name, shine ) )


def line( d, pts, w=30 ):
    d.line( pts, fill=255, width=w, joint="curve" )


def box( d, x0, y0, x1, y1, fill=255 ):
    d.rectangle( ( x0, y0, x1, y1 ), fill=fill )


def disc( d, x, y, r, fill=255 ):
    d.ellipse( ( x - r, y - r, x + r, y + r ), fill=fill )


def ring( d, x, y, r, w=28 ):
    d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )


# ---- the archive -----------------------------------------------------------------------------------------------------

def plaque():
    """A plaque: a date, a place, the last words, as marks."""
    s = Screen( 320, 200, 0, back=( 188, 164, 112 ) )
    ink = ( 54, 40, 22 )
    s.box( 6, 6, 314, 194, line=ink, width=3 )
    s.text( 24, 20, "1.877", ink, 30 )
    s.rows( 24, 70, 290, 100, 2, ink )
    for i in range( 2 ):
        x = 24
        for n in ( 52, 24, 70, 40 )[i:]:
            s.box( x, 122 + i * 30, x + n, 134 + i * 30, fill=ink )
            x += n + 12
    keep( s, "display_ar_plaque", 0.35, corner=4 )


def rows_plan():
    """The plan of the archive's rows: 46 of them, three empty."""
    s = Screen( 768, 216, 0 )
    for r in range( 4 ):
        for c in range( 23 ):
            x, y = 14 + c * 32, 14 + r * 50
            empty = ( r, c ) in ( ( 1, 7 ), ( 2, 15 ), ( 3, 3 ) )
            s.box( x, y, x + 24, y + 36, fill=None if empty else ( 20, 88, 100 ), line=RED if empty else CYAN, width=2 )
    keep( s, "display_ar_rows", 0.9 )


def curve():
    """The freezing curve of a mind: down, a plateau, down."""
    s = Screen( 256, 176, 32 )
    pts = [( 14, 30 ), ( 60, 40 ), ( 92, 86 ), ( 140, 92 ), ( 180, 132 ), ( 242, 150 )]
    s.line( pts, CYAN, 5 )
    s.ring( 140, 92, 8, fill=AMBER )
    s.text( 150, 24, "-41", PALE, 34 )
    keep( s, "display_ar_curve", 1.2 )


def wake():
    """The waking station: two thousand three hundred and a bar at nothing."""
    s = Screen( 640, 240, 40, back=( 30, 10, 10 ) )
    s.text( 320, 74, "2.300", PALE, 90, mid=True )
    s.box( 40, 150, 600, 186, line=RED, width=4 )
    s.box( 46, 156, 470, 180, fill=RED )
    for i in range( 14 ):
        s.ring( 60 + i * 40, 214, 9, fill=RED if i % 3 else AMBER )
    keep( s, "display_ax_wake", 1.6 )


def count():
    """The fuse box's count of charges."""
    s = Screen( 320, 130, 0, back=( 18, 6, 4 ) )
    s.text( 160, 66, "214", RED, 84, mid=True )
    keep( s, "display_ax_count", 1.8 )


def archive_signs():
    ivory, ochre, red, blue, teal = ( 236, 232, 214 ), ( 236, 184, 92 ), ( 232, 96, 72 ), ( 150, 196, 232 ), ( 120, 216, 208 )

    def sled( d ):
        line( d, [( 90, 340 ), ( 390, 340 ), ( 430, 280 )], 34 )
        box( d, 140, 220, 340, 300 )
        line( d, [( 90, 390 ), ( 420, 390 )], 22 )

    def kettle( d ):
        d.pieslice( ( 140, 190, 360, 420 ), 180, 360, fill=255 )
        box( d, 140, 300, 360, 370 )
        line( d, [( 360, 280 ), ( 430, 210 )], 30 )
        line( d, [( 220, 160 ), ( 205, 110 )], 20 )
        line( d, [( 280, 160 ), ( 295, 100 )], 20 )

    def bath( d ):
        box( d, 90, 270, 422, 370 )
        for i in range( 3 ):
            line( d, [( 256, 100 ), ( 256, 230 )], 24 )
            line( d, [( 196, 130 ), ( 316, 200 )], 24 )
            line( d, [( 316, 130 ), ( 196, 200 )], 24 )

    def drawers( d ):
        for r in range( 3 ):
            for c in range( 3 ):
                box( d, 100 + c * 108, 110 + r * 108, 190 + c * 108, 190 + r * 108 )
                box( d, 130 + c * 108, 144 + r * 108, 160 + c * 108, 156 + r * 108, 0 )

    def graver( d ):
        box( d, 100, 340, 412, 392 )
        poly( d, [( 256, 320 ), ( 210, 200 ), ( 302, 200 )] )
        box( d, 226, 90, 286, 200 )

    def canyon( d ):
        for x in ( 100, 340 ):
            for i in range( 6 ):
                box( d, x, 96 + i * 56, x + 74, 132 + i * 56 )
        line( d, [( 256, 420 ), ( 256, 110 )], 14 )

    def ladder( d ):
        line( d, [( 180, 420 ), ( 280, 90 )], 30 )
        line( d, [( 300, 420 ), ( 400, 90 )], 30 )
        for i in range( 5 ):
            line( d, [( 200 + i * 20, 360 - i * 60 ), ( 320 + i * 20, 360 - i * 60 )], 20 )

    def empty( d ):
        ring( d, 256, 256, 150 )
        box( d, 176, 240, 336, 272 )

    def cases( d ):
        for x in ( 100, 216, 332 ):
            d.rounded_rectangle( ( x, 130, x + 84, 380 ), 40, outline=255, width=24 )
            disc( d, x + 42, 256, 16 )

    def one( d ):
        box( d, 120, 150, 392, 330 )
        box( d, 160, 190, 352, 214, 0 )
        box( d, 160, 250, 300, 272, 0 )
        line( d, [( 256, 330 ), ( 256, 420 )], 28 )

    def press( d ):
        ring( d, 256, 256, 130, 40 )
        for a in range( 4 ):
            x, y = math.cos( a * math.pi / 4 ) * 120, math.sin( a * math.pi / 4 ) * 120
            line( d, [( 256 - x, 256 - y ), ( 256 + x, 256 + y )], 20 )

    def helium( d ):
        for x in ( 110, 220, 330 ):
            d.rounded_rectangle( ( x, 140, x + 76, 410 ), 38, fill=255 )
            box( d, x + 26, 96, x + 50, 140 )

    def shield( d ):
        poly( d, [( 256, 80 ), ( 410, 150 ), ( 380, 320 ), ( 256, 430 ), ( 132, 320 ), ( 102, 150 )] )
        ring_r = 60
        disc( d, 256, 240, ring_r, 0 )
        disc( d, 256, 240, 24 )

    def memorial( d ):
        box( d, 196, 90, 316, 390 )
        box( d, 90, 220, 170, 390 )
        box( d, 342, 220, 422, 390 )
        line( d, [( 70, 420 ), ( 442, 420 )], 24 )

    table = ( ( "ar_schleuse", sled, ivory ), ( "ar_waerter", kettle, ochre ), ( "ar_kuehlbad", bath, teal ),
              ( "ar_register", drawers, blue ), ( "ar_gravur", graver, ivory ), ( "ar_schlucht", canyon, ochre ),
              ( "ar_leiter", ladder, ochre ), ( "ar_leerregal", empty, blue ), ( "ar_alte", cases, ivory ),
              ( "ar_lotse", one, ivory ), ( "ar_verdichter", press, blue ), ( "ar_abwehr", shield, red ),
              ( "ar_helium", helium, blue ), ( "ar_gedenk", memorial, ivory ) )
    for role, draw, k in table:
        sign( role, draw, k )
        MINE.append( ( "sign_" + role, 0.0 ) )
    # The return's doors: the same figures in alarm red (the fuse board and the barricade have their own).
    same = dict( ( role, draw ) for role, draw, _ in table )

    def fuse( d ):
        for r in range( 3 ):
            for c in range( 4 ):
                disc( d, 130 + c * 84, 140 + r * 90, 24 )
        line( d, [( 110, 420 ), ( 402, 420 )], 24 )

    def barricade( d ):
        for y, a in ( ( 190, 30 ), ( 270, -24 ), ( 350, 16 ) ):
            line( d, [( 80, y + a ), ( 432, y - a )], 46 )

    def cameras( d ):
        box( d, 110, 200, 330, 330 )
        poly( d, [( 330, 240 ), ( 420, 190 ), ( 420, 340 ), ( 330, 290 )] )
        disc( d, 160, 140, 40 )

    for role, of in ( ( "ax_schleuse", "ar_schleuse" ), ( "ax_kuehlbad", "ar_kuehlbad" ),
                      ( "ax_schlucht", "ar_schlucht" ), ( "ax_leiter", "ar_leiter" ),
                      ( "ax_leerregal", "ar_leerregal" ), ( "ax_lotse", "ar_lotse" ), ( "ax_alte", "ar_alte" ),
                      ( "ax_verdichter", "ar_verdichter" ), ( "ax_helium", "ar_helium" ),
                      ( "ax_gedenk", "ar_gedenk" ) ):
        sign( role, same[of], red )
        MINE.append( ( "sign_" + role, 0.0 ) )
    for role, draw in ( ( "ax_zuender", fuse ), ( "ax_waerter", barricade ), ( "ax_weckstand", cameras ) ):
        sign( role, draw, red )
        MINE.append( ( "sign_" + role, 0.0 ) )


# ---- Kehr -----------------------------------------------------------------------------------------------------------

def meter():
    """The melter's meter: a water level and strokes."""
    s = Screen( 260, 280, 0 )
    s.box( 30, 24, 110, 256, line=CYAN, width=4 )
    s.box( 36, 140, 104, 250, fill=( 28, 110, 150 ) )
    for i in range( 9 ):
        s.line( [( 130, 40 + i * 26 ), ( 180 + 30 * ( i % 3 == 0 ), 40 + i * 26 )], PALE, 4 )
    keep( s, "display_kr_meter", 1.2 )


def duty():
    """The duty board: rows of names and ticks."""
    s = Screen( 260, 400, 0, back=( 206, 196, 166 ) )
    ink = ( 46, 40, 32 )
    rng = random.Random( 5 )
    for i in range( 11 ):
        y = 24 + i * 34
        s.box( 20, y, 20 + rng.randint( 70, 130 ), y + 9, fill=ink )
        for k in range( 3 ):
            s.box( 176 + k * 26, y - 3, 192 + k * 26, y + 13, fill=ink if rng.random() < 0.6 else None, line=ink, width=2 )
    keep( s, "display_kr_duty", 0.15, corner=2 )


def ringmap():
    """The town on the map: the ring's bands, the planet at the edge, the anchored blocks."""
    s = Screen( 640, 280, 40 )
    for i in range( 6 ):
        s.ring( 320, 520, 300 + i * 34, line=DIM if i % 2 else CYAN, width=3 )
    rng = random.Random( 11 )
    for i in range( 16 ):
        x = 40 + rng.random() * 560
        y = 520 - math.sqrt( max( 0, ( 340 + rng.random() * 120 ) ** 2 - ( x - 320 ) ** 2 ) )
        s.box( x - 8, y - 6, x + 8, y + 6, fill=PALE if i != 7 else RED )
    s.ring( 420, 150, 26, line=AMBER, width=4 )
    keep( s, "display_kr_map", 0.9 )


def plan():
    """The plan of the training: a machine drawn, its cut points marked."""
    s = Screen( 768, 256, 0, back=( 206, 196, 166 ) )
    ink = ( 46, 40, 32 )
    s.ring( 190, 128, 56, line=ink, width=5 )
    for i in range( 8 ):
        a = math.radians( 25 + i * 45 )
        x, y = 190 + 108 * math.cos( a ), 128 + 100 * math.sin( a )
        s.line( [( 190 + 56 * math.cos( a ), 128 + 56 * math.sin( a ) ), ( x, y )], ink, 5 )
        if i % 2 == 0:
            s.ring( x, y, 14, line=( 176, 40, 34 ), width=5 )
    s.rows( 350, 30, 740, 226, 8, ink )
    keep( s, "display_kr_plan", 0.15, corner=2 )


def window():
    """The window of the tea room: the ringed giant beyond the ice."""
    s = Screen( 384, 244, 0, back=( 8, 14, 30 ) )
    rng = random.Random( 3 )
    for i in range( 60 ):
        x, y = rng.random() * 384, rng.random() * 244
        s.box( x, y, x + 2, y + 2, fill=PALE )
    s.ring( 260, 130, 80, fill=( 188, 146, 108 ) )
    for dy, k in ( ( -28, ( 156, 110, 80 ) ), ( 4, ( 210, 176, 132 ) ), ( 30, ( 140, 100, 74 ) ) ):
        s.line( [( 188, 130 + dy ), ( 332, 130 + dy )], k, 10 )
    s.line( [( 60, 200 ), ( 380, 80 )], ( 196, 214, 230 ), 9 )
    s.line( [( 70, 214 ), ( 384, 96 )], ( 130, 158, 188 ), 4 )
    for x, y, r in ( ( 60, 214, 26 ), ( 110, 232, 34 ), ( 24, 238, 30 ) ):
        s.ring( x, y, r, fill=( 176, 208, 214 ) )
    keep( s, "display_kr_window", 1.0 )


def kehr_signs():
    ivory, ochre, red, blue, teal = ( 236, 232, 214 ), ( 236, 160, 72 ), ( 232, 96, 72 ), ( 160, 210, 236 ), ( 120, 216, 208 )

    def chain( d ):
        for i in range( 3 ):
            d.rounded_rectangle( ( 90 + i * 110, 200 - 20 * ( i % 2 ), 230 + i * 110, 300 + 20 * ( i % 2 ) ), 50,
                                 outline=255, width=26 )

    def slide( d ):
        line( d, [( 90, 150 ), ( 420, 380 )], 34 )
        box( d, 160, 110, 260, 196 )
        box( d, 312, 392, 420, 430 )

    def doors( d ):
        for x in ( 100, 216, 332 ):
            d.rounded_rectangle( ( x, 180, x + 80, 400 ), 36, fill=255 )
        line( d, [( 80, 130 ), ( 432, 130 )], 30 )

    def robot( d ):
        box( d, 150, 250, 340, 350 )
        ring( d, 130, 380, 46 )
        line( d, [( 340, 300 ), ( 430, 370 )], 30 )

    def bench( d ):
        line( d, [( 90, 320 ), ( 420, 320 )], 44 )
        line( d, [( 120, 320 ), ( 120, 400 )], 30 )
        line( d, [( 390, 320 ), ( 390, 400 )], 30 )
        for x in ( 180, 256, 332 ):
            line( d, [( x, 250 ), ( x - 16, 200 ), ( x + 8, 130 )], 22 )

    def drop( d ):
        poly( d, [( 256, 90 ), ( 370, 290 ), ( 142, 290 )] )
        disc( d, 256, 300, 114 )

    def bunks( d ):
        for y in ( 180, 320 ):
            box( d, 90, y, 422, y + 34 )
        line( d, [( 90, 120 ), ( 90, 420 )], 28 )
        line( d, [( 422, 120 ), ( 422, 420 )], 28 )

    def chart( d ):
        ring( d, 256, 256, 130 )
        line( d, [( 90, 330 ), ( 420, 190 )], 22 )
        disc( d, 300, 220, 22 )

    def target( d ):
        for r in ( 150, 90 ):
            ring( d, 256, 256, r )
        disc( d, 256, 256, 30 )

    def ringed( d ):
        disc( d, 256, 256, 90 )
        d.ellipse( ( 70, 200, 442, 312 ), outline=255, width=24 )

    def saw( d ):
        ring( d, 256, 256, 110, 30 )
        for i in range( 12 ):
            a = i * math.pi / 6
            line( d, [( 256 + 112 * math.cos( a ), 256 + 112 * math.sin( a ) ),
                      ( 256 + 160 * math.cos( a + 0.18 ), 256 + 160 * math.sin( a + 0.18 ) )], 26 )

    def cups( d ):
        for x in ( 110, 290 ):
            d.pieslice( ( x, 180, x + 112, 340 ), 0, 180, fill=255 )
            line( d, [( x + 56, 220 ), ( x + 40, 170 ), ( x + 66, 120 )], 18 )
        line( d, [( 90, 380 ), ( 422, 380 )], 30 )

    def gate( d ):
        box( d, 110, 130, 170, 420 )
        box( d, 342, 130, 402, 420 )
        box( d, 90, 110, 422, 160 )
        disc( d, 256, 280, 44 )

    for role, draw, k in ( ( "kr_anker", chain, ivory ), ( "kr_rutsche", slide, blue ), ( "kr_gasse", doors, ochre ),
                           ( "kr_hinterhof", robot, red ), ( "kr_bank", bench, ochre ), ( "kr_schmelze", drop, teal ),
                           ( "kr_schlafsaal", bunks, ivory ), ( "kr_karten", chart, teal ), ( "kr_ziel", target, red ),
                           ( "kr_steg", ringed, blue ), ( "kr_saege", saw, ivory ), ( "kr_tee", cups, ochre ),
                           ( "kr_platz", gate, ochre ) ):
        sign( role, draw, k )
        MINE.append( ( "sign_" + role, 0.0 ) )


# ---- the seeding station --------------------------------------------------------------------------------------------

def pulse():
    """A seed's readout: a slow green heartbeat."""
    s = Screen( 320, 140, 32 )
    pts = [( 8, 80 ), ( 80, 80 ), ( 100, 30 ), ( 120, 118 ), ( 140, 80 ), ( 230, 80 ), ( 246, 56 ), ( 262, 80 ), ( 312, 80 )]
    s.line( pts, GREEN, 5 )
    keep( s, "display_ss_pulse", 1.4 )


def genome():
    """The design's table: bars of traits."""
    s = Screen( 512, 250, 0 )
    for i, v in enumerate( ( 0.95, 0.9, 0.5, 0.92, 0.3 ) ):
        y = 30 + i * 42
        s.box( 24, y, 120, y + 20, fill=DIM )
        s.box( 144, y, 144 + 340 * v, y + 20, fill=GREEN if i != 4 else AMBER )
        s.box( 144, y, 484, y + 20, line=CYAN, width=2 )
    keep( s, "display_ss_genome", 1.1 )


def sheet():
    """A design drawing on white: a machine's outline and notes."""
    s = Screen( 260, 200, 0, back=( 224, 230, 228 ) )
    ink = ( 36, 60, 80 )
    s.ring( 90, 90, 34, line=ink, width=4 )
    s.ring( 90, 50, 17, line=ink, width=4 )
    for side in ( -1, 1 ):
        for i in range( 3 ):
            s.line( [( 90 + side * 30, 76 + i * 16 ), ( 90 + side * 66, 60 + i * 28 ), ( 90 + side * 58, 92 + i * 28 )], ink, 4 )
    s.rows( 170, 26, 244, 150, 7, ink )
    s.rows( 20, 166, 244, 190, 2, ink )
    keep( s, "display_ss_sheet", 0.2, corner=2 )


def room():
    """Through the window: the waking room next door in the dark, a bed under its lamps."""
    s = Screen( 1024, 320, 0, back=( 10, 30, 36 ) )
    s.box( 0, 240, 1024, 320, fill=( 20, 54, 58 ) )
    for x in ( 90, 830 ):
        s.box( x, 60, x + 110, 240, fill=( 14, 40, 52 ), line=DIM, width=3 )
        for k in range( 6 ):
            for c in range( 4 ):
                s.box( x + 16 + c * 22, 76 + k * 24, x + 26 + c * 22, 84 + k * 24, fill=GREEN if ( k + c ) % 3 else CYAN )
    s.d.polygon( [( 400 * 2, 0 ), ( 620 * 2, 0 ), ( 720 * 2, 250 * 2 ), ( 300 * 2, 250 * 2 )], fill=( 34, 74, 82 ) )
    s.box( 360, 214, 680, 250, fill=PALE )
    s.ring( 420, 196, 24, fill=( 150, 160, 170 ) )
    s.box( 446, 184, 610, 214, fill=( 120, 130, 144 ) )
    for i in range( 14 ):
        x = 380 + i * 22
        s.line( [( x, 214 ), ( 100 + i * 62, 300 )], ( 66, 190, 120 ) if i % 3 else ( 190, 90, 70 ), 2.5 )
    s.line( [( 512, 0 ), ( 512, 110 ), ( 470, 170 )], DIM, 8 )
    keep( s, "display_ss_room", 0.9, corner=2 )


def folder():
    """The folder on the laboratory computer: experiment nine, not opened."""
    s = Screen( 512, 236, 0 )
    s.d.polygon( [( 40 * 2, 50 * 2 ), ( 170 * 2, 50 * 2 ), ( 200 * 2, 80 * 2 ), ( 40 * 2, 80 * 2 )], fill=AMBER )
    s.box( 40, 72, 250, 200, fill=AMBER )
    s.text( 145, 136, "9", ( 40, 26, 6 ), 76, mid=True )
    s.rows( 280, 66, 480, 190, 5, CYAN )
    keep( s, "display_ss_folder", 1.0 )


def saat_signs():
    ivory, ochre, red, teal, green = ( 236, 232, 214 ), ( 236, 184, 92 ), ( 232, 96, 72 ), ( 120, 216, 208 ), ( 128, 220, 132 )

    def drill( d ):
        line( d, [( 256, 80 ), ( 256, 330 )], 34 )
        poly( d, [( 190, 320 ), ( 322, 320 ), ( 256, 430 )] )
        line( d, [( 120, 400 ), ( 216, 90 ), ( 296, 90 ), ( 392, 400 )], 22 )

    def hoist( d ):
        ring( d, 256, 160, 70 )
        line( d, [( 186, 160 ), ( 186, 290 )], 22 )
        box( d, 120, 290, 252, 400 )
        line( d, [( 90, 420 ), ( 422, 420 )], 26 )

    def seed( d ):
        d.rounded_rectangle( ( 140, 90, 372, 420 ), 50, outline=255, width=26 )
        disc( d, 256, 290, 62 )
        disc( d, 280, 214, 38 )

    def bench( d ):
        line( d, [( 80, 300 ), ( 432, 300 )], 34 )
        line( d, [( 90, 140 ), ( 422, 140 )], 34 )
        for x in ( 150, 256, 362 ):
            ring( d, x, 262, 26, 18 )
        line( d, [( 110, 300 ), ( 110, 420 )], 24 )
        line( d, [( 402, 300 ), ( 402, 420 )], 24 )

    def carousel( d ):
        for i in range( 8 ):
            a = i * math.pi / 4
            disc( d, 256 + 140 * math.cos( a ), 256 + 140 * math.sin( a ), 38 )
        disc( d, 256, 256, 50 )

    def bed( d ):
        line( d, [( 90, 330 ), ( 420, 230 )], 46 )
        disc( d, 388, 190, 36 )
        for x in ( 130, 200, 270 ):
            line( d, [( x, 330 ), ( x - 30, 430 )], 18 )

    def pane( d ):
        d.rectangle( ( 80, 130, 432, 340 ), outline=255, width=28 )
        line( d, [( 256, 130 ), ( 256, 340 )], 20 )
        line( d, [( 100, 400 ), ( 412, 400 )], 30 )

    def dish( d ):
        d.chord( ( 100, 60, 400, 360 ), 40, 220, fill=255 )
        line( d, [( 250, 210 ), ( 340, 110 )], 22 )
        line( d, [( 200, 320 ), ( 200, 430 )], 30 )
        line( d, [( 130, 430 ), ( 280, 430 )], 30 )

    def jets( d ):
        for x, h in ( ( 150, 200 ), ( 256, 90 ), ( 362, 170 ) ):
            poly( d, [( x - 20, 380 ), ( x + 20, 380 ), ( x + 52, h ), ( x - 6, h + 30 )] )
        line( d, [( 80, 410 ), ( 432, 410 )], 30 )

    def wallplan( d ):
        for r in range( 2 ):
            for c in range( 3 ):
                d.rectangle( ( 90 + c * 118, 120 + r * 150, 186 + c * 118, 240 + r * 150 ), outline=255, width=20 )
        line( d, [( 138, 180 ), ( 374, 330 )], 14 )

    def chip( d ):
        box( d, 150, 150, 362, 362 )
        box( d, 210, 210, 302, 302, 0 )
        for i in range( 4 ):
            for a, b in ( ( ( 90, 180 + i * 50 ), ( 150, 180 + i * 50 ) ), ( ( 362, 180 + i * 50 ), ( 422, 180 + i * 50 ) ) ):
                line( d, [a, b], 18 )

    def arm( d ):
        line( d, [( 80, 100 ), ( 432, 100 )], 34 )
        line( d, [( 256, 100 ), ( 340, 230 ), ( 240, 330 )], 30 )
        disc( d, 340, 230, 30 )
        line( d, [( 240, 330 ), ( 190, 400 )], 20 )
        line( d, [( 240, 330 ), ( 290, 410 )], 20 )

    for role, draw, k in ( ( "ss_bohrer", drill, ochre ), ( "ss_foerder", hoist, ochre ), ( "ss_wiegen", seed, green ),
                           ( "ss_werkbank", bench, ivory ), ( "ss_karussell", carousel, teal ), ( "ss_bett", bed, teal ),
                           ( "ss_fenster", pane, ivory ), ( "ss_schuessel", dish, ivory ), ( "ss_fontaene", jets, red ),
                           ( "ss_buero", wallplan, red ), ( "ss_rechner", chip, green ), ( "ss_halle", arm, ivory ) ):
        sign( role, draw, k )
        MINE.append( ( "sign_" + role, 0.0 ) )


def main():
    plaque()
    rows_plan()
    curve()
    wake()
    count()
    archive_signs()
    meter()
    duty()
    ringmap()
    plan()
    window()
    kehr_signs()
    pulse()
    genome()
    sheet()
    room()
    folder()
    saat_signs()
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

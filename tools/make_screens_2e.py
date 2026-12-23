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


# ---- the Mill, rebuilt -----------------------------------------------------------------------------------------------

def motto():
    s = Screen( 640, 130, 0, back=( 40, 30, 22 ) )
    s.box( 6, 6, 634, 124, line=( 214, 166, 86 ), width=4 )
    s.text( 320, 66, "WIR HABEN WEITERGEDACHT", ( 246, 220, 160 ), 38, mid=True )
    keep( s, "display_mu_motto", 0.8, corner=3 )


def lesson():
    """The school's board: sums, a plant drawn with its parts, letters."""
    s = Screen( 640, 250, 0, back=( 24, 46, 40 ) )
    chalk = ( 220, 232, 224 )
    s.text( 30, 30, "7 + 5 = 12", chalk, 40 )
    s.text( 30, 92, "A  B  C  D", chalk, 40 )
    s.rows( 30, 160, 330, 220, 2, chalk )
    s.line( [( 500, 220 ), ( 500, 70 )], chalk, 6 )
    for dx, y in ( ( -60, 150 ), ( 60, 130 ), ( -50, 90 ) ):
        s.ring( 500 + dx / 2, y, 32, 16, line=chalk, width=4 )
    s.ring( 500, 55, 22, line=( 240, 120, 90 ), width=8 )
    s.line( [( 420, 222 ), ( 590, 222 )], chalk, 5 )
    keep( s, "display_mu_lesson", 0.45, corner=3 )


def namelist():
    s = Screen( 250, 160, 0, back=( 226, 220, 204 ) )
    ink = ( 44, 40, 40 )
    s.text( 16, 12, "40 000", ink, 28 )
    s.rows( 16, 54, 232, 150, 6, ink )
    keep( s, "display_mu_list", 0.3, corner=2 )


def muehle_signs():
    def gate( d ):
        for x in ( 110, 290 ):
            box( d, x, 150, x + 112, 410 )
        box( d, 80, 100, 432, 136 )

    def ladle( d ):
        d.pieslice( ( 130, 160, 382, 420 ), 0, 180, fill=255 )
        line( d, [( 130, 290 ), ( 256, 100 ), ( 382, 290 )], 24 )

    def tomato( d ):
        disc( d, 256, 300, 110 )
        for a in ( -0.9, 0.0, 0.9 ):
            line( d, [( 256, 190 ), ( 256 + 90 * math.sin( a ), 190 - 90 * math.cos( a ) )], 34 )

    def tree( d ):
        disc( d, 256, 190, 110 )
        box( d, 236, 280, 276, 360 )
        d.polygon( [( 150, 350 ), ( 362, 350 ), ( 320, 430 ), ( 192, 430 )], fill=255 )

    def washing( d ):
        line( d, [( 80, 150 ), ( 432, 150 )], 20 )
        box( d, 120, 160, 210, 320 )
        d.polygon( [( 270, 160 ), ( 400, 160 ), ( 430, 230 ), ( 385, 240 ), ( 385, 360 ), ( 285, 360 ), ( 285, 240 ),
                    ( 240, 230 )], fill=255 )

    def fire( d ):
        d.polygon( [( 256, 80 ), ( 340, 220 ), ( 390, 190 ), ( 370, 350 ), ( 300, 420 ), ( 200, 420 ), ( 136, 340 ),
                    ( 150, 230 ), ( 200, 260 )], fill=255 )

    def loom( d ):
        for y in ( 150, 360 ):
            box( d, 90, y - 34, 422, y + 34 )
        for x in range( 130, 400, 52 ):
            line( d, [( x, 180 ), ( x, 330 )], 16 )

    def school( d ):
        box( d, 100, 120, 412, 250 )
        box( d, 120, 140, 392, 230, 0 )
        for x in ( 160, 256, 352 ):
            disc( d, x, 320, 34 )
        line( d, [( 110, 400 ), ( 402, 400 )], 30 )

    def sun( d ):
        disc( d, 256, 256, 80 )
        for i in range( 8 ):
            a = i * 0.785
            line( d, [( 256 + 115 * math.cos( a ), 256 + 115 * math.sin( a ) ),
                      ( 256 + 170 * math.cos( a ), 256 + 170 * math.sin( a ) )], 30 )

    def prism( d ):
        d.polygon( [( 256, 130 ), ( 140, 350 ), ( 372, 350 )], outline=255, width=28 )
        line( d, [( 70, 270 ), ( 200, 260 )], 20 )
        for y in ( 200, 260, 320 ):
            line( d, [( 310, 265 ), ( 440, y )], 18 )

    def wall( d ):
        for y in range( 130, 400, 56 ):
            line( d, [( 100, y ), ( 236, y )], 22 )
            line( d, [( 276, y ), ( 412, y )], 22 )

    def chisel( d ):
        line( d, [( 140, 380 ), ( 330, 180 )], 34 )
        box( d, 300, 100, 400, 190 )
        line( d, [( 110, 430 ), ( 300, 430 )], 24 )

    def dock( d ):
        ring( d, 256, 256, 120, 40 )
        for x, y in ( ( 140, 140 ), ( 372, 140 ), ( 140, 372 ), ( 372, 372 ) ):
            disc( d, x, y, 40 )

    signs( ( ( "mu_tor", gate, OCHRE ), ( "mu_messe", ladle, IVORY ), ( "mu_beete", tomato, CORAL ),
             ( "mu_baum", tree, LIME ), ( "mu_leinen", washing, BLUE ), ( "mu_brand", fire, CORAL ),
             ( "mu_weberei", loom, TEAL ), ( "mu_schule", school, IVORY ), ( "mu_sonne", sun, OCHRE ),
             ( "mu_leiter", prism, TEAL ), ( "mu_namen", wall, IVORY ), ( "mu_gravur", chisel, OCHRE ),
             ( "mu_andock", dock, CORAL ) ) )


def muehle2():
    motto()
    lesson()
    namelist()
    muehle_signs()


# ---- Skerra ----------------------------------------------------------------------------------------------------------

def wave():
    """The listening post's spectrum: hiss, and in it one voice."""
    s = Screen( 640, 200, 0, back=( 8, 22, 20 ) )
    rng = random.Random( 15 )
    pts = [( 8 + i * 6, 150 - rng.random() * 34 - ( 90 if 58 <= i <= 62 else 0 ) ) for i in range( 105 )]
    s.line( pts, ( 96, 236, 170 ), 4 )
    s.line( [( 8, 172 ), ( 632, 172 )], DIM, 4 )
    s.box( 348, 24, 392, 176, line=AMBER, width=4 )
    keep( s, "display_sk_wave", 1.2 )


def dossier():
    """A file leaf: a name, a photograph, lines, one of them struck."""
    s = Screen( 320, 210, 0, back=( 226, 214, 182 ) )
    ink = ( 52, 44, 38 )
    s.box( 20, 22, 100, 122, line=ink, width=4 )
    s.ring( 60, 58, 20, fill=ink )
    s.box( 36, 84, 84, 120, fill=ink, r=14 )
    s.rows( 120, 30, 300, 120, 4, ink )
    s.rows( 20, 140, 300, 196, 2, ink )
    s.line( [( 24, 150 ), ( 292, 150 )], ( 170, 50, 40 ), 7 )
    keep( s, "display_sk_file", 0.35, corner=2 )


def plan():
    """The operation on one sheet: the worlds as rings, the lines from one desk."""
    s = Screen( 640, 350, 0, back=( 20, 26, 40 ) )
    pts = [( 90, 80 ), ( 210, 260 ), ( 320, 70 ), ( 440, 280 ), ( 560, 110 ), ( 130, 290 ), ( 520, 280 )]
    for x, y in pts:
        s.line( [( 320, 180 ), ( x, y )], ( 110, 150, 200 ), 3 )
        s.ring( x, y, 24, line=PALE, width=5 )
    s.ring( 320, 180, 34, fill=( 210, 150, 70 ) )
    keep( s, "display_sk_plan", 0.8, corner=4 )


def skerra_signs():
    def lander( d ):
        d.rounded_rectangle( ( 130, 170, 382, 300 ), 50, fill=255 )
        for x, dx in ( ( 170, -60 ), ( 342, 60 ) ):
            line( d, [( x, 290 ), ( x + dx, 400 )], 26 )

    def antenna( d ):
        line( d, [( 256, 80 ), ( 256, 420 )], 24 )
        for x in ( 90, 422 ):
            line( d, [( 256, 110 ), ( x, 420 )], 14 )

    def ridge( d ):
        d.polygon( [( 70, 410 ), ( 160, 130 ), ( 236, 410 )], fill=255 )
        d.polygon( [( 276, 410 ), ( 352, 100 ), ( 442, 410 )], fill=255 )

    def mast( d ):
        d.polygon( [( 256, 70 ), ( 290, 420 ), ( 222, 420 )], fill=255 )
        for y, w in ( ( 170, 90 ), ( 250, 130 ), ( 330, 170 ) ):
            line( d, [( 256 - w, y ), ( 256 + w, y )], 18 )

    def fence( d ):
        for x in range( 110, 420, 76 ):
            box( d, x, 150, x + 36, 400 )
        line( d, [( 80, 220 ), ( 432, 220 )], 20 )

    def cage( d ):
        for x in ( 130, 214, 298, 382 ):
            line( d, [( x, 120 ), ( x, 400 )], 18 )
        for y in ( 120, 400 ):
            line( d, [( 120, y ), ( 392, y )], 22 )

    def ear( d ):
        d.pieslice( ( 90, 40, 422, 372 ), 45, 225, fill=255 )
        line( d, [( 210, 250 ), ( 340, 130 )], 18 )
        disc( d, 352, 118, 26 )
        box( d, 180, 370, 300, 430 )

    def phones( d ):
        d.arc( ( 110, 100, 402, 420 ), 180, 360, fill=255, width=34 )
        for x in ( 90, 350 ):
            d.rounded_rectangle( ( x, 250, x + 72, 380 ), 26, fill=255 )

    def reels( d ):
        for x in ( 160, 352 ):
            ring( d, x, 220, 82, 30 )
            disc( d, x, 220, 24 )
        line( d, [( 160, 340 ), ( 352, 340 )], 20 )

    def files( d ):
        d.polygon( [( 100, 140 ), ( 230, 140 ), ( 260, 180 ), ( 412, 180 ), ( 412, 390 ), ( 100, 390 )], fill=255 )

    def burn( d ):
        d.polygon( [( 256, 80 ), ( 340, 220 ), ( 380, 190 ), ( 360, 320 ), ( 290, 360 ), ( 210, 360 ), ( 150, 300 ),
                    ( 170, 220 ), ( 210, 240 )], fill=255 )
        box( d, 110, 390, 402, 430 )

    def key( d ):
        ring( d, 180, 180, 62, 34 )
        line( d, [( 225, 225 ), ( 400, 400 )], 34 )
        line( d, [( 340, 340 ), ( 390, 290 )], 30 )

    def shelter( d ):
        d.arc( ( 90, 110, 422, 440 ), 180, 360, fill=255, width=40 )
        box( d, 170, 340, 342, 372 )
        for x in ( 200, 300 ):
            box( d, x, 370, x + 16, 420 )

    signs( ( ( "sk_lande", lander, IVORY ), ( "sk_anker", antenna, BLUE ), ( "sk_grat", ridge, TEAL ),
             ( "sk_mastfeld", mast, LIME ), ( "sk_zaun", fence, IVORY ), ( "sk_kiste", cage, OCHRE ),
             ( "sk_ohr", ear, BLUE ), ( "sk_horcher", phones, TEAL ), ( "sk_baender", reels, OCHRE ),
             ( "sk_akten", files, IVORY ), ( "sk_ofen", burn, CORAL ), ( "sk_zimmer", key, OCHRE ),
             ( "sk_halle", shelter, TEAL ) ) )


def skerra():
    wave()
    dossier()
    plan()
    skerra_signs()


# ---- Sund in the dark ------------------------------------------------------------------------------------------------

def number():
    """The number board at the battery counter and the medical window: now served."""
    s = Screen( 320, 220, 0 )
    s.text( 160, 44, "Nummer", PALE, 40, mid=True )
    s.text( 160, 140, "4.112", AMBER, 88, mid=True )
    keep( s, "display_s2_number", 1.1 )


def banner():
    """Painted on a sheet over the barricade."""
    s = Screen( 640, 140, 0, back=( 214, 204, 176 ) )
    s.text( 320, 72, "UNSER LICHT", ( 120, 34, 30 ), 76, mid=True )
    keep( s, "display_s2_banner", 0.35, corner=2 )


def lots():
    """The hundred and one: a list of names by number, drawn so far marked."""
    s = Screen( 640, 240, 0, back=( 226, 220, 204 ) )
    ink = ( 44, 40, 40 )
    rng = random.Random( 101 )
    for i in range( 101 ):
        x, y = 16 + ( i % 17 ) * 36.5, 18 + ( i // 17 ) * 36
        s.box( x, y, x + 28, y + 22, fill=( 176, 60, 44 ) if rng.random() < 0.16 else None, line=ink, width=2 )
    keep( s, "display_s2_lots", 0.4, corner=3 )


def dark_signs():
    def crank( d ):
        ring( d, 220, 270, 110, 34 )
        line( d, [( 220, 270 ), ( 370, 270 ), ( 370, 150 ), ( 430, 150 )], 28 )

    def cell( d ):
        d.rounded_rectangle( ( 170, 130, 342, 420 ), 24, outline=255, width=28 )
        box( d, 222, 90, 290, 130 )
        d.polygon( [( 280, 180 ), ( 210, 300 ), ( 260, 300 ), ( 232, 380 ), ( 310, 250 ), ( 260, 250 )], fill=255 )

    def stall( d ):
        for y0, y1 in ( ( 150, 330 ), ):
            line( d, [( 90, y1 ), ( 420, y0 )], 40 )
            line( d, [( 90, y0 ), ( 420, y1 )], 40 )
        line( d, [( 70, 400 ), ( 442, 400 )], 30 )

    def bulb( d ):
        disc( d, 256, 210, 110 )
        box( d, 214, 300, 298, 390 )
        line( d, [( 214, 420 ), ( 298, 420 )], 18 )

    def bulb_off( d ):
        ring( d, 256, 210, 100, 24 )
        box( d, 214, 300, 298, 390 )
        line( d, [( 110, 90 ), ( 402, 420 )], 34 )

    def soup( d ):
        d.pieslice( ( 116, 150, 396, 420 ), 0, 180, fill=255 )
        line( d, [( 80, 285 ), ( 432, 285 )], 32 )
        for x in ( 196, 256, 316 ):
            line( d, [( x, 110 ), ( x + 20, 160 ), ( x, 210 )], 20 )

    def cross( d ):
        box( d, 210, 90, 302, 422 )
        box( d, 90, 210, 422, 302 )

    def queue( d ):
        for x in ( 110, 210, 310, 410 ):
            disc( d, x, 190, 36 )
            d.rounded_rectangle( ( x - 40, 240, x + 40, 380 ), 30, fill=255 )

    def drum_( d ):
        ring( d, 256, 256, 140, 30 )
        for i in range( 4 ):
            a = i * 0.785
            line( d, [( 256 - 140 * math.cos( a ), 256 - 140 * math.sin( a ) ),
                      ( 256 + 140 * math.cos( a ), 256 + 140 * math.sin( a ) )], 14 )

    def vote( d ):
        box( d, 120, 270, 392, 420 )
        box( d, 190, 270, 322, 300, 0 )
        d.polygon( [( 210, 90 ), ( 330, 130 ), ( 286, 270 ), ( 200, 250 )], fill=255 )

    def coil( d ):
        for x in ( 140, 256, 372 ):
            box( d, x - 34, 220, x + 34, 420 )
            for y in ( 110, 146, 182 ):
                line( d, [( x - 30, y ), ( x + 30, y )], 18 )

    def breaker( d ):
        disc( d, 150, 370, 36 )
        disc( d, 362, 370, 36 )
        line( d, [( 150, 370 ), ( 340, 130 )], 34 )

    def probe( d ):
        d.arc( ( 110, 90, 402, 420 ), 180, 360, fill=255, width=40 )
        for x in ( 130, 382 ):
            box( d, x - 20, 250, x + 20, 430 )
        for y in ( 270, 330, 390 ):
            line( d, [( 180, y ), ( 332, y )], 14 )

    signs( ( ( "s2_kurbel", crank, OCHRE ), ( "s2_ausgabe", cell, OCHRE ), ( "s2_barrikade", stall, CORAL ),
             ( "s2_hell", bulb, BLUE ), ( "s2_dunkel", bulb_off, OCHRE ), ( "s2_suppe", soup, IVORY ),
             ( "s2_lazarett", cross, LIME ), ( "s2_schlange", queue, IVORY ), ( "s2_los", drum_, OCHRE ),
             ( "s2_wahl", vote, IVORY ), ( "s2_trafo", coil, TEAL ), ( "s2_schalt", breaker, BLUE ),
             ( "s2_pruef", probe, CORAL ) ) )


def sund2():
    number()
    banner()
    lots()
    dark_signs()


PLACES = [lohe, muehle2, skerra, sund2]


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

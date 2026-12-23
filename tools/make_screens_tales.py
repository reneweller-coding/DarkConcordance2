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


# ---- Brandt -----------------------------------------------------------------------------------------------------------

def brandt():
    s = Screen( 384, 96, 0, back=( 16, 20, 14 ) )
    s.text( 192, 48, "23:40  HANSEPLATZ", AMBER, 34, mid=True )
    keep( s, "display_bt_tram", 0.9 )
    s = Screen( 384, 272, 0, back=( 214, 210, 196 ) )
    ink = ( 66, 58, 48 )
    s.text( 192, 40, "BRANDT", ink, 44, mid=True )
    s.box( 40, 70, 344, 76, fill=ink )
    s.rows( 40, 100, 344, 220, 5, ink )
    s.ring( 192, 244, 16, line=( 150, 40, 40 ), width=4 )
    keep( s, "display_bt_plaque", 0.2, corner=3 )
    s = Screen( 320, 128, 0, back=( 8, 20, 12 ) )
    s.line( [( 10, 64 ), ( 130, 64 ), ( 145, 40 ), ( 160, 90 ), ( 175, 64 ), ( 310, 64 )], GREEN, 4 )
    keep( s, "display_bt_mind", 1.2 )
    s = Screen( 192, 128, 0 )
    s.rows( 12, 12, 180, 116, 6, CYAN )
    keep( s, "display_bt_reader", 0.6 )
    s = Screen( 192, 268, 0, back=( 206, 224, 228 ) )
    ink = ( 30, 66, 78 )
    s.box( 18, 18, 120, 34, fill=ink )
    s.rows( 18, 56, 174, 200, 8, ink )
    s.box( 18, 214, 174, 216, fill=ink )
    s.ring( 140, 238, 18, line=( 150, 40, 60 ), width=4 )
    keep( s, "display_bt_page", 0.8 )
    marks( "bt_waldrand", BRASS, ( "e", ( 160, 80, 352, 272 ) ), ( "l", [( 256, 260 ), ( 256, 430 )], 38 ), ( "l", [( 256, 340 ), ( 330, 280 )], 24 ) )
    marks( "bt_schatten", LEAF, ( "p", [( 80, 180 ), ( 432, 180 ), ( 360, 270 ), ( 152, 270 )] ), ( "l", [( 170, 270 ), ( 150, 420 )], 18 ), ( "l", [( 256, 270 ), ( 256, 390 )], 18 ), ( "l", [( 342, 270 ), ( 362, 420 )], 18 ) )
    marks( "bt_brunnen", ICE, ( "e", ( 120, 250, 392, 420 ), 36 ), ( "l", [( 140, 300 ), ( 140, 120 ), ( 372, 120 ), ( 372, 300 )], 26 ), ( "e", ( 224, 180, 288, 244 ) ) )
    marks( "bt_trambahn", AMBER, ( "r", ( 90, 150, 422, 340 ), 30 ), ( "e", ( 130, 340, 200, 410 ) ), ( "e", ( 312, 340, 382, 410 ) ), ( "l", [( 110, 225 ), ( 402, 225 )], 20 ), ( "l", [( 256, 150 ), ( 300, 80 )], 16 ) )
    marks( "bt_laden", ROSE, ( "r", ( 110, 170, 402, 400 ), 28 ), ( "p", [( 80, 170 ), ( 130, 100 ), ( 382, 100 ), ( 432, 170 )] ), ( "e", ( 210, 230, 300, 320 ) ) )
    marks( "bt_platz", CREAM, ( "r", ( 180, 110, 332, 400 ), 30 ), ( "e", ( 224, 140, 288, 204 ), 18 ), ( "l", [( 210, 270 ), ( 302, 270 )], 18 ), ( "l", [( 210, 330 ), ( 302, 330 )], 18 ) )
    marks( "bt_modell", CREAM, ( "r", ( 90, 280, 170, 400 ) ), ( "r", ( 216, 190, 296, 400 ) ), ( "r", ( 342, 250, 422, 400 ) ), ( "p", [( 216, 190 ), ( 256, 110 ), ( 296, 190 )] ) )
    marks( "bt_stadtki", LEAF, ( "r", ( 130, 130, 382, 382 ), 28 ), ( "l", [( 160, 256 ), ( 222, 256 ), ( 244, 200 ), ( 272, 312 ), ( 292, 256 ), ( 352, 256 )], 18 ) )
    marks( "bt_lesen", BRASS, ( "l", [( 256, 160 ), ( 256, 390 )], 22 ), ( "l", [( 256, 160 ), ( 100, 130 ), ( 100, 360 ), ( 256, 390 ), ( 412, 360 ), ( 412, 130 ), ( 256, 160 )], 24 ) )
    marks( "bt_wand", CREAM, *[( "r", ( 100 + 115 * i, 120 + 110 * j, 180 + 115 * i, 200 + 110 * j ), 16 ) for i in range( 3 ) for j in range( 3 )] )
    marks( "bt_regale", ICE, ( "r", ( 90, 100, 170, 412 ), 22 ), ( "r", ( 190, 100, 270, 412 ), 22 ), ( "r", ( 342, 100, 422, 412 ), 22 ), ( "e", ( 290, 220, 330, 260 ) ) )
    marks( "bt_akte", ROSE, ( "p", [( 140, 100 ), ( 310, 100 ), ( 390, 180 ), ( 390, 420 ), ( 140, 420 )] ), )
    marks( "bt_halle", RED, ( "e", ( 110, 90, 402, 180 ), 26 ), ( "l", [( 110, 135 ), ( 110, 370 )], 26 ), ( "l", [( 402, 135 ), ( 402, 370 )], 26 ), ( "e", ( 110, 325, 402, 415 ), 26 ), ( "l", [( 110, 250 ), ( 402, 250 )], 18 ) )


# ---- Hedda's night shift ----------------------------------------------------------------------------------------------

def hedda():
    s = Screen( 580, 180, 0, back=( 34, 46, 34 ) )
    chalk = ( 224, 228, 204 )
    s.text( 20, 10, "NACHT  GANG BROCK", chalk, 30 )
    for i in range( 2 ):
        for j in range( 6 ):
            x, y = 20 + i * 280, 54 + j * 20
            s.box( x, y, x + 12, y + 12, line=chalk, width=2 )
            s.box( x + 24, y + 3, x + 24 + 90 + ( i * 31 + j * 47 ) % 110, y + 10, fill=chalk )
    s.text( 470, 148, "+1", AMBER, 30 )
    keep( s, "display_th_shift", 0.3, corner=3 )
    s = Screen( 192, 136, 0, back=( 226, 218, 190 ) )
    ink = ( 76, 68, 56 )
    s.rows( 14, 14, 178, 122, 7, ink )
    keep( s, "display_th_song", 0.15, corner=2 )
    marks( "th_spind", BRASS, ( "l", [( 180, 110 ), ( 180, 300 ), ( 256, 390 ), ( 332, 300 ), ( 332, 110 )], 40 ), ( "l", [( 180, 250 ), ( 332, 250 )], 26 ) )
    marks( "th_tafel", CREAM, ( "r", ( 90, 110, 422, 390 ), 26 ), ( "l", [( 130, 180 ), ( 380, 180 )], 20 ), ( "l", [( 130, 250 ), ( 340, 250 )], 20 ), ( "l", [( 130, 320 ), ( 360, 320 )], 20 ) )
    marks( "th_duft", BRASS, ( "r", ( 80, 200, 432, 390 ), 26 ), ( "l", [( 170, 160 ), ( 190, 110 )], 20 ), ( "l", [( 256, 160 ), ( 276, 100 )], 20 ), ( "l", [( 342, 160 ), ( 362, 110 )], 20 ) )
    marks( "th_lader", AMBER, ( "r", ( 80, 220, 300, 330 ) ), ( "r", ( 310, 260, 440, 330 ) ), ( "e", ( 100, 320, 190, 410 ) ), ( "e", ( 320, 320, 410, 410 ) ), ( "r", ( 90, 130, 180, 220 ), 22 ) )
    marks( "th_diebe", RED, ( "r", ( 100, 110, 412, 400 ), 28 ), ( "l", [( 190, 190 ), ( 322, 190 ), ( 322, 320 ), ( 190, 320 ), ( 190, 190 )], 16 ), ( "l", [( 322, 190 ), ( 420, 90 )], 22 ) )
    marks( "th_winde", AMBER, ( "e", ( 130, 130, 382, 382 ), 50 ), ( "e", ( 226, 226, 286, 286 ) ), ( "l", [( 382, 256 ), ( 440, 330 ), ( 420, 430 )], 22 ) )
    marks( "th_huette", RED, ( "p", [( 90, 220 ), ( 256, 110 ), ( 422, 220 )] ), ( "r", ( 130, 220, 382, 400 ), 28 ), ( "r", ( 226, 300, 286, 400 ) ) )
    marks( "th_gleis", RED, ( "l", [( 120, 420 ), ( 200, 90 )], 30 ), ( "l", [( 330, 420 ), ( 300, 250 ), ( 390, 90 )], 30 ), ( "l", [( 140, 340 ), ( 310, 340 )], 22 ), ( "l", [( 170, 210 ), ( 300, 210 )], 22 ) )
    marks( "th_lied", CREAM, ( "e", ( 130, 300, 230, 390 ) ), ( "l", [( 218, 340 ), ( 218, 120 ), ( 360, 90 ), ( 360, 300 )], 26 ), ( "e", ( 272, 270, 372, 360 ) ) )
    marks( "th_fuss", AMBER, ( "e", ( 90, 90, 422, 422 ), 26 ), ( "r", ( 170, 170, 230, 230 ) ), ( "r", ( 282, 170, 342, 230 ) ), ( "r", ( 170, 282, 230, 342 ) ), ( "r", ( 282, 282, 342, 342 ) ) )


# ---- Kasimir's last night ---------------------------------------------------------------------------------------------

def kasimir():
    s = Screen( 320, 160, 0, back=( 6, 10, 30 ) )
    rng = random.Random( 19 )
    for _ in range( 120 ):
        s.ring( rng.uniform( 8, 312 ), rng.uniform( 8, 152 ), 1, fill=PALE )
    s.ring( 250, 120, 60, line=CYAN, width=3 )
    keep( s, "display_tk_letter", 0.5 )
    s = Screen( 320, 264, 0 )
    s.text( 18, 14, "THAL, K.", PALE, 34 )
    s.rows( 18, 70, 300, 190, 6, CYAN )
    s.box( 18, 204, 302, 246, fill=RED )
    s.text( 160, 225, "!  DEFEKT  !", PALE, 26, mid=True )
    keep( s, "display_tk_record", 0.9 )
    s = Screen( 320, 264, 0 )
    s.rows( 18, 18, 300, 246, 11, DIM )
    keep( s, "display_tk_rows", 0.6 )
    s = Screen( 248, 148, 0 )
    s.ring( 124, 74, 52, line=CYAN, width=3 )
    s.ring( 124, 74, 30, line=PALE, width=3 )
    s.line( [( 20, 74 ), ( 94, 74 )], AMBER, 3 )
    s.line( [( 154, 74 ), ( 228, 74 )], AMBER, 3 )
    keep( s, "display_tk_reset", 0.9 )
    s = Screen( 480, 272, 40 )
    for r in ( 40, 80, 120 ):
        s.ring( 180, 140, r, line=DIM, width=2 )
    s.line( [( 20, 240 ), ( 180, 140 ), ( 330, 90 )], AMBER, 3 )
    s.ring( 330, 90, 12, line=RED, width=4 )
    s.text( 350, 60, "GUTE HOFFNUNG", PALE, 18 )
    keep( s, "display_tk_plot", 0.8 )
    s = Screen( 320, 56, 0, back=( 130, 30, 26 ) )
    s.text( 140, 28, "BEIBOOTE", PALE, 30, mid=True )
    s.line( [( 244, 28 ), ( 296, 28 ), ( 276, 14 ), ( 296, 28 ), ( 276, 42 )], PALE, 5 )
    keep( s, "display_tk_boats", 0.8 )
    marks( "tk_kabine", CREAM, ( "r", ( 90, 170, 422, 360 ), 24 ), ( "l", [( 90, 170 ), ( 256, 280 ), ( 422, 170 )], 22 ) )
    marks( "tk_waffen", RED, ( "l", [( 80, 280 ), ( 432, 280 )], 30 ), ( "r", ( 180, 210, 310, 245 ) ), ( "p", [( 120, 280 ), ( 170, 280 ), ( 130, 380 ), ( 90, 360 )] ) )
    marks( "tk_akte", ICE, ( "r", ( 120, 90, 392, 420 ), 26 ), ( "l", [( 170, 180 ), ( 340, 180 )], 22 ), ( "l", [( 170, 250 ), ( 340, 250 )], 22 ), ( "e", ( 280, 310, 350, 380 ) ) )
    marks( "tk_ruecksetz", RED, ( "l", [( 390, 190 ), ( 330, 110 ), ( 220, 90 ), ( 130, 150 ), ( 100, 260 ), ( 150, 370 ), ( 270, 420 ), ( 380, 360 )], 36 ), ( "p", [( 440, 130 ), ( 440, 260 ), ( 330, 210 )] ) )
    marks( "tk_messe", BRASS, ( "r", ( 160, 210, 310, 380 ), 28 ), ( "e", ( 290, 230, 370, 320 ), 22 ), ( "l", [( 200, 160 ), ( 215, 100 )], 18 ), ( "l", [( 265, 160 ), ( 280, 100 )], 18 ) )
    marks( "tk_ausguck", ICE, ( "e", ( 120, 120, 392, 392 ), 30 ), ( "l", [( 256, 80 ), ( 256, 432 )], 14 ), ( "l", [( 80, 256 ), ( 432, 256 )], 14 ) )
    marks( "tk_anzug", CREAM, ( "e", ( 190, 80, 322, 212 ), 30 ), ( "p", [( 140, 420 ), ( 170, 240 ), ( 342, 240 ), ( 372, 420 )] ) )
    marks( "tk_abschrift", ICE, ( "r", ( 130, 120, 382, 200 ), 22 ), ( "r", ( 130, 220, 382, 300 ), 22 ), ( "r", ( 130, 320, 382, 400 ), 22 ), ( "e", ( 236, 240, 276, 280 ) ) )
    marks( "tk_boote", AMBER, ( "p", [( 90, 280 ), ( 160, 200 ), ( 330, 200 ), ( 440, 270 ), ( 330, 330 ), ( 160, 330 )] ), ( "l", [( 150, 390 ), ( 370, 390 )], 24 ) )
    marks( "tk_hangar", RED, ( "e", ( 80, 80, 432, 432 ), 24 ), ( "p", [( 256, 130 ), ( 340, 350 ), ( 256, 300 ), ( 172, 350 )] ) )


# ---- LOTSE's night ----------------------------------------------------------------------------------------------------

def lotse_night():
    s = Screen( 830, 246, 40 )
    rng = random.Random( 5 )
    s.ring( 415, 420, 330, line=PALE, width=6 )
    for i in range( 14 ):
        a = math.radians( 236 + i * 5.2 )
        s.line( [( 415 + 330 * math.cos( a ), 420 + 330 * math.sin( a ) ), ( 415 + 368 * math.cos( a ), 420 + 368 * math.sin( a ) )], CYAN, 5 )
    for a, b in ( ( ( 0, 40 ), ( 190, 100 ) ), ( ( 830, 30 ), ( 660, 130 ) ), ( ( 20, 226 ), ( 180, 130 ) ), ( ( 500, 0 ), ( 450, 80 ) ) ):
        s.line( [a, b], AMBER, 3 )
    for _ in range( 90 ):
        s.ring( rng.uniform( 20, 810 ), rng.uniform( 16, 200 ), 3, fill=rng.choice( ( CYAN, PALE, AMBER, GREEN ) ) )
    s.ring( 640, 90, 26, line=RED, width=3 )
    s.text( 596, 120, "SCHLEPPER 7", PALE, 16 )
    s.text( 24, 12, "23:41", PALE, 26 )
    keep( s, "display_tl_harbour", 0.9 )
    s = Screen( 250, 170, 0, back=( 16, 8, 26 ) )
    s.rows( 16, 18, 234, 90, 4, ( 186, 150, 240 ) )
    s.text( 125, 130, "BITTE UM SCHUTZ", PALE, 22, mid=True )
    keep( s, "display_tl_order", 0.9 )
    s = Screen( 190, 200, 0, back=( 214, 224, 228 ) )
    ink = ( 40, 60, 76 )
    s.box( 16, 14, 174, 30, fill=ink )
    s.rows( 16, 50, 174, 160, 6, ink )
    s.box( 16, 176, 100, 180, fill=ink )
    keep( s, "display_tl_request", 0.4, corner=2 )
    s = Screen( 368, 216, 0, back=( 6, 24, 18 ) )
    s.text( 24, 20, "PRÜFUNG 1", GREEN, 28 )
    s.box( 24, 100, 344, 140, line=GREEN, width=3 )
    s.box( 30, 106, 30 + 28, 134, fill=GREEN )
    s.text( 184, 176, "9 %", PALE, 44, mid=True )
    keep( s, "display_tl_exam", 0.9 )
    s = Screen( 160, 72, 0 )
    s.bars( 10, 10, 150, 62, 9, CYAN, AMBER )
    keep( s, "display_tl_small", 0.8 )
    marks( "tl_kern", ICE, ( "e", ( 130, 130, 382, 382 ), 28 ), ( "e", ( 216, 216, 296, 296 ) ), ( "l", [( 256, 60 ), ( 256, 130 )], 22 ), ( "l", [( 256, 382 ), ( 256, 452 )], 22 ), ( "l", [( 60, 256 ), ( 130, 256 )], 22 ), ( "l", [( 382, 256 ), ( 452, 256 )], 22 ) )
    marks( "tl_leitung", ICE, ( "r", ( 80, 130, 432, 330 ), 24 ), ( "l", [( 120, 290 ), ( 220, 190 ), ( 290, 250 ), ( 390, 170 )], 18 ), ( "l", [( 200, 400 ), ( 312, 400 )], 28 ) )
    marks( "tl_spinnen", AMBER, ( "e", ( 190, 190, 322, 322 ) ), ( "l", [( 90, 130 ), ( 150, 110 ), ( 220, 220 )], 24 ), ( "l", [( 422, 130 ), ( 362, 110 ), ( 292, 220 )], 24 ), ( "l", [( 70, 330 ), ( 130, 250 ), ( 200, 260 )], 24 ), ( "l", [( 442, 330 ), ( 382, 250 ), ( 312, 260 )], 24 ), ( "l", [( 130, 440 ), ( 160, 340 ), ( 220, 300 )], 24 ), ( "l", [( 382, 440 ), ( 352, 340 ), ( 292, 300 )], 24 ) )
    marks( "tl_platz", ROSE, ( "l", [( 70, 110 ), ( 256, 180 ), ( 442, 110 )], 16 ), ( "e", ( 110, 180, 200, 300 ) ), ( "e", ( 211, 220, 301, 340 ) ), ( "e", ( 312, 180, 402, 300 ) ) )
    marks( "tl_fenster", BRASS, ( "e", ( 236, 140, 276, 180 ) ), *[( "l", [( 256 + 70 * math.cos( i * math.pi / 4 ), 160 + 70 * math.sin( i * math.pi / 4 ) ), ( 256 + 130 * math.cos( i * math.pi / 4 ), 160 + 130 * math.sin( i * math.pi / 4 ) )], 18 ) for i in range( 8 )], ( "r", ( 90, 370, 422, 420 ) ) )
    marks( "tl_hof", AMBER, ( "l", [( 100, 430 ), ( 100, 100 ), ( 412, 100 ), ( 412, 430 )], 30 ), ( "l", [( 256, 100 ), ( 256, 260 )], 16 ), ( "r", ( 180, 260, 332, 350 ) ) )
    marks( "tl_schacht", ROSE, ( "l", [( 180, 90 ), ( 210, 260 ), ( 180, 430 )], 30 ), ( "l", [( 256, 90 ), ( 256, 430 )], 30 ), ( "l", [( 332, 90 ), ( 302, 260 ), ( 332, 430 )], 30 ), ( "r", ( 140, 236, 372, 284 ) ) )
    marks( "tl_ablage", LEAF, ( "e", ( 90, 180, 250, 340 ), 24 ), ( "e", ( 262, 180, 422, 340 ), 24 ), ( "e", ( 150, 240, 190, 280 ) ), ( "e", ( 322, 240, 362, 280 ) ), ( "l", [( 170, 340 ), ( 342, 340 )], 18 ) )
    marks( "tl_pruefung", CREAM, ( "r", ( 110, 110, 402, 320 ), 26 ), ( "l", [( 180, 215 ), ( 240, 270 ), ( 340, 160 )], 26 ), ( "l", [( 200, 400 ), ( 312, 400 )], 28 ) )
    marks( "tl_stand", RED, ( "p", [( 50, 256 ), ( 160, 160 ), ( 256, 130 ), ( 352, 160 ), ( 462, 256 ), ( 352, 352 ), ( 256, 382 ), ( 160, 352 )] ), )


def main():
    gift()
    brandt()
    hedda()
    kasimir()
    lotse_night()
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

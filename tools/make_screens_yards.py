"""The door signs of the yards and hulls (the warehouse district, the mirror field, the founders' fleet, the
breakers' field), drawn with make_screens.py's tools (no picture model). Only its own entries in decals.txt are touched.

Usage: python tools/make_screens_yards.py
"""
import math
import os

from PIL import Image

from make_screens import DECALS, sign

MINE = []

IVORY, OCHRE, RED, BLUE, GREEN = ( 232, 226, 204 ), ( 232, 184, 84 ), ( 222, 92, 70 ), ( 130, 190, 224 ), ( 140, 204, 150 )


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


def poly( d, pts ):
    d.polygon( pts, fill=255 )


def spokes( d, x, y, r0, r1, n, w=24 ):
    for i in range( n ):
        a = 2.0 * math.pi * i / n
        line( d, [( x + r0 * math.cos( a ), y + r0 * math.sin( a ) ), ( x + r1 * math.cos( a ), y + r1 * math.sin( a ) )], w )


def add( rows ):
    for role, draw, k in rows:
        sign( role, draw, k )
        MINE.append( "sign_" + role )


def speicher():
    def tally( d ):
        for x in ( 130, 200, 270, 340 ):
            line( d, [( x, 130 ), ( x, 380 )], 34 )
        line( d, [( 90, 340 ), ( 400, 170 )], 34 )

    def harness( d ):
        line( d, [( 170, 90 ), ( 300, 300 ), ( 200, 420 )] )
        line( d, [( 342, 90 ), ( 212, 300 ), ( 312, 420 )] )
        disc( d, 256, 232, 52, 26 )

    def lane( d ):
        for y in ( 110, 210, 310 ):
            box( d, 70, y, 200, y + 82 )
            box( d, 312, y, 442, y + 82 )

    def tipped( d ):
        poly( d, [( 90, 190 ), ( 330, 120 ), ( 372, 260 ), ( 132, 330 )] )
        for x, y in ( ( 290, 390 ), ( 370, 370 ), ( 410, 420 ), ( 210, 410 ) ):
            disc( d, x, y, 30 )

    def cabin( d ):
        poly( d, [( 90, 220 ), ( 256, 110 ), ( 422, 220 )] )
        box( d, 120, 210, 392, 420, 30 )
        box( d, 190, 270, 322, 340 )

    def trolley( d ):
        line( d, [( 70, 120 ), ( 442, 120 )], 36 )
        box( d, 200, 120, 312, 180 )
        line( d, [( 220, 180 ), ( 220, 290 )], 18 )
        line( d, [( 292, 180 ), ( 292, 290 )], 18 )
        box( d, 140, 290, 372, 410 )

    def winch( d ):
        disc( d, 230, 240, 130, 36 )
        disc( d, 230, 240, 46 )
        line( d, [( 360, 240 ), ( 360, 430 )], 20 )
        d.arc( ( 310, 390, 370, 450 ), 0, 180, fill=255, width=20 )

    def cage( d ):
        box( d, 100, 130, 412, 400, 26 )
        for x in ( 170, 240, 310 ):
            line( d, [( x, 130 ), ( x, 400 )], 18 )
        disc( d, 368, 264, 34 )

    def frost( d ):
        spokes( d, 256, 256, 0, 180, 6, 30 )
        disc( d, 256, 256, 60 )

    def scales( d ):
        disc( d, 256, 220, 130, 36 )
        line( d, [( 256, 220 ), ( 330, 150 )], 26 )
        box( d, 120, 380, 392, 430 )

    def net( d ):
        pts = [( 256, 100 ), ( 400, 190 ), ( 370, 390 ), ( 142, 390 ), ( 112, 190 )]
        for p in pts:
            line( d, [( 256, 256 ), p], 20 )
            disc( d, p[0], p[1], 34 )
        disc( d, 256, 256, 64 )

    def rail( d ):
        line( d, [( 180, 430 ), ( 180, 150 )], 28 )
        line( d, [( 332, 430 ), ( 332, 150 )], 28 )
        for y in ( 230, 310, 390 ):
            line( d, [( 130, y ), ( 382, y )], 24 )
        box( d, 120, 90, 392, 150 )

    add( ( ( "sp_kontor", tally, IVORY ), ( "sp_gurte", harness, IVORY ), ( "sp_gasse", lane, OCHRE ),
           ( "sp_kippe", tipped, BLUE ), ( "sp_wache", cabin, OCHRE ), ( "sp_katze", trolley, OCHRE ),
           ( "sp_winde", winch, RED ), ( "sp_zoll", cage, IVORY ), ( "sp_kuehl", frost, BLUE ),
           ( "sp_waage", scales, OCHRE ), ( "sp_netz", net, GREEN ), ( "sp_schiene", rail, RED ) ) )


def spiegel():
    def hatch( d ):
        disc( d, 256, 256, 160, 40 )
        spokes( d, 256, 256, 0, 100, 4, 28 )

    def skiff( d ):
        d.ellipse( ( 80, 190, 432, 310 ), outline=255, width=30 )
        disc( d, 330, 250, 34 )
        for x in ( 150, 320 ):
            line( d, [( x, 300 ), ( x + 30, 400 )], 22 )
            line( d, [( x, 200 ), ( x + 30, 100 )], 22 )

    def helmet( d ):
        disc( d, 256, 250, 150, 36 )
        box( d, 180, 220, 332, 290 )
        box( d, 180, 390, 332, 440 )

    def winch( d ):
        disc( d, 256, 320, 100, 36 )
        line( d, [( 200, 240 ), ( 90, 80 )], 20 )
        line( d, [( 312, 240 ), ( 422, 80 )], 20 )

    def sail( d ):
        poly( d, [( 90, 90 ), ( 422, 90 ), ( 90, 422 )] )
        disc( d, 370, 370, 62, 28 )

    def rolls( d ):
        for x, y in ( ( 170, 330 ), ( 342, 330 ), ( 256, 180 ) ):
            disc( d, x, y, 80, 30 )
            disc( d, x, y, 18 )

    def panes( d ):
        for x in ( 90, 214, 338 ):
            box( d, x, 130, x + 84, 390, 24 )
        line( d, [( 222, 170 ), ( 290, 340 )], 14 )

    def quadrant( d ):
        d.arc( ( 80, 110, 432, 462 ), 180, 360, fill=255, width=48 )
        line( d, [( 256, 286 ), ( 160, 180 )], 30 )
        line( d, [( 80, 290 ), ( 432, 290 )], 30 )

    def sun( d ):
        disc( d, 256, 256, 80 )
        spokes( d, 256, 256, 120, 180, 8, 28 )

    def flame( d ):
        line( d, [( 256, 70 ), ( 256, 300 )], 50 )
        d.ellipse( ( 90, 300, 422, 430 ), outline=255, width=28 )
        disc( d, 256, 365, 36 )

    def gyro( d ):
        disc( d, 256, 256, 160, 30 )
        d.ellipse( ( 196, 100, 316, 412 ), outline=255, width=30 )
        disc( d, 256, 256, 36 )

    def jets( d ):
        disc( d, 256, 200, 100, 34 )
        for x in ( 130, 256, 382 ):
            poly( d, [( x - 18, 320 ), ( x + 18, 320 ), ( x + 46, 430 ), ( x - 46, 430 )] )

    def lens( d ):
        d.ellipse( ( 180, 90, 332, 422 ), outline=255, width=32 )
        for y in ( 150, 256, 362 ):
            line( d, [( 70, y ), ( 170, y )], 20 )
            line( d, [( 340, y ), ( 440, 256 )], 20 )

    add( ( ( "sf_schleuse", hatch, IVORY ), ( "sf_boot", skiff, BLUE ), ( "sf_dienst", helmet, IVORY ),
           ( "sf_winde", winch, OCHRE ), ( "sf_zipfel", sail, BLUE ), ( "sf_folien", rolls, OCHRE ),
           ( "sf_ersatz", panes, BLUE ), ( "sf_lenkung", quadrant, OCHRE ), ( "sf_sonne", sun, OCHRE ),
           ( "sf_brand", flame, RED ), ( "sf_kreisel", gyro, IVORY ), ( "sf_duese", jets, BLUE ),
           ( "sf_plattform", lens, RED ) ) )


def gruender():
    def bell( d ):
        d.pieslice( ( 150, 100, 362, 340 ), 180, 360, fill=255 )
        poly( d, [( 150, 218 ), ( 362, 218 ), ( 430, 360 ), ( 82, 360 )] )
        disc( d, 256, 400, 40 )

    def wreath( d ):
        disc( d, 256, 230, 130, 60 )
        line( d, [( 230, 350 ), ( 180, 450 )], 28 )
        line( d, [( 282, 350 ), ( 332, 450 )], 28 )

    def moss( d ):
        disc( d, 256, 256, 70, 30 )
        for a in range( 0, 360, 45 ):
            disc( d, 256 + 160 * math.cos( math.radians( a ) ), 256 + 160 * math.sin( math.radians( a ) ), 42 )

    def glass( d ):
        d.arc( ( 80, 110, 432, 420 ), 180, 360, fill=255, width=30 )
        box( d, 80, 260, 432, 420, 28 )
        line( d, [( 256, 120 ), ( 256, 420 )], 20 )

    def hive( d ):
        for y, w in ( ( 130, 90 ), ( 220, 130 ), ( 310, 160 ) ):
            box( d, 256 - w, y, 256 + w, y + 70 )
        poly( d, [( 120, 120 ), ( 256, 60 ), ( 392, 120 )] )

    def pump( d ):
        box( d, 220, 200, 290, 430 )
        line( d, [( 255, 210 ), ( 420, 110 )], 36 )
        line( d, [( 220, 260 ), ( 110, 260 ), ( 110, 310 )], 36 )

    def berth( d ):
        for y in ( 110, 290 ):
            for x in ( 80, 270 ):
                d.rounded_rectangle( ( x, y, x + 160, y + 110 ), 50, outline=255, width=30 )

    def pot( d ):
        d.pieslice( ( 110, 140, 402, 430 ), 0, 180, fill=255 )
        box( d, 90, 260, 422, 290 )
        for x in ( 196, 316 ):
            line( d, [( x, 220 ), ( x - 20, 160 ), ( x + 10, 100 )], 24 )

    def helm( d ):
        disc( d, 256, 256, 130, 36 )
        spokes( d, 256, 256, 0, 190, 8, 24 )
        disc( d, 256, 256, 40 )

    def fleet( d ):
        for x, y in ( ( 130, 160 ), ( 290, 130 ), ( 200, 270 ), ( 360, 260 ), ( 130, 370 ), ( 300, 380 ) ):
            d.ellipse( ( x - 62, y - 24, x + 62, y + 24 ), fill=255 )

    def book( d ):
        poly( d, [( 90, 140 ), ( 246, 170 ), ( 246, 410 ), ( 90, 380 )] )
        poly( d, [( 422, 140 ), ( 266, 170 ), ( 266, 410 ), ( 422, 380 )] )

    def scroll( d ):
        box( d, 140, 110, 372, 410, 26 )
        for y in ( 180, 240, 300 ):
            line( d, [( 180, y ), ( 332, y )], 20 )
        disc( d, 340, 370, 44 )

    def flame( d ):
        poly( d, [( 256, 70 ), ( 370, 270 ), ( 330, 400 ), ( 256, 430 ), ( 182, 400 ), ( 142, 270 ), ( 210, 210 )] )

    def shield( d ):
        d.polygon( [( 120, 90 ), ( 392, 90 ), ( 392, 270 ), ( 256, 440 ), ( 120, 270 )], outline=255, width=34 )
        disc( d, 256, 230, 50 )

    add( ( ( "gf_anleger", bell, OCHRE ), ( "gf_kraenze", wreath, GREEN ), ( "gf_moos", moss, GREEN ),
           ( "gf_glas", glass, BLUE ), ( "gf_imker", hive, OCHRE ), ( "gf_zisterne", pump, BLUE ),
           ( "gf_kojen", berth, IVORY ), ( "gf_kombuese", pot, OCHRE ), ( "gf_steuer", helm, OCHRE ),
           ( "gf_flotte", fleet, IVORY ), ( "gf_logbuch", book, GREEN ), ( "gf_urkunde", scroll, IVORY ),
           ( "gf_brand", flame, RED ), ( "gf_wachhalle", shield, OCHRE ) ) )


def abwrack():
    def winch( d ):
        disc( d, 180, 250, 90, 36 )
        disc( d, 340, 250, 90, 36 )
        line( d, [( 80, 400 ), ( 432, 400 )], 34 )

    def camp( d ):
        poly( d, [( 90, 400 ), ( 256, 120 ), ( 422, 400 )] )
        d.polygon( [( 256, 250 ), ( 320, 400 ), ( 192, 400 )], fill=0 )

    def ribs( d ):
        line( d, [( 90, 400 ), ( 422, 400 )], 36 )
        for x in ( 110, 190, 270, 350 ):
            d.arc( ( x, 120, x + 160, 660 ), 180, 260, fill=255, width=30 )

    def torch( d ):
        line( d, [( 256, 70 ), ( 256, 250 )], 70 )
        poly( d, [( 226, 260 ), ( 286, 260 ), ( 256, 340 )] )
        spokes( d, 256, 400, 20, 80, 8, 14 )

    def press( d ):
        box( d, 80, 90, 432, 150 )
        box( d, 80, 362, 432, 422 )
        box( d, 225, 150, 287, 250 )
        box( d, 150, 250, 362, 290 )

    def bug( d ):
        disc( d, 256, 256, 80 )
        for a in ( 30, 70, 110, 150, 210, 250, 290, 330 ):
            line( d, [( 256, 256 ), ( 256 + 180 * math.cos( math.radians( a ) ), 256 + 180 * math.sin( math.radians( a ) ) )], 22 )

    def windows( d ):
        d.arc( ( 60, 150, 452, 540 ), 200, 340, fill=255, width=40 )
        for x in ( 130, 220, 312 ):
            box( d, x, 250, x + 68, 340 )

    def tag( d ):
        poly( d, [( 140, 140 ), ( 300, 140 ), ( 420, 256 ), ( 300, 372 ), ( 140, 372 )] )
        d.ellipse( ( 296, 226, 356, 286 ), fill=0 )

    def bars( d ):
        for x in ( 130, 214, 298, 382 ):
            line( d, [( x, 100 ), ( x, 410 )], 28 )
        line( d, [( 90, 120 ), ( 422, 120 )], 30 )
        line( d, [( 90, 390 ), ( 422, 390 )], 30 )

    def cup( d ):
        box( d, 140, 220, 330, 420 )
        d.arc( ( 290, 250, 410, 370 ), 270, 90, fill=255, width=30 )
        for x in ( 190, 280 ):
            line( d, [( x, 180 ), ( x - 18, 130 ), ( x + 10, 80 )], 22 )

    def chair( d ):
        box( d, 170, 80, 216, 430 )
        box( d, 170, 270, 350, 316 )
        box( d, 314, 270, 350, 430 )
        line( d, [( 150, 170 ), ( 250, 170 )], 20 )

    def crown( d ):
        poly( d, [( 100, 380 ), ( 100, 160 ), ( 180, 260 ), ( 256, 110 ), ( 332, 260 ), ( 412, 160 ), ( 412, 380 )] )

    add( ( ( "aw_winde", winch, OCHRE ), ( "aw_lager", camp, RED ), ( "aw_rumpf", ribs, OCHRE ),
           ( "aw_brenner", torch, BLUE ), ( "aw_presse", press, OCHRE ), ( "aw_spinnen", bug, IVORY ),
           ( "aw_bruecke", windows, BLUE ), ( "aw_marken", tag, IVORY ), ( "aw_zelle", bars, BLUE ),
           ( "aw_messe", cup, OCHRE ), ( "aw_verhoer", chair, RED ), ( "aw_thron", crown, RED ) ) )


def main():
    abwrack()
    gruender()
    speicher()
    spiegel()
    path = os.path.join( DECALS, "decals.txt" )
    with open( path, encoding="utf-8" ) as f:
        old = [l for l in f.read().splitlines() if not ( l.startswith( "decal " ) and l.split()[1] in MINE )]
    for name in MINE:
        w, h = Image.open( os.path.join( DECALS, name + ".png" ) ).size
        old.append( "decal %s floor 1.00 %.3f 1.60 0.70 0.0 a 0.60 0.60 0.60" % ( name, h / w ) )
    with open( path, "w", encoding="utf-8", newline="\n" ) as f:
        f.write( "\n".join( old ) + "\n" )
    print( len( MINE ), "signs" )


if __name__ == "__main__":
    main()


def starfield():
    """The mirror field's sky: black, hard small stars and nothing else (equirectangular, like the other skies)."""
    import random
    from PIL import Image, ImageDraw
    with Image.open("assets/textures/skysund.png") as like:
        size = like.size
    sky = Image.new("RGB", size, (0, 0, 2))
    draw = ImageDraw.Draw(sky)
    rng = random.Random(4)
    for _ in range(size[0] * size[1] // 900):
        x, y = rng.randrange(size[0]), rng.randrange(size[1])
        v = int(30 + 200 * rng.random() ** 4)
        draw.point((x, y), fill=(v, v, min(255, v + rng.randrange(0, 30))))
    sky.save("assets/textures/skyspiegel.png")


starfield()

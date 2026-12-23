"""The screens and door signs of the worlds (Hallig by day and by night, Tamar, Brise), drawn with make_screens.py's
tools (no picture model). Only its own entries in decals.txt are touched.

Usage: python tools/make_screens_worlds.py
"""
import math
import os

from PIL import Image

from make_screens import ( AMBER, CYAN, DECALS, DIM, PALE, RED, Screen, sign )

MINE = []


def keep( s, name, shine, corner=8 ):
    s.save( name, corner=corner )
    MINE.append( ( name, shine ) )


def siel():
    """SIEL's desk: the sluices as columns of water against the line of the tide, a pulse under them."""
    s = Screen( 384, 144, 24 )
    for i, v in enumerate( ( 0.45, 0.6, 0.5, 0.82, 0.9, 0.55, 0.4, 0.7 ) ):
        x = 18 + i * 44
        s.box( x, 14, x + 26, 100, line=DIM, width=2 )
        s.box( x + 3, 100 - 82 * v, x + 23, 98, fill=RED if v > 0.85 else ( 30, 140, 160 ) )
    s.line( [( 10, 36 ), ( 374, 36 )], AMBER, 2 )
    s.line( [( 12 + i * 6, 122 + 12 * math.sin( i * 0.55 ) * math.exp( -( ( i - 30 ) / 14.0 ) ** 2 ) )
             for i in range( 61 )], PALE, 3 )
    keep( s, "display_hl_siel", 1.2 )


def waves( d, y, amp=22, n=3 ):
    for k in range( n ):
        d.line( [( 80 + i * 22, y + k * 62 + amp * math.sin( i * 0.9 ) ) for i in range( 17 )], fill=255, width=24,
                joint="curve" )


def put( d, points, width=28 ):
    d.line( points, fill=255, width=width, joint="curve" )


def circle( d, x, y, r, width=28 ):
    d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=width )


def hallig_signs():
    def buoy( d ):
        circle( d, 256, 200, 90 )
        put( d, [( 256, 110 ), ( 256, 70 )] )
        waves( d, 340, 20, 2 )

    def wreck( d ):
        put( d, [( 90, 250 ), ( 160, 340 ), ( 370, 340 ), ( 430, 230 )] )
        put( d, [( 230, 330 ), ( 300, 90 ), ( 390, 190 ), ( 285, 190 )] )
        waves( d, 410, 14, 1 )

    def pool( d ):
        d.ellipse( ( 80, 170, 432, 370 ), outline=255, width=26 )
        for x, y, r in ( ( 180, 260, 20 ), ( 270, 230, 12 ), ( 320, 300, 24 ), ( 230, 320, 10 ) ):
            d.ellipse( ( x - r, y - r, x + r, y + r ), fill=255 )

    def stilt( d ):
        for x in ( 150, 362 ):
            put( d, [( x, 90 ), ( x, 420 )], 34 )
        put( d, [( 100, 110 ), ( 412, 110 )], 34 )
        put( d, [( 165, 140 ), ( 347, 300 )], 18 )
        for y in ( 300, 350, 400 ):
            put( d, [( 190, y ), ( 322, y )], 14 )

    def basket( d ):
        put( d, [( 120, 90 ), ( 392, 90 )] )
        put( d, [( 256, 90 ), ( 140, 270 )], 16 )
        put( d, [( 256, 90 ), ( 372, 270 )], 16 )
        put( d, [( 130, 270 ), ( 382, 270 ), ( 340, 410 ), ( 172, 410 ), ( 130, 270 )] )

    def crates( d ):
        for x, y in ( ( 100, 270 ), ( 270, 270 ), ( 185, 110 ) ):
            d.rounded_rectangle( ( x, y, x + 140, y + 140 ), 14, outline=255, width=24 )

    def gate( d ):
        put( d, [( 110, 80 ), ( 110, 430 )], 40 )
        put( d, [( 402, 80 ), ( 402, 430 )], 40 )
        d.rectangle( ( 140, 190, 372, 330 ), outline=255, width=24 )
        put( d, [( 256, 190 ), ( 256, 80 )], 24 )
        put( d, [( 190, 85 ), ( 322, 85 )], 24 )

    def pumps( d ):
        circle( d, 256, 270, 120, 34 )
        circle( d, 256, 270, 34, 24 )
        put( d, [( 350, 195 ), ( 410, 140 ), ( 410, 80 )], 40 )

    def eels( d ):
        for y in ( 150, 260, 370 ):
            put( d, [( 100 + i * 26, y + 30 * math.sin( i * 0.8 + y ) ) for i in range( 12 )], 26 )
            d.ellipse( ( 374, y - 26, 424, y + 22 ), fill=255 )

    def wrench( d ):
        put( d, [( 150, 362 ), ( 330, 182 )], 54 )
        d.arc( ( 270, 90, 420, 240 ), 20, 340, fill=255, width=40 )

    def boat( d ):
        put( d, [( 80, 230 ), ( 150, 310 ), ( 390, 310 ), ( 440, 230 ), ( 80, 230 )] )
        d.rectangle( ( 200, 150, 320, 215 ), outline=255, width=22 )
        put( d, [( 90, 420 ), ( 430, 370 )], 24 )

    def nets( d ):
        for i in range( 6 ):
            put( d, [( 90 + i * 66, 100 ), ( 90 + i * 66, 400 )], 14 )
            put( d, [( 90, 100 + i * 60 ), ( 420, 100 + i * 60 )], 14 )

    def gauges( d ):
        for i, v in enumerate( ( 0.5, 0.8, 0.35, 0.65 ) ):
            x = 100 + i * 86
            d.rectangle( ( x, 100, x + 56, 410 ), outline=255, width=18 )
            d.rectangle( ( x + 14, 396 - int( 270 * v ), x + 42, 396 ), fill=255 )

    for role, draw in ( ( "hl_boje", buoy ), ( "hl_wrack", wreck ), ( "hl_priel", pool ), ( "hl_tuempel", pool ),
                        ( "hl_stelzenfuss", stilt ), ( "hl_faehre", basket ), ( "hl_lager", crates ),
                        ( "hl_schott", gate ), ( "hl_pumpen", pumps ), ( "hl_aale", eels ), ( "hl_schieber", wrench ),
                        ( "hl_slip", boat ), ( "hl_netzboden", nets ), ( "hl_pegel", gauges ),
                        ( "hl_hauptsiel", gate ) ):
        sign( role, draw )
        MINE.append( ( "sign_" + role, 0.0 ) )


def hallig2_signs():
    def stair( d ):
        put( d, [( 80 + 0, 400 ), ( 160, 400 ), ( 160, 330 ), ( 230, 330 ), ( 230, 260 ), ( 300, 260 ), ( 300, 190 ),
                 ( 420, 190 )], 30 )
        waves( d, 440, 10, 1 )

    def drone( d ):
        circle( d, 256, 256, 60, 26 )
        for x, y in ( ( 140, 140 ), ( 372, 140 ), ( 140, 372 ), ( 372, 372 ) ):
            circle( d, x, y, 55, 20 )
            put( d, [( 256, 256 ), ( x, y )], 18 )

    def pump( d ):
        put( d, [( 90, 180 ), ( 420, 120 )] )
        put( d, [( 256, 150 ), ( 256, 340 )], 40 )
        d.rectangle( ( 170, 340, 342, 420 ), fill=255 )
        for x, y in ( ( 90, 180 ), ( 420, 120 ) ):
            put( d, [( x, y - 40 ), ( x, y + 40 )], 24 )

    def hoses( d ):
        for x, y in ( ( 150, 340 ), ( 256, 340 ), ( 362, 340 ), ( 203, 248 ), ( 309, 248 ), ( 256, 156 ) ):
            circle( d, x, y, 46, 24 )
        put( d, [( 80, 410 ), ( 432, 410 )] )

    def gate( d ):
        put( d, [( 110, 80 ), ( 110, 430 )], 40 )
        put( d, [( 402, 80 ), ( 402, 430 )], 40 )
        put( d, [( 140, 180 ), ( 372, 260 ), ( 372, 380 ), ( 140, 300 ), ( 140, 180 )], 22 )
        put( d, [( 200, 390 ), ( 300, 440 )], 30 )

    def lamp( d ):
        circle( d, 256, 270, 90 )
        put( d, [( 200, 390 ), ( 312, 390 )], 40 )
        for a in ( 200, 270, 340 ):
            c, s = math.cos( math.radians( a ) ), math.sin( math.radians( a ) )
            put( d, [( 256 + 130 * c, 270 + 130 * s ), ( 256 + 180 * c, 270 + 180 * s )], 22 )

    for role, draw in ( ( "h2_boje", lamp ), ( "h2_wrack", lamp ), ( "h2_tuempel", lamp ), ( "h2_damm", hoses ),
                        ( "h2_treppe", stair ), ( "h2_landeplatz", drone ), ( "h2_korb", stair ), ( "h2_tor", gate ),
                        ( "h2_handpumpe", pump ), ( "h2_pumpen", pump ), ( "h2_slip", lamp ), ( "h2_netze", lamp ),
                        ( "h2_pegel", lamp ), ( "h2_hauptsiel", gate ) ):
        sign( role, draw, ( 240, 120, 90 ) )
        MINE.append( ( "sign_" + role, 0.0 ) )


def tamar_signs():
    def crystal( d, x=256, top=80, foot=420, wide=60 ):
        put( d, [( x, top ), ( x + wide, top + 90 ), ( x + wide * 0.8, foot ), ( x - wide * 0.8, foot ),
                 ( x - wide, top + 90 ), ( x, top )], 24 )

    def green( d ):
        d.arc( ( 80, 130, 432, 470 ), 180, 360, fill=255, width=30 )
        put( d, [( 80, 300 ), ( 80, 420 ), ( 432, 420 ), ( 432, 300 )] )
        for x in ( 180, 256, 332 ):
            put( d, [( x, 400 ), ( x, 260 )], 20 )
            d.ellipse( ( x - 30, 235, x + 30, 295 ), fill=255 )

    def pump( d ):
        put( d, [( 90, 190 ), ( 410, 120 )] )
        put( d, [( 180, 420 ), ( 250, 160 ), ( 320, 420 )] )
        d.ellipse( ( 66, 190, 130, 270 ), fill=255 )

    def dome( d ):
        d.arc( ( 90, 130, 422, 460 ), 180, 360, fill=255, width=32 )
        put( d, [( 70, 296 ), ( 442, 296 )] )
        d.rectangle( ( 215, 220, 297, 296 ), fill=255 )

    def gate( d ):
        put( d, [( 100, 430 ), ( 190, 110 ), ( 250, 90 )], 50 )
        put( d, [( 412, 430 ), ( 322, 110 ), ( 262, 90 )], 50 )

    def fallen( d ):
        put( d, [( 70, 290 ), ( 140, 230 ), ( 280, 250 ), ( 265, 350 ), ( 135, 345 ), ( 70, 290 )], 24 )
        put( d, [( 320, 250 ), ( 440, 275 ), ( 420, 365 ), ( 305, 350 ), ( 320, 250 )], 24 )

    def pool( d ):
        for y, w in ( ( 340, 170 ), ( 260, 120 ), ( 190, 70 ) ):
            d.ellipse( ( 256 - w, y - 40, 256 + w, y + 40 ), outline=255, width=22 )

    def sing( d ):
        crystal( d, 256, 80, 400, 46 )
        for r in ( 120, 180 ):
            d.arc( ( 256 - r, 250 - r, 256 + r, 250 + r ), 140, 220, fill=255, width=20 )
            d.arc( ( 256 - r, 250 - r, 256 + r, 250 + r ), -40, 40, fill=255, width=20 )

    def saw( d ):
        circle( d, 256, 250, 140, 30 )
        for i in range( 16 ):
            a = i * math.pi / 8
            put( d, [( 256 + 140 * math.cos( a ), 250 + 140 * math.sin( a ) ),
                     ( 256 + 180 * math.cos( a + 0.14 ), 250 + 180 * math.sin( a + 0.14 ) )], 20 )
        circle( d, 256, 250, 30, 24 )

    def tripod( d ):
        d.rectangle( ( 210, 100, 302, 180 ), fill=255 )
        for x in ( 130, 256, 382 ):
            put( d, [( 256, 180 ), ( x, 430 )], 26 )

    def sledge( d ):
        put( d, [( 70, 390 ), ( 390, 390 ), ( 440, 320 )] )
        put( d, [( 100, 320 ), ( 360, 320 )] )
        for x, t in ( ( 150, 180 ), ( 230, 130 ), ( 310, 200 ) ):
            crystal( d, x, t, 300, 36 )

    def bunk( d ):
        for y in ( 210, 340 ):
            put( d, [( 90, y ), ( 422, y )], 34 )
        for x in ( 90, 422 ):
            put( d, [( x, 110 ), ( x, 420 )] )

    def case( d ):
        d.rounded_rectangle( ( 90, 190, 422, 400 ), 30, outline=255, width=28 )
        put( d, [( 200, 190 ), ( 200, 130 ), ( 312, 130 ), ( 312, 190 )] )
        put( d, [( 90, 270 ), ( 422, 270 )], 20 )

    def model( d ):
        circle( d, 256, 256, 170, 28 )
        for x, h in ( ( 180, 80 ), ( 230, 150 ), ( 286, 110 ), ( 336, 60 ) ):
            put( d, [( x, 320 ), ( x, 320 - h )], 26 )

    def seed( d ):
        d.rectangle( ( 80, 300, 432, 420 ), outline=255, width=28 )
        crystal( d, 256, 70, 300, 50 )
        crystal( d, 160, 180, 300, 26 )
        crystal( d, 352, 180, 300, 26 )

    def dish( d ):
        d.arc( ( 100, 40, 412, 320 ), 30, 150, fill=255, width=40 )
        put( d, [( 256, 320 ), ( 256, 430 )], 36 )
        put( d, [( 180, 430 ), ( 332, 430 )] )
        circle( d, 256, 170, 20, 20 )

    for role, draw in ( ( "tm_hof", green ), ( "tm_brunnen", pump ), ( "tm_wohn", dome ), ( "tm_tor", gate ),
                        ( "tm_saeule", fallen ), ( "tm_quelle", pool ), ( "tm_klang", sing ), ( "tm_saege", saw ),
                        ( "tm_stative", tripod ), ( "tm_schlitten", sledge ), ( "tm_rast", bunk ),
                        ( "tm_messraum", case ), ( "tm_modell", model ), ( "tm_saat", seed ), ( "tm_relais", dish ) ):
        sign( role, draw, ( 250, 236, 214 ) )
        MINE.append( ( "sign_" + role, 0.0 ) )


def debt():
    """The firm's debt: the great figure in red, the price of oil falling under it."""
    s = Screen( 520, 232, 26, back=( 28, 8, 6 ) )
    s.text( 22, 16, "-41 000 000", RED, 70 )
    pts = [( 24 + i * 23, 112 + 92 * ( i / 20.0 ) ** 0.55 + 7 * math.sin( i * 2.1 ) ) for i in range( 21 )]
    s.line( pts, AMBER, 5 )
    s.line( [( 20, 214 ), ( 500, 214 )], DIM, 2 )
    s.text( 390, 120, "-94 %", PALE, 40 )
    keep( s, "display_br_debt", 1.1 )


def brise_signs():
    def raft( d ):
        put( d, [( 80, 310 ), ( 432, 310 )], 36 )
        for x in ( 130, 256, 382 ):
            circle( d, x, 370, 44, 24 )
        put( d, [( 150, 310 ), ( 150, 100 ), ( 330, 140 ), ( 150, 190 )], 24 )

    def bales( d ):
        for x, y in ( ( 100, 270 ), ( 270, 270 ), ( 185, 120 ) ):
            d.rounded_rectangle( ( x, y, x + 140, y + 130 ), 46, outline=255, width=24 )

    def hut( d ):
        d.arc( ( 110, 220, 402, 500 ), 180, 360, fill=255, width=30 )
        circle( d, 256, 140, 76, 24 )
        put( d, [( 200, 190 ), ( 130, 300 )], 14 )
        put( d, [( 312, 190 ), ( 382, 300 )], 14 )

    def fire( d ):
        put( d, [( 256, 90 ), ( 190, 230 ), ( 210, 300 ), ( 300, 300 ), ( 330, 220 ), ( 256, 90 )], 26 )
        put( d, [( 100, 390 ), ( 412, 390 )], 40 )

    def frames( d ):
        put( d, [( 80, 100 ), ( 432, 100 )] )
        for x in ( 130, 214, 298, 382 ):
            put( d, [( x, 110 ), ( x, 380 )], 36 )
        put( d, [( 80, 420 ), ( 432, 420 )], 20 )

    def harpoon( d ):
        put( d, [( 90, 420 ), ( 400, 110 )] )
        put( d, [( 300, 100 ), ( 420, 90 ), ( 410, 210 )] )
        circle( d, 170, 340, 70, 24 )

    def knife( d ):
        put( d, [( 100, 410 ), ( 210, 300 )], 40 )
        d.polygon( [( 190, 280 ), ( 390, 90 ), ( 430, 110 ), ( 400, 230 ), ( 250, 340 )], fill=255 )

    def vat( d ):
        d.rectangle( ( 120, 200, 392, 420 ), outline=255, width=28 )
        d.polygon( [( 256, 60 ), ( 215, 130 ), ( 297, 130 )], fill=255 )
        d.ellipse( ( 214, 98, 298, 178 ), fill=255 )
        put( d, [( 140, 270 ), ( 372, 270 )], 18 )

    def drifter( d ):
        d.ellipse( ( 100, 70, 412, 280 ), outline=255, width=30 )
        for x in ( 160, 224, 288, 352 ):
            put( d, [( x, 280 ), ( x - 20, 340 ), ( x + 15, 390 ), ( x - 5, 440 )], 16 )

    def net( d ):
        circle( d, 256, 270, 150, 24 )
        for x in ( 190, 256, 322 ):
            put( d, [( x, 135 ), ( x, 405 )], 14 )
        for y in ( 220, 300 ):
            put( d, [( 120, y ), ( 392, y )], 14 )

    def ledger( d ):
        d.rectangle( ( 110, 80, 402, 430 ), outline=255, width=26 )
        for y in ( 160, 230, 300 ):
            put( d, [( 150, y ), ( 362, y )], 18 )
        put( d, [( 180, 370 ), ( 330, 370 )], 34 )

    def press( d ):
        put( d, [( 100, 100 ), ( 412, 100 )], 40 )
        put( d, [( 120, 100 ), ( 120, 420 )] )
        put( d, [( 392, 100 ), ( 392, 420 )] )
        put( d, [( 256, 100 ), ( 256, 250 )], 36 )
        d.rectangle( ( 170, 250, 342, 290 ), fill=255 )
        d.rectangle( ( 185, 330, 327, 420 ), outline=255, width=22 )

    def anchor( d ):
        circle( d, 256, 110, 40, 22 )
        put( d, [( 256, 150 ), ( 256, 420 )], 34 )
        put( d, [( 180, 200 ), ( 332, 200 )] )
        d.arc( ( 110, 170, 402, 430 ), 20, 160, fill=255, width=34 )

    for role, draw in ( ( "br_floss", raft ), ( "br_fracht", bales ), ( "br_huette", hut ), ( "br_feuer", fire ),
                        ( "br_trocken", frames ), ( "br_harpune", harpoon ), ( "br_flensdeck", knife ),
                        ( "br_oel", vat ), ( "br_herde", drifter ), ( "br_kalb", net ), ( "br_schuld", ledger ),
                        ( "br_presse", press ), ( "br_liegeplatz", anchor ) ):
        sign( role, draw, ( 248, 228, 188 ) )
        MINE.append( ( "sign_" + role, 0.0 ) )


def main():
    debt()
    siel()
    hallig_signs()
    hallig2_signs()
    tamar_signs()
    brise_signs()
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

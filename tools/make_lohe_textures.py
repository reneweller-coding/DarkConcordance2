"""Lohe's own surfaces, drawn in code (no picture model): the pale crust of the sulphur field, the large cast panels of
the settlement's walls and the field's outer faces, and the cold blue-grey deck of the Concordance's border post. Each
<name>_albedo / _normal (OpenGL, green up) / _orm (occlusion, roughness, metal), 1024 px, tiling.

Usage: python tools/make_lohe_textures.py
"""
import os

import numpy as np
from PIL import Image

OUT = os.path.join( os.path.dirname( os.path.abspath( __file__ ) ), "..", "assets", "textures" )
N = 1024
Y, X = np.mgrid[0:N, 0:N].astype( np.float32 )


def noise( seed, cut ):
    """Smooth tiling noise in [-1, 1]: white noise with the frequencies above `cut` per picture taken out."""
    f = np.fft.fft2( np.random.default_rng( seed ).standard_normal( ( N, N ) ) )
    k = np.fft.fftfreq( N, 1.0 / N )
    f *= np.exp( -( k[None, :] ** 2 + k[:, None] ** 2 ) / ( cut * cut ) )
    a = np.real( np.fft.ifft2( f ) )
    return ( a / ( np.abs( a ).max() + 1e-9 ) ).astype( np.float32 )


def save( name, albedo, height, rough, metal, depth, occlusion ):
    dx = ( np.roll( height, -1, 1 ) - np.roll( height, 1, 1 ) ) * 0.5 * depth
    dy = ( np.roll( height, -1, 0 ) - np.roll( height, 1, 0 ) ) * 0.5 * depth
    n = np.dstack( ( -dx, dy, np.ones_like( dx ) ) )
    n /= np.linalg.norm( n, axis=2, keepdims=True )
    orm = np.dstack( ( occlusion, rough, np.full_like( rough, metal ) ) )
    for kind, a in ( ( "albedo", albedo ), ( "normal", ( n * 0.5 + 0.5 ) * 255.0 ), ( "orm", orm * 255.0 ) ):
        Image.fromarray( np.clip( a, 0, 255 ).astype( np.uint8 ), "RGB" ).save(
            os.path.join( OUT, "%s_%s.png" % ( name, kind ) ) )


def crust():
    """Large flat shields of dull sulphur, a few of their edges cracked dark."""
    rng = np.random.default_rng( 9 )
    pts = np.array( [( ( i + rng.uniform( 0.15, 0.85 ) ) * N / 3, ( j + rng.uniform( 0.15, 0.85 ) ) * N / 3 )
                     for i in range( 3 ) for j in range( 3 )], np.float32 )
    wx, wy = X + 46 * noise( 1, 9 ), Y + 46 * noise( 2, 9 )
    d = np.stack( [np.hypot( ( wx - px + N / 2 ) % N - N / 2, ( wy - py + N / 2 ) % N - N / 2 ) for px, py in pts] )
    cell = np.argmin( d, 0 )
    two = np.partition( d, 1, 0 )
    edge = two[1] - two[0]
    shade = rng.uniform( -1.0, 1.0, len( pts ) ).astype( np.float32 )[cell]
    seam = np.clip( 1.0 - edge / 26.0, 0.0, 1.0 )
    crack = np.clip( 1.0 - edge / 7.0, 0.0, 1.0 ) * np.clip( noise( 3, 5 ) * 3.0, 0.0, 1.0 )
    tone = 1.0 + 0.045 * shade + 0.07 * noise( 4, 14 ) + 0.035 * noise( 5, 130 ) - 0.07 * seam
    albedo = np.array( ( 110.0, 103.0, 77.0 ) ) * tone[..., None]
    albedo = albedo * ( 1.0 - crack[..., None] ) + np.array( ( 70.0, 50.0, 36.0 ) ) * crack[..., None]
    height = -seam * 0.5 - crack * 0.6 + 0.35 * noise( 6, 24 ) + 0.06 * noise( 7, 150 )
    save( "sulphurcrust", albedo, height, 0.93 + 0.04 * noise( 8, 40 ), 0.0, 5.0, 1.0 - 0.45 * crack )


def panels( name, seed, base, wide, high, seam_tone, rivet, rough, metal, mottle ):
    """Plates of `wide` x `high` per picture with sunk seams and, where `rivet`, a row of rivets along their edges."""
    rng = np.random.default_rng( seed )
    w, h = N / wide, N / high
    u, v = X % w, Y % h
    ex, ey = np.minimum( u, w - u ), np.minimum( v, h - v )
    edge = np.minimum( ex, ey )
    shade = rng.uniform( -1.0, 1.0, ( high, wide ) ).astype( np.float32 )[( Y // h ).astype( int ), ( X // w ).astype( int )]
    seam = np.clip( 1.0 - edge / 6.0, 0.0, 1.0 )
    bevel = np.clip( edge / 22.0, 0.0, 1.0 )
    dots = np.zeros_like( X )
    if rivet:
        step = 96.0
        for along, across in ( ( u, ey ), ( v, ex ) ):
            a = ( along % step ) - step / 2
            dots = np.maximum( dots, np.clip( 1.0 - np.hypot( a, across - 30.0 ) / 11.0, 0.0, 1.0 ) )
    tone = 1.0 + 0.04 * shade + mottle * noise( seed + 1, 12 ) + 0.025 * noise( seed + 2, 120 ) + 0.10 * ( dots > 0 )
    albedo = np.array( base ) * tone[..., None]
    albedo = albedo * ( 1.0 - seam[..., None] ) + np.array( seam_tone ) * seam[..., None]
    height = bevel + 0.6 * np.sqrt( dots ) + 0.05 * noise( seed + 3, 60 )
    save( name, albedo, height, rough + 0.06 * noise( seed + 4, 30 ), metal, 4.0, 1.0 - 0.4 * seam )


def main():
    crust()
    panels( "lohewall", 20, ( 150.0, 108.0, 66.0 ), 2, 1, ( 58.0, 40.0, 28.0 ), True, 0.72, 0.1, 0.07 )
    panels( "frontierdeck", 40, ( 128.0, 144.0, 168.0 ), 2, 2, ( 66.0, 78.0, 98.0 ), False, 0.55, 0.05, 0.035 )


if __name__ == "__main__":
    main()

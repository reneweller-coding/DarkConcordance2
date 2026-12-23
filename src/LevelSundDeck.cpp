/**
 * @file    LevelSundDeck.cpp
 * @brief   Sund as a station: the house fronts of enamelled plate (port windows in brass, handwheel hatches, grilles,
 *          conduits, house marks, stencilled numbers, stepped gables) on the walls of a town grown out of hulls, and
 *          what is laid flush in or stands on its decks ("inlay" in the level file): the harbour star, the fourteen
 *          ports' sectors, crane rails, rubber runners, irrigation pipes, welded tubs, grow lamps, the one piece of
 *          real wood.
 * @author  Rene Weller
 */

#include "Level.h"

#include "LevelPieces.h"
#include "LevelSundKit.h"
#include "MeshBuilder.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>

namespace spaceopera
{

namespace
{

/** @brief A house's enamel: what its textured walls are multiplied with, and the same colour for smooth paint. */
struct Enamel
{
    Color m_wall;    ///< on the plate's picture (linear: the picture is a light grey)
    Color m_paint;   ///< on smooth paint (as seen)
};

/** @brief Oxblood, bottle green, ochre, navy, cream. */
constexpr Enamel Houses[5] = { { { 188, 38, 26, 255 }, { 134, 44, 38, 255 } },
                               { { 30, 116, 68, 255 }, { 46, 104, 74, 255 } },
                               { { 255, 158, 34, 255 }, { 196, 140, 46, 255 } },
                               { { 36, 74, 164, 255 }, { 48, 72, 122, 255 } },
                               { { 255, 238, 196, 255 }, { 208, 198, 166, 255 } } };

/** @brief A house is four cells of its row or column: the two neighbours of a house are never of its colour. */
int houseOf( int r, int c )
{
    return ( ( r / 4 ) * 2 + c / 4 ) % 5;
}

/** @brief The segments of a digit: top, top right, bottom right, bottom, bottom left, top left, middle. */
constexpr unsigned char Digits[10] = { 0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F };

}   // namespace

Color Level::houseWall( int r, int c ) const
{
    return Houses[houseOf( r, c )].m_wall;
}

void Level::sundInlays( DressKit &kit )
{
    for ( const Inlay &in : m_inlays )
        PieceFrame( *this, hashCell( (int)in.m_z, (int)in.m_x, 171 ), { in.m_x, 0.0f, in.m_z }, in.m_a * DEG2RAD, kit )
            .sundInlay( in.m_kind, in.m_size );
}

/** @brief A flat triangle on the deck, its face up whichever way its corners were named. */
static void flat( MeshBuilder &b, Vector3 a, Vector3 q, Vector3 p )
{
    const Vector3 n = Vector3CrossProduct( Vector3Subtract( q, a ), Vector3Subtract( p, a ) );
    if ( n.y < 0.0f ) std::swap( q, p );
    b.triangle( a, q, p );
}

void Level::PieceFrame::sundFront( int d, int wr, int wc, float hi )
{
    using namespace sund;
    const Enamel  &house = Houses[houseOf( wr, wc )];
    const unsigned h = m_seed;
    m_painted = true;
    PieceFrame  &f = *this;
    MeshBuilder &enamel = m_kit.m_enamel, &metal = m_kit.m_metal;
    const Color  paint = house.m_paint;
    const Color  deep = { (unsigned char)( paint.r * 0.55f ), (unsigned char)( paint.g * 0.55f ),
                          (unsigned char)( paint.b * 0.55f ), 255 };
    const Color  Bare = { 150, 152, 150, 255 };
    // The place along the house (0..3): where its frames stand and how high its gable steps.
    const int   along = ( d == 0 || d == 2 ) ? wc % 4 : wr % 4;
    const float step = along == 1 || along == 2 ? 0.72f : 0.3f;
    // The stepped gable: plate above the wall's top, a brass coping on each step, a bare frame at the house's ends.
    f.box( enamel, paint, f.place( 0.0f, hi + step * 0.5f, -0.1f ), 1.0f, step * 0.5f, 0.09f );
    f.box( metal, Brass, f.place( 0.0f, hi + step + 0.03f, -0.08f ), 1.0f, 0.035f, 0.14f );
    f.box( enamel, deep, f.place( 0.0f, hi - 0.1f, 0.05f ), 1.0f, 0.09f, 0.05f );
    f.box( metal, Brass, f.place( 0.0f, hi - 0.21f, 0.06f ), 1.0f, 0.018f, 0.04f );
    for ( float x = -0.75f; x < 1.0f; x += 0.5f )
        f.box( metal, Brass, f.place( x, hi - 0.1f, 0.11f ), 0.02f, 0.02f, 0.012f );
    // The kick strip: enamel worn off to the steel.
    f.box( metal, Bare, f.place( 0.0f, 0.14f, 0.035f ), 1.0f, 0.13f, 0.03f );
    f.box( enamel, deep, f.place( 0.0f, 0.31f, 0.045f ), 1.0f, 0.035f, 0.035f );
    if ( along == 0 )
        f.box( enamel, deep, f.place( ( d == 1 || d == 2 ) ? 0.93f : -0.93f, hi * 0.5f, 0.07f ), 0.07f, hi * 0.5f,
               0.07f );

    // A ring of tube facing out, coarse: a street shows hundreds of them, and their triangles count in every shadow.
    auto loop = [&]( MeshBuilder &b, Color k, float x, float y, float z, float rad, float thick )
    {
        std::vector<Vector3> path;
        for ( int i = 0; i <= 12; ++i )
            path.push_back( f.spot( x + rad * cosf( i * PI / 6.0f ), y + rad * sinf( i * PI / 6.0f ), z ) );
        b.m_color = f.tone( b, k );
        b.tube( path, std::vector<float>( path.size(), thick ), 4 );
    };
    // A port window: a brass frame with its bolts round a pane, lit or dark.
    auto port = [&]( float x, float y, float rad, unsigned seed )
    {
        const Vector4 lit[4] = { { 1.9f, 1.15f, 0.45f, 0.0f },
                                 { 1.5f, 1.1f, 0.65f, 0.0f },
                                 { 0.45f, 0.85f, 1.3f, 0.0f },
                                 { 0.05f, 0.07f, 0.09f, 0.0f } };
        f.drum( enamel, deep, x, y, 0.02f, rad + 0.14f, 0.05f, 0.0f, 12 );
        f.glow( x, y, 0.075f, { rad * 0.82f, rad * 0.52f, 0.008f }, lit[seed % 4] );
        f.glow( x, y, 0.073f, { rad * 0.52f, rad * 0.82f, 0.008f }, lit[seed % 4] );
        loop( metal, Brass, x, y, 0.09f, rad + 0.03f, 0.055f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = ( i + 0.5f ) * PI / 2.0f;
            f.box( metal, Brass, f.place( x + ( rad + 0.11f ) * cosf( a ), y + ( rad + 0.11f ) * sinf( a ), 0.085f ),
                   0.022f, 0.022f, 0.015f );
        }
        f.box( metal, Brass, f.place( x, y, 0.09f ), rad, 0.016f, 0.012f );
    };
    // Stencilled digits in cream.
    auto number = [&]( float x, float y, unsigned value, int count )
    {
        for ( int i = 0; i < count; ++i )
        {
            unsigned digit = value % 10;
            value /= 10;
            const float cx = x + ( count - 1 - i ) * 0.17f;
            const float seg[7][4] = {
                { 0, 0.14f, 0.055f, 0.016f },  { 0.055f, 0.07f, 0.016f, 0.07f },   { 0.055f, -0.07f, 0.016f, 0.07f },
                { 0, -0.14f, 0.055f, 0.016f }, { -0.055f, -0.07f, 0.016f, 0.07f }, { -0.055f, 0.07f, 0.016f, 0.07f },
                { 0, 0, 0.055f, 0.016f }
            };
            for ( int k = 0; k < 7; ++k )
                if ( Digits[digit] & ( 1 << k ) )
                    f.box( enamel, Cream, f.place( cx + seg[k][0], y + seg[k][1], 0.022f ), seg[k][2], seg[k][3],
                           0.006f );
        }
    };

    // Upstairs: one large port, two small ones, or a long window of three.
    const float up = hi - 0.95f;
    const int   top = ( h >> 3 ) % 4;
    if ( top == 0 )
        port( 0.0f, up, 0.36f, h >> 6 );
    else if ( top == 1 )
    {
        port( -0.48f, up, 0.24f, h >> 6 );
        port( 0.48f, up, 0.24f, h >> 9 );
    }
    else if ( top == 2 )
    {
        f.soft( metal, Brass, f.place( 0.0f, up, 0.04f ), 0.74f, 0.33f, 0.035f, 0.075f );
        for ( int i = -1; i <= 1; ++i )
            f.glow( i * 0.44f, up, 0.082f, { 0.18f, 0.24f, 0.006f },
                    ( h >> ( 7 + i ) ) % 3 ? Vector4{ 1.6f, 1.05f, 0.5f, 0.0f }
                                           : Vector4{ 0.05f, 0.07f, 0.09f, 0.0f } );
    }
    // (else: bare plate, so the walls breathe.)

    // At the deck: a hatch, a grille, conduits or the house's mark.
    switch ( ( h >> 8 ) % 5 )
    {
    case 0:
    case 1:
    {
        // A hatch with a handwheel, its brass frame, a canvas hood over some, the berth's number beside it.
        const float x = ( h >> 12 ) % 2 ? -0.28f : 0.28f;
        f.soft( metal, Brass, f.place( x, 0.98f, 0.03f ), 0.52f, 0.96f, 0.035f, 0.075f );
        f.soft( enamel, deep, f.place( x, 0.98f, 0.06f ), 0.44f, 0.88f, 0.03f, 0.07f );
        const Color wheel = ( h >> 13 ) % 2 ? Signal : Cream;
        loop( enamel, wheel, x, 0.98f, 0.17f, 0.2f, 0.022f );
        for ( int i = 0; i < 3; ++i )
            f.box( enamel, wheel, f.by( f.place( x, 0.98f, 0.17f ), 0.0f, 0.0f, 0.0f, i * PI / 3.0f ), 0.195f, 0.012f,
                   0.012f );
        for ( float y : { 0.45f, 1.5f } ) f.box( metal, Bare, f.place( x - 0.42f, y, 0.1f ), 0.07f, 0.05f, 0.02f );
        f.box( metal, Dark, f.place( x, 2.02f, 0.1f ), 0.14f, 0.05f, 0.08f );
        f.glow( x, 1.96f, 0.13f, { 0.09f, 0.012f, 0.05f }, { 7.0f, 4.2f, 1.6f, 0.0f } );
        if ( ( h >> 15 ) % 2 )
            m_level.m_lights.push_back( { spot( 0.0f, 1.9f, 0.55f ), { 6.0f, 3.8f, 1.6f }, 4.0f, 0.0f } );
        number( x > 0.0f ? -0.72f : 0.48f, 1.5f, 1 + ( h >> 16 ) % 89, 2 );
        break;
    }
    case 2:
    {
        // A ventilation grille: louvres in a frame, a code stencilled under it.
        f.box( metal, Dark, f.place( 0.0f, 0.95f, 0.02f ), 0.56f, 0.4f, 0.02f );
        for ( int i = 0; i < 6; ++i )
            f.box( metal, Bare, f.place( 0.0f, 0.65f + i * 0.12f, 0.065f, 0.0f, 0.5f ), 0.5f, 0.03f, 0.022f );
        for ( float x : { -0.6f, 0.6f } ) f.box( metal, Brass, f.place( x, 0.95f, 0.06f ), 0.035f, 0.46f, 0.03f );
        number( -0.25f, 1.65f, 100 + ( h >> 16 ) % 899, 3 );
        break;
    }
    case 3:
    {
        // Conduits down the front into a junction box with its lamps.
        const Color pipes[3] = { Copper, Bare, paint };
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.62f + i * 0.17f;
            f.pipe( metal, pipes[( h + i ) % 3],
                    { { x, hi - 0.25f, 0.1f }, { x, 1.15f, 0.1f }, { x + 0.3f, 0.9f, 0.1f } }, 0.045f );
            for ( float y : { 1.45f, 2.3f } ) f.box( metal, Dark, f.place( x, y, 0.1f ), 0.07f, 0.035f, 0.07f );
        }
        f.soft( metal, Iron, f.place( 0.0f, 0.82f, 0.11f ), 0.28f, 0.24f, 0.11f, 0.04f );
        f.glow( -0.12f, 0.92f, 0.225f, { 0.03f, 0.03f, 0.006f }, { 0.4f, 4.0f, 0.6f, 0.0f } );
        f.glow( 0.05f, 0.92f, 0.225f, { 0.03f, 0.03f, 0.006f }, { 4.6f, 2.5f, 0.8f, 0.0f } );
        f.box( m_kit.m_hazard, WHITE, f.place( 0.0f, 0.68f, 0.225f ), 0.24f, 0.05f, 0.006f );
        number( 0.45f, 1.5f, 1 + ( h >> 16 ) % 9, 1 );
        break;
    }
    default:
    {
        // The house's mark in relief: a brass ring round its sign, a plate with the berth under it.
        f.drum( enamel, deep, 0.0f, 1.3f, 0.02f, 0.46f, 0.05f, 0.0f, 14 );
        loop( metal, Brass, 0.0f, 1.3f, 0.09f, 0.42f, 0.045f );
        const int sign = houseOf( wr, wc );
        if ( sign == 0 )
            for ( int i = 0; i < 4; ++i )
                f.box( metal, Brass, f.by( f.place( 0.0f, 1.3f, 0.1f ), 0.0f, 0.0f, 0.0f, i * PI / 4.0f ), 0.3f, 0.028f,
                       0.02f );
        else if ( sign == 1 )
        {
            for ( int i = -1; i <= 1; ++i )
                f.box( metal, Brass, f.place( 0.0f, 1.3f + i * 0.14f, 0.1f ), 0.26f - 0.07f * fabsf( (float)i ), 0.035f,
                       0.02f );
        }
        else if ( sign == 2 )
            f.box( metal, Brass, f.by( f.place( 0.0f, 1.3f, 0.1f ), 0.0f, 0.0f, 0.0f, PI / 4.0f ), 0.18f, 0.18f,
                   0.02f );
        else if ( sign == 3 )
        {
            f.box( metal, Brass, f.place( 0.0f, 1.3f, 0.1f ), 0.035f, 0.3f, 0.02f );
            f.hoop( metal, Brass, 0.0f, 1.24f, 0.1f, 0.2f, PI, 2.0f * PI, 0.035f );
            f.box( metal, Brass, f.place( 0.0f, 1.46f, 0.1f ), 0.16f, 0.028f, 0.02f );
        }
        else
        {
            loop( metal, Brass, 0.0f, 1.3f, 0.1f, 0.2f, 0.035f );
            f.drum( metal, Brass, 0.0f, 1.3f, 0.08f, 0.07f, 0.05f );
        }
        number( -0.17f, 0.62f, 10 + ( h >> 16 ) % 89, 2 );
        break;
    }
    }
}

void Level::PieceFrame::sundInlay( const std::string &kind, float size )
{
    using namespace sund;
    m_painted = true;
    PieceFrame  &f = *this;
    MeshBuilder &metal = m_kit.m_metal, &enamel = m_kit.m_enamel;
    const Color  Bare = { 150, 152, 150, 255 };
    const Color  Gilt = { 160, 100, 28, 255 };   // brass laid flush, on the matte builder (linear)
    auto         at = [&]( float a, float rad, float y )
    { return Vector3{ m_at.x + cosf( a ) * rad, y, m_at.z + sinf( a ) * rad }; };
    // A ring laid flush: short bars round a circle.
    auto ring = [&]( float rad, float wide, float y, Color k )
    {
        const int n = std::max( 24, (int)( rad * 14.0f ) );
        for ( int i = 0; i < n; ++i )
        {
            const float a0 = i * 2.0f * PI / n, a1 = ( i + 1 ) * 2.0f * PI / n;
            m_kit.m_cloth.m_color = k;
            flat( m_kit.m_cloth, at( a0, rad - wide, y ), at( a0, rad + wide, y ), at( a1, rad + wide, y ) );
            flat( m_kit.m_cloth, at( a0, rad - wide, y ), at( a1, rad + wide, y ), at( a1, rad - wide, y ) );
            m_kit.m_cloth.m_color = WHITE;
        }
    };
    if ( kind == "star" )
    {
        // The harbour star: fourteen points of brass, one for each port, on a dark round plate (size: radius).
        const float radius = size;
        for ( int i = 0; i < 56; ++i )
        {
            m_kit.m_cloth.m_color = { 9, 9, 11, 255 };
            flat( m_kit.m_cloth, { m_at.x, 0.004f, m_at.z }, at( i * PI / 28.0f, radius, 0.004f ),
                  at( ( i + 1 ) * PI / 28.0f, radius, 0.004f ) );
            m_kit.m_cloth.m_color = WHITE;
        }
        for ( int i = 0; i < 14; ++i )
        {
            const float a = i * PI / 7.0f, w = PI / 14.0f, len = i % 2 ? radius * 0.72f : radius * 0.94f;
            m_kit.m_cloth.m_color = { 190, 122, 34, 255 };
            flat( m_kit.m_cloth, { m_at.x, 0.009f, m_at.z }, at( a - w, radius * 0.3f, 0.009f ), at( a, len, 0.009f ) );
            m_kit.m_cloth.m_color = { 96, 58, 16, 255 };
            flat( m_kit.m_cloth, { m_at.x, 0.009f, m_at.z }, at( a, len, 0.009f ), at( a + w, radius * 0.3f, 0.009f ) );
            m_kit.m_cloth.m_color = WHITE;
        }
        ring( radius, 0.09f, 0.012f, Gilt );
        ring( radius * 0.3f, 0.06f, 0.012f, Gilt );
    }
    else if ( kind == "sectors" )
    {
        // The Hansetag's floor: fourteen sectors in brass, each port's colour at its rim.
        const float radius = size;
        for ( int i = 0; i < 14; ++i )
        {
            const float   a = i * PI / 7.0f - PI / 2.0f, side = 0.05f;
            const Vector3 across = { -sinf( a ) * side, 0.0f, cosf( a ) * side };
            const Vector3 p = at( a, radius * 0.16f, 0.007f ), q = at( a, radius, 0.007f );
            m_kit.m_cloth.m_color = Gilt;
            flat( m_kit.m_cloth, Vector3Subtract( p, across ), Vector3Add( p, across ), Vector3Add( q, across ) );
            flat( m_kit.m_cloth, Vector3Subtract( p, across ), Vector3Add( q, across ), Vector3Subtract( q, across ) );
            m_kit.m_cloth.m_color = WHITE;
            for ( int k = 0; k < 4; ++k )
            {
                const float a0 = a + ( 0.14f + k * 0.18f ) * PI / 7.0f, a1 = a0 + 0.18f * PI / 7.0f;
                // (Enamel plates worn dull, not signal paint.)
                enamel.m_color = tone( enamel, ColorBrightness( PortColours[i], -0.3f ) );
                flat( enamel, at( a0, radius * 0.89f, 0.008f ), at( a0, radius * 0.95f, 0.008f ),
                      at( a1, radius * 0.95f, 0.008f ) );
                flat( enamel, at( a0, radius * 0.89f, 0.008f ), at( a1, radius * 0.95f, 0.008f ),
                      at( a1, radius * 0.89f, 0.008f ) );
                enamel.m_color = WHITE;
            }
        }
        for ( float k : { 0.16f, 0.83f, 0.98f } ) ring( radius * k, 0.06f, 0.008f, Gilt );
    }
    else if ( kind == "rails" )
    {
        // Crane rails flush in the deck along x (size: their length), two of them, their grooves dark.
        const float half = size * 0.5f;
        for ( float z : { -0.8f, 0.8f } )
        {
            f.box( metal, Dark, f.place( 0.0f, 0.004f, z ), half, 0.004f, 0.16f );
            f.box( metal, Bare, f.place( 0.0f, 0.016f, z ), half, 0.012f, 0.045f );
            for ( float x = -half + 0.5f; x < half; x += 1.0f )
                f.box( metal, Iron, f.place( x, 0.01f, z ), 0.06f, 0.006f, 0.13f );
        }
    }
    else if ( kind == "runner" )
    {
        // A rubber runner down an alley (turned by the inlay's angle; size: its length): matte, ribbed across.
        const float  half = size * 0.5f;
        MeshBuilder &mat = m_kit.m_cloth;
        f.box( mat, { 12, 13, 14, 255 }, f.place( 0.0f, 0.007f, 0.0f ), half, 0.007f, 0.6f );
        for ( float x = -half + 0.15f; x < half; x += 0.22f )
            f.box( mat, { 22, 23, 25, 255 }, f.place( x, 0.016f, 0.0f ), 0.05f, 0.003f, 0.52f );
        for ( float z : { -0.64f, 0.64f } ) f.box( metal, Brass, f.place( 0.0f, 0.01f, z ), half, 0.008f, 0.03f );
    }
    else if ( kind == "pipes" )
    {
        // Irrigation along a bed (size: its length): a pipe on saddles, drippers, a valve's wheel.
        const float half = size * 0.5f;
        f.rod( metal, Copper, 0.0f, 0.16f, 0.0f, 0.06f, size );
        for ( float x = -half + 0.4f; x < half; x += 1.2f )
        {
            f.box( metal, Dark, f.place( x, 0.06f, 0.0f ), 0.06f, 0.06f, 0.11f );
            f.pipe( metal, Iron, { { x + 0.5f, 0.2f, 0.0f }, { x + 0.5f, 0.3f, 0.12f }, { x + 0.5f, 0.22f, 0.24f } },
                    0.018f );
        }
        f.cyl( metal, Iron, -half + 0.3f, 0.16f, 0.0f, 0.04f, 0.22f, 8 );
        f.cyl( enamel, Crimson, -half + 0.3f, 0.38f, 0.0f, 0.16f, 0.035f, 12 );
    }
    else if ( kind == "tub" )
    {
        // A planting tub of welded plate, its seams and lifting lugs; earth and what grows in it.
        f.box( metal, Iron, f.place( 0.0f, 0.3f, 0.0f ), 0.82f, 0.3f, 0.5f );
        f.box( metal, Brass, f.place( 0.0f, 0.62f, 0.0f ), 0.86f, 0.025f, 0.54f );
        f.box( m_kit.m_rock, { 70, 52, 40, 255 }, f.place( 0.0f, 0.655f, 0.0f ), 0.76f, 0.012f, 0.44f );
        for ( float x : { -0.55f, 0.0f, 0.55f } )
        {
            f.box( metal, Bare, f.place( x, 0.3f, 0.51f ), 0.02f, 0.3f, 0.012f );
            f.ball( enamel, { 74, 132, 62, 255 }, x, 0.82f, 0.0f, { 0.24f, 0.2f, 0.24f }, 0.35f );
            f.ball( enamel, { 120, 160, 70, 255 }, x + 0.18f, 0.74f, 0.2f, { 0.15f, 0.12f, 0.15f }, 0.35f );
        }
        f.block( 0.0f, 0.0f, 0.7f );
    }
    else if ( kind == "growlamp" )
    {
        // A grow lamp: a post, an arm with a long hood, violet-white light on the bed.
        f.cyl( metal, Iron, 0.0f, 0.0f, 0.0f, 0.06f, 2.5f, 8 );
        f.box( metal, Dark, f.place( 0.0f, 0.06f, 0.0f ), 0.22f, 0.06f, 0.22f );
        f.box( metal, Iron, f.place( 0.0f, 2.5f, 0.32f ), 0.04f, 0.04f, 0.34f );
        f.box( enamel, JadeDark, f.place( 0.0f, 2.46f, 0.66f ), 0.7f, 0.07f, 0.16f );
        f.glow( 0.0f, 2.38f, 0.66f, { 0.62f, 0.012f, 0.1f }, { 4.2f, 2.6f, 4.8f, 0.0f } );
        f.light( 0.0f, 2.1f, 0.7f, "soft", 7.0f, 5.0f );
        f.block( 0.0f, 0.0f, 0.2f );
    }
    else if ( kind == "wood" )
    {
        // The one piece of real wood aboard: a board with its grain, in a brass frame, under glass, lamp-lit.
        const float y = 2.0f;
        f.soft( metal, Brass, f.place( 0.0f, y, 0.05f ), 0.92f, 0.58f, 0.045f, 0.06f );
        f.box( enamel, Night, f.place( 0.0f, y, 0.09f ), 0.82f, 0.48f, 0.014f );
        for ( int i = 0; i < 9; ++i )
        {
            const Color grain[3] = { { 150, 98, 54, 255 }, { 172, 116, 64, 255 }, { 124, 78, 44, 255 } };
            f.box( enamel, grain[( i * 2 + i / 3 ) % 3], f.place( 0.0f, y - 0.36f + i * 0.09f, 0.11f ), 0.68f, 0.046f,
                   0.012f );
        }
        f.hoop( enamel, { 92, 56, 32, 255 }, 0.22f, y - 0.03f, 0.125f, 0.08f, 0.0f, 2.0f * PI, 0.016f );
        f.box( metal, Brass, f.place( 0.0f, y - 0.72f, 0.06f ), 0.3f, 0.06f, 0.015f );
        f.box( metal, Dark, f.place( 0.0f, y + 0.8f, 0.2f ), 0.4f, 0.05f, 0.07f );
        f.glow( 0.0f, y + 0.74f, 0.22f, { 0.36f, 0.01f, 0.04f }, { 6.0f, 4.4f, 2.2f, 0.0f } );
        f.light( 0.0f, y + 0.5f, 0.7f, "soft", 4.0f, 3.0f );
    }
}

}   // namespace spaceopera

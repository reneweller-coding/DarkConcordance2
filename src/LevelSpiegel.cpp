/**
 * @file LevelSpiegel.cpp
 * @brief   What the rooms of the mirror field are known by (sets/spiegel.txt): the suit lock, the mirror skiff, the
 *          guy-wire winch, the corner of a mirror sail with its ring standing out into space, the store of folded foil,
 *          the steering gear of one mirror, the sun sensor on its mount, the burning spot on the scorched deck, the
 *          control gyros, the cluster of gas jets, and the focusing platform in the last hall.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::spiegel( const std::string &name, unsigned v )
{
    using namespace sund;
    if ( name.rfind( "sf_", 0 ) != 0 ) return false;
    const Vector4 Sun = { 7.0f, 5.2f, 2.0f, 0.0f }, Gold = { 4.8f, 3.2f, 0.7f, 0.0f }, Ice = { 0.8f, 2.6f, 4.2f, 0.0f },
                  Frost = { 2.6f, 3.2f, 4.2f, 0.0f }, Go = { 0.4f, 3.4f, 1.1f, 0.0f },
                  Stop = { 4.8f, 0.45f, 0.2f, 0.0f };
    const Color   Silver = { 196, 208, 222, 255 }, SilverDim = { 138, 152, 172, 255 }, Navy = { 38, 48, 74, 255 },
                  Gilt = { 226, 180, 76, 255 }, Char = { 22, 20, 20, 255 }, Ember = { 120, 52, 28, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel;

    auto stripes = [&]( float x, float z, float half, float wide )
    {
        const int n = std::max( 2, (int)( half * 4.0f ) );
        for ( int i = 0; i < n; ++i )
            box( enamel, i % 2 ? Gilt : Char, place( x - half + ( i + 0.5f ) * 2.0f * half / n, 0.008f, z ), half / n,
                 0.008f, wide );
    };
    // A mirror: its middle, half width and height, how it is turned and leans back; a thin pale sheet in a lattice, spars
    // behind it, two glints across it.
    auto mirror = [&]( float x, float y, float z, float hw, float hh, float spin, float lean )
    {
        const Matrix m = place( x, y, z, spin, -lean );
        box( enamel, Silver, m, hw, hh, 0.015f );
        const int nx = std::max( 2, (int)( hw * 2.0f ) ), ny = std::max( 2, (int)( hh * 2.0f ) );
        for ( int i = 0; i <= nx; ++i )
            box( metal, Navy, by( m, -hw + i * 2.0f * hw / nx, 0.0f, 0.022f ), 0.018f, hh, 0.006f );
        for ( int i = 0; i <= ny; ++i )
            box( metal, Navy, by( m, 0.0f, -hh + i * 2.0f * hh / ny, 0.022f ), hw, 0.018f, 0.006f );
        for ( int i = 0; i < nx; ++i )
            for ( int j = 0; j < ny; ++j )
                if ( rnd( (unsigned)( i * 11 + j + (int)( x * 7.0f ) + 90 ) ) > 0.62f )
                    box( enamel, SilverDim,
                         by( m, -hw + ( i + 0.5f ) * 2.0f * hw / nx, -hh + ( j + 0.5f ) * 2.0f * hh / ny, 0.018f ),
                         hw / nx - 0.03f, hh / ny - 0.03f, 0.004f );
        for ( float s : { -1.0f, 1.0f } ) box( metal, Steel, by( m, s * hw, 0.0f, -0.02f ), 0.05f, hh + 0.05f, 0.05f );
        for ( float s : { -1.0f, 1.0f } ) box( metal, Steel, by( m, 0.0f, s * hh, -0.02f ), hw + 0.05f, 0.05f, 0.05f );
        for ( int i = 0; i < 2; ++i )
        {
            const Vector3 w = Vector3Transform( { -hw * 0.45f + i * hw * 0.8f, hh * 0.3f - i * hh * 0.55f, 0.05f }, m );
            m_kit.m_glows.push_back( { w, { 0.07f, 0.07f, 0.02f }, Frost } );
        }
    };
    // A white work lamp on a thin post.
    auto post = [&]( float x, float z, float h, const char *colour = "white", float power = 3.0f )
    {
        cyl( metal, Steel, x, 0.0f, z, 0.045f, h, 8 );
        box( metal, Char, place( x, h + 0.09f, z ), 0.2f, 0.07f, 0.12f );
        glow( x, h + 0.01f, z + 0.02f, { 0.16f, 0.02f, 0.08f }, Frost );
        light( x, h - 0.2f, z + 0.3f, colour, power, 5.0f );
    };
    auto tank = [&]( float x, float y, float z, float r, float len, Color k )
    {
        rod( enamel, k, x, y, z, r, len, 24 );
        for ( float s : { -0.5f, 0.5f } ) ball( enamel, k, x + s * len, y, z, { r * 0.55f, r, r } );
        for ( float s : { -0.3f, 0.3f } ) rod( metal, Gilt, x + s * len, y, z, r + 0.035f, 0.09f, 24 );
    };

    m_painted = true;
    const Mark from = mark();
    if ( name == "sf_lock" )
    {
        // The suit lock: two round hatches in a frame of ribs, four suits in their cradles, the air gauges and a red bar.
        box( enamel, Navy, place( 0.0f, 1.55f, 0.1f ), 4.1f, 1.55f, 0.1f );
        for ( float x : { -0.95f, 0.95f } )
        {
            drum( metal, Steel, x, 1.3f, 0.25f, 0.92f, 0.14f, 0.0f, 32 );
            drum( enamel, Silver, x, 1.3f, 0.34f, 0.76f, 0.08f, 0.0f, 32 );
            drum( metal, Char, x, 1.45f, 0.4f, 0.24f, 0.03f, 0.0f, 20 );
            glow( x, 1.45f, 0.43f, { 0.14f, 0.14f, 0.006f }, { 0.1f, 0.3f, 0.6f, 0.0f } );
            wheel( Gilt, x, 0.95f, 0.5f, 0.3f );
            for ( int i = 0; i < 10; ++i )
            {
                const float a = i * PI / 5.0f;
                drum( metal, Gilt, x + 0.84f * cosf( a ), 1.3f + 0.84f * sinf( a ), 0.34f, 0.055f, 0.05f, 0.0f, 8 );
            }
        }
        box( enamel, Gilt, place( 0.0f, 2.42f, 0.25f ), 1.95f, 0.11f, 0.06f );
        glow( 0.0f, 2.62f, 0.24f, { 0.9f, 0.05f, 0.03f }, Stop );
        for ( float x : { -3.55f, -2.55f, 2.55f, 3.55f } )
        {
            soft( enamel, Char, place( x, 1.25f, 0.24f ), 0.42f, 1.15f, 0.05f, 0.03f );
            box( metal, Steel, place( x, 0.12f, 0.55f ), 0.34f, 0.12f, 0.3f );
            // The suit hung in it: pale, with its helmet and pack.
            for ( float s : { -0.14f, 0.14f } )
                soft( enamel, Silver, place( x + s, 0.62f, 0.55f ), 0.11f, 0.4f, 0.13f, 0.06f );
            soft( enamel, Silver, place( x, 1.35f, 0.55f ), 0.29f, 0.36f, 0.19f, 0.1f );
            for ( float s : { -0.38f, 0.38f } )
                soft( enamel, Silver, place( x + s, 1.25f, 0.55f ), 0.09f, 0.4f, 0.1f, 0.05f );
            ball( enamel, Silver, x, 1.95f, 0.58f, { 0.23f, 0.23f, 0.23f } );
            ball( metal, Gilt, x, 1.94f, 0.72f, { 0.15f, 0.13f, 0.1f } );
            box( enamel, x < 0.0f ? Wine : Jade, place( x, 1.42f, 0.76f ), 0.13f, 0.1f, 0.02f );
        }
        for ( int i = 0; i < 3; ++i ) gauge( -0.34f + i * 0.34f, 2.12f, 0.24f, 0.13f, -0.4f + 0.4f * i, i == 2 );
        stripes( 0.0f, 1.05f, 2.0f, 0.12f );
        soft( enamel, Navy, place( 0.0f, 0.24f, 1.6f ), 1.6f, 0.07f, 0.24f, 0.03f );
        for ( float x : { -1.3f, 1.3f } ) box( metal, Steel, place( x, 0.09f, 1.6f ), 0.06f, 0.09f, 0.18f );
        for ( float x : { -2.9f, 2.9f } )
        {
            box( metal, Char, place( x, 3.0f, 0.35f ), 0.55f, 0.07f, 0.14f );
            glow( x, 2.91f, 0.35f, { 0.48f, 0.02f, 0.09f }, Frost );
            light( x, 2.5f, 1.2f, "white", 3.0f, 4.4f );
        }
        light( 0.0f, 2.2f, 1.4f, "amber", 2.4f, 3.8f );
        for ( float x : { -3.5f, -2.5f, -1.2f, 0.0f, 1.2f, 2.5f, 3.5f } ) block( x, 0.45f, 0.55f );
        for ( float x : { -1.0f, 1.0f } ) block( x, 1.6f, 0.4f );
    }
    else if ( name == "sf_skiff" )
    {
        // The mirror skiff on its cradle: a spindle of a boat with a clear bubble, outriggers with pads, the polishing
        // roll under its nose, two gas bottles, a sheet of new foil rolled out beside it.
        for ( float x : { -2.0f, 1.6f } )
        {
            box( metal, Gilt, place( x, 0.16f, 0.0f ), 0.14f, 0.16f, 0.95f );
            for ( float z : { -0.7f, 0.7f } ) pipe( metal, Gilt, { { x, 0.2f, z }, { x, 0.75f, z * 0.55f } }, 0.06f );
        }
        tank( -0.2f, 1.1f, 0.0f, 0.72f, 4.2f, Silver );
        lathe( enamel, Gilt, 0.0f, 0.0f, 0.0f, { { 0.0f, 0.0f }, { 0.01f, 0.01f } }, 6 );
        ball( enamel, Navy, 2.7f, 1.1f, 0.0f, { 1.1f, 0.6f, 0.62f }, 0.0f, 14 );
        ball( metal, Char, 1.55f, 1.62f, 0.0f, { 0.75f, 0.52f, 0.55f }, 0.0f, 14 );
        glow( 1.55f, 1.62f, 0.5f, { 0.4f, 0.16f, 0.05f }, Ice );
        for ( float z : { -1.0f, 1.0f } )
        {
            box( enamel, Gilt, place( -0.6f, 1.0f, z * 0.95f ), 1.4f, 0.06f, 0.34f );
            tank( -0.8f, 1.22f, z * 1.15f, 0.22f, 1.7f, z > 0 ? Wine : Jade );
            for ( float x : { -1.9f, 0.7f } )
            {
                pipe( metal, Steel, { { x, 1.0f, z * 1.0f }, { x + 0.2f, 0.07f, z * 1.55f } }, 0.05f );
                cyl( metal, Char, x + 0.2f, 0.0f, z * 1.55f, 0.2f, 0.07f, 14 );
            }
            glow( 0.85f, 1.02f, z * 1.3f, { 0.06f, 0.04f, 0.04f }, z > 0 ? Stop : Go );
        }
        for ( float y : { 0.7f, 1.45f } )
            for ( float z : { -0.35f, 0.35f } )
            {
                lathe( metal, Steel, -2.95f, y, z, { { 0.0f, 0.0f }, { 0.2f, 0.01f }, { 0.12f, 0.26f } }, 14 );
                glow( -3.05f, y + 0.02f, z, { 0.05f, 0.1f, 0.1f }, Ice );
            }
        rod( enamel, Silver, 3.55f, 0.28f, 0.0f, 0.24f, 0.2f, 16 );
        box( enamel, Silver, place( 0.2f, 0.02f, 2.0f ), 2.6f, 0.012f, 0.55f );
        rod( enamel, SilverDim, 2.95f, 0.24f, 2.0f, 0.22f, 0.3f, 20 );
        stripes( 0.0f, -1.95f, 3.4f, 0.1f );
        post( -3.6f, -1.3f, 2.9f );
        post( 3.6f, -1.3f, 2.9f );
        light( 1.6f, 2.0f, 1.0f, "cold", 2.6f, 4.0f );
        for ( float x : { -2.6f, -1.3f, 0.0f, 1.3f, 2.6f } ) block( x, 0.0f, 1.2f );
    }
    else if ( name == "sf_winch" )
    {
        // The guy-wire winch: two drums on a bed, their wires running up and out to the sails, the brake wheel, the
        // tension dials.
        box( metal, Navy, place( 0.0f, 0.12f, 0.0f ), 3.7f, 0.12f, 1.15f );
        stripes( 0.0f, 1.3f, 3.7f, 0.11f );
        for ( float x : { -1.85f, 1.85f } )
        {
            rod( metal, Char, x, 1.2f, 0.0f, 0.72f, 1.6f, 28 );
            for ( int i = 0; i < 13; ++i ) rod( metal, Steel, x - 0.72f + i * 0.12f, 1.2f, 0.0f, 0.76f, 0.05f, 28 );
            for ( float s : { -0.86f, 0.86f } )
            {
                rod( enamel, Gilt, x + s, 1.2f, 0.0f, 0.98f, 0.1f, 32 );
                soft( enamel, Silver, place( x + s * 1.19f, 0.72f, 0.0f ), 0.07f, 0.72f, 0.66f, 0.04f );
            }
            pipe( metal, Silver, { { x, 1.95f, -0.2f }, { x * 1.55f, 4.3f, -2.3f }, { x * 2.3f, 6.2f, -4.4f } },
                  0.035f );
            pipe( metal, Silver, { { x + 0.35f, 1.9f, -0.3f }, { x * 0.5f, 4.6f, -2.8f } }, 0.02f );
            block( x, 0.0f, 1.05f );
        }
        soft( enamel, Navy, place( 0.0f, 0.75f, -0.25f ), 0.5f, 0.55f, 0.55f, 0.08f );
        for ( int i = 0; i < 3; ++i ) gauge( -0.32f + i * 0.32f, 1.5f, 0.34f, 0.13f, 0.5f - 0.3f * i, i == 0 );
        wheel( Crimson, 0.0f, 0.85f, 0.65f, 0.38f );
        glow( 0.0f, 1.85f, -0.25f, { 0.1f, 0.1f, 0.1f }, Gold );
        block( 0.0f, 0.0f, 0.7f );
        post( -3.55f, -0.8f, 3.1f );
        post( 3.55f, -0.8f, 3.1f );
        light( 0.0f, 2.4f, 1.2f, "cold", 3.0f, 5.0f );
    }
    else if ( name == "sf_sail" )
    {
        // The corner of a mirror sail: the great ring standing out over the edge, the sail stretched from it in two
        // pale leaves, its booms and shrouds, the cleats on the deck.
        const float z = -1.6f;
        mirror( -2.35f, 2.3f, z - 0.2f, 1.95f, 1.75f, 0.16f, 0.12f );
        mirror( 2.35f, 2.3f, z - 0.2f, 1.95f, 1.75f, -0.16f, 0.12f );
        hoop( metal, Gilt, 0.0f, 2.7f, z + 0.15f, 1.3f, 0.0f, 2.0f * PI, 0.17f );
        hoop( metal, Steel, 0.0f, 2.7f, z + 0.18f, 0.9f, 0.0f, 2.0f * PI, 0.05f );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI / 4.0f;
            pipe( metal, Silver, { { 0.0f, 2.7f, z + 0.3f }, { 1.3f * cosf( a ), 2.7f + 1.3f * sinf( a ), z + 0.15f } },
                  0.025f );
        }
        drum( metal, Char, 0.0f, 2.7f, z + 0.3f, 0.28f, 0.2f );
        glow( 0.0f, 2.7f, z + 0.43f, { 0.12f, 0.12f, 0.012f }, Gold );
        truss( metal, SilverDim, { 0.0f, 0.3f, -0.2f }, { 0.0f, 1.45f, z + 0.1f }, 0.18f, 0.04f );
        box( metal, Navy, place( 0.0f, 0.14f, -0.2f ), 0.75f, 0.14f, 0.65f );
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Silver, { { s * 4.3f, 4.05f, z - 0.4f }, { s * 4.4f, 0.12f, 0.9f } }, 0.022f );
            pipe( metal, Silver, { { s * 1.2f, 3.3f, z + 0.15f }, { s * 2.7f, 0.12f, 0.9f } }, 0.022f );
            for ( float x : { 2.7f, 4.4f } )
            {
                box( metal, Gilt, place( s * x, 0.07f, 0.9f ), 0.26f, 0.07f, 0.2f );
                rod( metal, Steel, s * x, 0.2f, 0.9f, 0.07f, 0.42f, 10 );
                block( s * x, 0.9f, 0.3f );
            }
        }
        stripes( 0.0f, 0.65f, 3.3f, 0.09f );
        post( -1.35f, 0.2f, 2.0f, "cold", 2.6f );
        post( 1.35f, 0.2f, 2.0f, "cold", 2.6f );
        light( 0.0f, 3.4f, 0.4f, "key", 3.4f, 6.0f );
        light( -3.0f, 1.6f, 0.2f, "cold", 2.4f, 4.5f );
        light( 3.0f, 1.6f, 0.2f, "cold", 2.4f, 4.5f );
        block( 0.0f, -0.2f, 0.85f );
        for ( int i = 0; i < 9; ++i ) block( -4.0f + i, -1.75f, 0.55f );
    }
    else if ( name == "sf_foil" )
    {
        // The store of foil: a rack of great rolls, gold and silver, one drawn off over the folding table.
        for ( float x : { -3.6f, -1.2f, 1.2f, 3.6f } )
        {
            box( metal, Navy, place( x, 1.35f, 0.3f ), 0.09f, 1.35f, 0.26f );
            block( x, 0.4f, 0.5f );
        }
        for ( int f = 0; f < 3; ++f )
            for ( int i = 0; i < 3; ++i )
            {
                const float x = -2.4f + i * 2.4f, y = 0.42f + f * 0.82f;
                const Color k = ( f + i ) % 3 == 0 ? Gilt : ( f + i ) % 3 == 1 ? Silver : SilverDim;
                rod( enamel, k, x, y, 0.52f, 0.34f, 2.1f, 24 );
                for ( float s : { -0.8f, 0.1f, 0.75f } ) rod( enamel, Navy, x + s, y, 0.52f, 0.35f, 0.07f, 24 );
                rod( metal, Char, x, y, 0.52f, 0.09f, 2.3f, 10 );
            }
        soft( enamel, Navy, place( 0.4f, 0.72f, 2.0f ), 2.2f, 0.06f, 0.6f, 0.02f );
        for ( float x : { -1.6f, 2.4f } ) box( metal, Steel, place( x, 0.33f, 2.0f ), 0.07f, 0.33f, 0.5f );
        box( enamel, Gilt, place( 0.0f, 0.8f, 2.0f ), 1.5f, 0.012f, 0.55f );
        box( enamel, Gilt, place( -1.55f, 0.4f, 2.0f, 0.0f ), 0.012f, 0.4f, 0.55f );
        for ( int i = 0; i < 4; ++i )
            box( enamel, i % 2 ? Silver : Gilt, place( 2.0f, 0.82f + i * 0.04f, 2.0f, 0.15f * i ), 0.38f, 0.02f, 0.4f );
        pipe( metal, Signal, { { -0.6f, 0.84f, 1.6f }, { 0.4f, 0.84f, 2.35f } }, 0.02f );
        for ( float x : { -1.9f, 1.9f } )
        {
            box( metal, Char, place( x, 2.95f, 0.9f ), 0.5f, 0.06f, 0.12f );
            glow( x, 2.87f, 0.9f, { 0.44f, 0.02f, 0.08f }, Frost );
            light( x, 2.4f, 1.5f, "white", 2.8f, 4.2f );
        }
        light( 0.0f, 1.4f, 2.6f, "amber", 2.2f, 3.2f );
        for ( float x : { -2.4f, 0.0f, 2.4f } ) block( x, 0.5f, 0.75f );
        for ( float x : { -1.2f, 0.4f, 2.0f } ) block( x, 2.0f, 0.65f );
    }
    else if ( name == "sf_steering" )
    {
        // The steering gear of one mirror: the great toothed quadrant, the worm and its motor, the small mirror it turns
        // above, and the control desk someone has wired into.
        box( metal, Navy, place( -0.7f, 0.12f, -0.2f ), 2.9f, 0.12f, 0.85f );
        for ( int i = 0; i <= 28; ++i )
        {
            const float a = PI * ( 0.04f + 0.92f * i / 28.0f );
            box( metal, Gilt, place( -0.9f - 2.25f * cosf( a ), 0.55f + 2.25f * sinf( a ), -0.3f, 0.0f ), 0.09f, 0.09f,
                 0.16f );
        }
        hoop( enamel, Gilt, -0.9f, 0.55f, -0.3f, 2.02f, 0.1f, PI - 0.1f, 0.16f );
        for ( int i = 1; i < 6; ++i )
        {
            const float a = i * PI / 6.0f;
            pipe( metal, Steel,
                  { { -0.9f, 0.55f, -0.3f }, { -0.9f + 2.0f * cosf( a ), 0.55f + 2.0f * sinf( a ), -0.3f } }, 0.07f );
        }
        drum( metal, Char, -0.9f, 0.55f, -0.1f, 0.42f, 0.3f );
        drum( enamel, Gilt, -0.9f, 0.55f, 0.06f, 0.2f, 0.06f );
        mirror( -0.9f, 3.55f, -0.75f, 1.7f, 0.85f, 0.0f, 0.35f );
        pipe( metal, Steel, { { -0.9f, 0.6f, -0.55f }, { -0.9f, 3.3f, -0.85f } }, 0.12f );
        soft( enamel, Silver, place( -3.0f, 0.75f, -0.1f ), 0.5f, 0.5f, 0.5f, 0.1f );
        rod( metal, Steel, -2.2f, 0.75f, -0.1f, 0.16f, 1.1f, 14 );
        for ( int i = 0; i < 8; ++i ) rod( metal, Char, -2.65f + i * 0.13f, 0.75f, -0.1f, 0.24f, 0.05f, 14 );
        // The desk, its cover off.
        desk( 2.9f, 0.45f, -0.35f, 0.95f, 2u, 2 );
        for ( int i = 0; i < 4; ++i )
            pipe( enamel, i % 2 ? Crimson : Signal,
                  { { 2.3f + i * 0.3f, 0.8f, 0.8f },
                    { 2.0f + i * 0.4f, 0.05f, 1.45f },
                    { 0.8f, 0.05f, 0.4f + i * 0.1f } },
                  0.028f );
        soft( enamel, Char, place( 3.2f, 1.25f, 0.45f, -0.35f ), 0.18f, 0.12f, 0.12f, 0.02f );
        glow( 3.2f, 1.4f, 0.45f, { 0.05f, 0.03f, 0.05f }, Stop );
        stripes( -0.7f, 1.0f, 2.9f, 0.11f );
        post( -3.7f, -0.8f, 2.9f );
        light( -0.9f, 2.4f, 1.0f, "amber", 3.0f, 4.6f );
        light( 2.9f, 1.8f, 1.3f, "cold", 2.6f, 3.6f );
        for ( float x : { -3.0f, -2.0f, -0.9f, 0.3f, 1.2f } ) block( x, -0.2f, 0.75f );
        block( 2.9f, 0.45f, 0.85f );
    }
    else if ( name == "sf_sensor" )
    {
        // The sun sensor on its mount: a turret of three legs, a ring mount, the great tube with its baffles looking up
        // and out, smaller finders beside it, the reading posts.
        cyl( metal, Navy, 0.0f, 0.0f, 0.0f, 1.55f, 0.22f, 36 );
        arc( metal, Gilt, 0.0f, 0.24f, 0.0f, 1.45f, 0.0f, 2.0f * PI, 0.05f );
        for ( int i = 0; i < 24; ++i )
        {
            const float a = i * PI / 12.0f;
            box( enamel, i % 2 ? Gilt : Char, place( 1.85f * cosf( a ), 0.01f, 1.85f * sinf( a ), -a ), 0.14f, 0.01f,
                 0.12f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Silver, place( s * 0.95f, 1.15f, 0.0f ), 0.18f, 0.95f, 0.5f, 0.08f );
            drum( metal, Gilt, s * 1.16f, 1.85f, 0.0f, 0.34f, 0.1f, PI * 0.5f );
        }
        for ( int i = 0; i < 7; ++i )
        {
            const float t = i / 6.0f;
            cyl( enamel, i % 2 ? Silver : Navy, 0.0f, 1.25f + t * 1.9f, 0.55f - t * 1.5f, 0.62f + 0.05f * i, 0.34f,
                 28 );
        }
        cyl( metal, Char, 0.0f, 3.5f, -0.95f, 0.8f, 0.08f, 28 );
        glow( 0.0f, 3.6f, -0.95f, { 0.45f, 0.015f, 0.45f }, Gold );
        for ( float s : { -1.0f, 1.0f } )
        {
            cyl( enamel, Gilt, s * 0.95f, 2.2f, -0.15f, 0.2f, 0.9f, 18 );
            glow( s * 0.95f, 3.12f, -0.15f, { 0.13f, 0.01f, 0.13f }, Ice );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Navy, place( s * 3.0f, 0.55f, 0.5f, -s * 0.5f ), 0.55f, 0.55f, 0.3f, 0.06f );
            show( "nav", place( s * 3.0f, 0.75f, 0.5f, -s * 0.5f ), 0.0f, 0.42f, 0.26f, 0.32f, false );
            pipe( enamel, Char, { { s * 2.6f, 0.05f, 0.4f }, { s * 2.0f, 0.05f, 0.9f }, { s * 1.3f, 0.2f, 0.4f } },
                  0.06f );
            post( s * 2.9f, -1.2f, 2.6f );
            block( s * 3.0f, 0.5f, 0.55f );
        }
        light( 0.0f, 2.2f, 1.6f, "cold", 3.0f, 4.8f );
        block( 0.0f, -0.1f, 1.45f );
    }
    else if ( name == "sf_spot" )
    {
        // The burning spot: the deck scorched black in rings, its plates glowing and curled where the beam stands, the
        // column of light in the dust, a mast that was too near.
        cyl( metal, Ember, 0.0f, 0.0f, 0.0f, 2.3f, 0.012f, 48 );
        cyl( metal, Char, 0.0f, 0.012f, 0.0f, 1.75f, 0.012f, 48 );
        for ( int i = 0; i < 34; ++i )
        {
            const float a = i * 0.71f, r = 2.1f + rnd( i ) * 1.3f;
            cyl( metal, Char, r * cosf( a ) * 1.15f, 0.0f, r * sinf( a ) * 0.8f, 0.18f + 0.3f * rnd( i + 50 ),
                 0.006f + 0.0002f * i, 10 );
        }
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f, r = 1.05f + 0.25f * rnd( i + 7 );
            glow( r * cosf( a ), 0.04f, r * sinf( a ), { 0.12f, 0.014f, 0.05f + 0.05f * rnd( i ) },
                  { 5.0f, 1.5f, 0.2f, 0.0f } );
        }
        cyl( enamel, { 255, 236, 180, 255 }, 0.0f, 0.02f, 0.0f, 0.85f, 0.014f, 36 );
        for ( float s : { -0.45f, 0.0f, 0.45f } ) glow( s, 0.05f, s * 0.4f, { 0.2f, 0.006f, 0.3f }, Sun );
        glow( 0.0f, 0.06f, 0.0f, { 0.55f, 0.008f, 0.55f }, Sun );
        column( 0.0f, 3.4f, 0.0f, 0.2f, 3.3f, { 0.75f, 0.58f, 0.24f, 0.0f } );
        column( 0.0f, 5.4f, 0.0f, 0.55f, 1.6f, { 0.14f, 0.1f, 0.04f, 0.0f } );
        for ( int i = 0; i < 9; ++i )   // plates curled up at the rim
        {
            const float a = i * 0.7f + 0.3f, r = 1.9f;
            box( metal, i % 2 ? SilverDim : Ember, place( r * cosf( a ), 0.14f, r * sinf( a ), -a + 1.57f, 0.7f ), 0.3f,
                 0.02f, 0.2f );
        }
        // A mast bent over, its lamp dead; a drum of coolant burst; a survey tripod warning.
        pipe( metal, SilverDim, { { -3.4f, 0.0f, -1.0f }, { -3.3f, 1.6f, -1.0f }, { -2.5f, 2.2f, -0.7f } }, 0.09f );
        box( metal, Char, place( -2.45f, 2.14f, -0.68f, 0.3f, 0.5f ), 0.28f, 0.09f, 0.15f );
        ball( metal, Char, -3.4f, 0.0f, -1.0f, { 0.4f, 0.2f, 0.4f }, 0.3f );
        tank( 3.1f, 0.34f, 1.0f, 0.34f, 1.0f, Jade );
        ball( metal, Char, 2.55f, 0.0f, 1.0f, { 0.55f, 0.04f, 0.4f }, 0.3f );
        for ( float x : { 3.0f, 3.7f } )
        {
            box( enamel, Gilt, place( x, 0.7f, -1.2f, -0.4f ), 0.3f, 0.28f, 0.03f );
            box( metal, Steel, place( x, 0.24f, -1.2f ), 0.03f, 0.24f, 0.03f );
            glow( x, 1.08f, -1.2f, { 0.06f, 0.06f, 0.06f }, Stop );
        }
        light( 0.0f, 1.3f, 0.0f, "amber", 6.5f, 6.0f, 0.25f );
        light( 0.0f, 3.5f, 1.0f, "amber", 2.5f, 5.0f );
        block( 0.0f, 0.0f, 1.5f );
        block( -3.4f, -1.0f, 0.4f );
        block( 3.1f, 1.0f, 0.55f );
    }
    else if ( name == "sf_gyros" )
    {
        // The control gyros: three great wheels in their gimbals, turning on edge at three angles.
        box( metal, Navy, place( 0.0f, 0.1f, 0.0f ), 4.0f, 0.1f, 1.1f );
        stripes( 0.0f, 1.25f, 4.0f, 0.11f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.65f + i * 2.65f, y = 1.55f;
            for ( float s : { -1.22f, 1.22f } )
            {
                soft( enamel, Silver, place( x + s, 0.82f, 0.0f ), 0.09f, 0.72f, 0.32f, 0.04f );
                drum( metal, Gilt, x + s, 1.55f, 0.0f, 0.16f, 0.2f, PI * 0.5f, 14 );
            }
            hoop( enamel, Silver, x, y, 0.0f, 1.14f, 0.0f, 2.0f * PI, 0.07f );
            const float  a = 0.6f + i * 0.8f;
            const Matrix m =
                MatrixMultiply( MatrixRotateX( PI * 0.5f - 0.5f + 0.4f * i ), place( x, y, 0.0f, a - 1.4f ) );
            enamel.m_color = tone( enamel, Gilt );
            enamel.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, -0.09f, 0.0f ), m ), 0.86f, 0.18f, 36 );
            metal.m_color = Char;
            metal.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, -0.12f, 0.0f ), m ), 0.6f, 0.24f, 36 );
            metal.m_color = Steel;
            metal.cylinder( MatrixMultiply( MatrixTranslate( 0.0f, -0.2f, 0.0f ), m ), 0.17f, 0.4f, 16 );
            glow( x, 2.82f, 0.0f, { 0.1f, 0.06f, 0.1f }, i == 1 ? Stop : Go );
            light( x, 2.2f, 1.1f, i == 1 ? "amber" : "cold", 2.6f, 3.8f );
            block( x, 0.0f, 1.2f );
        }
        for ( float x : { -1.33f, 1.33f } )
            pipe( metal, Char, { { x, 0.25f, -0.8f }, { x, 1.0f, -0.9f }, { x + 0.5f, 0.25f, -0.8f } }, 0.08f );
    }
    else if ( name == "sf_jets" )
    {
        // The gas jets that hold the mirror: two great spheres of propellant, a manifold, four bells that point out.
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 2.55f;
            ball( enamel, s < 0.0f ? Silver : Gilt, x, 1.45f, -0.3f, { 1.15f, 1.15f, 1.15f }, 0.0f, 16 );
            arc( metal, Navy, x, 1.45f, -0.3f, 1.16f, 0.0f, 2.0f * PI, 0.07f );
            for ( float dx : { -0.7f, 0.7f } )
                pipe( metal, Steel, { { x + dx, 0.0f, 0.3f }, { x + dx * 0.8f, 1.0f, 0.0f } }, 0.09f );
            pipe( metal, Gilt, { { x, 2.55f, -0.3f }, { x, 3.0f, -0.3f }, { s * 0.6f, 2.3f, -0.2f } }, 0.11f );
            block( x, -0.3f, 1.25f );
        }
        soft( enamel, Navy, place( 0.0f, 1.35f, -0.25f ), 0.75f, 0.9f, 0.55f, 0.12f );
        for ( float x : { -0.42f, 0.42f } )
            for ( float y : { 0.95f, 1.75f } )
            {
                const Matrix m = MatrixMultiply( MatrixRotateX( PI * 0.5f ), place( x, y, 0.3f ) );
                metal.m_color = Silver;
                metal.lathe( m, { { 0.14f, 0.0f }, { 0.2f, 0.2f }, { 0.36f, 0.62f } }, 20 );
                hoop( metal, Gilt, x, y, 0.93f, 0.36f, 0.0f, 2.0f * PI, 0.035f );
                glow( x, y, 0.55f, { 0.1f, 0.1f, 0.05f }, Ice );
            }
        for ( int i = 0; i < 3; ++i ) gauge( -0.32f + i * 0.32f, 2.45f, 0.3f, 0.12f, 0.2f * i, i == 2 );
        for ( float x : { -1.3f, 1.3f } ) wheel( Crimson, x, 0.75f, 0.45f, 0.26f );
        pipe( metal, Steel, { { -2.0f, 0.5f, 0.55f }, { 2.0f, 0.5f, 0.55f } }, 0.09f );
        // Frost where the gas leaks.
        for ( int i = 0; i < 7; ++i )
            ball( enamel, { 224, 238, 248, 255 }, -1.0f + i * 0.33f, 0.0f, 1.3f + 0.3f * rnd( i ),
                  { 0.3f, 0.05f + 0.05f * rnd( i + 3 ), 0.25f }, 0.4f );
        stripes( 0.0f, 1.9f, 3.4f, 0.1f );
        light( 0.0f, 1.3f, 1.8f, "cold", 3.4f, 4.6f, 0.3f );
        post( -4.0f, 0.3f, 2.8f );
        post( 4.0f, 0.3f, 2.8f );
        block( 0.0f, -0.2f, 1.0f );
    }
    else if ( name == "sf_suits" )
    {
        // The duty room: a long bench with helmets on it, the charging rack for the air bottles, a board of who is out.
        box( enamel, Navy, place( 0.0f, 1.6f, 0.07f ), 2.4f, 0.75f, 0.07f );
        show( "cargo", place( 0.0f, 1.7f, 0.16f ), 0.0f, 1.0f, 0.55f, 0.01f, false );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -2.0f + i * 0.8f;
            cyl( enamel, i % 3 == 0 ? Wine : i % 3 == 1 ? Jade : Gilt, x, 0.0f, 0.4f, 0.17f, 0.85f, 14 );
            ball( metal, Steel, x, 0.92f, 0.4f, { 0.08f, 0.08f, 0.08f } );
        }
        soft( enamel, Silver, place( 0.0f, 0.45f, 1.35f ), 2.2f, 0.07f, 0.28f, 0.03f );
        for ( float x : { -1.9f, 1.9f } ) box( metal, Steel, place( x, 0.19f, 1.35f ), 0.06f, 0.19f, 0.22f );
        for ( float x : { -1.3f, 0.1f, 1.45f } )
        {
            ball( enamel, Silver, x, 0.75f, 1.35f, { 0.23f, 0.23f, 0.23f } );
            ball( metal, Gilt, x, 0.75f, 1.5f, { 0.15f, 0.12f, 0.1f } );
        }
        box( metal, Char, place( 0.0f, 2.6f, 0.3f ), 0.9f, 0.06f, 0.1f );
        glow( 0.0f, 2.52f, 0.3f, { 0.8f, 0.02f, 0.07f }, Frost );
        light( 0.0f, 2.1f, 1.2f, "soft", 3.0f, 4.2f );
        for ( float x : { -1.8f, -0.6f, 0.6f, 1.8f } ) block( x, 0.4f, 0.45f ), block( x, 1.35f, 0.35f );
    }
    else if ( name == "sf_panes" )
    {
        // Spare facets of mirror, stood on edge in two cradles, one cracked across.
        for ( float z : { 0.35f, 1.25f } )
        {
            box( metal, Gilt, place( 0.0f, 0.08f, z ), 2.3f, 0.08f, 0.3f );
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -1.7f + i * 1.13f + ( z > 1.0f ? 0.25f : 0.0f );
                mirror( x, 0.95f, z, 0.52f, 0.78f, 0.1f, z > 1.0f ? 0.12f : 0.2f );
                block( x, z, 0.5f );
            }
        }
        pipe( metal, Char, { { -0.5f, 1.6f, 1.35f }, { -0.3f, 1.1f, 1.42f }, { 0.05f, 0.4f, 1.48f } }, 0.012f );
        post( 2.6f, 0.7f, 2.4f, "cold", 2.6f );
        light( -1.0f, 2.2f, 1.8f, "white", 2.6f, 3.8f );
    }
    else if ( name == "sf_lens" )
    {
        // The focusing platform's array: five mirrors in an arc on their masts, all turned to one glass, the glass in its
        // gimbal, burning.
        for ( int i = 0; i < 5; ++i )
        {
            const float s = i - 2.0f, x = s * 2.55f, z = -0.9f + fabsf( s ) * 0.28f;
            cyl( metal, Navy, x, 0.0f, z - 0.25f, 0.16f, 1.7f, 12 );
            mirror( x, 2.7f, z, 1.15f, 1.15f, -s * 0.24f, 0.25f );
            pipe( metal, { 255, 214, 130, 255 }, { { x, 2.7f, z + 0.15f }, { 0.0f, 2.2f, 1.25f } }, 0.012f );
            block( x, z - 0.2f, 0.8f );
        }
        for ( float s : { -1.0f, 1.0f } )
            pipe( metal, Gilt, { { s * 1.6f, 0.0f, 1.3f }, { s * 1.45f, 2.2f, 1.25f } }, 0.13f );
        hoop( metal, Gilt, 0.0f, 2.2f, 1.25f, 1.38f, 0.0f, 2.0f * PI, 0.13f );
        hoop( enamel, Silver, 0.0f, 2.2f, 1.27f, 1.0f, 0.0f, 2.0f * PI, 0.09f );
        drum( metal, Silver, 0.0f, 2.2f, 1.25f, 0.5f, 0.12f );
        glow( 0.0f, 2.2f, 1.36f, { 0.3f, 0.3f, 0.03f }, Sun );
        light( 0.0f, 2.2f, 2.0f, "amber", 5.0f, 6.0f, 0.2f );
        for ( float x : { -4.6f, 4.6f } ) light( x, 3.0f, 1.0f, "cold", 3.4f, 5.0f );
        stripes( 0.0f, 2.2f, 5.0f, 0.12f );
        block( -1.55f, 1.3f, 0.35f );
        block( 1.55f, 1.3f, 0.35f );
    }
    else if ( name == "sf_anchor" )
    {
        // A guy wire made fast: the eye in the deck, the turnbuckle, the wire away into the dark.
        box( metal, Navy, place( 0.0f, 0.1f, 0.5f ), 0.55f, 0.1f, 0.4f );
        hoop( metal, Gilt, 0.0f, 0.22f, 0.5f, 0.24f, 0.0f, PI, 0.07f );
        rod( metal, Steel, 0.0f, 0.5f, 0.45f, 0.1f, 0.3f, 10 );
        pipe( metal, Silver, { { 0.0f, 0.4f, 0.5f }, { 0.3f, 2.4f, -0.2f }, { 0.9f, 5.0f, -1.6f } }, 0.03f );
        glow( 0.4f, 0.24f, 0.75f, { 0.04f, 0.04f, 0.04f }, Gold );
        block( 0.0f, 0.5f, 0.5f );
    }
    else if ( name == "sf_bottles" )
    {
        // Gas for the jets, lashed two deep.
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -0.8f + i * 0.4f, z = 0.3f + ( i % 2 ) * 0.28f;
            cyl( enamel, ( i + v ) % 3 == 0 ? Gilt : Silver, x, 0.0f, z, 0.17f, 1.25f, 14 );
            ball( metal, Steel, x, 1.3f, z, { 0.09f, 0.09f, 0.09f } );
        }
        box( metal, Crimson, place( 0.0f, 0.8f, 0.78f ), 1.05f, 0.04f, 0.02f );
        for ( float x : { -0.6f, 0.0f, 0.6f } ) block( x, 0.45f, 0.42f );
    }
    else if ( name == "sf_rolls" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float y = i < 2 ? 0.26f : 0.7f, z = i < 2 ? 0.3f + i * 0.55f : 0.57f;
            rod( enamel, i == 2 ? Gilt : Silver, 0.0f, y, z, 0.26f, 1.7f, 20 );
            rod( metal, Char, 0.0f, y, z, 0.07f, 1.9f, 8 );
        }
        for ( float x : { -0.6f, 0.6f } ) block( x, 0.55f, 0.55f );
    }
    else
        return false;
    // Each landmark as large as its room asks (the camera sees 14 m of floor): lamps, blocks and pictures with it.
    static const struct
    {
        const char *m_name;
        float       m_factor;
    } Larger[] = { { "sf_lock", 1.15f },  { "sf_skiff", 1.25f },    { "sf_winch", 1.20f },  { "sf_sail", 1.20f },
                   { "sf_foil", 1.15f },  { "sf_steering", 1.25f }, { "sf_sensor", 1.35f }, { "sf_spot", 1.30f },
                   { "sf_gyros", 1.15f }, { "sf_jets", 1.15f },     { "sf_suits", 1.50f },  { "sf_panes", 1.50f },
                   { "sf_lens", 1.30f } };
    for ( const auto &large : Larger )
        if ( name == large.m_name ) grow( from, large.m_factor );
    return true;
}

}   // namespace spaceopera

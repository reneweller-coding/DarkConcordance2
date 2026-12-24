/**
 * @file LevelDockers.cpp
 * @brief   What the rooms of the dockers' hall are known by (sets/dockers.txt): the soup kitchen with its cauldrons and
 *          the banners being painted, the tool pawn and the wall of the lost dockers' hooks, the strike fund, the old
 *          signal station with its levers, the battery room, the rows of benches, the speaker's rostrum under the
 *          flags of fourteen ports, the envoy's white chair; in the last hall the old ship's bell.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

void Level::PieceFrame::portFlag( int port, float x, float y, float z, float hw, float hh )
{
    using namespace sund;
    static const Color field[] = { Wine,  Jade,   Blue,   Cream, Night, Crimson, JadeDark,
                                   Slate, Signal, Copper, White, Wine,  Blue,    Jade };
    static const Color mark[] = { Cream,  Cream, White, Wine, Signal, White, Brass,
                                  Signal, Night, Cream, Blue, Signal, Cream, Signal };
    const int          n = ( port % 14 + 14 ) % 14;
    MeshBuilder       &enamel = m_kit.m_enamel;
    // The pole, the field and its border, then the port's figure.
    rod( m_kit.m_metal, Brass, x, y + hh + 0.04f, z, 0.022f, hw * 2.3f, 8 );
    box( enamel, field[n], place( x, y, z ), hw, hh, 0.012f );
    box( enamel, mark[n], place( x, y - hh + 0.04f, z + 0.014f ), hw, 0.035f, 0.004f );
    const float f = z + 0.016f, s = std::min( hw, hh ) * 0.62f;
    switch ( n % 7 )
    {
    case 0:   // a ring with its spokes: a station
        hoop( enamel, mark[n], x, y, f, s, 0.0f, 2.0f * PI, s * 0.14f );
        box( enamel, mark[n], place( x, y, f ), s, s * 0.1f, 0.004f );
        box( enamel, mark[n], place( x, y, f ), s * 0.1f, s, 0.004f );
        break;
    case 1:   // three bars: the holds
        for ( int i = -1; i <= 1; ++i )
            box( enamel, mark[n], place( x, y + i * s * 0.6f, f ), hw * 0.75f, s * 0.14f, 0.004f );
        break;
    case 2:   // a diamond
        box( enamel, mark[n], by( place( x, y, f ), 0.0f, 0.0f, 0.0f, PI * 0.25f ), s * 0.7f, s * 0.7f, 0.004f );
        break;
    case 3:   // a hook
        box( enamel, mark[n], place( x, y + s * 0.3f, f ), s * 0.12f, s * 0.6f, 0.004f );
        hoop( enamel, mark[n], x - s * 0.35f, y - s * 0.3f, f, s * 0.35f, PI, 2.0f * PI, s * 0.12f );
        break;
    case 4:   // two suns
        for ( float d : { -0.5f, 0.5f } )
            drum( enamel, mark[n], x + d * s, y - d * s * 0.6f, f, s * 0.42f, 0.008f, 0.0f, 16 );
        break;
    case 5:   // a cross of the northern lanes, set aslant
        for ( float a : { 0.8f, -0.8f } )
            box( enamel, mark[n], by( place( x, y, f ), 0.0f, 0.0f, 0.0f, a ), s * 1.05f, s * 0.13f, 0.004f );
        break;
    default:   // a star of a port: a disc with a ring about it
        drum( enamel, mark[n], x, y, f, s * 0.38f, 0.008f, 0.0f, 16 );
        hoop( enamel, mark[n], x, y, f, s * 0.8f, 0.0f, 2.0f * PI, s * 0.08f );
    }
}

bool Level::PieceFrame::dockers( const std::string &name, unsigned v )
{
    using namespace sund;
    const Vector4 Amb = { 4.4f, 2.6f, 0.7f, 0.0f }, Lamp = { 3.6f, 3.2f, 2.4f, 0.0f }, Go = { 0.4f, 3.6f, 1.1f, 0.0f },
                  Stop = { 4.8f, 0.45f, 0.2f, 0.0f }, Pure = { 3.6f, 3.9f, 4.2f, 0.0f };
    const Color   Armour = { 92, 98, 102, 255 }, Bread = { 172, 116, 62, 255 }, Soup = { 180, 108, 44, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rust = m_kit.m_rust;

    // A rib of the founders' hull armour standing at the wall, riveted.
    auto rib = [&]( float x, float z, float high )
    {
        soft( metal, Armour, place( x, high * 0.5f, z ), 0.14f, high * 0.5f, 0.16f, 0.02f );
        box( rust, Armour, place( x, high * 0.5f, z + 0.17f ), 0.19f, high * 0.5f, 0.02f );
        for ( int i = 0; i < (int)( high * 3.0f ); ++i )
            for ( float s : { -0.13f, 0.13f } )
                drum( metal, Brass, x + s, 0.2f + i * 0.34f, z + 0.2f, 0.024f, 0.015f, 0.0f, 8 );
    };
    // Loose papers: flyers on the floor.
    auto flyers = [&]( float x, float z, float spread, int n, unsigned salt )
    {
        for ( int i = 0; i < n; ++i )
            box( enamel, i % 3 ? Cream : Signal,
                 place( x + spread * ( rnd( salt + i ) - 0.5f ), 0.008f + i * 0.0006f,
                        z + spread * 0.5f * ( rnd( salt + i + 50 ) - 0.5f ), rnd( salt + i + 90 ) * 3.0f ),
                 0.1f, 0.003f, 0.14f );
    };

    // A long trestle table with its benches, bowls and a pot on it.
    auto table = [&]( float x, float z )
    {
        soft( enamel, Jade, place( x, 0.72f, z ), 1.6f, 0.035f, 0.42f, 0.02f );
        for ( float d : { -1.35f, 1.35f } ) box( metal, Iron, place( x + d, 0.36f, z ), 0.05f, 0.36f, 0.34f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Wine, place( x, 0.44f, z + s * 0.72f ), 1.55f, 0.035f, 0.15f, 0.02f );
            for ( float d : { -1.3f, 1.3f } )
                box( metal, Iron, place( x + d, 0.21f, z + s * 0.72f ), 0.04f, 0.21f, 0.1f );
        }
        for ( int i = 0; i < 7; ++i )
            cyl( enamel, i % 2 ? White : Cream, x - 1.3f + i * 0.43f, 0.755f, z + ( i % 2 ? 0.2f : -0.2f ), 0.11f,
                 0.07f, 14 );
        lathe( metal, Copper, x + 0.2f, 0.755f, z,
               { { 0.14f, 0.0f }, { 0.2f, 0.06f }, { 0.19f, 0.28f }, { 0.0f, 0.3f } }, 18 );
        for ( float d : { -1.0f, 0.0f, 1.0f } ) block( x + d, z, 0.6f );
    };

    m_painted = true;
    const Mark from = mark();
    if ( name == "sh_soup" )
    {
        // The strike kitchen: three great kettles on their burners under a hood, the long counter with bowls before them.
        box( metal, Dark, place( -0.4f, 0.14f, 0.7f ), 3.3f, 0.14f, 0.65f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.6f + i * 1.9f, r = i == 1 ? 0.74f : 0.62f;
            glow( x, 0.3f, 0.7f + r * 0.95f, { r * 0.6f, 0.06f, 0.012f }, Vector4{ 3.6f, 1.2f, 0.3f, 0.0f } );
            cyl( metal, Black, x, 0.28f, 0.7f, r * 0.85f, 0.1f, 24 );
            lathe( enamel, i == 1 ? Wine : Jade, x, 0.38f, 0.7f,
                   { { r * 0.8f, 0.0f },
                     { r, 0.18f },
                     { r, 0.78f },
                     { r * 1.08f, 0.82f },
                     { r * 0.96f, 0.86f },
                     { r * 0.94f, 0.74f } },
                   32 );
            cyl( enamel, Soup, x, 1.12f, 0.7f, r * 0.94f, 0.02f, 32 );
            arc( metal, Brass, x, 0.62f, 0.7f, r + 0.015f, 0.0f, 2.0f * PI, 0.022f );
            for ( int k = 0; k < 6; ++k )
                ball( enamel, k % 2 ? Cream : Bread, x + ( rnd( i * 9 + k ) - 0.5f ) * r, 1.14f,
                      0.7f + ( rnd( i * 9 + k + 40 ) - 0.5f ) * r, { 0.07f, 0.03f, 0.07f } );
        }
        pipe( metal, Steel, { { -0.7f, 1.5f, 0.7f }, { -0.7f, 1.8f, 0.45f } }, 0.05f );   // the ladle
        ball( metal, Steel, -0.7f, 1.3f, 0.7f, { 0.14f, 0.08f, 0.14f } );
        soft( enamel, Cream, place( -0.4f, 2.45f, 0.45f, 0.0f, 0.25f ), 3.3f, 0.2f, 0.4f, 0.06f );
        pipe( metal, Armour, { { 1.8f, 2.55f, 0.35f }, { 2.6f, 2.9f, 0.2f }, { 2.6f, 3.3f, 0.05f } }, 0.2f );
        // The counter with its stacks of bowls, the bread.
        soft( enamel, JadeDark, place( -0.7f, 0.45f, 2.1f ), 2.8f, 0.45f, 0.3f, 0.04f );
        box( metal, Brass, place( -0.7f, 0.92f, 2.1f ), 2.86f, 0.025f, 0.36f );
        for ( int i = 0; i < 6; ++i )
            for ( int k = 0; k < 2 + (int)( rnd( i ) * 4 ); ++k )
                cyl( enamel, i % 2 ? White : Cream, -3.1f + i * 0.34f, 0.95f + k * 0.055f, 2.05f, 0.13f, 0.045f, 16 );
        for ( int i = 0; i < 7; ++i )
            soft( cloth, Bread, place( 0.1f + i * 0.24f, 1.02f, 2.1f + 0.08f * ( i % 2 ), 0.3f * i ), 0.09f, 0.07f,
                  0.18f, 0.06f );
        for ( float x : { 2.55f, 3.25f } )
        {
            cyl( rust, Blue, x, 0.0f, 0.6f, 0.34f, 0.95f, 20 );
            arc( metal, Iron, x, 0.64f, 0.6f, 0.345f, 0.0f, 2.0f * PI, 0.022f );
            block( x, 0.6f, 0.36f );
        }
        light( -2.0f, 2.2f, 1.7f, "soft", 4.0f, 4.6f );
        light( 0.8f, 2.2f, 1.7f, "soft", 3.4f, 4.6f );
        light( -0.6f, 0.5f, 1.6f, "fire", 2.2f, 3.0f, 0.3f );
        for ( int i = 0; i < 8; ++i ) block( -3.2f + i * 0.85f, 0.7f, 0.6f );
        for ( int i = 0; i < 6; ++i ) block( -3.0f + i * 0.95f, 2.1f, 0.42f );
        // Where those on the picket line eat.
        table( -2.7f, 4.3f );
        table( 2.2f, 4.3f );
        light( -0.2f, 3.0f, 4.0f, "soft", 4.6f, 6.0f );
    }
    else if ( name == "sh_banner" )
    {
        // Banners for the rally on frames three metres high, across the room: one half painted, one in wine red, one in
        // the dockers' green; paint, rolls of canvas and flyers under them.
        const float bx[] = { -4.0f, 0.1f, 4.1f }, bz[] = { 0.1f, 1.5f, -0.1f };
        const Color field[] = { Wine, Cream, Jade }, ink[] = { Cream, Wine, Signal };
        for ( int f = 0; f < 3; ++f )
        {
            const float x = bx[f], z = bz[f];
            for ( float sx : { -1.75f, 1.75f } )
            {
                pipe( metal, Steel, { { x + sx, 0.0f, z }, { x + sx, 3.2f, z } }, 0.07f );
                box( metal, Iron, place( x + sx, 0.04f, z ), 0.28f, 0.04f, 0.55f );
                block( x + sx, z, 0.3f );
            }
            for ( float y : { 0.75f, 3.1f } ) rod( metal, Steel, x, y, z, 0.05f, 3.6f, 10 );
            box( cloth, field[f], place( x, 1.92f, z ), 1.62f, 1.12f, 0.02f );
            for ( int i = 0; i < 12; ++i )
                pipe( cloth, Rope,
                      { { x - 1.55f + i * 0.28f, i % 2 ? 2.96f : 0.88f, z },
                        { x - 1.5f + i * 0.28f, i % 2 ? 3.1f : 0.75f, z } },
                      0.014f );
            // The hook of the dockers over two lines of letters.
            box( enamel, ink[f], place( x, 2.62f, z + 0.026f ), 0.07f, 0.26f, 0.006f );
            hoop( enamel, ink[f], x - 0.15f, 2.38f, z + 0.028f, 0.16f, PI, 2.0f * PI, 0.06f );
            for ( int i = 0; i < 8; ++i )
                box( enamel, f == 1 && i > 4 ? Canvas : ink[f], place( x - 1.22f + i * 0.35f, 1.82f, z + 0.026f ),
                     0.13f, 0.19f, 0.005f );
            for ( int i = 0; i < 6; ++i )
                box( enamel, f == 1 && i > 2 ? Canvas : ink[f], place( x - 0.88f + i * 0.35f, 1.27f, z + 0.026f ),
                     0.13f, 0.17f, 0.005f );
            light( x, 2.9f, z + 1.3f, "soft", 3.2f, 4.0f );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -4.6f + i * 1.1f + 0.3f * rnd( i ), z = 2.2f + 0.4f * rnd( i + 9 );
            cyl( metal, Steel, x, 0.0f, z, 0.17f, 0.3f, 14 );
            cyl( enamel, i % 3 == 0 ? Wine : i % 3 == 1 ? Night : Signal, x, 0.3f, z, 0.15f, 0.012f, 14 );
            pipe( metal, Brass, { { x, 0.25f, z }, { x + 0.22f, 0.55f, z + 0.1f } }, 0.016f );
        }
        for ( int i = 0; i < 3; ++i )
            rod( cloth, i == 1 ? Wine : Canvas, -2.6f, 0.15f + ( i == 2 ? 0.26f : 0.0f ),
                 2.6f + ( i == 2 ? 0.15f : i * 0.32f ), 0.15f, 2.4f, 14 );
        flyers( 1.4f, 2.4f, 4.0f, 14, 40 );
    }
    else if ( name == "sh_bread" )
    {
        // What was given for the strikers: wire racks of loaves, sacks of meal, tins.
        for ( float x : { -2.2f, -0.73f, 0.73f, 2.2f } )
            for ( float z : { 0.12f, 0.62f } ) box( metal, Iron, place( x, 1.0f, z ), 0.03f, 1.0f, 0.03f );
        for ( int k = 0; k < 4; ++k )
        {
            box( m_kit.m_grate, Steel, place( 0.0f, 0.25f + k * 0.5f, 0.37f ), 2.2f, 0.015f, 0.27f );
            for ( int i = 0; i < 15; ++i )
            {
                if ( rnd( k * 15 + i ) > 0.82f ) continue;
                if ( k == 0 )
                    cyl( enamel, i % 4 ? Jade : Cream, -2.0f + i * 0.29f, 0.27f, 0.37f, 0.11f, 0.3f, 14 );
                else
                    soft( cloth, Bread, place( -2.0f + i * 0.29f, 0.35f + k * 0.5f, 0.37f ), 0.11f, 0.08f, 0.2f,
                          0.07f );
            }
        }
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -1.8f + i * 0.85f, z = 1.1f + 0.15f * ( i % 2 );
            soft( cloth, Canvas, place( x, 0.3f, z, rnd( i ) * 0.6f - 0.3f ), 0.3f, 0.3f, 0.22f, 0.14f );
            ball( cloth, Rope, x, 0.64f, z, { 0.08f, 0.09f, 0.08f }, 0.2f );
            box( enamel, Wine, place( x, 0.34f, z + 0.225f ), 0.12f, 0.08f, 0.003f );
            block( x, z, 0.36f );
        }
        light( 0.0f, 2.4f, 1.2f, "soft", 3.0f, 3.8f );
        for ( float x : { -1.6f, 0.0f, 1.6f } ) block( x, 0.37f, 0.55f );
    }
    else if ( name == "sh_pawn" )
    {
        // The pawn: tools handed over for money, each tagged, behind a counter with a brass grille.
        box( enamel, Night, place( 0.0f, 1.45f, 0.05f ), 3.4f, 1.45f, 0.05f );
        for ( float y : { 0.95f, 1.65f, 2.35f } ) box( metal, Iron, place( 0.0f, y, 0.3f ), 3.35f, 0.025f, 0.24f );
        for ( int k = 0; k < 3; ++k )
            for ( int i = 0; i < 9; ++i )
            {
                const float x = -3.0f + i * 0.75f, y = 0.98f + k * 0.7f;
                const int   what = ( i + k * 4 + (int)v ) % 4;
                if ( what == 0 )   // a winch
                {
                    rod( metal, Signal, x, y + 0.18f, 0.3f, 0.15f, 0.32f, 14 );
                    for ( float s : { -0.2f, 0.2f } ) rod( metal, Dark, x + s, y + 0.18f, 0.3f, 0.19f, 0.04f, 14 );
                }
                else if ( what == 1 )   // a chain hoist
                {
                    soft( enamel, Wine, place( x, y + 0.27f, 0.3f ), 0.16f, 0.14f, 0.11f, 0.05f );
                    hoop( metal, Steel, x, y + 0.16f, 0.45f, 0.13f, 0.0f, 2.0f * PI, 0.02f );
                }
                else if ( what == 2 )   // a case of gauges
                {
                    soft( enamel, Jade, place( x, y + 0.16f, 0.3f ), 0.26f, 0.15f, 0.16f, 0.04f );
                    box( metal, Brass, place( x, y + 0.34f, 0.3f ), 0.1f, 0.025f, 0.03f );
                }
                else   // boots, a coil
                {
                    for ( float s : { -0.1f, 0.1f } )
                        soft( cloth, Rubber, place( x + s, y + 0.13f, 0.32f ), 0.08f, 0.12f, 0.17f, 0.05f );
                    hoop( cloth, Rope, x, y + 0.34f, 0.2f, 0.15f, 0.0f, 2.0f * PI, 0.04f );
                }
                box( enamel, Cream, place( x + 0.2f, y - 0.07f, 0.56f, 0.0f ), 0.06f, 0.075f, 0.004f );
            }
        soft( enamel, Jade, place( -0.3f, 0.55f, 1.7f ), 2.8f, 0.55f, 0.32f, 0.04f );
        box( metal, Brass, place( -0.3f, 1.12f, 1.7f ), 2.88f, 0.03f, 0.4f );
        for ( int i = 0; i <= 26; ++i )
        {
            if ( i >= 12 && i <= 15 ) continue;   // the hatch
            box( metal, Brass, place( -3.0f + i * 0.208f, 1.55f, 1.55f ), 0.014f, 0.4f, 0.014f );
        }
        box( metal, Brass, place( -0.3f, 1.97f, 1.55f ), 2.72f, 0.04f, 0.03f );
        show( "sh_tariff", place( -2.3f, 0.6f, 2.03f ), 0.0f, 0.55f, 0.32f, 0.004f, false );
        cyl( metal, Iron, 0.45f, 1.15f, 1.8f, 0.14f, 0.04f, 18 );   // the scale's pan
        pipe( metal, Iron, { { 0.45f, 1.18f, 1.8f }, { 0.45f, 1.5f, 1.65f } }, 0.02f );
        light( -1.6f, 2.5f, 1.2f, "soft", 3.2f, 4.2f );
        light( 1.6f, 2.5f, 1.2f, "soft", 2.6f, 4.0f );
        light( -0.3f, 1.8f, 2.4f, "soft", 2.4f, 3.0f );
        for ( int i = 0; i < 7; ++i ) block( -2.9f + i * 0.9f, 1.65f, 0.5f );
        for ( int i = 0; i < 8; ++i ) block( -3.0f + i * 0.86f, 0.3f, 0.45f );
    }
    else if ( name == "sh_hooks" )
    {
        // The wall of the lost: every dead docker's hook on its plate, row upon row, a small lamp under some.
        for ( float x : { -4.4f, -2.2f, 0.0f, 2.2f, 4.4f } ) rib( x, 0.16f, 2.9f );
        for ( int bay = 0; bay < 4; ++bay )
        {
            const float x0 = -3.3f + bay * 2.2f;
            box( enamel, bay % 2 ? Wine : JadeDark, place( x0, 1.45f, 0.07f ), 0.92f, 1.25f, 0.05f );
            for ( int r = 0; r < 4; ++r )
                for ( int c = 0; c < 4; ++c )
                {
                    const unsigned q = bay * 16 + r * 4 + c;
                    const float    x = x0 - 0.66f + c * 0.44f, y = 2.45f - r * 0.6f;
                    box( enamel, Cream, place( x, y - 0.4f, 0.14f ), 0.14f, 0.055f, 0.008f );
                    if ( rnd( q ) > 0.93f ) continue;   // taken down
                    box( metal, Brass, place( x, y, 0.16f ), 0.03f, 0.04f, 0.04f );
                    box( metal, Steel, place( x, y - 0.13f, 0.2f ), 0.016f, 0.13f, 0.016f );
                    hoop( metal, Steel, x - 0.07f, y - 0.24f, 0.2f, 0.072f, PI, 2.0f * PI, 0.017f );
                    box( cloth, rnd( q + 80 ) > 0.8f ? Color{ 16, 16, 18, 255 } : Rope, place( x, y - 0.02f, 0.21f ),
                         0.034f, 0.07f, 0.02f );
                    if ( rnd( q + 160 ) > 0.78f ) glow( x + 0.14f, y - 0.4f, 0.17f, { 0.022f, 0.03f, 0.022f }, Amb );
                }
        }
        box( metal, Armour, place( 0.0f, 1.55f, 0.0f ), 4.55f, 1.55f, 0.04f );
        // The names, under each hook.
        for ( int bay = 0; bay < 4; ++bay )
            for ( int r = 0; r < 4; ++r )
                show( "sh_names", place( -3.3f + bay * 2.2f, 2.05f - r * 0.6f, 0.15f ), 0.0f, 0.86f, 0.055f, 0.004f,
                      false );
        // The ledge with what is laid down there.
        soft( metal, Armour, place( 0.0f, 0.28f, 0.45f ), 4.5f, 0.05f, 0.25f, 0.02f );
        for ( int i = 0; i < 22; ++i )
        {
            const float x = -4.2f + i * 0.4f;
            if ( i % 3 == 0 )
                cyl( enamel, Cream, x, 0.33f, 0.45f, 0.06f, 0.14f, 10 ),
                    glow( x, 0.5f, 0.45f, { 0.02f, 0.035f, 0.02f }, Amb );
            else if ( i % 3 == 1 )
                hoop( cloth, i % 2 ? Wine : Jade, x, 0.36f, 0.5f, 0.11f, 0.0f, 2.0f * PI, 0.04f );
        }
        light( -2.6f, 2.6f, 1.5f, "soft", 3.0f, 4.4f );
        light( 2.6f, 2.6f, 1.5f, "soft", 3.0f, 4.4f );
        light( 0.0f, 0.7f, 1.0f, "fire", 1.6f, 3.0f, 0.4f );
        light( 0.0f, 2.8f, 1.8f, "soft", 4.6f, 4.6f );
        for ( int i = 0; i < 11; ++i ) block( -4.3f + i * 0.86f, 0.35f, 0.45f );
    }
    else if ( name == "sh_fund" )
    {
        // The strike fund: the old safe off a founders' ship, its door open, the desk with the ledger, the tally.
        soft( metal, Armour, place( -1.7f, 0.95f, 0.55f ), 0.85f, 0.95f, 0.5f, 0.08f );
        box( metal, Black, place( -1.7f, 1.0f, 1.04f ), 0.64f, 0.7f, 0.02f );
        for ( int k = 0; k < 3; ++k )
        {
            box( metal, Iron, place( -1.7f, 0.55f + k * 0.45f, 1.07f ), 0.62f, 0.015f, 0.04f );
            for ( int i = 0; i < 5 - k; ++i )
                soft( cloth, Canvas, place( -2.15f + i * 0.23f, 0.68f + k * 0.45f, 1.07f ), 0.09f, 0.11f, 0.05f,
                      0.04f );
        }
        const Matrix door = place( -2.55f, 1.0f, 1.5f, -1.25f );
        soft( metal, Armour, door, 0.66f, 0.74f, 0.09f, 0.04f );
        hoop( metal, Brass, -2.66f, 1.05f, 1.55f, 0.24f, 0.0f, 2.0f * PI, 0.035f );
        soft( enamel, Jade, place( 0.9f, 0.76f, 0.8f ), 1.25f, 0.04f, 0.5f, 0.025f );
        for ( float x : { -0.2f, 2.0f } ) box( metal, Iron, place( x, 0.37f, 0.8f ), 0.06f, 0.37f, 0.42f );
        for ( float s : { -1.0f, 1.0f } )
            box( enamel, Cream, place( 0.7f + s * 0.22f, 0.81f, 0.8f, 0.0f ), 0.21f, 0.012f, 0.28f );
        for ( int i = 0; i < 6; ++i )
            box( enamel, Night, place( 0.7f, 0.826f, 0.6f + i * 0.08f ), 0.4f, 0.002f, 0.012f );
        for ( int i = 0; i < 6; ++i )
            for ( int k = 0; k < 1 + i % 4; ++k )
                cyl( metal, Brass, 1.3f + i * 0.14f, 0.8f + k * 0.035f, 1.1f, 0.055f, 0.028f, 12 );
        cyl( metal, Iron, 0.7f, 0.0f, 1.65f, 0.07f, 0.46f, 10 );
        soft( cloth, Wine, place( 0.7f, 0.52f, 1.65f ), 0.3f, 0.07f, 0.28f, 0.05f );
        show( "sh_tally", place( 0.9f, 1.9f, 0.08f ), 0.0f, 1.2f, 0.7f, 0.004f, false );
        box( metal, Brass, place( 0.9f, 1.9f, 0.04f ), 1.28f, 0.76f, 0.03f );
        light( 0.6f, 1.9f, 1.4f, "soft", 3.2f, 3.8f );
        light( -1.9f, 1.9f, 1.8f, "cold", 1.8f, 3.0f );
        block( -1.7f, 0.6f, 0.9f );
        block( 0.4f, 0.8f, 0.6f );
        block( 1.5f, 0.8f, 0.6f );
    }
    else if ( name == "sh_levers" )
    {
        // The old signal station: a frame of long levers, the lamp diagram over it, the signal lamps on their arms; one
        // blinks on its own: someone is in it.
        box( metal, Dark, place( 0.0f, 0.22f, 0.8f ), 3.4f, 0.22f, 0.55f );
        for ( int i = 0; i < 13; ++i )
        {
            const float  x = -3.0f + i * 0.5f, lean = rnd( i + v ) > 0.55f ? 0.45f : -0.2f;
            const Color  k = i % 4 == 0 ? Crimson : i % 4 == 1 ? Night : i % 4 == 2 ? Cream : Signal;
            const Matrix m = place( x, 0.45f, 0.8f, 0.0f, lean );
            box( enamel, k, by( m, 0.0f, 0.5f, 0.0f ), 0.035f, 0.55f, 0.045f );
            soft( metal, Brass, by( m, 0.0f, 1.1f, 0.0f ), 0.05f, 0.1f, 0.05f, 0.04f );
            box( metal, Steel, by( m, 0.0f, 0.82f, 0.08f ), 0.016f, 0.14f, 0.016f );
            box( metal, Black, place( x, 0.455f, 0.8f ), 0.08f, 0.012f, 0.42f );
            box( enamel, Cream, place( x, 0.3f, 1.36f ), 0.09f, 0.07f, 0.006f );
        }
        const Matrix board = place( 0.0f, 2.15f, 0.14f, 0.0f, -0.1f );
        soft( enamel, JadeDark, board, 2.9f, 0.62f, 0.07f, 0.03f );
        show( "sh_signal", board, 0.0f, 2.75f, 0.54f, 0.076f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            cyl( metal, Iron, s * 3.9f, 0.0f, 0.6f, 0.09f, 2.3f, 10 );
            pipe( metal, Iron, { { s * 3.9f, 2.3f, 0.6f }, { s * 3.6f, 2.75f, 0.9f } }, 0.05f );
            for ( int k = 0; k < 3; ++k )
            {
                const float y = 1.25f + k * 0.45f;
                drum( enamel, Night, s * 3.9f, y, 0.76f, 0.2f, 0.18f, 0.0f, 16 );
                glow( s * 3.9f, y, 0.87f, { 0.1f, 0.1f, 0.012f },
                      k == ( s > 0 ? 0 : 2 ) ? ( s > 0 ? Go : Stop ) : Vector4{ 0.28f, 0.2f, 0.1f, 0.0f } );
            }
            block( s * 3.9f, 0.6f, 0.3f );
        }
        // The hidden guest: a spider's cable run out of the frame into a lamp that blinks green.
        pipe( metal, Black, { { 1.4f, 0.5f, 1.3f }, { 2.2f, 0.06f, 1.9f }, { 3.0f, 0.06f, 1.7f } }, 0.025f );
        soft( enamel, Cream, place( 3.15f, 0.2f, 1.75f, 0.5f ), 0.24f, 0.19f, 0.2f, 0.07f );
        glow( 3.15f, 0.43f, 1.75f, { 0.07f, 0.04f, 0.07f }, Go );
        light( 3.15f, 0.8f, 1.9f, "green", 2.6f, 3.0f, 0.8f );
        light( -1.6f, 2.8f, 1.5f, "soft", 3.0f, 4.4f );
        light( 1.6f, 2.8f, 1.5f, "soft", 3.0f, 4.4f );
        for ( int i = 0; i < 8; ++i ) block( -3.0f + i * 0.86f, 0.8f, 0.6f );
        block( 3.15f, 1.75f, 0.28f );
    }
    else if ( name == "sh_batteries" )
    {
        // The battery room: two tiers of great cells under copper bars, one of them spitting.
        for ( float y : { 0.12f, 1.1f } )
        {
            box( metal, Iron, place( 0.0f, y, 0.6f ), 2.4f, 0.05f, 0.48f );
            for ( int i = 0; i < 7; ++i )
            {
                const float x = -2.05f + i * 0.685f;
                soft( enamel, i == 4 && y > 1.0f ? Wine : Slate, place( x, y + 0.4f, 0.6f ), 0.29f, 0.34f, 0.4f,
                      0.05f );
                box( enamel, Cream, place( x, y + 0.4f, 1.005f ), 0.13f, 0.09f, 0.004f );
                for ( float s : { -0.14f, 0.14f } ) cyl( metal, Brass, x + s, y + 0.74f, 0.7f, 0.055f, 0.09f, 10 );
                glow( x, y + 0.22f, 1.01f, { 0.04f, 0.02f, 0.006f }, i == 4 && y > 1.0f ? Stop : Go );
            }
            pipe( metal, Copper, { { -2.2f, y + 0.86f, 0.7f }, { 2.2f, y + 0.86f, 0.7f } }, 0.035f );
        }
        for ( float x : { -2.45f, 2.45f } ) box( metal, Iron, place( x, 1.1f, 0.6f ), 0.05f, 1.1f, 0.48f );
        pipe( metal, Copper, { { -2.2f, 1.96f, 0.7f }, { -2.5f, 2.4f, 0.4f }, { -2.5f, 3.3f, 0.1f } }, 0.045f );
        for ( int i = 0; i < 5; ++i )
            glow( 0.68f + 0.14f * ( rnd( i ) - 0.5f ), 2.0f + 0.09f * i, 0.75f, { 0.02f, 0.05f, 0.02f },
                  Vector4{ 1.2f, 2.8f, 5.0f, 0.0f } );
        for ( int i = 0; i < 9; ++i )
            box( m_kit.m_hazard, WHITE, place( -2.0f + i * 0.5f, 0.005f, 1.35f ), 0.25f, 0.005f, 0.12f );
        light( 0.7f, 2.2f, 1.2f, "cold", 2.8f, 3.4f, 0.8f );
        light( -1.4f, 2.6f, 1.6f, "soft", 2.6f, 4.0f );
        for ( float x : { -1.8f, -0.6f, 0.6f, 1.8f } ) block( x, 0.6f, 0.65f );
    }
    else if ( name == "sh_benches" )
    {
        // Rows of benches bolted to the deck, an aisle between them; caps, placards and a small jacket left behind.
        for ( int row = 0; row < 6; ++row )
            for ( float s : { -1.0f, 1.0f } )
            {
                const float x = s * 2.35f, z = -2.6f + row * 1.05f;
                const bool  torn = row == (int)( v % 6 ) && s > 0.0f;
                const float spin = torn ? 0.5f : 0.0f;
                soft( enamel, row % 2 ? Jade : JadeDark, place( x, torn ? 0.2f : 0.46f, z, spin ), 1.6f, 0.05f, 0.24f,
                      0.03f );
                soft( enamel, row % 2 ? Jade : JadeDark, place( x, torn ? 0.42f : 0.82f, z + 0.27f, spin ), 1.6f, 0.17f,
                      0.035f, 0.03f );
                for ( float d : { -1.35f, 0.0f, 1.35f } )
                {
                    box( metal, Brass, place( x + d * cosf( spin ), torn ? 0.1f : 0.24f, z - d * sinf( spin ), spin ),
                         0.05f, torn ? 0.1f : 0.24f, 0.2f );
                    box( metal, Brass, place( x + d * cosf( spin ), 0.012f, z - d * sinf( spin ), spin ), 0.12f, 0.012f,
                         0.26f );
                }
                for ( float d : { -1.0f, 0.0f, 1.0f } ) block( x + d, z + 0.1f, 0.35f );
            }
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -3.6f + 7.2f * rnd( i + 3 ), z = -2.05f + ( i % 5 ) * 1.05f;
            if ( i % 2 )
            {
                const Matrix m = place( x, 0.05f, z, rnd( i ) * 3.0f );
                box( enamel, Cream, m, 0.34f, 0.012f, 0.26f );
                box( enamel, Wine, by( m, 0.0f, 0.016f, 0.0f ), 0.26f, 0.004f, 0.08f );
                box( metal, Steel, by( m, 0.62f, 0.0f, 0.0f ), 0.3f, 0.014f, 0.02f );
            }
            else
                ball( cloth, i % 4 ? Night : Wine, x, 0.07f, z, { 0.13f, 0.07f, 0.15f } );
        }
        soft( cloth, Blue, place( 0.1f, 0.06f, 0.5f, 0.9f ), 0.22f, 0.05f, 0.3f, 0.04f );   // the boy's jacket
        flyers( 0.0f, -0.2f, 6.0f, 26, 70 );
        // The hall's great lamps over the blocks.
        for ( float x : { -2.4f, 2.4f } )
            for ( float z : { -1.6f, 1.6f } )
            {
                pipe( metal, Iron, { { x, 4.2f, z }, { x, 3.55f, z } }, 0.03f );
                cyl( enamel, JadeDark, x, 3.35f, z, 0.42f, 0.2f, 24 );
                glow( x, 3.33f, z, { 0.28f, 0.02f, 0.28f }, Lamp );
                light( x, 3.0f, z, "soft", 4.2f, 5.6f );
            }
    }
    else if ( name == "sh_rostrum" )
    {
        // The speaker's stage, eight metres of armour plate half a metre high, and behind it the flags of the fourteen
        // ports in one row, each as tall as two men.
        box( metal, Armour, place( 0.0f, 0.25f, 0.95f ), 4.1f, 0.25f, 0.95f );
        box( m_kit.m_hazard, WHITE, place( 0.0f, 0.46f, 1.92f ), 4.1f, 0.04f, 0.02f );
        for ( int k = 0; k < 3; ++k )
            box( metal, Iron, place( -3.2f, 0.08f + k * 0.16f, 2.4f - k * 0.17f ), 0.7f, 0.08f, 0.17f );
        // The bulkhead behind it, so that it carries its flags wherever the stand is set.
        // (Variant 1 where the wall is short: the flags in two rows of seven.)
        const bool  two = v == 1u;
        const float half = two ? 5.8f : 11.2f;
        box( metal, Armour, place( 0.0f, 1.9f, 0.02f ), half, 1.9f, 0.04f );
        for ( float s : { -half, half } ) rib( s, 0.12f, 3.8f );
        rod( metal, Brass, 0.0f, 3.62f, 0.14f, 0.05f, half * 2.0f, 10 );
        for ( int i = 0; i < 14; ++i )
        {
            const float x = two ? -4.8f + ( i % 7 ) * 1.6f : -10.4f + i * 1.6f;
            if ( two )
                portFlag( i, x, i < 7 ? 2.8f : 1.25f, 0.12f, 0.7f, 0.68f );
            else
                portFlag( i, x, 2.2f, 0.12f + 0.02f * ( i % 2 ), 0.73f, 1.3f );
            if ( i % 2 == 0 && ( !two || i < 7 ) ) light( x + 0.8f, 3.3f, 1.3f, "soft", 2.6f, 3.6f );
        }
        soft( enamel, Wine, place( 0.0f, 0.95f, 1.45f ), 0.6f, 0.55f, 0.22f, 0.06f );
        soft( enamel, Cream, place( 0.0f, 1.55f, 1.45f, 0.0f, 0.3f ), 0.68f, 0.04f, 0.28f, 0.02f );
        hoop( enamel, Brass, 0.0f, 1.0f, 1.69f, 0.28f, 0.0f, 2.0f * PI, 0.035f );
        pipe( metal, Black, { { 0.2f, 1.6f, 1.45f }, { 0.12f, 1.95f, 1.6f } }, 0.016f );
        ball( metal, Black, 0.11f, 1.98f, 1.63f, { 0.06f, 0.06f, 0.08f } );
        for ( float x : { -2.6f, 2.6f } )
        {
            cyl( metal, Steel, x, 0.4f, 1.3f, 0.04f, 1.7f, 8 );
            for ( float s : { -1.0f, 1.0f } )
            {
                const Matrix m =
                    MatrixMultiply( MatrixRotateX( PI * 0.5f ), place( x + s * 0.18f, 2.15f, 1.3f, s * 0.35f ) );
                metal.m_color = tone( metal, Brass );
                metal.lathe( m, { { 0.04f, 0.0f }, { 0.07f, 0.2f }, { 0.2f, 0.38f } }, 16 );
            }
            block( x, 1.3f, 0.2f );
        }
        for ( float x : { -3.2f, 3.2f } ) light( x, 3.2f, 2.6f, "soft", 4.8f, 6.0f );
        light( 0.0f, 2.4f, 2.4f, "white", 3.6f, 3.6f );
        for ( int i = 0; i < 10; ++i ) block( -3.8f + i * 0.84f, 0.95f, 0.85f );
        for ( int i = 0; i < ( two ? 13 : 26 ); ++i ) block( 0.4f - half + i * 0.88f, 0.15f, 0.4f );
    }
    else if ( name == "sh_flagstore" )
    {
        // The flags when there is no sitting: rolled on their poles in the rack, one spread on the table to be mended.
        for ( float x : { -2.3f, 2.3f } ) box( metal, Iron, place( x, 1.2f, 0.25f ), 0.06f, 1.2f, 0.18f );
        for ( int k = 0; k < 5; ++k )
        {
            const Color c[] = { Wine, Jade, Blue, Cream, Signal };
            rod( metal, Brass, 0.0f, 0.55f + k * 0.42f, 0.25f, 0.03f, 4.7f, 8 );
            rod( cloth, c[( k + v ) % 5], ( k % 2 ? 0.2f : -0.2f ), 0.55f + k * 0.42f, 0.25f, 0.14f, 3.9f, 14 );
            for ( float x : { -1.2f, 0.0f, 1.2f } ) rod( cloth, Rope, x, 0.55f + k * 0.42f, 0.25f, 0.15f, 0.05f, 14 );
        }
        soft( enamel, JadeDark, place( 0.0f, 0.68f, 1.4f ), 1.7f, 0.04f, 0.55f, 0.02f );
        for ( float x : { -1.5f, 1.5f } ) box( metal, Iron, place( x, 0.32f, 1.4f ), 0.06f, 0.32f, 0.45f );
        box( cloth, Wine, place( 0.0f, 0.73f, 1.4f, 0.04f ), 1.35f, 0.012f, 0.5f );
        box( cloth, Cream, place( -0.4f, 0.748f, 1.4f ), 0.3f, 0.004f, 0.06f );
        box( cloth, Cream, place( -0.4f, 0.749f, 1.4f ), 0.06f, 0.004f, 0.3f );
        ball( cloth, Cream, 1.0f, 0.8f, 1.2f, { 0.1f, 0.08f, 0.1f }, 0.2f );
        light( 0.0f, 2.3f, 1.6f, "soft", 3.0f, 3.8f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 1.4f, 0.6f ), block( x * 1.6f, 0.3f, 0.45f );
    }
    else if ( name == "sh_envoy" )
    {
        const Color Porcelain = { 142, 147, 152, 255 };   // (under its own lamp White had no edge left)
        // The envoy's place, brought along: a white chair without a seam on a white round, soft light, a rope before it.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.0f, 1.55f, 0.07f, 48 );
        arc( metal, Brass, 0.0f, 0.07f, 0.0f, 1.5f, 0.0f, 2.0f * PI, 0.02f );
        glow( 0.0f, 0.02f, 0.0f, { 1.1f, 0.012f, 1.1f }, Vector4{ 0.5f, 0.55f, 0.65f, 0.0f } );
        lathe(
            enamel, Porcelain, 0.0f, 0.07f, -0.25f,
            { { 0.55f, 0.0f }, { 0.28f, 0.14f }, { 0.22f, 0.34f }, { 0.6f, 0.52f }, { 0.55f, 0.58f }, { 0.0f, 0.55f } },
            32 );
        soft( enamel, Porcelain, place( 0.0f, 1.3f, -0.66f, 0.0f, -0.18f ), 0.5f, 0.78f, 0.09f, 0.09f );
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Porcelain, place( s * 0.62f, 0.85f, -0.25f ), 0.09f, 0.09f, 0.45f, 0.08f );
        column( 0.0f, 2.95f, -0.25f, 0.22f, 0.02f, Pure );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = PI * ( 0.08f + 0.168f * i ), x = 1.95f * cosf( a ), z = 1.95f * sinf( a );
            cyl( metal, Brass, x, 0.0f, z, 0.035f, 0.9f, 8 );
            cyl( metal, Brass, x, 0.0f, z, 0.14f, 0.04f, 14 );
            if ( i < 5 )
            {
                const float b = PI * ( 0.08f + 0.168f * ( i + 1 ) );
                pipe( cloth, Wine,
                      { { x, 0.88f, z },
                        { 1.95f * cosf( ( a + b ) * 0.5f ), 0.7f, 1.95f * sinf( ( a + b ) * 0.5f ) },
                        { 1.95f * cosf( b ), 0.88f, 1.95f * sinf( b ) } },
                      0.03f );
            }
            block( x, z, 0.15f );
        }
        light( 0.0f, 2.6f, 0.2f, "white", 1.7f, 4.6f );
        block( 0.0f, -0.35f, 0.75f );
    }
    else if ( name == "sh_bell" )
    {
        // The old bell of the founders' ship, hung between two ribs of its hull; under it the deck it came from.
        for ( float x : { -4.6f, -3.0f, 3.0f, 4.6f } ) rib( x, 0.22f, 3.3f );
        for ( float x : { -1.9f, 1.9f } )
        {
            soft( metal, Armour, place( x, 1.5f, 0.9f ), 0.2f, 1.5f, 0.24f, 0.05f );
            box( metal, Iron, place( x, 0.08f, 0.9f ), 0.45f, 0.08f, 0.55f );
        }
        soft( metal, Armour, place( 0.0f, 3.1f, 0.9f ), 2.2f, 0.18f, 0.26f, 0.05f );
        lathe( metal, Brass, 0.0f, 0.95f, 0.9f,
               { { 1.18f, 0.0f },
                 { 1.14f, 0.12f },
                 { 0.86f, 0.42f },
                 { 0.68f, 0.95f },
                 { 0.6f, 1.45f },
                 { 0.42f, 1.68f },
                 { 0.0f, 1.76f } },
               44 );
        for ( float y : { 1.12f, 1.22f, 2.25f } )
            arc( metal, Copper, 0.0f, y, 0.9f, y < 2.0f ? 1.04f - ( y - 1.12f ) * 0.9f : 0.62f, 0.0f, 2.0f * PI,
                 0.022f );
        pipe( metal, Iron, { { 0.0f, 2.7f, 0.9f }, { 0.0f, 2.95f, 0.9f } }, 0.12f );
        ball( metal, Black, 0.0f, 0.92f, 0.9f, { 0.2f, 0.22f, 0.2f } );
        pipe( cloth, Rope, { { 0.0f, 0.9f, 0.9f }, { 0.3f, 0.45f, 1.7f }, { 0.9f, 0.06f, 2.0f } }, 0.035f );
        for ( int i = 0; i < 4; ++i )
            portFlag( i * 3 + 1, i < 2 ? -6.0f + i * 0.9f : 5.1f + ( i - 2 ) * 0.9f, 1.8f, 0.12f, 0.38f, 0.85f );
        light( 0.0f, 2.2f, 2.6f, "soft", 4.4f, 5.0f );
        for ( float x : { -4.0f, 4.0f } ) light( x, 2.4f, 1.6f, "fire", 2.4f, 4.6f, 0.3f );
        for ( float x : { -4.6f, -3.0f, -1.9f, 1.9f, 3.0f, 4.6f } ) block( x, 0.5f, 0.45f );
        block( 0.0f, 0.9f, 1.3f );
    }
    else if ( name == "sh_patch" )
    {
        const Color k = v % 2 ? Wine : Jade;
        for ( int p = 0; p < 2; ++p )
        {
            const float x = -0.85f + p * 1.6f, y = 1.0f + 0.7f * rnd( p * 7 + v ), hw = 0.75f - 0.15f * p, hh = 0.7f;
            box( enamel, p ? ( v % 2 ? Jade : Wine ) : k, place( x, y, 0.06f + 0.012f * p ), hw, hh, 0.02f );
            for ( float sx = -hw + 0.08f; sx <= hw; sx += 0.22f )
                for ( float sy : { -hh + 0.07f, hh - 0.07f } )
                    drum( metal, Brass, x + sx, y + sy, 0.09f + 0.012f * p, 0.025f, 0.012f, 0.0f, 8 );
        }
        block( 0.0f, 0.1f, 0.1f );
    }
    else if ( name == "sh_kettles" )
    {
        // Tea urns and a crate of tin mugs, set down wherever there is room.
        soft( enamel, Slate, place( 0.0f, 0.36f, 0.42f ), 0.85f, 0.36f, 0.3f, 0.03f );
        for ( float x : { -0.45f, 0.1f } )
        {
            cyl( metal, Copper, x, 0.72f, 0.42f, 0.2f, 0.5f, 18 );
            cyl( metal, Brass, x, 1.22f, 0.42f, 0.08f, 0.07f, 12 );
            pipe( metal, Brass, { { x, 0.82f, 0.6f }, { x, 0.82f, 0.72f }, { x, 0.76f, 0.74f } }, 0.02f );
        }
        for ( int i = 0; i < 5; ++i )
            cyl( enamel, i % 2 ? Cream : Jade, 0.45f + ( i % 3 ) * 0.14f, 0.73f, 0.32f + ( i / 3 ) * 0.18f, 0.055f,
                 0.11f, 10 );
        block( 0.0f, 0.42f, 0.55f );
    }
    else if ( name == "sh_cargo" )
    {
        // Dockers' gear waiting: a net of fenders, coils of rope on a skid.
        box( metal, Signal, place( 0.0f, 0.07f, 0.55f ), 0.9f, 0.07f, 0.45f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.55f + i * 0.55f;
            for ( int k = 0; k < 3 - ( i + (int)v ) % 2; ++k )
                arc( cloth, Rope, x, 0.2f + k * 0.085f, 0.55f, 0.22f - k * 0.012f, 0.0f, 2.0f * PI, 0.05f );
        }
        for ( float x : { -0.4f, 0.4f } ) ball( cloth, Rubber, x, 0.58f, 0.3f, { 0.24f, 0.24f, 0.24f } );
        block( 0.0f, 0.55f, 0.7f );
    }
    else if ( name == "sh_placards" )
    {
        // Placards leaning against the wall, painted on both sides of the quarrel.
        for ( int i = 0; i < 4; ++i )
        {
            const float  x = -0.65f + i * 0.44f, lean = -0.22f - 0.05f * ( i % 2 );
            const Matrix m = place( x, 0.0f, 0.5f + 0.06f * ( i % 2 ), 0.1f * ( i - 1.5f ), lean );
            box( metal, Steel, by( m, 0.0f, 0.8f, 0.0f ), 0.022f, 0.8f, 0.018f );
            box( enamel, i % 2 ? Cream : Wine, by( m, 0.0f, 1.42f + 0.1f * ( i % 3 ), 0.04f ), 0.3f, 0.26f, 0.014f );
            for ( int k = 0; k < 3; ++k )
                box( enamel, i % 2 ? Night : Cream, by( m, 0.0f, 1.54f + 0.1f * ( i % 3 ) - k * 0.12f, 0.058f ),
                     0.22f - 0.04f * k, 0.028f, 0.003f );
        }
        block( 0.0f, 0.4f, 0.6f );
    }
    else if ( name == "sh_lampspares" )
    {
        // Spare signal lamps on their rack, their coloured glasses in a tray.
        for ( float x : { -0.85f, 0.85f } ) box( metal, Iron, place( x, 0.8f, 0.35f ), 0.03f, 0.8f, 0.25f );
        for ( int k = 0; k < 3; ++k )
        {
            box( metal, Iron, place( 0.0f, 0.2f + k * 0.55f, 0.35f ), 0.88f, 0.018f, 0.26f );
            for ( int i = 0; i < 4; ++i )
            {
                if ( rnd( k * 4 + i ) > 0.8f ) continue;
                const float x = -0.6f + i * 0.4f, y = 0.38f + k * 0.55f;
                drum( enamel, Night, x, y, 0.36f, 0.15f, 0.24f, 0.0f, 14 );
                drum( enamel,
                      ( k + i ) % 3 == 0   ? Crimson
                      : ( k + i ) % 3 == 1 ? Jade
                                           : Signal,
                      x, y, 0.5f, 0.1f, 0.03f, 0.0f, 14 );
            }
        }
        block( 0.0f, 0.35f, 0.55f );
    }
    else
        return false;
    if ( name == "sh_envoy" ) grow( from, 1.4f );
    if ( name == "sh_fund" ) grow( from, 1.25f );
    return true;
}

}   // namespace spaceopera

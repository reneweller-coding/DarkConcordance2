/**
 * @file    LevelDress2.cpp
 * @brief   Part 2's places dressed: the mudflat's beacons, wrecks and tidal pools; the sluice works' gates and pump
 *          houses; Tamar's towers of glass; the rafts' bladders and rigging; Lohe's sulphur cones and vents; Skerra's
 *          coil masts and instrument huts; the founders' beds and greenhouses on the hulls; the Hanse's stalls, flags and
 *          painted containers. Props by the walls, waist-high counters, the show pieces in the larger rooms.
 * @author  Rene Weller
 */

#include "Level.h"

#include "MeshBuilder.h"

#include <raymath.h>

#include <cmath>

namespace spaceopera
{

namespace
{

/** @brief The Hanse's container paint: ochre from Lohe, turquoise from Hallig, copper from Brandt (and a red, a blue). */
const Color HansePaint[5] = {
    { 196, 138, 48, 255 }, { 48, 150, 150, 255 }, { 176, 96, 56, 255 }, { 160, 52, 44, 255 }, { 56, 86, 140, 255 }
};

/** @brief Sulphur's colours: yellow, orange, red, a sick green. */
const Color SulphurPaint[4] = {
    { 232, 210, 70, 255 }, { 224, 140, 40, 255 }, { 170, 50, 36, 255 }, { 150, 180, 60, 255 }
};

}   // namespace

bool outdoor2( ThemeE t )
{
    return t == ThemeE::MUDFLAT || t == ThemeE::CRYSTALWOOD || t == ThemeE::RAFT || t == ThemeE::SULPHUR ||
           t == ThemeE::AURORA;
}

void Level::counter2( ThemeE t, int r, int c, Vector3 mid, DressKit &kit )
{
    // Waist high, one shoots over it.
    unsigned h = hashCell( r, c, 401 );
    float    turn = ( h % 7 ) * 0.25f;
    switch ( t )
    {
    case ThemeE::KONTOR:
        // A market counter: planks on trestles, crates of goods, an awning's pole.
        {
            // (A station's counter is plate, not planks.)
            MeshBuilder &stand = m_enamelled ? kit.m_metal : kit.m_crate;
            stand.m_color = m_enamelled ? Color{ 120, 128, 126, 255 } : Color{ 150, 104, 66, 255 };
            stand.box( place( { mid.x, 0.82f, mid.z } ), { 0.92f, 0.05f, 0.5f } );
            stand.box( place( { mid.x, 0.4f, mid.z } ), { 0.85f, 0.38f, 0.42f } );
        }
        for ( int i = 0; i < 3; ++i )
        {
            kit.m_cloth.m_color = HansePaint[( h >> ( i * 3 ) ) % 5];
            kit.m_cloth.roundedBox( place( { mid.x - 0.55f + i * 0.55f, 0.97f, mid.z } ), { 0.2f, 0.1f, 0.22f }, 0.06f,
                                    2 );
        }
        break;
    case ThemeE::SLUICE:
        // A workbench of tarred timber, a vice, a lamp.
        kit.m_rust.m_color = { 60, 50, 42, 255 };
        kit.m_rust.box( place( { mid.x, 0.8f, mid.z } ), { 0.9f, 0.06f, 0.45f } );
        kit.m_rust.box( place( { mid.x, 0.38f, mid.z } ), { 0.82f, 0.36f, 0.38f } );
        kit.m_hazard.box( place( { mid.x + 0.6f, 0.95f, mid.z } ), { 0.12f, 0.1f, 0.1f } );
        kit.m_glows.push_back( { { mid.x - 0.5f, 0.9f, mid.z }, { 0.06f, 0.03f, 0.06f }, { 4.0f, 3.0f, 1.4f, 0.0f } } );
        break;
    case ThemeE::HULLGARDEN:
        // A raised bed on the plating: a box of earth, green things growing.
        kit.m_metal.m_color = { 88, 136, 116, 255 };
        kit.m_metal.box( place( { mid.x, 0.4f, mid.z } ), { 0.9f, 0.4f, 0.55f } );
        kit.m_rock.m_color = { 70, 52, 40, 255 };
        kit.m_rock.box( place( { mid.x, 0.81f, mid.z } ), { 0.85f, 0.02f, 0.5f } );
        if ( m_gardenKit )
        {
            // (With the gardens' leaves: clumps of them, and blooms.)
            for ( int i = 0; i < 4; ++i )
                plant( i % 2 ? PlantE::BED : PlantE::BUSH, { mid.x - 0.6f + i * 0.4f, 0.8f, mid.z }, 0.42f, h + i,
                       *m_gardenKit );
            break;
        }
        for ( int i = 0; i < 5; ++i )
        {
            kit.m_cloth.m_color = i % 2 ? Color{ 80, 136, 60, 255 } : Color{ 120, 156, 70, 255 };
            kit.m_cloth.roundedBox( place( { mid.x - 0.7f + i * 0.35f, 0.98f, mid.z + ( i % 2 ? 0.15f : -0.15f ) } ),
                                    { 0.16f, 0.16f, 0.16f }, 0.12f, 2 );
        }
        break;
    case ThemeE::MUDFLAT:
        // A stranded dinghy, keel up, mud round it.
        kit.m_crate.m_color = { 120, 96, 72, 255 };
        kit.m_crate.lathe( frame( { 0.0f, 1.0f, 0.0f }, { cosf( turn ), 0.0f, sinf( turn ) },
                                  Vector3CrossProduct( { 0.0f, 1.0f, 0.0f }, { cosf( turn ), 0.0f, sinf( turn ) } ),
                                  { mid.x - cosf( turn ) * 0.95f, 0.05f, mid.z - sinf( turn ) * 0.95f } ),
                           { { 0.0f, 0.0f }, { 0.5f, 0.3f }, { 0.55f, 1.0f }, { 0.45f, 1.6f }, { 0.0f, 1.9f } }, 10,
                           0.0f, PI );
        break;
    case ThemeE::CRYSTALWOOD:
        // A fallen shard of a tower, lying across.
        kit.m_rock.m_color = { 236, 208, 196, 255 };
        kit.m_rock.box( place( { mid.x, 0.42f, mid.z }, { 0.15f, turn, 0.1f } ), { 0.95f, 0.38f, 0.3f } );
        kit.m_glows.push_back( { { mid.x, 0.84f, mid.z }, { 0.5f, 0.01f, 0.1f }, { 3.0f, 1.6f, 4.0f, 0.0f } } );
        break;
    case ThemeE::RAFT:
        // Bales of the harvest under a net.
        for ( int i = 0; i < 3; ++i )
        {
            kit.m_cloth.m_color = i == 1 ? Color{ 150, 130, 80, 255 } : Color{ 170, 150, 96, 255 };
            kit.m_cloth.roundedBox( place( { mid.x - 0.6f + i * 0.6f, 0.4f, mid.z }, { 0.0f, turn * 0.3f, 0.0f } ),
                                    { 0.3f, 0.38f, 0.42f }, 0.15f, 2 );
        }
        break;
    case ThemeE::SULPHUR:
        // A block of sulphur rock, crusted in colour.
        kit.m_rock.m_color = SulphurPaint[h % 4];
        kit.m_rock.roundedBox( place( { mid.x, 0.45f, mid.z }, { 0.1f, turn, 0.05f } ), { 0.9f, 0.45f, 0.6f }, 0.2f,
                               2 );
        break;
    default:   // AURORA
        // An instrument case, shielded, a status light.
        kit.m_metal.m_color = { 70, 74, 84, 255 };
        kit.m_metal.box( place( { mid.x, 0.45f, mid.z } ), { 0.85f, 0.45f, 0.55f } );
        kit.m_hazard.box( place( { mid.x, 0.91f, mid.z } ), { 0.86f, 0.015f, 0.56f } );
        kit.m_glows.push_back( { { mid.x + 0.6f, 0.75f, mid.z + 0.56f },
                                 { 0.05f, 0.05f, 0.01f },
                                 h % 3 ? Vector4{ 0.4f, 3.0f, 1.0f, 0.0f } : Vector4{ 3.4f, 0.6f, 0.3f, 0.0f } } );
        break;
    }
    for ( MeshBuilder *b :
          { &kit.m_metal, &kit.m_rust, &kit.m_crate, &kit.m_box, &kit.m_cloth, &kit.m_hazard, &kit.m_rock } )
        b->m_color = WHITE;
}

void Level::wallProp2( ThemeE t, int r, int c, Vector3 at, Vector3 n, float turn, DressKit &kit )
{
    unsigned h = hashCell( r, c, 402 );
    float    yaw = atan2f( n.x, n.z );
    auto     glow = [&]( Vector3 p, Vector3 half, Vector4 colour ) { kit.m_glows.push_back( { p, half, colour } ); };
    switch ( t )
    {
    case ThemeE::MUDFLAT:
        if ( h % 3 == 0 )
        {
            // A beacon pole (a broom of twigs on top, as the tide marks were set on old Earth).
            kit.m_crate.m_color = { 96, 76, 56, 255 };
            kit.m_crate.cylinder( place( { at.x, 0.0f, at.z }, { 0.08f, 0.0f, 0.05f } ), 0.07f, 3.2f, 8 );
            kit.m_crate.lathe( place( { at.x, 3.0f, at.z } ), { { 0.0f, 0.0f }, { 0.3f, 0.45f }, { 0.0f, 0.55f } },
                               10 );
            m_props.push_back( { at, 0.3f } );
        }
        else if ( h % 3 == 1 )
        {
            // A mussel bed: dark shells heaped, a tidal pool glowing blue-green beside it.
            kit.m_rock.m_color = { 40, 44, 52, 255 };
            for ( int i = 0; i < 10; ++i )
            {
                float a = hash01( r, c, 410 + i ) * 6.28f, d = hash01( r, c, 420 + i ) * 0.5f;
                kit.m_rock.roundedBox(
                    place( { at.x + cosf( a ) * d, 0.06f, at.z + sinf( a ) * d }, { 0.3f, a, 0.0f } ),
                    { 0.09f, 0.04f, 0.05f }, 0.03f, 1 );
            }
            Vector3 pool = Vector3Add( at, Vector3Scale( n, 0.9f ) );
            glow( { pool.x, 0.015f, pool.z }, { 0.55f, 0.005f, 0.4f }, { 0.3f, 2.4f, 2.0f, 0.0f } );
            m_lights.push_back( { { pool.x, 0.5f, pool.z }, { 0.4f, 2.6f, 2.2f }, 3.0f, 0.3f } );
            m_props.push_back( { at, 0.45f } );
        }
        else
        {
            // Stakes of a groyne, leaning, a rope between them.
            kit.m_crate.m_color = { 84, 66, 50, 255 };
            Vector3 along = { n.z, 0.0f, -n.x };
            for ( int i = -1; i <= 1; ++i )
            {
                Vector3 p = Vector3Add( at, Vector3Scale( along, i * 0.45f ) );
                kit.m_crate.cylinder( place( { p.x, 0.0f, p.z }, { 0.1f * i, 0.0f, 0.12f } ), 0.08f,
                                      1.2f + 0.2f * ( i & 1 ), 8 );
            }
            m_props.push_back( { at, 0.55f } );
        }
        break;
    case ThemeE::SLUICE:
        if ( h % 2 == 0 )
        {
            // A sluice wheel on its post: turn it and a gate somewhere moves.
            kit.m_metal.m_color = { 48, 140, 140, 255 };
            kit.m_metal.box( place( { at.x, 0.55f, at.z }, { 0.0f, yaw, 0.0f } ), { 0.12f, 0.55f, 0.12f } );
            Vector3 hub = Vector3Add( { at.x, 1.15f, at.z }, Vector3Scale( n, 0.15f ) );
            kit.m_rust.m_color = { 170, 60, 40, 255 };
            kit.m_rust.lathe( frame( { n.z, 0.0f, -n.x }, n, { 0.0f, 1.0f, 0.0f }, hub ),
                              { { 0.38f, 0.0f }, { 0.42f, 0.02f }, { 0.42f, 0.05f }, { 0.38f, 0.07f } }, 16 );
            for ( int i = 0; i < 3; ++i )
            {
                float   a = i * PI / 3.0f;
                Vector3 x = { n.z * cosf( a ), sinf( a ), -n.x * cosf( a ) };
                kit.m_rust.box( frame( x, n, Vector3CrossProduct( x, n ), hub ), { 0.4f, 0.02f, 0.02f } );
            }
            m_props.push_back( { at, 0.4f } );
        }
        else
        {
            // A pump housing in turquoise, its gauge lit, a pipe into the wall.
            kit.m_hull.m_color = { 56, 150, 148, 255 };
            kit.m_hull.box( place( { at.x, 0.7f, at.z }, { 0.0f, yaw + turn * 0.2f, 0.0f } ), { 0.5f, 0.7f, 0.4f } );
            kit.m_metal.m_color = { 150, 150, 156, 255 };
            kit.m_metal.cylinder( place( { at.x, 1.4f, at.z } ), 0.1f, 1.4f, 10 );
            Vector3 face = Vector3Add( { at.x, 1.0f, at.z }, Vector3Scale( n, 0.41f ) );
            glow( face, { 0.08f, 0.08f, 0.01f }, { 3.6f, 3.0f, 1.2f, 0.0f } );
            m_props.push_back( { at, 0.6f } );
        }
        break;
    case ThemeE::CRYSTALWOOD:
    {
        // A tower of glass grown against the cliff: prisms in two colours, the light inside them.
        bool blue = h % 2 == 0;
        kit.m_rock.m_color = blue ? Color{ 196, 214, 250, 255 } : Color{ 250, 214, 190, 255 };
        int n2 = 3 + (int)( h % 3 );
        for ( int i = 0; i < n2; ++i )
        {
            float   a = turn + i * 2.4f, tall = 1.4f + hash01( r, c, 430 + i ) * 2.2f;
            Vector3 p = { at.x + cosf( a ) * 0.25f, 0.0f, at.z + sinf( a ) * 0.25f };
            kit.m_rock.box( place( { p.x, tall * 0.5f, p.z }, { 0.12f * cosf( a ), a, 0.12f * sinf( a ) } ),
                            { 0.12f + 0.03f * ( i % 2 ), tall * 0.5f, 0.12f } );
        }
        glow( { at.x, 1.2f, at.z }, { 0.08f, 0.9f, 0.08f },
              blue ? Vector4{ 0.8f, 1.8f, 4.6f, 0.0f } : Vector4{ 4.6f, 2.0f, 0.8f, 0.0f } );
        m_lights.push_back( { { at.x + n.x * 0.8f, 1.4f, at.z + n.z * 0.8f },
                              blue ? Vector3{ 1.0f, 2.2f, 5.0f } : Vector3{ 5.0f, 2.4f, 1.0f },
                              4.0f,
                              0.0f } );
        m_props.push_back( { at, 0.5f } );
        break;
    }
    case ThemeE::RAFT:
        if ( h % 2 == 0 )
        {
            // A gas bladder tied down: it strains upward on its lines.
            kit.m_cloth.m_color = { 214, 150, 140, 255 };
            kit.m_cloth.roundedBox( place( { at.x, 2.3f, at.z } ), { 0.55f, 0.7f, 0.55f }, 0.5f, 3 );
            kit.m_crate.m_color = { 120, 96, 64, 255 };
            for ( int i = 0; i < 3; ++i )
            {
                float   a = i * 2.094f + turn;
                Vector3 foot = { at.x + cosf( a ) * 0.45f, 0.0f, at.z + sinf( a ) * 0.45f };
                Vector3 top = { at.x + cosf( a ) * 0.3f, 1.75f, at.z + sinf( a ) * 0.3f };
                Vector3 d = Vector3Subtract( top, foot );
                Vector3 y = Vector3Normalize( d );
                Vector3 x = Vector3Normalize( Vector3CrossProduct( { 0.0f, 0.0f, 1.0f }, y ) );
                kit.m_crate.box( frame( x, y, Vector3CrossProduct( x, y ), Vector3Lerp( foot, top, 0.5f ) ),
                                 { 0.012f, Vector3Length( d ) * 0.5f, 0.012f } );
            }
            m_props.push_back( { at, 0.45f } );
        }
        else
        {
            // A coil of rope and a harvest hook on its pole.
            kit.m_crate.m_color = { 150, 120, 80, 255 };
            for ( int i = 0; i < 4; ++i )
                kit.m_crate.lathe( place( { at.x, 0.06f * i, at.z } ),
                                   { { 0.3f, 0.0f }, { 0.34f, 0.03f }, { 0.3f, 0.06f } }, 14 );
            kit.m_metal.m_color = { 110, 110, 114, 255 };
            Vector3 pole = Vector3Add( at, Vector3Scale( { n.z, 0.0f, -n.x }, 0.5f ) );
            kit.m_metal.cylinder( place( { pole.x, 0.0f, pole.z } ), 0.04f, 2.4f, 8 );
            kit.m_metal.box( place( { pole.x, 2.3f, pole.z }, { 0.0f, yaw, 0.6f } ), { 0.03f, 0.3f, 0.03f } );
            m_props.push_back( { at, 0.5f } );
        }
        break;
    case ThemeE::SULPHUR:
        if ( h % 2 == 0 )
        {
            // A vent smoking at the cliff's foot: a crust cone, its throat glowing.
            kit.m_rock.m_color = SulphurPaint[( h >> 2 ) % 4];
            kit.m_rock.lathe( place( { at.x, 0.0f, at.z } ),
                              { { 0.0f, 0.0f }, { 0.65f, 0.0f }, { 0.35f, 0.7f }, { 0.18f, 0.72f }, { 0.2f, 0.55f } },
                              12 );
            glow( { at.x, 0.62f, at.z }, { 0.15f, 0.02f, 0.15f }, { 5.0f, 3.2f, 0.6f, 0.0f } );
            m_lights.push_back( { { at.x, 1.0f, at.z }, { 5.0f, 3.0f, 0.6f }, 3.5f, 0.5f } );
            m_props.push_back( { at, 0.6f } );
        }
        else
        {
            // Sulphur crystals: needles in yellow and red.
            for ( int i = 0; i < 7; ++i )
            {
                float   a = hash01( r, c, 440 + i ) * 6.28f, lean = 0.2f + 0.4f * hash01( r, c, 450 + i );
                Vector3 p = { at.x + cosf( a ) * 0.2f, 0.0f, at.z + sinf( a ) * 0.2f };
                float   len = 0.5f + hash01( r, c, 460 + i ) * 0.7f;
                kit.m_rock.m_color = SulphurPaint[i % 2];
                kit.m_rock.box( place( { p.x + cosf( a ) * len * 0.3f, len * 0.45f, p.z + sinf( a ) * len * 0.3f },
                                       { lean * sinf( a ), a, -lean * cosf( a ) } ),
                                { 0.05f, len * 0.5f, 0.05f } );
            }
            m_props.push_back( { at, 0.45f } );
        }
        break;
    case ThemeE::AURORA:
        if ( h % 2 == 0 )
        {
            // A magnetic mast: a black pole, coils glowing green, a warning light on top.
            kit.m_metal.m_color = { 40, 42, 48, 255 };
            kit.m_metal.cylinder( place( { at.x, 0.0f, at.z } ), 0.1f, 3.6f, 10 );
            for ( int i = 0; i < 3; ++i )
            {
                kit.m_rust.m_color = { 170, 100, 50, 255 };
                kit.m_rust.lathe( place( { at.x, 1.0f + i * 0.8f, at.z } ),
                                  { { 0.18f, 0.0f }, { 0.24f, 0.05f }, { 0.24f, 0.2f }, { 0.18f, 0.25f } }, 14 );
                glow( { at.x, 1.12f + i * 0.8f, at.z }, { 0.25f, 0.02f, 0.25f }, { 0.4f, 4.0f, 1.8f, 0.0f } );
            }
            glow( { at.x, 3.65f, at.z }, { 0.06f, 0.06f, 0.06f }, { 6.0f, 0.6f, 0.3f, 0.0f } );
            m_props.push_back( { at, 0.35f } );
        }
        else
        {
            // A shielded box: where the probe and the drones hide from the storm.
            kit.m_metal.m_color = { 120, 124, 132, 255 };
            kit.m_metal.box( place( { at.x, 0.6f, at.z }, { 0.0f, yaw, 0.0f } ), { 0.6f, 0.6f, 0.5f } );
            kit.m_hazard.box( place( { at.x, 1.22f, at.z }, { 0.0f, yaw, 0.0f } ), { 0.62f, 0.03f, 0.52f } );
            Vector3 face = Vector3Add( { at.x, 0.6f, at.z }, Vector3Scale( n, 0.51f ) );
            glow( face, { fabsf( n.z ) > 0.5f ? 0.3f : 0.01f, 0.02f, fabsf( n.x ) > 0.5f ? 0.3f : 0.01f },
                  { 0.6f, 2.0f, 4.0f, 0.0f } );
            m_props.push_back( { at, 0.65f } );
        }
        break;
    case ThemeE::HULLGARDEN:
        if ( h % 2 == 0 )
        {
            // A small tree in a tub of verdigris.
            kit.m_metal.m_color = { 88, 136, 116, 255 };
            kit.m_metal.lathe( place( { at.x, 0.0f, at.z } ),
                               { { 0.0f, 0.0f }, { 0.35f, 0.0f }, { 0.42f, 0.55f }, { 0.0f, 0.55f } }, 14 );
            kit.m_rust.m_color = { 104, 76, 56, 255 };
            kit.m_rust.cylinder( place( { at.x, 0.5f, at.z } ), 0.07f, 1.4f, 8 );
            if ( m_gardenKit )
                plant( PlantE::BUSH, { at.x, 1.55f, at.z }, 0.95f, h,
                       *m_gardenKit );   // a crown of the gardens' leaves
            else
            {
                kit.m_cloth.m_color = h % 4 ? Color{ 74, 132, 64, 255 } : Color{ 196, 120, 140, 255 };   // in bloom
                kit.m_cloth.roundedBox( place( { at.x, 2.15f, at.z }, { 0.0f, turn, 0.0f } ), { 0.65f, 0.5f, 0.6f },
                                        0.4f, 3 );
            }
            m_props.push_back( { at, 0.45f } );
        }
        else
        {
            // A brass lamp on a post, warm over the beds.
            kit.m_metal.m_color = { 186, 150, 84, 255 };
            kit.m_metal.cylinder( place( { at.x, 0.0f, at.z } ), 0.05f, 2.6f, 8 );
            kit.m_metal.lathe( place( { at.x, 2.55f, at.z } ),
                               { { 0.0f, 0.3f }, { 0.08f, 0.3f }, { 0.22f, 0.0f }, { 0.2f, 0.0f } }, 12 );
            glow( { at.x, 2.53f, at.z }, { 0.1f, 0.02f, 0.1f }, { 7.0f, 4.6f, 2.0f, 0.0f } );
            m_lights.push_back( { { at.x, 2.3f, at.z }, { 8.0f, 5.2f, 2.2f }, 5.0f, 0.0f } );
            m_props.push_back( { at, 0.3f } );
        }
        break;
    default:   // KONTOR
    {
        unsigned pick = h % 3;
        if ( pick == 0 )
        {
            // Painted containers stacked against the wall: ochre, turquoise, copper.
            for ( int i = 0; i < 2; ++i )
            {
                kit.m_box.m_color = HansePaint[( h >> ( 2 + i * 3 ) ) % 5];
                kit.m_box.box( place( { at.x, 0.55f + i * 1.1f, at.z }, { 0.0f, yaw + ( i ? 0.08f : 0.0f ), 0.0f } ),
                               { 0.75f, 0.55f, 0.5f } );
            }
            m_props.push_back( { at, 0.85f } );
        }
        else if ( pick == 1 )
        {
            // Barrels of goods from the ports.
            for ( int i = 0; i < 3; ++i )
            {
                float   a = turn + i * 2.1f;
                Vector3 b = { at.x + cosf( a ) * 0.32f, 0.0f, at.z + sinf( a ) * 0.32f };
                // (A station's barrels are enamelled drums.)
                MeshBuilder &cask = m_enamelled ? kit.m_metal : kit.m_crate;
                cask.m_color = m_enamelled ? HansePaint[( h >> ( 3 + i ) ) % 5] : Color{ 132, 92, 60, 255 };
                cask.lathe( place( b ),
                            { { 0.0f, 0.0f }, { 0.26f, 0.0f }, { 0.3f, 0.42f }, { 0.26f, 0.84f }, { 0.0f, 0.84f } },
                            14 );
                kit.m_metal.m_color = { 70, 70, 74, 255 };
                kit.m_metal.lathe( place( { b.x, 0.2f, b.z } ), { { 0.285f, 0.0f }, { 0.285f, 0.04f } }, 14 );
            }
            m_props.push_back( { at, 0.65f } );
        }
        else
        {
            // A flag pole with a port's flag.
            kit.m_metal.m_color = { 200, 200, 196, 255 };
            kit.m_metal.cylinder( place( { at.x, 0.0f, at.z } ), 0.04f, 4.0f, 8 );
            kit.m_drape.m_color = PortColours[h % 14];
            kit.m_drape.box( place( Vector3Add( { at.x, 3.5f, at.z }, Vector3Scale( { n.z, 0.0f, -n.x }, 0.42f ) ),
                                    { 0.0f, yaw + PI * 0.5f, 0.0f } ),
                             { 0.4f, 0.26f, 0.015f } );
            kit.m_drape.m_color = WHITE;
            m_props.push_back( { at, 0.25f } );
        }
        break;
    }
    }
    for ( MeshBuilder *b : { &kit.m_metal, &kit.m_rust, &kit.m_crate, &kit.m_box, &kit.m_cloth, &kit.m_hazard,
                             &kit.m_rock, &kit.m_hull } )
        b->m_color = WHITE;
}

void Level::showPiece2( ThemeE t, unsigned h, Vector3 at, DressKit &kit )
{
    auto P = [&]( float x, float y, float z ) { return Vector3Add( at, { x, y, z } ); };
    auto M = [&]( float x, float y, float z, float spin = 0.0f )
    { return place( P( x, y, z ), { 0.0f, spin, 0.0f } ); };
    auto glow = [&]( float x, float y, float z, Vector3 half, Vector4 colour )
    { kit.m_glows.push_back( { P( x, y, z ), half, colour } ); };
    auto light = [&]( float x, float y, float z, Vector3 colour, float radius, float flicker = 0.0f )
    { m_lights.push_back( { P( x, y, z ), colour, radius, flicker } ); };
    unsigned pick = h >> 5;
    switch ( t )
    {
    case ThemeE::MUDFLAT:
        if ( pick % 2 == 0 )
        {
            // A fishing cutter stranded on its side at low water: the hull, its mast leaning, a lamp still lit.
            Vector3 fwd = { 1.0f, 0.0f, 0.2f }, side = { 0.0f, 0.75f, 0.66f };
            fwd = Vector3Normalize( fwd ), side = Vector3Normalize( side );
            kit.m_crate.m_color = { 72, 92, 104, 255 };
            kit.m_crate.lathe( frame( side, fwd, Vector3CrossProduct( side, fwd ), P( -1.5f, 0.45f, 0.0f ) ),
                               { { 0.0f, 0.0f }, { 0.55f, 0.3f }, { 0.75f, 1.2f }, { 0.7f, 2.4f }, { 0.0f, 3.1f } },
                               12 );
            kit.m_crate.m_color = { 110, 86, 64, 255 };
            kit.m_crate.box( frame( fwd, side, Vector3CrossProduct( fwd, side ), P( 0.0f, 1.4f, 0.8f ) ),
                             { 0.05f, 1.6f, 0.05f } );
            glow( 0.4f, 0.9f, 0.6f, { 0.06f, 0.06f, 0.06f }, { 5.0f, 3.6f, 1.2f, 0.0f } );
            light( 0.4f, 1.3f, 0.9f, { 4.0f, 2.8f, 1.0f }, 4.5f, 0.3f );
            m_props.push_back( { at, 1.4f } );
        }
        else
        {
            // A beacon tower on stilts over a tidal pool that glows.
            kit.m_metal.m_color = { 60, 66, 70, 255 };
            for ( int i = 0; i < 4; ++i )
            {
                float a = PI * 0.25f + i * PI * 0.5f;
                kit.m_metal.box( place( P( cosf( a ) * 0.55f, 1.6f, sinf( a ) * 0.55f ),
                                        { -sinf( a ) * 0.08f, 0.0f, cosf( a ) * 0.08f } ),
                                 { 0.05f, 1.6f, 0.05f } );
            }
            kit.m_hazard.box( M( 0, 3.3f, 0 ), { 0.5f, 0.1f, 0.5f } );
            kit.m_metal.lathe( M( 0, 3.4f, 0 ), { { 0.0f, 0.0f }, { 0.2f, 0.0f }, { 0.2f, 0.5f }, { 0.0f, 0.7f } },
                               10 );
            glow( 0.0f, 3.65f, 0.0f, { 0.12f, 0.12f, 0.12f }, { 8.0f, 6.0f, 2.0f, 0.0f } );
            glow( 0.0f, 0.015f, 0.0f, { 1.2f, 0.005f, 1.2f }, { 0.3f, 2.2f, 2.0f, 0.0f } );
            light( 0.0f, 3.8f, 0.0f, { 9.0f, 6.0f, 2.0f }, 8.0f, 0.2f );
            light( 0.0f, 0.4f, 0.0f, { 0.4f, 2.6f, 2.2f }, 4.0f, 0.4f );
            m_props.push_back( { at, 0.85f } );
        }
        break;
    case ThemeE::SLUICE:
    {
        // A sluice gate in its frame across a channel; the wheel on top, the water's line glowing.
        kit.m_metal.m_color = { 48, 140, 140, 255 };
        for ( float x : { -1.2f, 1.2f } ) kit.m_metal.box( M( x, 1.5f, 0 ), { 0.15f, 1.5f, 0.2f } );
        kit.m_metal.box( M( 0, 3.0f, 0 ), { 1.35f, 0.15f, 0.22f } );
        kit.m_rust.m_color = { 70, 58, 46, 255 };
        kit.m_rust.box( M( 0, 0.9f, 0 ), { 1.05f, 0.9f, 0.08f } );
        kit.m_rust.m_color = { 170, 60, 40, 255 };
        kit.m_rust.lathe(
            frame( { 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, P( 0.0f, 3.5f, 0.0f ) ),
            { { 0.4f, -0.03f }, { 0.45f, 0.0f }, { 0.4f, 0.03f } }, 16 );
        glow( 0.0f, 0.3f, 0.12f, { 1.0f, 0.03f, 0.02f }, { 0.4f, 2.4f, 2.2f, 0.0f } );
        light( 0.0f, 2.0f, 1.0f, { 2.0f, 4.0f, 4.0f }, 5.0f );
        m_props.push_back( { at, 1.4f } );
        break;
    }
    case ThemeE::CRYSTALWOOD:
    {
        // A cluster of glass towers, some as tall as a house, in both suns' colours.
        for ( int i = 0; i < 7; ++i )
        {
            float a = i * 0.9f + ( h % 5 ) * 0.4f, d = i == 0 ? 0.0f : 0.55f + 0.2f * ( i % 2 );
            float tall = i == 0 ? 5.0f : 1.8f + ( ( h >> i ) % 4 ) * 0.7f;
            kit.m_rock.m_color = i % 2 ? Color{ 196, 214, 250, 255 } : Color{ 250, 216, 192, 255 };
            kit.m_rock.box(
                place( P( cosf( a ) * d, tall * 0.5f, sinf( a ) * d ), { 0.1f * cosf( a ), a, 0.1f * sinf( a ) } ),
                { 0.2f, tall * 0.5f, 0.2f } );
        }
        glow( 0.0f, 2.5f, 0.0f, { 0.1f, 2.2f, 0.1f }, { 4.0f, 3.0f, 5.0f, 0.0f } );
        light( 0.0f, 3.0f, 0.0f, { 4.0f, 3.0f, 6.0f }, 9.0f );
        m_props.push_back( { at, 1.0f } );
        break;
    }
    case ThemeE::RAFT:
    {
        // A mast with its rigging, a great gas bladder above it straining at the lines.
        kit.m_crate.m_color = { 120, 96, 64, 255 };
        kit.m_crate.cylinder( M( 0, 0, 0 ), 0.14f, 5.5f, 10 );
        kit.m_cloth.m_color = { 220, 156, 140, 255 };
        kit.m_cloth.roundedBox( M( 0, 6.6f, 0 ), { 1.4f, 1.1f, 1.8f }, 1.0f, 4 );
        for ( int i = 0; i < 4; ++i )
        {
            float   a = PI * 0.25f + i * PI * 0.5f;
            Vector3 foot = P( cosf( a ) * 1.3f, 0.0f, sinf( a ) * 1.3f ), top = P( 0.0f, 5.3f, 0.0f );
            Vector3 d = Vector3Subtract( top, foot ), y = Vector3Normalize( d );
            Vector3 x = Vector3Normalize( Vector3CrossProduct( { 0.0f, 0.0f, 1.0f }, y ) );
            kit.m_crate.box( frame( x, y, Vector3CrossProduct( x, y ), Vector3Lerp( foot, top, 0.5f ) ),
                             { 0.015f, Vector3Length( d ) * 0.5f, 0.015f } );
        }
        glow( 0.0f, 5.6f, 0.0f, { 0.08f, 0.08f, 0.08f }, { 6.0f, 4.0f, 1.6f, 0.0f } );
        light( 0.0f, 4.0f, 0.0f, { 6.0f, 4.0f, 1.8f }, 7.0f, 0.2f );
        m_props.push_back( { at, 0.6f } );
        break;
    }
    case ThemeE::SULPHUR:
    {
        // A sulphur cone with its crater glowing, crusts of every colour round it.
        kit.m_rock.m_color = SulphurPaint[h % 4];
        kit.m_rock.lathe(
            M( 0, 0, 0 ),
            { { 0.0f, 0.0f }, { 1.5f, 0.0f }, { 1.0f, 1.0f }, { 0.55f, 1.6f }, { 0.4f, 1.5f }, { 0.3f, 1.2f } }, 16 );
        for ( int i = 0; i < 6; ++i )
        {
            float a = i * 1.05f;
            kit.m_rock.m_color = SulphurPaint[( h + i ) % 4];
            kit.m_rock.roundedBox( M( cosf( a ) * 1.6f, 0.08f, sinf( a ) * 1.6f, a ), { 0.4f, 0.08f, 0.3f }, 0.06f, 1 );
        }
        glow( 0.0f, 1.25f, 0.0f, { 0.35f, 0.04f, 0.35f }, { 6.0f, 3.4f, 0.4f, 0.0f } );
        light( 0.0f, 2.2f, 0.0f, { 7.0f, 4.0f, 0.6f }, 7.0f, 0.4f );
        m_props.push_back( { at, 1.5f } );
        break;
    }
    case ThemeE::AURORA:
    {
        // A coil tower: three rings of copper round a black core, the aurora's colours crawling up it.
        kit.m_metal.m_color = { 36, 38, 44, 255 };
        kit.m_metal.cylinder( M( 0, 0, 0 ), 0.35f, 5.0f, 12 );
        kit.m_metal.box( M( 0, 0.2f, 0 ), { 0.9f, 0.2f, 0.9f } );
        for ( int i = 0; i < 3; ++i )
        {
            kit.m_rust.m_color = { 176, 104, 52, 255 };
            kit.m_rust.lathe( M( 0, 1.2f + i * 1.3f, 0 ),
                              { { 0.6f, 0.0f }, { 0.75f, 0.1f }, { 0.75f, 0.4f }, { 0.6f, 0.5f } }, 18 );
            glow( 0.0f, 1.45f + i * 1.3f, 0.0f, { 0.78f, 0.03f, 0.78f },
                  i == 1 ? Vector4{ 3.6f, 0.8f, 4.0f, 0.0f } : Vector4{ 0.4f, 4.4f, 2.0f, 0.0f } );
        }
        glow( 0.0f, 5.1f, 0.0f, { 0.1f, 0.1f, 0.1f }, { 6.0f, 0.6f, 0.3f, 0.0f } );
        light( 0.0f, 2.5f, 0.0f, { 1.0f, 5.0f, 3.0f }, 8.0f, 0.3f );
        m_props.push_back( { at, 1.0f } );
        break;
    }
    case ThemeE::HULLGARDEN:
    {
        // A greenhouse dome of brass ribs, a tree inside it, its lamp warm.
        kit.m_metal.m_color = { 186, 150, 84, 255 };
        for ( int i = 0; i < 8; ++i )
        {
            float a = i * PI * 0.25f;
            for ( int k = 0; k < 4; ++k )
            {
                float   e0 = k * PI / 8.0f, e1 = ( k + 1 ) * PI / 8.0f;
                Vector3 p0 = P( cosf( a ) * cosf( e0 ) * 1.6f, sinf( e0 ) * 1.6f, sinf( a ) * cosf( e0 ) * 1.6f );
                Vector3 p1 = P( cosf( a ) * cosf( e1 ) * 1.6f, sinf( e1 ) * 1.6f, sinf( a ) * cosf( e1 ) * 1.6f );
                Vector3 d = Vector3Subtract( p1, p0 ), y = Vector3Normalize( d );
                Vector3 x = Vector3Normalize( Vector3CrossProduct( { 0.0f, 1.0f, 0.0f }, y ) );
                if ( Vector3Length( x ) < 0.5f ) x = { 1.0f, 0.0f, 0.0f };
                kit.m_metal.box( frame( x, y, Vector3CrossProduct( x, y ), Vector3Lerp( p0, p1, 0.5f ) ),
                                 { 0.03f, Vector3Length( d ) * 0.5f, 0.03f } );
            }
        }
        kit.m_rust.m_color = { 104, 76, 56, 255 };
        kit.m_rust.cylinder( M( 0, 0, 0 ), 0.1f, 1.1f, 8 );
        if ( m_gardenKit )
            plant( PlantE::BUSH, P( 0.0f, 0.85f, 0.0f ), 0.8f, h, *m_gardenKit );
        else
        {
            kit.m_cloth.m_color = { 84, 140, 70, 255 };
            kit.m_cloth.roundedBox( M( 0, 1.1f, 0 ), { 0.7f, 0.35f, 0.7f }, 0.3f, 3 );
        }
        glow( 0.0f, 1.58f, 0.0f, { 0.12f, 0.03f, 0.12f }, { 7.0f, 4.6f, 2.0f, 0.0f } );
        light( 0.0f, 1.4f, 0.0f, { 8.0f, 5.2f, 2.2f }, 6.0f );
        m_props.push_back( { at, 1.7f } );
        break;
    }
    default:   // KONTOR
    {
        // The fourteen ports' flags in a ring round a fountain of the harbour's bronze.
        kit.m_rock.m_color = { 160, 150, 140, 255 };
        kit.m_rock.lathe(
            M( 0, 0, 0 ),
            { { 0.0f, 0.0f }, { 1.3f, 0.0f }, { 1.3f, 0.45f }, { 1.15f, 0.45f }, { 1.15f, 0.25f }, { 0.0f, 0.25f } },
            20 );
        kit.m_metal.m_color = { 150, 110, 60, 255 };
        kit.m_metal.lathe( M( 0, 0.25f, 0 ),
                           { { 0.0f, 0.0f }, { 0.25f, 0.0f }, { 0.12f, 0.9f }, { 0.4f, 1.1f }, { 0.0f, 1.2f } }, 12 );
        glow( 0.0f, 0.3f, 0.0f, { 1.1f, 0.01f, 1.1f }, { 0.5f, 1.6f, 2.2f, 0.0f } );
        for ( int i = 0; i < 14; ++i )
        {
            float a = i * 2.0f * PI / 14.0f;
            kit.m_metal.m_color = { 200, 200, 196, 255 };
            kit.m_metal.cylinder( M( cosf( a ) * 2.1f, 0.0f, sinf( a ) * 2.1f ), 0.03f, 3.4f, 6 );
            kit.m_drape.m_color = PortColours[i];
            kit.m_drape.box( M( cosf( a ) * 2.45f, 3.05f, sinf( a ) * 2.45f, -a ), { 0.32f, 0.22f, 0.012f } );
        }
        kit.m_drape.m_color = WHITE;
        light( 0.0f, 2.5f, 0.0f, { 6.0f, 5.0f, 3.4f }, 7.0f );
        m_props.push_back( { at, 1.4f } );
        break;
    }
    }
    for ( MeshBuilder *b : { &kit.m_metal, &kit.m_rust, &kit.m_crate, &kit.m_box, &kit.m_cloth, &kit.m_hazard,
                             &kit.m_grate, &kit.m_rock, &kit.m_hull } )
        b->m_color = WHITE;
}

}   // namespace spaceopera

/**
 * @file LevelHallig.cpp
 * @brief   What the rooms of Hallig are known by (sets/hallig.txt and sets/hallig2.txt): the stranded tide buoy, the
 *          wreck in the silt, the plankton pool, the foot of a stilt tower with its tide marks, the ferry basket, the
 *          great sluice gate, the pumps, the eel ladder, the mud boat on its slip, the net loft, SIEL's control wall;
 *          and for the night of the power cut the jammed gate, the stair full of plankton light, the landing mat of the
 *          rescue drones, the hand pump and the flood barrier of water hoses.
 * @details Built with a piece's frame (LevelPieces.h). By night (the level is `dark`) the storm lamps burn red.
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::hallig( const std::string &name, unsigned v )
{
    if ( name.rfind( "hl_", 0 ) != 0 && name.rfind( "h2_", 0 ) != 0 ) return false;
    using namespace sund;
    MeshBuilder &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &grate = m_kit.m_grate,
                &rust = m_kit.m_rust, &rock = m_kit.m_rock;
    const bool    night = m_level.m_dark;
    const char   *storm = night ? "red" : "amber";
    const Vector4 Storm = night ? Vector4{ 5.0f, 0.5f, 0.2f, 0.0f } : Vector4{ 5.0f, 3.4f, 0.9f, 0.0f };
    const Vector4 Plankton = { 0.15f, 2.4f, 1.6f, 0.0f }, Speck = { 0.5f, 5.0f, 3.6f, 0.0f };
    const Color   Silver = { 158, 170, 172, 255 }, Deep = { 58, 82, 92, 255 }, Sand = { 112, 106, 90, 255 };
    const Color   Ochre = { 214, 172, 76, 255 }, Brick = { 168, 58, 44, 255 }, Kelp = { 62, 84, 52, 255 };
    const Color   Foam = { 208, 220, 220, 255 }, Water = night ? Color{ 6, 30, 30, 255 } : Color{ 48, 78, 82, 255 };

    m_painted = true;
    const Mark from = mark();

    // A storm lamp: a cage with a yellow (by night red) glass, its light.
    auto lantern = [&]( float x, float y, float z, float reach, float strength = 3.4f )
    {
        cyl( metal, Dark, x, y - 0.14f, z, 0.11f, 0.05f, 10 );
        for ( int i = 0; i < 4; ++i )
            box( metal, Dark, place( x + 0.1f * cosf( i * 1.571f ), y, z + 0.1f * sinf( i * 1.571f ) ), 0.012f, 0.14f,
                 0.012f );
        glow( x, y, z, { 0.075f, 0.11f, 0.075f }, Storm );
        cyl( metal, Dark, x, y + 0.14f, z, 0.13f, 0.06f, 10 );
        light( x, y + 0.1f, z, storm, strength, reach, night ? 0.25f : 0.0f );
    };
    // A heap of dark mud round a thing's foot.
    auto mud = [&]( float x, float z, float rx, float rz, int salt )
    {
        for ( int i = 0; i < 9; ++i )
        {
            const float a = i * 0.7f + rnd( salt + i );
            ball( rock, Sand, x + rx * 0.8f * cosf( a ), 0.0f, z + rz * 0.8f * sinf( a ),
                  { 0.45f + 0.35f * rnd( salt + i + 9 ), 0.1f + 0.08f * rnd( salt + i + 19 ),
                    0.35f + 0.3f * rnd( salt + i + 29 ) },
                  0.25f, 5 );
        }
    };
    // Water lying: a flat oval of dark mirror with a pale rim, specks of light where it is alive.
    auto pool = [&]( float x, float z, float rx, float rz, int specks, int salt )
    {
        const float s[] = { 1.0f, 0.93f };
        for ( int k = 0; k < 2; ++k )
            for ( int i = 0; i < 9; ++i )
            {
                const float t = -0.9f + 0.225f * i, w = sqrtf( std::max( 0.0f, 1.0f - t * t ) );
                box( metal, k ? Water : Foam, place( x, 0.008f + 0.006f * k, z + t * rz * s[k] ),
                     rx * w * s[k] * ( 0.9f + 0.2f * rnd( salt + i ) ), 0.004f, rz * 0.118f * s[k] );
            }
        for ( int i = 0; i < specks; ++i )
        {
            const float a = rnd( salt + 40 + i ) * 6.28f, r = sqrtf( rnd( salt + 80 + i ) ) * 0.85f;
            glow( x + rx * r * cosf( a ), 0.035f, z + rz * r * sinf( a ),
                  { 0.02f + 0.04f * rnd( salt + i ), 0.004f, 0.02f }, rnd( salt + 120 + i ) > 0.6f ? Speck : Plankton );
        }
    };
    // Heaps of weed and shells.
    auto wrack = [&]( float x, float z, int n, int salt )
    {
        for ( int i = 0; i < n; ++i )
            pipe( enamel, Kelp,
                  { { x + rnd( salt + i ) - 0.5f, 0.04f, z + rnd( salt + i + 7 ) - 0.5f },
                    { x + rnd( salt + i + 14 ) - 0.5f, 0.09f, z + rnd( salt + i + 21 ) - 0.5f },
                    { x + 1.4f * ( rnd( salt + i + 28 ) - 0.5f ), 0.03f, z + 1.4f * ( rnd( salt + i + 35 ) - 0.5f ) } },
                  0.035f );
    };
    // A chain lying or hanging: links along a path from a to b, sagging.
    auto chain = [&]( Vector3 a, Vector3 b, float sag, int n )
    {
        for ( int i = 0; i < n; ++i )
        {
            const float t = ( i + 0.5f ) / n;
            const float x = a.x + ( b.x - a.x ) * t, z = a.z + ( b.z - a.z ) * t,
                        y = std::max( 0.08f, a.y + ( b.y - a.y ) * t - sag * 4.0f * t * ( 1.0f - t ) );
            box( metal, Iron, place( x, y, z, atan2f( -( b.z - a.z ), b.x - a.x ) ), 0.14f, i % 2 ? 0.03f : 0.08f,
                 i % 2 ? 0.08f : 0.03f );
        }
    };

    if ( name == "hl_buoy" )
    {
        // A tide buoy as big as a lorry, thrown on the flat: red and white drum, its mast and cage lying, the chain to
        // the sinker it tore out of the ground.
        const float y = 1.25f;
        rod( enamel, Brick, -0.9f, y, 0.0f, 1.3f, 2.6f, 28 );
        rod( enamel, White, -0.9f, y, 0.0f, 1.33f, 0.55f, 28 );
        rod( enamel, Brick, 1.0f, y, 0.0f, 0.95f, 1.2f, 28 );
        ball( enamel, Brick, -2.2f, y, 0.0f, { 0.55f, 1.28f, 1.28f }, 0.0f, 14 );
        for ( float x : { -1.9f, 0.1f } ) rod( metal, Dark, x, y, 0.0f, 1.36f, 0.09f, 28 );
        // The mast: a tripod of tubes going off to the east, a lamp cage at its end.
        for ( float z : { -0.8f, 0.0f, 0.8f } )
            pipe( metal, Steel, { { 1.4f, y + 0.5f * ( 1.0f - fabsf( z ) ), z }, { 3.9f, 1.55f, 0.0f } }, 0.075f );
        for ( float x : { 2.2f, 3.0f } )
            pipe( metal, Steel, { { x, 1.55f, -0.5f }, { x, 1.95f, 0.0f }, { x, 1.55f, 0.5f }, { x, 1.55f, -0.5f } },
                  0.035f );
        drum( metal, Ochre, 3.9f, 1.55f, 0.0f, 0.35f, 0.12f, PI * 0.5f );
        lantern( 4.15f, 1.55f, 0.0f, 6.0f, 4.6f );
        // The sinker and the chain.
        soft( rock, Sand, place( -4.0f, 0.3f, 0.9f, 0.4f ), 0.65f, 0.35f, 0.6f, 0.15f );
        hoop( metal, Iron, -4.0f, 0.78f, 0.9f, 0.18f, 0.0f, 2.0f * PI, 0.05f );
        chain( { -4.0f, 0.75f, 0.9f }, { -2.5f, 1.2f, 0.2f }, 0.6f, 8 );
        chain( { -3.9f, 0.1f, 1.2f }, { -0.5f, 0.1f, 2.0f }, 0.0f, 14 );
        mud( -0.6f, 0.0f, 2.4f, 1.4f, 3 );
        wrack( -1.4f, 1.5f, 12, 61 );
        wrack( 1.6f, -1.2f, 8, 71 );
        pool( 1.9f, 1.8f, 1.5f, 0.8f, 12, 200 );
        for ( int i = 0; i < 6; ++i )
            ball( enamel, Foam, -1.6f + i * 0.35f, 2.45f - 0.03f * i, 0.4f - 0.14f * i, { 0.08f, 0.06f, 0.08f }, 0.3f,
                  5 );
        light( -1.0f, 3.2f, 1.6f, night ? "red" : "white", 2.6f, 5.0f );
        for ( float x : { -2.0f, -0.6f, 0.8f } ) block( x, 0.0f, 1.2f );
        block( 2.8f, 0.0f, 0.6f );
        block( -4.0f, 0.9f, 0.7f );
    }
    else if ( name == "hl_wreck" )
    {
        // A wreck of hull plate half in the silt: the keel, the bent ribs, one side still planked with plates, the mast
        // lying over with its stay and lamp.
        box( rust, Iron, place( 0.0f, 0.15f, 0.0f ), 3.9f, 0.14f, 0.16f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -3.4f + i * 0.85f, w = 1.55f * sinf( 0.4f + i * 0.3f ) + 0.25f, h = w * 0.95f;
            for ( float s : { -1.0f, 1.0f } )
            {
                const float top = s > 0.0f && i > 2 && i < 7 ? 0.55f : 1.0f;   // the near side broken open
                pipe( rust, i % 3 ? Iron : Dark,
                      { { x, 0.15f, 0.0f },
                        { x, h * 0.25f * top, s * w * 0.75f },
                        { x, h * 0.65f * top, s * w },
                        { x, h * 1.15f * top, s * w * 1.05f } },
                      0.07f );
            }
        }
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -2.98f + i * 0.85f, w = 1.55f * sinf( 0.55f + i * 0.3f ) + 0.25f;
            for ( int k = 0; k < 3; ++k )
                soft( k == 1 ? enamel : rust, k == 1 ? Deep : Silver,
                      place( x, 0.3f + k * 0.42f, -w * ( 0.82f + 0.09f * k ), 0.0f, -0.35f + 0.12f * k ), 0.41f, 0.19f,
                      0.035f, 0.015f );
        }
        for ( int i = 0; i < 3; ++i )
            soft( rust, Deep, place( 2.3f + i * 0.55f, 0.35f + 0.12f * i, 1.3f - 0.1f * i, 0.2f, 0.9f ), 0.26f, 0.4f,
                  0.03f, 0.01f );
        // The stem and a rudder.
        pipe( rust, Dark, { { 3.5f, 0.1f, 0.0f }, { 4.0f, 0.9f, 0.0f }, { 3.95f, 1.9f, 0.0f } }, 0.12f );
        soft( rust, Brick, place( -3.95f, 0.7f, 0.0f, 0.3f ), 0.35f, 0.65f, 0.06f, 0.02f );
        // The mast over the side, its lamp still on its cell.
        pipe( metal, Steel, { { -0.4f, 0.2f, 0.0f }, { 0.9f, 2.9f, -0.9f } }, 0.1f );
        pipe( metal, Steel, { { 0.25f, 1.9f, -0.55f }, { 1.5f, 1.7f, -0.3f } }, 0.045f );
        pipe( metal, Black, { { 0.9f, 2.9f, -0.9f }, { 3.6f, 0.6f, 0.4f } }, 0.018f );
        lantern( 0.9f, 3.1f, -0.9f, 6.5f, 4.0f );
        lantern( 1.55f, 1.45f, -0.3f, 3.5f, 2.0f );
        mud( 0.0f, 0.0f, 4.0f, 1.7f, 17 );
        wrack( -2.2f, 1.4f, 14, 91 );
        pool( -0.3f, 0.3f, 2.2f, 0.7f, 20, 240 );
        pool( 2.6f, 1.9f, 1.1f, 0.6f, 8, 260 );
        light( -2.0f, 2.6f, 1.6f, night ? "red" : "soft", 2.6f, 4.8f );
        for ( float x : { -3.0f, -1.6f, -0.2f, 1.2f, 2.6f, 3.6f } ) block( x, -0.3f, 0.95f );
    }
    else if ( name == "hl_pool" )
    {
        // A pool the last tide left, alive with plankton: a rim of stones and mud, a plank of grating across it, the
        // sampling frame with its jars.
        pool( 0.0f, 0.0f, 3.0f, 2.0f, 90, 300 );
        for ( int i = 0; i < 7; ++i )
            box( metal, night ? Color{ 4, 90, 66, 255 } : Color{ 24, 118, 104, 255 },
                 place( 0.0f, 0.02f, -1.2f + i * 0.4f ), 2.1f - 0.2f * fabsf( i - 3.0f ) * fabsf( i - 3.0f ) * 0.5f,
                 0.004f, 0.16f );
        for ( int i = 0; i < 26; ++i )
        {
            const float a = i * 2.0f * PI / 26.0f + 0.1f * rnd( i );
            if ( i % 13 == 3 ) continue;
            ball( rock, i % 3 ? Sand : Iron, 3.05f * cosf( a ), 0.08f, 2.05f * sinf( a ),
                  { 0.3f + 0.22f * rnd( i + 3 ), 0.18f + 0.14f * rnd( i + 40 ), 0.28f }, 0.3f, 6 );
        }
        for ( float x : { -0.3f, 0.3f } ) box( metal, Iron, place( x + 0.6f, 0.3f, 0.0f ), 0.04f, 0.05f, 2.4f );
        for ( int i = 0; i < 22; ++i )
            box( grate, Steel, place( 0.6f, 0.36f, -2.2f + i * 0.2f ), 0.34f, 0.015f, 0.07f );
        // The sampling frame: two posts, a bar, jars that shine.
        for ( float x : { -2.9f, -1.5f } ) cyl( metal, Steel, x, 0.0f, -1.9f, 0.07f, 2.0f, 8 );
        rod( metal, Steel, -2.2f, 2.0f, -1.9f, 0.055f, 1.55f, 8 );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.7f + i * 0.34f;
            pipe( metal, Black, { { x, 2.0f, -1.9f }, { x, 1.55f, -1.9f } }, 0.008f );
            column( x, 1.4f, -1.9f, 0.1f, 0.13f, i == 1 ? Speck : Plankton );
            cyl( metal, Brass, x, 1.54f, -1.9f, 0.11f, 0.05f, 10 );
        }
        cyl( enamel, Ochre, -3.0f, 0.0f, 1.4f, 0.28f, 0.55f, 14 );
        cyl( enamel, Deep, -2.55f, 0.0f, 1.85f, 0.2f, 0.4f, 12 );
        lantern( 3.0f, 1.3f, -1.4f, 5.0f, 3.2f );
        cyl( metal, Iron, 3.0f, 0.0f, -1.4f, 0.06f, 1.2f, 8 );
        light( -1.0f, 0.7f, 0.0f, "teal", night ? 5.5f : 3.8f, 6.0f );
        light( 1.5f, 0.6f, 0.4f, "teal", night ? 4.0f : 2.4f, 4.0f );
        block( -1.4f, 0.0f, 1.5f );
        block( 1.9f, 0.0f, 1.2f );
    }
    else if ( name == "hl_stilt" )
    {
        // The foot of a stilt tower: three great legs of rolled plate with their braces, the tide marks painted and
        // grown over up their height, a gallery, the ladder, storm lamps on brackets.
        for ( int k = -1; k <= 1; ++k )
        {
            const float x = k * 3.2f, z = 0.9f;
            cyl( rock, Sand, x, 0.0f, z, 0.95f, 0.22f, 20 );
            cyl( metal, Dark, x, 0.2f, z, 0.78f, 0.22f, 20 );
            cyl( enamel, Silver, x, 0.4f, z, 0.6f, 4.1f, 24 );
            cyl( enamel, Deep, x, 0.4f, z, 0.615f, 0.85f, 24 );   // below the daily water: dark and grown over
            for ( int i = 0; i < 34; ++i )
            {
                const float a = rnd( 300 + i + k * 40 ) * 6.28f, h = 0.5f + rnd( 340 + i ) * 0.85f;
                ball( enamel, i % 3 ? Color{ 188, 186, 164, 255 } : Kelp, x + 0.62f * cosf( a ), h,
                      z + 0.62f * sinf( a ), { 0.07f, 0.06f, 0.07f }, 0.35f, 4 );
            }
            const float marks[] = { 1.3f, 2.15f, 2.85f };
            const Color paint[] = { Ochre, Color{ 236, 126, 40, 255 }, Brick };
            for ( int i = 0; i < 3; ++i )
            {
                cyl( enamel, paint[i], x, marks[i], z, 0.625f, 0.13f, 24 );
                box( enamel, White, place( x, marks[i] + 0.22f, z + 0.615f ), 0.2f, 0.09f, 0.012f );
                for ( int n = 0; n <= i; ++n )
                    box( enamel, Black, place( x - 0.1f + n * 0.1f, marks[i] + 0.22f, z + 0.63f ), 0.022f, 0.06f,
                         0.006f );
            }
            for ( float h : { 3.4f, 4.4f } ) cyl( metal, Iron, x, h, z, 0.67f, 0.12f, 24 );
            block( x, z, 0.8f );
        }
        for ( float x : { -1.6f, 1.6f } )
        {
            pipe( metal, Iron, { { x - 1.4f, 0.6f, 0.85f }, { x + 1.4f, 3.3f, 0.85f } }, 0.07f );
            pipe( metal, Iron, { { x + 1.4f, 0.6f, 0.75f }, { x - 1.4f, 3.3f, 0.75f } }, 0.07f );
        }
        box( grate, Steel, place( 0.0f, 3.65f, 0.35f ), 4.2f, 0.03f, 0.35f );
        rod( metal, Ochre, 0.0f, 4.5f, 0.68f, 0.035f, 8.4f, 8 );
        for ( int i = 0; i < 12; ++i ) cyl( metal, Ochre, -4.1f + i * 0.745f, 3.65f, 0.68f, 0.022f, 0.85f, 6 );
        for ( float s : { -0.24f, 0.24f } ) box( metal, Ochre, place( 1.6f + s, 1.85f, 1.05f ), 0.028f, 1.85f, 0.028f );
        for ( int i = 1; i < 12; ++i ) rod( metal, Ochre, 1.6f, i * 0.31f, 1.05f, 0.018f, 0.48f, 6 );
        for ( float x : { -4.0f, -1.55f, 4.0f } )
        {
            pipe( metal, Dark, { { x, 2.9f, 0.1f }, { x, 3.0f, 1.0f }, { x, 2.7f, 1.45f } }, 0.035f );
            lantern( x, 2.45f, 1.45f, 4.8f );
        }
        for ( int i = 0; i < 3; ++i )
            hoop( enamel, Rope, -4.0f, 1.4f, 0.14f + i * 0.04f, 0.45f - i * 0.04f, 0.0f, 2.0f * PI, 0.045f );
        pool( -1.6f, 2.2f, 1.6f, 0.75f, 18, 360 );
        pool( 2.6f, 2.0f, 1.2f, 0.6f, 12, 380 );
        wrack( 0.2f, 1.9f, 10, 101 );
        light( 0.0f, 3.0f, 2.6f, night ? "teal" : "white", 2.2f, 6.0f );
    }
    else if ( name == "hl_basket" )
    {
        // The ferry basket: a gantry of yellow girders, the winch with its rope, the net basket over its hatch where one
        // is lowered from tower to water, a second basket waiting.
        cyl( metal, Black, 0.0f, 0.0f, 0.2f, 1.45f, 0.012f, 40 );
        arc( enamel, Signal, 0.0f, 0.05f, 0.2f, 1.55f, 0.0f, 2.0f * PI, 0.07f );
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( enamel, Ochre, { { s * 2.4f, 0.0f, -0.8f }, { s * 1.7f, 3.8f, 0.0f } }, 0.13f );
            pipe( enamel, Ochre, { { s * 2.4f, 0.0f, 0.9f }, { s * 1.7f, 3.8f, 0.0f } }, 0.13f );
            block( s * 2.3f, -0.6f, 0.3f );
            block( s * 2.3f, 0.8f, 0.3f );
        }
        girder( metal, Iron, 0.0f, 3.9f, 0.0f, 2.0f, 0.18f, 0.3f );
        hoop( metal, Steel, 0.0f, 3.55f, 0.22f, 0.34f, 0.0f, 2.0f * PI, 0.06f );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            pipe( enamel, Rope, { { 0.0f, 3.2f, 0.2f }, { 1.05f * cosf( a ), 1.75f, 0.2f + 1.05f * sinf( a ) } },
                  0.035f );
            pipe( enamel, Rope,
                  { { 1.05f * cosf( a ), 1.75f, 0.2f + 1.05f * sinf( a ) },
                    { 0.8f * cosf( a ), 0.75f, 0.2f + 0.8f * sinf( a ) } },
                  0.035f );
        }
        for ( float y : { 1.75f, 1.35f, 1.0f } )
            arc( enamel, y > 1.7f ? Brick : Rope, 0.0f, y, 0.2f, 1.05f - ( 1.75f - y ) * 0.26f, 0.0f, 2.0f * PI,
                 y > 1.7f ? 0.09f : 0.028f );
        lathe( cloth, Canvas, 0.0f, 0.55f, 0.2f, { { 0.0f, 0.0f }, { 0.72f, 0.04f }, { 0.82f, 0.24f } }, 24 );
        for ( int i = 0; i < 3; ++i )
            soft( enamel, i % 2 ? Deep : Ochre, place( -0.3f + 0.3f * i, 0.95f, 0.1f * i, 0.6f * i ), 0.2f, 0.18f, 0.2f,
                  0.05f );
        // The winch beside it, its rope over the girder.
        box( metal, Dark, place( 3.5f, 0.1f, 0.1f ), 0.75f, 0.1f, 0.6f );
        rod( metal, Iron, 3.45f, 0.75f, 0.1f, 0.45f, 0.9f, 20 );
        rod( enamel, Rope, 3.45f, 0.75f, 0.1f, 0.5f, 0.55f, 20 );
        for ( float x : { 2.95f, 3.95f } ) rod( enamel, Deep, x, 0.75f, 0.1f, 0.68f, 0.1f, 24 );
        wheel( Brick, 3.5f, 0.75f, 0.95f, 0.36f );
        pipe( enamel, Rope, { { 3.4f, 1.2f, 0.1f }, { 1.9f, 3.9f, 0.15f }, { 0.3f, 3.85f, 0.2f } }, 0.035f );
        block( 3.5f, 0.1f, 0.8f );
        // The second basket, set down.
        for ( float y : { 0.08f, 0.45f, 0.85f } ) arc( enamel, Rope, -3.6f, y, 0.3f, 0.7f, 0.0f, 2.0f * PI, 0.04f );
        for ( int i = 0; i < 10; ++i )
            cyl( enamel, Rope, -3.6f + 0.7f * cosf( i * 0.628f ), 0.05f, 0.3f + 0.7f * sinf( i * 0.628f ), 0.03f, 0.85f,
                 6 );
        block( -3.6f, 0.3f, 0.75f );
        block( 0.0f, 0.2f, 1.2f );
        lantern( -1.6f, 3.3f, 0.3f, 5.0f );
        lantern( 1.6f, 3.3f, 0.3f, 5.0f );
        lantern( 3.5f, 1.75f, -0.4f, 3.0f, 2.2f );
        light( 0.0f, 2.6f, 1.8f, night ? "red" : "white", 2.4f, 4.6f );
    }
    else if ( name == "hl_gate" || name == "h2_jam" )
    {
        // The great sluice gate: two piers, the ribbed plate between them, two screws with their wheels to raise it; by
        // night it hangs crooked, jammed on a boat and girders, the water pouring past.
        const bool  jam = name == "h2_jam";
        const float lean = jam ? 0.13f : 0.0f;
        box( metal, Black, place( 0.0f, 0.01f, 1.15f ), 3.4f, 0.008f, 0.7f );
        pool( 0.0f, 1.15f, 3.3f, 0.75f, jam ? 80 : 40, 400 );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Silver, place( s * 3.9f, 1.7f, 0.5f ), 0.55f, 1.7f, 0.55f, 0.08f );
            soft( enamel, Deep, place( s * 3.9f, 0.35f, 0.55f ), 0.62f, 0.35f, 0.62f, 0.05f );
            for ( float h : { 1.4f, 2.3f, 3.0f } )
                box( enamel, h > 2.9f ? Brick : Ochre, place( s * 3.9f, h, 1.06f ), 0.53f, 0.08f, 0.012f );
            box( metal, Iron, place( s * 3.28f, 1.7f, 0.55f ), 0.09f, 1.7f, 0.22f );
            block( s * 3.9f, 0.5f, 0.75f );
            lantern( s * 3.9f, 3.75f, 0.9f, 5.5f, 3.6f );
        }
        const Matrix g = by( place( jam ? 0.1f : 0.0f, jam ? 1.45f : 1.3f, 0.5f ), 0.0f, 0.0f, 0.0f, lean );
        soft( enamel, jam ? Color{ 104, 116, 116, 255 } : Deep, by( g, 0.0f, 0.0f, 0.0f ), 3.15f, 1.15f, 0.14f, 0.03f );
        for ( int i = 0; i < 5; ++i ) box( metal, Iron, by( g, 0.0f, -0.95f + i * 0.48f, 0.18f ), 3.15f, 0.06f, 0.07f );
        for ( int i = 0; i < 9; ++i )
            box( enamel, i % 2 ? Signal : Black, by( g, -2.8f + i * 0.7f, 1.02f, 0.2f ), 0.35f, 0.11f, 0.06f );
        girder( metal, Iron, 0.0f, 3.75f, 0.45f, 3.6f, 0.2f, 0.34f );
        for ( float x : { -1.6f, 1.6f } )
        {
            const float top = jam && x > 0.0f ? 4.2f : 4.6f;
            cyl( metal, Steel, x, 2.35f, 0.45f, 0.1f, top - 2.35f, 10 );
            for ( int i = 0; i < 14; ++i ) cyl( metal, Dark, x, 2.55f + i * 0.14f, 0.45f, 0.16f, 0.045f, 12 );
            soft( enamel, Ochre, place( x, 4.0f, 0.45f ), 0.34f, 0.14f, 0.3f, 0.06f );
            arc( enamel, Brick, x, top, 0.45f, 0.55f, 0.0f, 2.0f * PI, 0.065f );
            for ( int i = 0; i < 4; ++i )
                box( enamel, Brick, place( x, top, 0.45f, i * PI / 4.0f ), 0.55f, 0.025f, 0.025f );
        }
        // The gauge board beside it: how high the water stands outside.
        soft( enamel, Cream, place( -5.1f, 1.6f, 0.15f ), 0.4f, 1.5f, 0.07f, 0.03f );
        for ( int i = 0; i < 14; ++i )
            box( enamel, i > 9 ? Brick : Black, place( -5.2f, 0.35f + i * 0.2f, 0.235f ), i % 5 ? 0.1f : 0.2f, 0.022f,
                 0.006f );
        glow( -4.85f, jam ? 2.7f : 1.3f, 0.26f, { 0.07f, 0.04f, 0.03f }, Storm );
        // Water through the gap at the foot.
        for ( int i = 0; i < 26; ++i )
        {
            const float x = -2.9f + 5.8f * rnd( 420 + i );
            ball( enamel, Foam, x, 0.08f + 0.1f * rnd( 460 + i ), 0.75f + 0.45f * rnd( 500 + i ),
                  { 0.16f, 0.07f, 0.13f }, 0.4f, 5 );
        }
        if ( jam )
        {
            // A boat's bow and broken girders wedged under the leaf, sparks at the motor.
            soft( rust, Brick, place( 1.4f, 0.75f, 1.05f, 0.5f, 0.25f ), 1.15f, 0.32f, 0.5f, 0.2f );
            soft( rust, Deep, place( 2.35f, 0.95f, 1.0f, 0.9f, 0.25f ), 0.55f, 0.25f, 0.3f, 0.2f );
            girder( rust, Iron, -1.0f, 0.5f, 1.35f, 1.5f, 0.12f, 0.16f );
            pipe( rust, Dark, { { -2.6f, 0.1f, 1.6f }, { -0.6f, 1.5f, 0.9f }, { 0.2f, 2.9f, 0.7f } }, 0.11f );
            pipe( rust, Dark, { { 0.4f, 0.1f, 1.9f }, { -1.6f, 2.0f, 0.8f } }, 0.08f );
            for ( int i = 0; i < 10; ++i )
                glow( 1.6f + 0.5f * ( rnd( 520 + i ) - 0.5f ), 3.9f + 0.5f * ( rnd( 540 + i ) - 0.5f ), 0.85f,
                      { 0.025f, 0.025f, 0.025f }, { 6.0f, 4.0f, 1.0f, 0.0f } );
            light( 1.6f, 3.6f, 1.3f, "amber", 3.0f, 3.5f, 0.9f );
        }
        light( 0.0f, 2.8f, 2.4f, night ? "red" : "white", night ? 4.0f : 3.0f, 6.0f );
        light( 0.0f, 0.5f, 1.9f, "teal", night ? 3.4f : 1.8f, 4.5f );
        for ( float x : { -2.6f, -1.3f, 0.0f, 1.3f, 2.6f } ) block( x, 0.6f, 0.75f );
    }
    else if ( name == "hl_pumps" )
    {
        // The pump hall's three great pumps side by side: the snail housings facing out, their motors behind, the
        // risers into one main.
        for ( int k = -1; k <= 1; ++k )
        {
            const float x = k * 2.7f;
            box( metal, Dark, place( x, 0.14f, 0.9f ), 1.2f, 0.14f, 0.95f );
            drum( enamel, Deep, x, 1.25f, 1.25f, 1.05f, 0.6f, 0.0f, 32 );
            drum( enamel, Silver, x, 1.25f, 1.6f, 0.72f, 0.2f, 0.0f, 28 );
            drum( metal, Brass, x, 1.25f, 1.75f, 0.28f, 0.14f, 0.0f, 16 );
            for ( int i = 0; i < 10; ++i )
                drum( metal, Brass, x + 0.89f * cosf( i * 0.628f ), 1.25f + 0.89f * sinf( i * 0.628f ), 1.57f, 0.06f,
                      0.05f, 0.0f, 8 );
            soft( enamel, Ochre, place( x, 1.0f, 0.5f ), 0.62f, 0.62f, 0.48f, 0.2f );
            for ( int i = 0; i < 5; ++i ) box( metal, Dark, place( x, 0.55f + i * 0.22f, 0.5f ), 0.66f, 0.025f, 0.52f );
            pipe( enamel, Silver, { { x + 0.75f, 1.7f, 1.25f }, { x + 0.85f, 2.6f, 1.0f }, { x + 0.85f, 3.0f, 0.4f } },
                  0.27f );
            cyl( metal, Brass, x + 0.82f, 2.4f, 1.05f, 0.32f, 0.12f, 16 );
            gauge( x - 0.55f, 2.45f, 0.85f, 0.22f, 0.3f * k, k == 1 );
            glow( x - 0.95f, 2.2f, 1.0f, { 0.05f, 0.05f, 0.05f },
                  night && k != 0 ? Vector4{ 5.0f, 0.4f, 0.2f, 0.0f } : Vector4{ 0.4f, 4.0f, 0.8f, 0.0f } );
            block( x, 1.0f, 1.15f );
        }
        rod( enamel, Silver, 0.2f, 3.05f, 0.35f, 0.34f, 7.8f, 24 );
        for ( float x : { -3.6f, -1.0f, 1.7f, 3.9f } ) rod( metal, Brass, x, 3.05f, 0.35f, 0.4f, 0.14f, 24 );
        pool( 0.0f, 2.2f, 3.8f, 0.55f, 20, 560 );
        lantern( -1.35f, 2.55f, 1.5f, 4.5f );
        lantern( 1.35f, 2.55f, 1.5f, 4.5f );
        light( 0.0f, 3.2f, 2.6f, night ? "red" : "cold", 3.0f, 6.0f );
    }
    else if ( name == "hl_eels" )
    {
        // The eel ladder: basins stepping up to the wall, the water spilling from one to the next, eels in it.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.55f + i * 1.7f, h = 0.45f + i * 0.45f, z = 0.95f;
            soft( enamel, Silver, place( x, h * 0.5f, z ), 0.82f, h * 0.5f, 0.85f, 0.04f );
            for ( float s : { -1.0f, 1.0f } )
            {
                box( enamel, Deep, place( x, h + 0.14f, z + s * 0.8f ), 0.82f, 0.14f, 0.07f );
                box( enamel, Deep, place( x + s * 0.77f, h + 0.14f, z ), 0.06f, 0.14f, 0.8f );
            }
            box( metal, night ? Color{ 4, 80, 64, 255 } : Color{ 26, 110, 100, 255 }, place( x, h + 0.14f, z ), 0.7f,
                 0.01f, 0.73f );
            for ( int k = 0; k < 3; ++k )
            {
                const float ex = x - 0.4f + 0.3f * k, ez = z - 0.4f + 0.7f * rnd( 600 + i * 5 + k );
                pipe( enamel, Color{ 22, 30, 24, 255 },
                      { { ex - 0.25f, h + 0.17f, ez },
                        { ex, h + 0.19f, ez + 0.16f },
                        { ex + 0.2f, h + 0.17f, ez - 0.05f },
                        { ex + 0.42f, h + 0.18f, ez + 0.08f } },
                      0.04f );
            }
            for ( int k = 0; k < 6; ++k )
                glow( x - 0.6f + 1.2f * rnd( 640 + i * 7 + k ), h + 0.165f, z - 0.6f + 1.2f * rnd( 660 + i * 7 + k ),
                      { 0.025f, 0.005f, 0.025f }, Speck );
            if ( i ) box( enamel, Foam, place( x - 0.86f, h - 0.1f, z ), 0.05f, 0.24f, 0.45f );
            pipe( metal, Iron, { { x, h + 0.3f, 1.8f }, { x, h + 0.75f, 1.8f } }, 0.03f );
            block( x, z, 0.95f );
        }
        pipe( metal, Iron, { { -2.55f, 1.2f, 1.8f }, { 2.55f, 2.55f, 1.8f } }, 0.035f );
        pool( -3.9f, 1.1f, 0.9f, 1.0f, 20, 680 );
        lantern( 2.55f, 2.9f, 0.3f, 4.5f );
        lantern( -0.85f, 2.0f, 0.2f, 3.5f, 2.4f );
        light( -1.0f, 1.8f, 2.0f, "teal", 4.0f, 5.0f );
        light( 1.8f, 2.8f, 1.8f, night ? "red" : "white", 2.2f, 4.0f );
    }
    else if ( name == "hl_slip" )
    {
        // A mud boat on its slip: flat broad hull of plate, its skids and propeller cage, the rails running down.
        for ( float z : { -0.9f, 0.9f } )
        {
            box( metal, Iron, place( 0.0f, 0.12f, z ), 4.4f, 0.1f, 0.12f );
            for ( float x : { -2.6f, -0.4f, 1.8f } )
            {
                box( metal, Dark, place( x, 0.45f, z ), 0.16f, 0.32f, 0.16f );
                box( enamel, Ochre, place( x, 0.8f, z ), 0.26f, 0.07f, 0.24f );
            }
        }
        for ( float x : { -3.6f, -1.8f, 0.0f, 1.8f, 3.6f } )
            box( metal, Dark, place( x, 0.05f, 0.0f ), 0.14f, 0.05f, 1.2f );
        soft( enamel, Deep, place( -0.3f, 1.2f, 0.0f ), 2.9f, 0.36f, 1.25f, 0.24f );
        soft( enamel, Brick, place( -0.3f, 0.92f, 0.0f ), 2.8f, 0.1f, 1.15f, 0.09f );
        for ( int i = 0; i < 4; ++i )
            soft( enamel, Deep, place( 2.65f + i * 0.34f, 1.24f + i * 0.09f, 0.0f ), 0.22f, 0.3f - i * 0.03f,
                  1.08f - i * 0.26f, 0.12f );
        box( enamel, Silver, place( -0.3f, 1.56f, 0.0f ), 2.8f, 0.02f, 1.18f );
        for ( float z : { -1.2f, 1.2f } ) rod( metal, Brass, -0.3f, 1.62f, z, 0.05f, 5.8f, 8 );
        soft( enamel, Ochre, place( 0.5f, 2.05f, -0.15f ), 0.8f, 0.48f, 0.72f, 0.16f );
        box( enamel, Black, place( 0.5f, 2.15f, 0.58f ), 0.66f, 0.19f, 0.014f );
        soft( enamel, Deep, place( 0.5f, 2.6f, -0.15f ), 0.9f, 0.07f, 0.82f, 0.05f );
        // The fan in its cage at the stern.
        for ( float r : { 0.9f, 0.55f } ) hoop( metal, Steel, -2.9f, 2.3f, 0.0f, r, 0.0f, 2.0f * PI, 0.04f );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            pipe( metal, Iron, { { -2.9f, 2.3f, 0.05f }, { -2.9f + 0.9f * cosf( a ), 2.3f + 0.9f * sinf( a ), 0.05f } },
                  0.022f );
            box( enamel, Signal, by( place( -2.9f, 2.3f, -0.08f ), 0.0f, 0.0f, 0.0f, a ), 0.72f, 0.09f, 0.025f );
        }
        drum( metal, Brass, -2.9f, 2.3f, 0.08f, 0.14f, 0.2f );
        // Plates half fitted, the welding set, its blue spark.
        for ( int i = 0; i < 3; ++i )
            soft( rust, Silver, place( 2.9f + 0.12f * i, 0.45f + 0.04f * i, 1.75f, 0.2f * i, 0.5f ), 0.55f, 0.4f, 0.03f,
                  0.01f );
        soft( enamel, Brick, place( -1.6f, 0.42f, 1.85f ), 0.4f, 0.4f, 0.3f, 0.08f );
        pipe( metal, Black, { { -1.6f, 0.82f, 1.85f }, { -0.6f, 0.1f, 2.1f }, { 0.1f, 1.0f, 1.35f } }, 0.025f );
        glow( 0.1f, 1.05f, 1.3f, { 0.05f, 0.05f, 0.05f }, { 2.0f, 4.0f, 8.0f, 0.0f } );
        light( 0.1f, 1.2f, 1.7f, "cold", 2.6f, 3.0f, 0.95f );
        for ( float x : { -4.3f, 4.3f } )
        {
            cyl( metal, Iron, x, 0.0f, -1.5f, 0.09f, 3.2f, 8 );
            lantern( x, 3.35f, -1.5f, 6.0f, 3.8f );
            block( x, -1.5f, 0.18f );
        }
        light( 0.0f, 3.4f, 1.6f, night ? "red" : "white", 3.0f, 6.0f );
        for ( float x : { -2.8f, -1.4f, 0.0f, 1.4f, 2.8f } ) block( x, 0.0f, 1.3f );
    }
    else if ( name == "hl_nets" )
    {
        // The net loft: poles with nets hung to dry between them, yellow floats in rows, heaps of net, the mending
        // table.
        for ( float x : { -4.0f, -1.3f, 1.4f, 4.0f } )
        {
            cyl( metal, Steel, x, 0.0f, 0.5f, 0.09f, 3.4f, 10 );
            block( x, 0.5f, 0.25f );
        }
        rod( metal, Brass, 0.0f, 3.3f, 0.5f, 0.07f, 8.2f, 10 );
        const Color net[] = { Color{ 60, 126, 110, 255 }, Color{ 186, 124, 60, 255 }, Color{ 72, 98, 140, 255 } };
        for ( int k = 0; k < 3; ++k )
        {
            const float x0 = -3.9f + k * 2.7f;
            for ( int i = 0; i <= 9; ++i )
            {
                const float x = x0 + i * 0.28f, sag = 0.5f * sinf( i * PI / 9.0f );
                pipe(
                    enamel, net[k],
                    { { x, 3.25f, 0.5f }, { x, 2.0f, 0.75f + sag * 0.6f }, { x, 0.7f + 0.3f * rnd( 700 + i ), 1.0f } },
                    0.018f );
            }
            for ( int i = 0; i < 9; ++i )
            {
                const float y = 3.0f - i * 0.27f, z = 0.55f + i * 0.055f;
                pipe( enamel, net[k], { { x0, y, z }, { x0 + 1.26f, y - 0.1f, z + 0.25f }, { x0 + 2.52f, y, z } },
                      0.018f );
            }
            for ( int i = 0; i < 6; ++i )
                ball( enamel, Ochre, x0 + 0.2f + i * 0.44f, 0.66f + 0.15f * rnd( 720 + i + k * 9 ), 1.05f,
                      { 0.14f, 0.14f, 0.14f }, 0.0f, 8 );
        }
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.0f + k * 2.6f;
            ball( cloth, net[( k + 1 ) % 3], x, 0.12f, 1.85f, { 0.65f, 0.3f, 0.48f }, 0.35f, 8 );
            for ( int i = 0; i < 4; ++i )
                ball( enamel, i % 2 ? Brick : Ochre, x - 0.4f + 0.27f * i, 0.42f,
                      1.85f + 0.25f * ( rnd( 750 + i + k ) - 0.5f ), { 0.12f, 0.12f, 0.12f }, 0.0f, 7 );
            block( x, 1.85f, 0.6f );
        }
        soft( enamel, Deep, place( 4.3f, 0.82f, 1.7f, -0.5f ), 0.75f, 0.05f, 0.42f, 0.02f );
        for ( float x : { 3.8f, 4.8f } ) box( metal, Iron, place( x, 0.4f, 1.7f ), 0.04f, 0.4f, 0.04f );
        pipe( enamel, Rope,
              { { 3.8f, 0.9f, 1.6f }, { 4.3f, 0.92f, 1.9f }, { 4.7f, 0.9f, 1.65f }, { 5.0f, 0.1f, 2.1f } }, 0.025f );
        block( 4.3f, 1.7f, 0.65f );
        lantern( -1.3f, 2.85f, 1.0f, 4.8f );
        lantern( 1.4f, 2.85f, 1.0f, 4.8f );
        light( 0.0f, 3.2f, 2.4f, night ? "red" : "soft", 2.8f, 6.0f );
    }
    else if ( name == "hl_siel" )
    {
        // SIEL's control wall: a long desk before a wall of water gauges, one tube for every sluice with its own level,
        // and in the middle the round lens it looks and speaks through.
        const Vector4 Cyan = { 0.3f, 2.8f, 3.6f, 0.0f }, White4 = { 3.0f, 3.6f, 3.8f, 0.0f };
        soft( enamel, Color{ 34, 56, 66, 255 }, place( 0.0f, 1.9f, 0.14f ), 5.0f, 1.9f, 0.14f, 0.05f );
        soft( enamel, Silver, place( 0.0f, 3.9f, 0.3f ), 5.15f, 0.14f, 0.3f, 0.05f );
        for ( float x : { -5.05f, 5.05f } ) soft( enamel, Silver, place( x, 2.0f, 0.3f ), 0.14f, 2.0f, 0.3f, 0.05f );
        for ( int i = 0; i < 8; ++i )
        {
            const float x = ( i < 4 ? -4.55f + i * 0.86f : 1.97f + ( i - 4 ) * 0.86f );
            const float level = 0.45f + 1.9f * rnd( 800 + i );
            cyl( metal, Brass, x, 0.95f, 0.5f, 0.27f, 0.16f, 16 );
            column( x, 1.11f + level * 0.5f, 0.5f, 0.17f, level * 0.5f,
                    night && i % 3 == 0 ? Vector4{ 4.4f, 0.4f, 0.2f, 0.0f } : Cyan );
            box( metal, Brass, place( x, 1.11f + level, 0.5f ), 0.24f, 0.022f, 0.24f );   // the float on the water
            for ( float s : { -0.2f, 0.2f } ) box( metal, Steel, place( x + s, 2.2f, 0.66f ), 0.018f, 1.15f, 0.018f );
            for ( int k = 0; k < 9; ++k )
                box( metal, Steel, place( x + 0.26f, 1.25f + k * 0.24f, 0.62f ), k % 4 ? 0.05f : 0.09f, 0.012f,
                     0.012f );
            cyl( metal, Brass, x, 3.35f, 0.5f, 0.27f, 0.2f, 16 );
            pipe( enamel, Silver, { { x, 3.55f, 0.5f }, { x, 3.78f, 0.35f }, { x * 0.6f, 3.82f, 0.3f } }, 0.06f );
            box( enamel, Cream, place( x, 0.82f, 0.62f ), 0.2f, 0.09f, 0.012f );
        }
        // The lens.
        const float ly = 2.35f;
        drum( enamel, Black, 0.0f, ly, 0.36f, 1.35f, 0.14f, 0.0f, 40 );
        hoop( metal, Brass, 0.0f, ly, 0.45f, 1.38f, 0.0f, 2.0f * PI, 0.09f );
        hoop( metal, Silver, 0.0f, ly, 0.47f, 0.92f, 0.0f, 2.0f * PI, 0.05f );
        for ( int i = 0; i < 36; ++i )
        {
            const float a = i * PI / 18.0f;
            glow( 1.15f * cosf( a ), ly + 1.15f * sinf( a ), 0.46f, { 0.035f, 0.035f, 0.01f },
                  i % 6 == 0 ? White4 : Cyan );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float t = -0.4f + 0.1f * i;
            glow( 0.0f, ly + t, 0.48f, { sqrtf( std::max( 0.02f, 0.2f - t * t ) ), 0.045f, 0.012f },
                  i == 4 ? White4 : Cyan );
        }
        // The desk, its screen, the chairs of the keepers.
        soft( enamel, Silver, place( 0.0f, 0.55f, 1.25f ), 2.6f, 0.55f, 0.32f, 0.08f );
        const Matrix top = place( 0.0f, 1.18f, 1.35f, 0.0f, 0.3f );
        soft( enamel, Deep, top, 2.7f, 0.04f, 0.42f, 0.02f );
        show( "display_hl_siel", top, 0.0f, 0.85f, 0.32f, 0.048f, true );
        for ( int i = 0; i < 14; ++i )
            glow( ( i < 7 ? -2.3f + i * 0.2f : 1.15f + ( i - 7 ) * 0.2f ), 1.24f, 1.35f, { 0.035f, 0.012f, 0.035f },
                  i % 5 == 2 ? Storm : Cyan );
        for ( float x : { -1.6f, 1.6f } )
        {
            cyl( metal, Iron, x, 0.0f, 2.25f, 0.08f, 0.5f, 10 );
            soft( cloth, Deep, place( x, 0.56f, 2.25f ), 0.32f, 0.07f, 0.3f, 0.05f );
            soft( cloth, Deep, place( x, 0.95f, 2.52f ), 0.3f, 0.34f, 0.06f, 0.04f );
            block( x, 2.3f, 0.35f );
        }
        for ( int i = 0; i < 6; ++i )
            pipe( enamel, i % 2 ? Black : Deep,
                  { { -3.6f + i * 1.4f, 0.8f, 0.3f },
                    { -3.3f + i * 1.3f, 0.05f, 0.9f },
                    { -1.5f + i * 0.6f, 0.05f, 1.2f } },
                  0.05f );
        light( 0.0f, 2.4f, 1.6f, "teal", 6.0f, 6.0f );
        light( -3.4f, 2.6f, 1.6f, "teal", 3.6f, 4.5f );
        light( 3.4f, 2.6f, 1.6f, "teal", 3.6f, 4.5f );
        light( 0.0f, 3.6f, 3.2f, night ? "red" : "soft", 2.4f, 5.5f );
        for ( float x : { -4.4f, -3.2f, -2.0f, -0.8f, 0.4f, 1.6f, 2.8f, 4.2f } ) block( x, 0.5f, 0.75f );
    }
    else if ( name == "h2_stair" )
    {
        // A stair tower's foot, flooded: the flight going up to the dry floors, the water standing in it full of light,
        // lanterns on the landing, what people left on the steps.
        pool( -0.6f, 1.6f, 3.6f, 1.3f, 130, 900 );
        for ( int i = 0; i < 11; ++i )
        {
            const float x = -3.4f + i * 0.5f, h = 0.24f + i * 0.24f;
            box( metal, Iron, place( x, h, 0.85f ), 0.26f, 0.035f, 0.7f );
            box( enamel, Signal, place( x - 0.24f, h + 0.042f, 0.85f ), 0.035f, 0.008f, 0.68f );
            if ( i < 4 ) glow( x, h + 0.045f, 1.2f, { 0.2f, 0.004f, 0.22f }, Plankton );
        }
        for ( float z : { 0.14f, 1.56f } )
        {
            pipe( metal, Steel, { { -3.65f, 0.12f, z }, { 1.6f, 2.66f, z } }, 0.09f );
            pipe( metal, Ochre, { { -3.6f, 1.1f, z }, { 1.6f, 3.65f, z } }, 0.035f );
            for ( int i = 0; i < 6; ++i )
                pipe( metal, Ochre, { { -3.4f + i, 0.35f + i * 0.48f, z }, { -3.4f + i, 1.2f + i * 0.485f, z } },
                      0.022f );
        }
        box( grate, Steel, place( 2.9f, 2.68f, 0.85f ), 1.3f, 0.04f, 0.75f );
        for ( float x : { 1.8f, 4.1f } )
            for ( float z : { 0.25f, 1.45f } ) cyl( metal, Iron, x, 0.0f, z, 0.09f, 2.66f, 8 );
        soft( enamel, Deep, place( 3.2f, 3.6f, 0.2f ), 0.55f, 0.9f, 0.08f, 0.03f );
        glow( 3.2f, 4.4f, 0.3f, { 0.4f, 0.07f, 0.02f }, { 0.3f, 4.0f, 0.8f, 0.0f } );
        lantern( 2.0f, 3.1f, 1.3f, 4.5f );
        lantern( 4.0f, 3.1f, 1.3f, 3.5f );
        soft( cloth, Canvas, place( -1.4f, 1.42f, 0.5f, 0.3f ), 0.2f, 0.16f, 0.14f, 0.08f );
        soft( cloth, Brick, place( 0.1f, 2.12f, 1.1f, -0.4f ), 0.18f, 0.12f, 0.2f, 0.08f );
        soft( enamel, Ochre, place( 1.5f, 0.12f, 2.3f, 0.5f ), 0.16f, 0.07f, 0.09f, 0.05f );   // a child's shoe
        someone( cloth, Ochre, Color{ 196, 154, 122, 255 }, 3.1f, 2.72f, 0.9f, 0.2f, false );
        light( -1.8f, 0.6f, 1.7f, "teal", 5.5f, 5.0f );
        light( 0.8f, 1.2f, 2.0f, "teal", 3.5f, 4.5f );
        for ( float x : { -2.8f, -1.4f, 0.0f, 1.4f, 2.8f, 4.0f } ) block( x, 0.85f, 0.8f );
    }
    else if ( name == "h2_pad" )
    {
        // The landing mat of the Konkordanz's rescue drones: a white round with its lights, one drone down with its
        // cradle open, one hovering with its beam.
        cyl( cloth, Color{ 190, 196, 204, 255 }, 0.0f, 0.0f, 0.0f, 3.3f, 0.035f, 48 );
        arc( enamel, Color{ 60, 130, 220, 255 }, 0.0f, 0.05f, 0.0f, 2.7f, 0.0f, 2.0f * PI, 0.07f );
        arc( enamel, White, 0.0f, 0.05f, 0.0f, 1.2f, 0.0f, 2.0f * PI, 0.05f );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * PI / 6.0f;
            cyl( metal, Dark, 3.15f * cosf( a ), 0.0f, 3.15f * sinf( a ), 0.11f, 0.1f, 8 );
            glow( 3.15f * cosf( a ), 0.13f, 3.15f * sinf( a ), { 0.06f, 0.035f, 0.06f }, { 1.0f, 2.6f, 6.0f, 0.0f } );
        }
        auto drone = [&]( float x, float y, float z, float spin, bool low )
        {
            soft( enamel, White, place( x, y, z, spin ), 0.95f, 0.24f, 0.55f, 0.22f );
            ball( enamel, Color{ 70, 92, 130, 255 }, x + 0.75f * cosf( spin ), y + 0.1f, z - 0.75f * sinf( spin ),
                  { 0.3f, 0.2f, 0.3f }, 0.0f, 10 );
            for ( float a : { 0.75f, 2.39f, 3.89f, 5.53f } )
            {
                const float rx = x + 1.35f * cosf( a + spin ), rz = z - 1.35f * sinf( a + spin );
                pipe( metal, Silver, { { x, y + 0.05f, z }, { rx, y + 0.2f, rz } }, 0.06f );
                arc( metal, Steel, rx, y + 0.24f, rz, 0.52f, 0.0f, 2.0f * PI, 0.035f );
                for ( float b : { 0.3f, 1.87f } )
                    box( metal, Dark, place( rx, y + 0.22f, rz, b ), 0.46f, 0.008f, 0.045f );
            }
            glow( x, y + 0.27f, z, { 0.12f, 0.02f, 0.12f }, { 0.8f, 3.0f, 6.0f, 0.0f } );
            if ( low )
                for ( float s : { -1.0f, 1.0f } )
                    pipe( metal, Iron, { { x - 0.8f, 0.05f, z + s * 0.6f }, { x + 0.8f, 0.05f, z + s * 0.6f } },
                          0.05f );
        };
        drone( -0.6f, 0.55f, 0.1f, 0.25f, true );
        drone( 2.1f, 2.7f, -1.5f, -0.5f, false );
        column( 2.1f, 1.3f, -1.5f, 0.05f, 1.25f, { 0.8f, 2.4f, 5.0f, 0.0f } );
        // The cradle with a blanket and someone on it.
        soft( enamel, Color{ 232, 132, 40, 255 }, place( 0.9f, 0.2f, 1.4f, 0.4f ), 0.9f, 0.1f, 0.4f, 0.08f );
        soft( cloth, Silver, place( 0.95f, 0.4f, 1.38f, 0.4f ), 0.6f, 0.13f, 0.28f, 0.12f );
        ball( cloth, Color{ 190, 150, 120, 255 }, 0.3f, 0.45f, 1.65f, { 0.14f, 0.14f, 0.14f }, 0.0f, 8 );
        someone( cloth, Color{ 232, 132, 40, 255 }, Color{ 196, 154, 122, 255 }, 2.0f, 0.0f, 1.5f, -2.0f, false );
        light( 0.0f, 2.4f, 0.6f, "white", 4.4f, 5.5f );
        light( 2.1f, 1.0f, -1.5f, "cold", 3.4f, 3.5f );
        block( -0.6f, 0.1f, 1.2f );
        block( 0.9f, 1.4f, 0.6f );
    }
    else if ( name == "h2_pump" )
    {
        // A hand pump as long as a lorry: the rocking beam with two at each end, the barrel, the fat hoses out to the
        // water, the lanterns they work by.
        box( metal, Dark, place( 0.0f, 0.1f, 0.0f ), 2.1f, 0.1f, 0.75f );
        soft( enamel, Brick, place( 0.0f, 0.7f, 0.0f ), 1.1f, 0.52f, 0.55f, 0.14f );
        for ( float x : { -0.55f, 0.55f } )
        {
            cyl( metal, Brass, x, 1.2f, 0.0f, 0.34f, 0.55f, 18 );
            pipe( metal, Steel, { { x, 1.7f, 0.0f }, { x, 2.0f + ( x < 0.0f ? 0.2f : -0.2f ), 0.0f } }, 0.07f );
        }
        box( metal, Iron, place( 0.0f, 1.55f, -0.45f ), 0.09f, 0.75f, 0.09f );
        pipe( enamel, Ochre, { { -2.7f, 2.45f, -0.35f }, { 2.7f, 1.7f, -0.35f } }, 0.1f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float y = s < 0.0f ? 2.45f : 1.7f;
            pipe( metal, Silver, { { s * 2.7f, y, -0.9f }, { s * 2.7f, y, 0.9f } }, 0.055f );
            for ( float z : { -0.75f, 0.75f } )
                someone( cloth, z < 0.0f ? Deep : Color{ 120, 90, 50, 255 }, Color{ 196, 154, 122, 255 }, s * 3.15f,
                         0.0f, z, s < 0.0f ? 1.57f : -1.57f, false );
            block( s * 3.1f, 0.0f, 0.7f );
        }
        pipe( enamel, Black,
              { { 0.9f, 0.6f, 0.4f }, { 1.7f, 0.18f, 1.4f }, { 3.0f, 0.16f, 1.7f }, { 4.1f, 0.14f, 1.2f } }, 0.17f );
        pipe( enamel, Black, { { -0.9f, 0.5f, 0.4f }, { -1.5f, 0.16f, 1.5f }, { -3.6f, 0.15f, 1.9f } }, 0.15f );
        pool( 3.9f, 1.2f, 1.3f, 0.8f, 30, 940 );
        pool( -3.4f, 2.0f, 1.4f, 0.6f, 30, 960 );
        for ( float x : { -1.6f, 1.6f } )
        {
            cyl( metal, Iron, x, 0.0f, -1.3f, 0.05f, 2.4f, 8 );
            lantern( x, 2.55f, -1.3f, 5.0f, 4.0f );
        }
        light( 0.0f, 2.8f, 1.8f, "soft", 2.6f, 5.0f );
        for ( float x : { -1.6f, 0.0f, 1.6f } ) block( x, 0.0f, 0.85f );
    }
    else if ( name == "h2_hoses" )
    {
        // A wall against the flood with no sand to be had: fat hoses filled with water, stacked three high and pegged,
        // the water standing against them outside.
        const Color hose[] = { Color{ 214, 104, 40, 255 }, Color{ 196, 92, 36, 255 } };
        for ( int i = 0; i < 6; ++i )
        {
            const int   row = i < 3 ? 0 : i < 5 ? 1 : 2;
            const float z = row == 0 ? 0.55f + i * 0.72f : row == 1 ? 0.91f + ( i - 3 ) * 0.72f : 1.27f;
            const float y = 0.36f + row * 0.58f;
            rod( enamel, hose[i % 2], 0.0f, y, z, 0.37f, 7.6f, 18 );
            for ( float s : { -1.0f, 1.0f } )
            {
                ball( enamel, hose[i % 2], s * 3.8f, y, z, { 0.28f, 0.36f, 0.36f }, 0.0f, 10 );
                rod( metal, Silver, s * 3.6f, y, z, 0.4f, 0.14f, 18 );
            }
            for ( float x : { -1.3f, 1.3f } ) rod( metal, Silver, x, y, z, 0.39f, 0.09f, 18 );
        }
        for ( float x : { -2.6f, 0.0f, 2.6f } )
        {
            pipe( enamel, Black, { { x, 0.05f, 0.1f }, { x, 1.7f, 1.27f }, { x, 0.05f, 2.45f } }, 0.035f );
            cyl( metal, Iron, x, 0.0f, 2.5f, 0.07f, 0.45f, 8 );
        }
        pool( 0.0f, 0.1f, 3.9f, 0.4f, 60, 980 );
        for ( float x : { -3.3f, 3.3f } )
        {
            cyl( metal, Iron, x, 0.0f, 2.35f, 0.05f, 1.9f, 8 );
            lantern( x, 2.05f, 2.35f, 4.8f, 3.6f );
        }
        light( 0.0f, 0.9f, -0.1f, "teal", 4.0f, 4.5f );
        light( 0.0f, 2.6f, 2.8f, "soft", 2.4f, 5.0f );
        for ( float x : { -3.2f, -1.6f, 0.0f, 1.6f, 3.2f } ) block( x, 1.25f, 1.0f );
    }
    // What fills the walls left: each section's own.
    else if ( name == "hl_posts" )
    {
        // The posts of an old way over the flat, a rope between them.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.8f + i * 0.8f, h = 0.8f + 0.5f * rnd( i );
            cyl( rust, Dark, x, 0.0f, 0.4f, 0.11f, h, 10 );
            cyl( enamel, i == 1 ? Brick : Foam, x, h - 0.2f, 0.4f, 0.12f, 0.12f, 10 );
        }
        pipe( enamel, Rope,
              { { -0.8f, 0.6f, 0.4f }, { -0.4f, 0.35f, 0.45f }, { 0.0f, 0.65f, 0.4f }, { 0.8f, 0.55f, 0.4f } },
              0.025f );
        wrack( 0.0f, 0.5f, 6, 110 );
        block( 0.0f, 0.4f, 0.4f );
    }
    else if ( name == "hl_drift" )
    {
        // What the tide left: a crate on its side, floats, weed, a puddle.
        pool( 0.1f, 0.8f, 1.1f, 0.55f, 9, 130 );
        soft( rust, Deep, place( -0.5f, 0.3f, 0.4f, 0.5f, 0.3f ), 0.4f, 0.3f, 0.3f, 0.04f );
        ball( enamel, Ochre, 0.5f, 0.2f, 0.5f, { 0.24f, 0.22f, 0.24f }, 0.0f, 8 );
        ball( enamel, Brick, 0.85f, 0.15f, 0.85f, { 0.17f, 0.16f, 0.17f }, 0.0f, 8 );
        wrack( -0.1f, 0.7f, 9, 140 );
        block( -0.5f, 0.4f, 0.45f );
    }
    else if ( name == "hl_coils" )
    {
        // Coils of hawser and a bollard.
        for ( int i = 0; i < 4; ++i )
            arc( enamel, Rope, -0.45f, 0.08f + i * 0.09f, 0.55f, 0.45f - i * 0.02f, 0.0f, 2.0f * PI, 0.055f );
        for ( int i = 0; i < 3; ++i )
            arc( enamel, Canvas, -0.45f, 0.1f + i * 0.09f, 0.55f, 0.25f, 0.0f, 2.0f * PI, 0.055f );
        cyl( metal, Iron, 0.55f, 0.0f, 0.45f, 0.2f, 0.5f, 14 );
        cyl( metal, Dark, 0.55f, 0.5f, 0.45f, 0.28f, 0.14f, 14 );
        block( -0.45f, 0.55f, 0.45f );
        block( 0.55f, 0.45f, 0.3f );
    }
    else if ( name == "hl_drums" )
    {
        // Water-tight drums on a pallet, one tipped.
        box( metal, Dark, place( 0.0f, 0.06f, 0.55f ), 0.95f, 0.06f, 0.5f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.55f + i * 0.55f;
            cyl( enamel, i == 1 ? Ochre : Deep, x, 0.12f, 0.5f, 0.25f, 0.8f, 16 );
            for ( float h : { 0.3f, 0.7f } ) cyl( metal, Silver, x, h, 0.5f, 0.265f, 0.05f, 16 );
        }
        rod( enamel, Brick, 0.3f, 0.2f, 1.2f, 0.2f, 0.6f, 14 );
        block( 0.0f, 0.55f, 0.8f );
    }
    else if ( name == "hl_valve" )
    {
        // A sluice keeper's valve stand: two wheels on their risers, a gauge.
        for ( float x : { -0.45f, 0.45f } )
        {
            cyl( enamel, Silver, x, 0.0f, 0.35f, 0.14f, 0.95f, 14 );
            arc( enamel, x < 0.0f ? Brick : Ochre, x, 1.1f, 0.35f, 0.34f, 0.0f, 2.0f * PI, 0.05f );
            for ( int i = 0; i < 3; ++i ) box( metal, Steel, place( x, 1.1f, 0.35f, i * 1.047f ), 0.34f, 0.02f, 0.02f );
            cyl( metal, Brass, x, 0.95f, 0.35f, 0.07f, 0.18f, 8 );
        }
        rod( enamel, Silver, 0.0f, 0.3f, 0.2f, 0.12f, 1.9f, 12 );
        gauge( 0.0f, 0.95f, 0.45f, 0.16f, 0.4f, false );
        block( 0.0f, 0.35f, 0.6f );
    }
    else if ( name == "hl_toolrack" )
    {
        // The boatwright's rack: a board with hammers and clamps, the gas bottles.
        soft( enamel, Deep, place( -0.3f, 1.15f, 0.08f ), 0.85f, 0.65f, 0.05f, 0.02f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -1.0f + i * 0.28f;
            box( metal, Steel, place( x, 1.2f - 0.1f * ( i % 2 ), 0.17f ), 0.025f, 0.32f, 0.02f );
            box( metal, i % 3 ? Iron : Brass, place( x, 1.52f - 0.1f * ( i % 2 ), 0.17f ), 0.09f, 0.05f, 0.03f );
        }
        soft( enamel, Silver, place( -0.3f, 0.45f, 0.35f ), 0.85f, 0.04f, 0.3f, 0.01f );
        for ( int i = 0; i < 2; ++i )
        {
            cyl( enamel, i ? Brick : Color{ 70, 120, 90, 255 }, 0.8f + i * 0.34f, 0.0f, 0.35f, 0.15f, 1.15f, 14 );
            cyl( metal, Brass, 0.8f + i * 0.34f, 1.15f, 0.35f, 0.06f, 0.14f, 8 );
        }
        block( 0.0f, 0.35f, 0.9f );
    }
    else if ( name == "hl_cabinet" )
    {
        // SIEL's line cabinets: two tall cases with their rows of lamps.
        for ( float x : { -0.52f, 0.52f } )
        {
            soft( enamel, Silver, place( x, 0.95f, 0.3f ), 0.46f, 0.95f, 0.28f, 0.06f );
            box( metal, Black, place( x, 1.05f, 0.59f ), 0.36f, 0.7f, 0.008f );
            for ( int r = 0; r < 6; ++r )
                for ( int c = 0; c < 4; ++c )
                    if ( rnd( r * 4 + c + ( x > 0 ? 40 : 0 ) ) > 0.45f )
                        glow( x - 0.21f + c * 0.14f, 0.55f + r * 0.2f, 0.6f, { 0.025f, 0.018f, 0.006f },
                              { 0.3f, 2.6f, 3.0f, 0.0f } );
            block( x, 0.3f, 0.5f );
        }
    }
    else if ( name == "hl_lanterns" )
    {
        // Emergency lanterns set down in a row beside the blankets (the night's filler).
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.8f + i * 0.55f, z = 0.35f + 0.3f * rnd( i );
            cyl( metal, Dark, x, 0.0f, z, 0.14f, 0.12f, 10 );
            glow( x, 0.24f, z, { 0.085f, 0.12f, 0.085f }, i == 1 ? Vector4{ 5.0f, 3.0f, 0.9f, 0.0f } : Storm );
            cyl( metal, Dark, x, 0.36f, z, 0.13f, 0.07f, 10 );
        }
        light( -0.3f, 0.8f, 0.7f, "amber", 1.8f, 2.8f, 0.3f );
        soft( cloth, Canvas, place( 0.85f, 0.16f, 0.5f, 0.2f ), 0.35f, 0.14f, 0.3f, 0.1f );
        soft( cloth, Deep, place( 0.9f, 0.4f, 0.48f, -0.2f ), 0.3f, 0.11f, 0.26f, 0.1f );
        block( 0.0f, 0.45f, 0.8f );
    }
    else if ( name == "hl_puddle" )
    {
        pool( 0.0f, 0.0f, 1.9f, 1.1f, night ? 34 : 14, 150 + (int)( v % 40u ) );
    }
    else
        return false;
    // Larger than drawn: a room is known by what one sees from its door.
    static const std::pair<const char *, float> Larger[] = {
        { "hl_buoy", 1.35f },   { "hl_wreck", 1.30f }, { "hl_pool", 1.30f }, { "hl_stilt", 1.20f },
        { "hl_basket", 1.40f }, { "hl_gate", 1.20f },  { "h2_jam", 1.20f },  { "hl_pumps", 1.30f },
        { "hl_eels", 1.45f },   { "hl_slip", 1.35f },  { "hl_nets", 1.30f }, { "hl_siel", 1.25f },
        { "h2_stair", 1.30f },  { "h2_pad", 1.30f },   { "h2_pump", 1.35f }, { "h2_hoses", 1.25f },
        { "hl_puddle", 1.00f },
    };
    float k = 1.20f;
    for ( const auto &[what, by] : Larger )
        if ( name == what ) k = by;
    if ( k != 1.0f ) grow( from, k );
    return true;
}

}   // namespace spaceopera

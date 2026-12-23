/**
 * @file LevelTamar.cpp
 * @brief   What the rooms of Tamar are known by (sets/tamar.txt): the settlers' glasshouse, their water pump and their
 *          dome; the gate of two leaning crystals, the fallen column, the hot mineral terraces, the singing stand; the
 *          crystal saw, the field of survey tripods, the ore sledge; the mine's model in light, the console the seed
 *          has grown through, and the relay post in the last hall.
 * @details Built with a piece's frame (LevelPieces.h). Two suns: what stands tall gets an orange lamp from the west,
 *          a blue-white one from the east, and a second, blue shadow on the ground opposite the sun's own.
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::tamar( const std::string &name, unsigned v )
{
    if ( name.rfind( "tm_", 0 ) != 0 ) return false;
    using namespace sund;
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;
    const Color   Violet = { 156, 104, 196, 255 }, Amber4 = { 236, 146, 62, 255 }, Teal = { 76, 206, 196, 255 };
    const Color   Pale = { 222, 224, 244, 255 }, Rose = { 214, 108, 150, 255 }, Crust = { 190, 160, 140, 255 };
    const Color   Hullgrey = { 188, 186, 180, 255 }, Deep = { 62, 58, 84, 255 }, Leaf = { 82, 150, 74, 255 };
    const Color   Sandy = { 214, 164, 104, 255 };
    const Vector4 Sun = { 5.0f, 2.6f, 0.7f, 0.0f }, Blue2 = { 1.4f, 2.8f, 6.0f, 0.0f };
    const Vector4 Seed = { 0.3f, 4.6f, 3.6f, 0.0f };

    m_painted = true;

    // The second sun's shadow: a long flat wedge from a tall thing's foot towards the south-west.
    auto shadow = [&]( float x, float z, float r, float high )
    {
        const int n = 7;
        for ( int i = 0; i < n; ++i )
        {
            const float t = ( i + 0.5f ) / n;
            box( enamel, Color{ 56, 46, 96, 255 },
                 place( x - high * 0.55f * t, 0.007f + 0.0004f * i, z + high * 0.3f * t, 0.5f ),
                 high * 0.62f / n + 0.05f, 0.003f, r * ( 0.9f - 0.55f * t ) );
        }
    };
    // A crystal: a six-sided shaft with its point, turned by `spin` and leaning by `lean`, a light in its heart.
    auto crystal = [&]( float x, float y, float z, float r, float high, Color k, float spin = 0.0f, float lean = 0.0f,
                        bool lit = false )
    {
        const Matrix m = place( x, y, z, spin, lean );
        enamel.m_color = tone( enamel, k );
        enamel.lathe( m, { { r * 0.82f, 0.0f }, { r, high * 0.18f }, { r * 0.92f, high * 0.74f }, { 0.0f, high } }, 6 );
        const Color edge = ColorBrightness( k, 0.45f );
        enamel.m_color = tone( enamel, edge );
        for ( int i = 0; i < 3; ++i )   // the light on three of its edges
        {
            const float a = i * 2.0944f + 0.2f;
            box( enamel, edge, by( m, r * 0.94f * cosf( a ), high * 0.44f, r * 0.94f * sinf( a ) ), 0.025f,
                 high * 0.29f, 0.025f );
        }
        if ( lit )
            column( x, y + high * 0.4f, z + r * 0.9f, r * 0.16f, high * 0.18f, k.r > 200 && k.b < 120 ? Sun : Blue2 );
    };
    // A group of crystals on their crust.
    auto cluster = [&]( float x, float z, float r, float high, Color a, Color b, int salt, int n = 6 )
    {
        for ( int i = 0; i < 5; ++i )
            ball( rock, Crust, x + r * 1.3f * ( rnd( salt + i ) - 0.5f ), 0.0f,
                  z + r * 1.3f * ( rnd( salt + 20 + i ) - 0.5f ), { r * 0.8f, r * 0.22f, r * 0.7f }, 0.3f, 6 );
        crystal( x, 0.0f, z, r * 0.52f, high, a, rnd( salt ) * 6.0f, 0.06f, true );
        for ( int i = 1; i < n; ++i )
        {
            const float ang = i * 6.283f / ( n - 1 ) + rnd( salt + 40 + i );
            const float h = high * ( 0.25f + 0.4f * rnd( salt + 60 + i ) );
            crystal( x + r * 0.62f * cosf( ang ), 0.0f, z + r * 0.62f * sinf( ang ),
                     r * ( 0.18f + 0.14f * rnd( salt + i ) ), h, i % 2 ? b : a, 1.571f - ang,
                     0.25f + 0.3f * rnd( salt + 80 + i ) );
        }
    };
    // The two suns' light on a thing: orange from the west, blue-white from the east.
    auto suns = [&]( float x, float y, float z, float wide, float strength )
    {
        light( x - wide, y, z + 1.2f, "fire", strength, wide + 3.2f );
        light( x + wide, y, z + 1.2f, "cold", strength * 1.3f, wide + 3.2f );
    };
    auto stripes = [&]( float x, float z, float half, float wide )
    {
        const int n = std::max( 2, (int)( half * 3.0f ) );
        for ( int i = 0; i < n; ++i )
            box( enamel, i % 2 ? Signal : Rubber, place( x - half + ( i + 0.5f ) * 2.0f * half / n, 0.008f, z ),
                 half / n, 0.006f, wide );
    };
    // A survey tripod with its head and its beam.
    auto tripod = [&]( float x, float z, float high, float aim, bool beam )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.0944f + aim;
            pipe( metal, Signal, { { x + 0.55f * cosf( a ), 0.02f, z + 0.55f * sinf( a ) }, { x, high, z } }, 0.035f );
        }
        soft( enamel, Hullgrey, place( x, high + 0.16f, z, aim ), 0.22f, 0.16f, 0.17f, 0.05f );
        drum( metal, Deep, x + 0.17f * sinf( aim ), high + 0.18f, z + 0.17f * cosf( aim ), 0.11f, 0.12f, aim );
        glow( x + 0.26f * sinf( aim ), high + 0.18f, z + 0.26f * cosf( aim ), { 0.05f, 0.05f, 0.05f }, Seed );
        if ( beam )
            for ( int k = 1; k < 8; ++k )
                glow( x + k * 0.34f * sinf( aim ), high + 0.18f, z + k * 0.34f * cosf( aim ),
                      { 0.025f, 0.012f, 0.025f }, { 0.2f, 3.0f, 2.4f, 0.0f } );
    };

    if ( name == "tm_greenhouse" )
    {
        // The settlers' glasshouse: seven ribs of composite over three long troughs of green, grow lamps under the
        // ridge, the mist pipes, sacks and a barrow at its end.
        box( metal, Deep, place( 0.0f, 0.03f, 0.0f ), 4.0f, 0.03f, 1.75f );
        for ( int i = 0; i < 6; ++i )
        {
            const float          x = -3.85f + i * 1.54f;
            std::vector<Vector3> rib;
            for ( int k = 0; k <= 10; ++k )
            {
                const float a = PI * k / 10.0f;
                rib.push_back( { x, 0.1f + 2.45f * sinf( a ), -1.7f * cosf( a ) } );
            }
            pipe( enamel, White, rib, 0.075f );
        }
        for ( float z : { -1.2f, 0.0f, 1.2f } )
            rod( metal, Hullgrey, 0.0f, 0.1f + 2.45f * sinf( acosf( -z / 1.7f ) ), z, 0.035f, 7.7f, 8 );
        for ( int r = -1; r <= 1; ++r )
        {
            const float z = r * 1.05f;
            soft( enamel, Hullgrey, place( 0.0f, 0.3f, z ), 3.6f, 0.26f, 0.34f, 0.06f );
            box( rock, Color{ 96, 66, 46, 255 }, place( 0.0f, 0.57f, z ), 3.5f, 0.03f, 0.28f );
            for ( int i = 0; i < 17; ++i )
            {
                const float x = -3.35f + i * 0.42f, s = 0.17f + 0.14f * rnd( i + r * 40 + 50 );
                ball( enamel, i % 3 ? Leaf : Color{ 130, 182, 80, 255 }, x, 0.62f + s * 0.6f, z, { s, s * 1.1f, s },
                      0.45f, 6 );
                if ( rnd( i + r * 40 + 90 ) > 0.62f )
                    ball( enamel, r ? Color{ 214, 70, 52, 255 } : Signal, x + 0.1f, 0.72f + s, z + 0.14f,
                          { 0.07f, 0.07f, 0.07f }, 0.0f, 6 );
            }
        }
        for ( float x : { -2.3f, 0.0f, 2.3f } )
        {
            rod( enamel, Deep, x, 2.3f, 0.0f, 0.09f, 1.5f, 10 );
            glow( x, 2.2f, 0.0f, { 0.68f, 0.02f, 0.06f }, { 3.4f, 1.0f, 4.2f, 0.0f } );
            light( x, 1.9f, 0.3f, "violet", 2.8f, 3.6f );
        }
        for ( int i = 0; i < 3; ++i )
            soft( cloth, Canvas, place( 4.35f, 0.18f + 0.26f * i, 1.1f - 0.15f * i, 0.4f * i ), 0.36f, 0.14f, 0.26f,
                  0.1f );
        suns( 0.0f, 2.8f, 0.8f, 4.0f, 2.6f );
        for ( float x : { -2.8f, -1.4f, 0.0f, 1.4f, 2.8f } ) block( x, 0.0f, 1.35f );
    }
    else if ( name == "tm_pump" )
    {
        // The water pump of the farm: a lattice tower with its wheel, the nodding beam, the round tank with its ladder
        // and the pipe off to the fields.
        cyl( rock, Crust, -2.0f, 0.0f, 0.0f, 2.0f, 0.1f, 28 );
        cyl( enamel, Hullgrey, -2.4f, 0.1f, 0.0f, 1.45f, 2.0f, 32 );
        for ( float h : { 0.45f, 1.2f, 1.9f } ) cyl( metal, Copper, -2.4f, h, 0.0f, 1.48f, 0.08f, 32 );
        cyl( metal, Deep, -2.4f, 2.1f, 0.0f, 1.5f, 0.1f, 32 );
        cyl( enamel, Teal, -2.4f, 2.2f, 0.0f, 0.5f, 0.12f, 16 );
        for ( float s : { -0.22f, 0.22f } )
            box( metal, Signal, place( -2.4f + s, 1.15f, 1.55f ), 0.026f, 1.15f, 0.026f );
        for ( int i = 1; i < 8; ++i ) rod( metal, Signal, -2.4f, i * 0.3f, 1.55f, 0.016f, 0.44f, 6 );
        block( -2.4f, 0.0f, 1.6f );
        // The beam pump.
        box( metal, Deep, place( 1.8f, 0.1f, 0.0f ), 2.0f, 0.1f, 0.8f );
        for ( float z : { -0.4f, 0.4f } )
        {
            pipe( metal, Copper, { { 1.0f, 0.2f, z }, { 1.7f, 2.4f, z * 0.3f } }, 0.1f );
            pipe( metal, Copper, { { 2.4f, 0.2f, z }, { 1.7f, 2.4f, z * 0.3f } }, 0.1f );
        }
        box( enamel, Amber4, place( 1.7f, 2.55f, 0.0f ), 0.14f, 0.16f, 0.2f );
        pipe( enamel, Amber4, { { -0.1f, 3.05f, 0.0f }, { 3.5f, 2.05f, 0.0f } }, 0.14f );
        ball( enamel, Amber4, -0.1f, 2.85f, 0.0f, { 0.3f, 0.52f, 0.22f }, 0.0f, 10 );
        pipe( metal, Black, { { -0.15f, 2.5f, 0.0f }, { -0.15f, 0.2f, 0.0f } }, 0.035f );
        cyl( metal, Steel, -0.15f, 0.1f, 0.0f, 0.24f, 0.6f, 14 );
        soft( enamel, Deep, place( 3.35f, 0.62f, 0.0f ), 0.55f, 0.5f, 0.5f, 0.1f );
        rod( enamel, Amber4, 3.35f, 0.9f, 0.55f, 0.45f, 0.12f, 20 );
        pipe( metal, Steel, { { 3.35f, 1.1f, 0.6f }, { 3.5f, 2.05f, 0.2f } }, 0.06f );
        pipe( enamel, Teal,
              { { -0.15f, 0.55f, 0.1f }, { -0.5f, 0.4f, 0.9f }, { -1.3f, 0.4f, 1.2f }, { -1.7f, 0.7f, 0.9f } }, 0.13f );
        pipe( enamel, Teal,
              { { -0.15f, 0.3f, -0.1f }, { 0.6f, 0.18f, 1.2f }, { 2.8f, 0.18f, 1.5f }, { 4.4f, 0.18f, 1.1f } }, 0.13f );
        glow( 3.35f, 1.16f, 0.4f, { 0.05f, 0.04f, 0.04f }, { 0.4f, 4.0f, 0.8f, 0.0f } );
        shadow( -2.4f, 0.8f, 1.2f, 2.6f );
        suns( 0.0f, 2.6f, 0.6f, 3.8f, 3.0f );
        for ( float x : { 0.4f, 1.8f, 3.2f } ) block( x, 0.0f, 0.8f );
    }
    else if ( name == "tm_dome" )
    {
        // The settlers' dome of hull plate and canvas: ribs, lit round windows, the porch with its hatch, sun sheets
        // beside it, washing on a line.
        lathe( enamel, Hullgrey, -0.6f, 0.0f, -0.2f,
               { { 2.35f, 0.0f }, { 2.3f, 0.7f }, { 1.95f, 1.5f }, { 1.2f, 2.05f }, { 0.35f, 2.3f }, { 0.0f, 2.32f } },
               28 );
        for ( int i = 0; i < 9; ++i )
        {
            const float          a = i * 0.698f;
            std::vector<Vector3> rib;
            for ( Vector2 q : { Vector2{ 2.4f, 0.0f }, Vector2{ 2.34f, 0.7f }, Vector2{ 1.99f, 1.52f },
                                Vector2{ 1.22f, 2.08f }, Vector2{ 0.35f, 2.34f } } )
                rib.push_back( { -0.6f + q.x * cosf( a ), q.y, -0.2f + q.x * sinf( a ) } );
            pipe( metal, Copper, rib, 0.055f );
        }
        for ( float a : { 0.75f, 2.4f } )
        {
            const float x = -0.6f + 2.22f * cosf( a ), z = -0.2f + 2.22f * sinf( a );
            drum( metal, Brass, x, 1.0f, z, 0.38f, 0.14f, atan2f( cosf( a ), sinf( a ) ) );
            glow( x + 0.09f * cosf( a ), 1.0f, z + 0.09f * sinf( a ), { 0.2f, 0.2f, 0.03f }, Sun );
        }
        soft( enamel, Amber4, place( -0.6f, 0.85f, 2.05f ), 0.72f, 0.85f, 0.34f, 0.18f );
        box( enamel, Deep, place( -0.6f, 0.72f, 2.4f ), 0.45f, 0.7f, 0.02f );
        hoop( metal, Brass, -0.6f, 0.85f, 2.45f, 0.18f, 0.0f, 2.0f * PI, 0.03f );
        glow( -0.6f, 1.55f, 2.42f, { 0.3f, 0.035f, 0.02f }, Sun );
        cyl( metal, Steel, -1.5f, 1.8f, -0.9f, 0.14f, 1.1f, 10 );
        for ( int i = 0; i < 3; ++i )
        {
            const Matrix sheet = place( 2.45f + 0.05f * i, 0.7f, -1.2f + i * 1.15f, 0.0f, -0.5f );
            soft( enamel, Color{ 34, 46, 110, 255 }, sheet, 0.75f, 0.45f, 0.025f, 0.01f );
            for ( int k = -1; k <= 1; ++k )
                box( metal, Hullgrey, by( sheet, k * 0.4f, 0.0f, 0.03f ), 0.012f, 0.45f, 0.008f );
            pipe( metal, Iron, { { 2.45f, 0.0f, -1.2f + i * 1.15f - 0.2f }, { 2.45f, 0.65f, -1.2f + i * 1.15f } },
                  0.035f );
            block( 2.45f, -1.2f + i * 1.15f, 0.5f );
        }
        for ( float x : { -4.0f, -3.1f } ) cyl( metal, Iron, x, 0.0f, 1.6f, 0.05f, 1.6f, 8 );
        rod( metal, Black, -3.55f, 1.55f, 1.6f, 0.012f, 0.9f, 6 );
        for ( int i = 0; i < 3; ++i )
            box( cloth, i == 0 ? Rose : ( i == 1 ? Teal : White ), place( -3.85f + 0.3f * i, 1.28f, 1.6f ), 0.12f,
                 0.24f, 0.015f );
        shadow( -0.6f, 0.0f, 2.0f, 2.4f );
        suns( -0.4f, 2.6f, 0.8f, 3.2f, 2.6f );
        block( -0.6f, -0.2f, 2.35f );
        block( -0.6f, 2.0f, 0.75f );
    }
    else if ( name == "tm_gate" )
    {
        // A gate the planet grew: two crystals as high as houses leaning together over the way, their brood round the
        // feet, a third lying across their shoulders.
        for ( float s : { -1.0f, 1.0f } )
        {
            const Color a = s < 0.0f ? Amber4 : Teal, b = s < 0.0f ? Rose : Violet;
            const float spin = s < 0.0f ? 1.571f : -1.571f;   // leaning towards the middle
            shadow( s * 2.9f, 0.0f, 1.0f, 5.0f );
            crystal( s * 2.9f, 0.0f, 0.0f, 0.82f, 5.3f, a, spin, 0.3f, true );
            cluster( s * 3.7f, -0.4f, 0.95f, 2.9f, b, a, s < 0.0f ? 10 : 110, 6 );
            cluster( s * 2.7f, 1.0f, 0.55f, 1.3f, a, b, s < 0.0f ? 210 : 310, 5 );
            block( s * 3.1f, 0.0f, 1.3f );
        }
        crystal( -2.0f, 3.75f, -0.1f, 0.3f, 4.1f, Pale, 1.571f, 1.45f );
        for ( int i = 0; i < 9; ++i )
            glow( -1.2f + 0.3f * i, 0.02f, 0.0f + 0.25f * sinf( i * 1.3f ), { 0.09f, 0.004f, 0.09f },
                  i % 2 ? Sun : Blue2 );
        suns( 0.0f, 2.2f, 0.4f, 3.0f, 4.0f );
    }
    else if ( name == "tm_fallen" )
    {
        // A column that fell: its great shaft broken in three across the floor, the stump it left, splinters.
        shadow( -3.9f, -0.2f, 1.0f, 3.0f );
        cluster( -3.9f, -0.2f, 1.2f, 2.4f, Violet, Pale, 400, 7 );
        crystal( -3.0f, 0.72f, 0.0f, 0.85f, 2.6f, Violet, 1.571f, 1.571f );
        crystal( -0.05f, 0.66f, 0.45f, 0.78f, 2.0f, Rose, 1.75f, 1.571f );
        crystal( 2.3f, 0.55f, 0.15f, 0.68f, 2.5f, Violet, 1.4f, 1.571f );
        for ( int i = 0; i < 26; ++i )
        {
            const float x = -1.8f + 6.0f * rnd( 420 + i ), z = -1.4f + 2.8f * rnd( 460 + i );
            crystal( x, 0.06f, z, 0.05f + 0.07f * rnd( i ), 0.3f + 0.4f * rnd( 500 + i ), i % 3 ? Pale : Teal,
                     rnd( 540 + i ) * 6.28f, 1.45f );
        }
        for ( float x : { -0.3f, 2.0f } ) glow( x, 0.03f, 0.2f, { 0.1f, 0.006f, 0.6f }, Blue2 );
        suns( 0.0f, 2.2f, 0.4f, 4.0f, 4.0f );
        for ( float x : { -3.9f, -2.3f, -1.0f, 0.4f, 1.8f, 3.2f, 4.4f } ) block( x, 0.15f, 0.85f );
    }
    else if ( name == "tm_pool" )
    {
        // Hot mineral terraces: three basins of pale crust one over the other, the water lit from below.
        const float basin[3][4] = { { -1.1f, 0.1f, 2.5f, 0.3f },
                                    { 1.6f, -0.4f, 1.8f, 0.62f },
                                    { 3.1f, 0.3f, 1.15f, 0.95f } };
        for ( int i = 0; i < 3; ++i )
        {
            const float x = basin[i][0], z = basin[i][1], r = basin[i][2], h = basin[i][3];
            cyl( rock, Crust, x, 0.0f, z, r + 0.1f, h - 0.14f, 28 );
            cyl( metal, Color{ 22, 120, 126, 255 }, x, h - 0.14f, z, r - 0.1f, 0.02f, 28 );
            cyl( enamel, Color{ 40, 170, 168, 255 }, x, h - 0.12f, z, r * 0.62f, 0.01f, 24 );
            for ( int k = 0; k < 22; ++k )
            {
                const float a = k * 6.283f / 22.0f;
                ball( rock, k % 3 ? Pale : Sandy, x + r * cosf( a ), h - 0.12f, z + r * sinf( a ),
                      { 0.27f, 0.16f + 0.08f * rnd( 600 + k ), 0.27f }, 0.3f, 6 );
            }
            for ( int k = 0; k < 16; ++k )
            {
                const float a = rnd( 640 + k + i * 20 ) * 6.28f, q = sqrtf( rnd( 700 + k + i * 20 ) ) * r * 0.8f;
                glow( x + q * cosf( a ), h - 0.1f, z + q * sinf( a ), { 0.04f, 0.006f, 0.04f }, Seed );
            }
            light( x, h + 0.35f, z, "teal", 3.4f - i * 0.6f, r + 1.6f );
            block( x, z, r * 0.9f );
        }
        cluster( -3.6f, -1.2f, 0.7f, 2.2f, Amber4, Rose, 620, 6 );
        cluster( 3.7f, -1.5f, 0.55f, 1.7f, Violet, Pale, 660, 5 );
        shadow( -3.6f, -1.2f, 0.6f, 2.2f );
        suns( 0.0f, 2.6f, 0.6f, 4.0f, 2.4f );
    }
    else if ( name == "tm_sing" )
    {
        // The singing stand: tall thin blades in a half round, each a note; rings in the floor where one hears it.
        for ( float r : { 1.0f, 1.55f, 2.1f } )
            arc( enamel, r > 2.0f ? Violet : ( r > 1.5f ? Teal : Amber4 ), 0.0f, 0.02f, 0.3f, r, 0.0f, 2.0f * PI,
                 0.035f );
        const Color tones[] = { Teal, Pale, Violet, Rose, Amber4 };
        for ( int i = 0; i < 11; ++i )
        {
            const float a = PI * ( 1.02f + 0.96f * i / 10.0f ), x = 2.75f * cosf( a ), z = 0.3f + 2.2f * sinf( a );
            const float h = 2.0f + 2.2f * sinf( PI * i / 10.0f ) + 0.5f * rnd( 720 + i );
            if ( i % 2 == 0 ) shadow( x, z, 0.3f, h );
            crystal( x, 0.0f, z, 0.24f + 0.08f * ( i % 2 ), h, tones[i % 5], 1.571f - a, 0.04f, i % 3 == 0 );
            ball( rock, Crust, x, 0.0f, z, { 0.45f, 0.16f, 0.4f }, 0.3f, 6 );
            block( x, z, 0.4f );
        }
        crystal( 0.0f, 0.0f, 0.3f, 0.34f, 1.2f, Teal, 0.0f, 0.0f, true );
        light( 0.0f, 1.6f, 0.9f, "teal", 3.0f, 4.0f );
        suns( 0.0f, 2.4f, 0.0f, 3.2f, 3.2f );
        block( 0.0f, 0.3f, 0.4f );
    }
    else if ( name == "tm_saw" )
    {
        // The crystal saw: a crystal clamped on its bed of rails, the gantry over it with the great disc, the water jet,
        // cut slabs standing in a rack.
        stripes( 0.0f, 1.45f, 4.3f, 0.12f );
        for ( float z : { -0.6f, 0.6f } ) box( metal, Iron, place( -0.3f, 0.14f, z ), 4.2f, 0.12f, 0.1f );
        for ( int i = 0; i < 8; ++i ) box( metal, Deep, place( -4.1f + i * 1.1f, 0.3f, 0.0f ), 0.12f, 0.12f, 0.8f );
        crystal( -3.9f, 1.05f, 0.0f, 0.68f, 4.3f, Teal, 1.571f, 1.571f, false );
        for ( float x : { -3.2f, -1.7f } )
        {
            for ( float z : { -0.78f, 0.78f } ) soft( enamel, Amber4, place( x, 0.85f, z ), 0.14f, 0.5f, 0.09f, 0.03f );
            box( metal, Steel, place( x, 1.8f, 0.0f ), 0.09f, 0.07f, 0.85f );
        }
        for ( float z : { -1.15f, 1.15f } ) soft( enamel, Signal, place( 0.8f, 1.5f, z ), 0.24f, 1.5f, 0.16f, 0.05f );
        soft( enamel, Signal, place( 0.8f, 3.1f, 0.0f ), 0.34f, 0.2f, 1.35f, 0.06f );
        metal.m_color = tone( metal, Steel );
        metal.cylinder( lieX( 0.74f, 1.65f, 0.0f ), 1.15f, 0.12f, 40 );
        metal.m_color = tone( metal, Copper );
        metal.cylinder( lieX( 0.68f, 1.65f, 0.0f ), 0.3f, 0.24f, 20 );
        for ( int i = 0; i < 24; ++i )
        {
            const float a = i * PI / 12.0f;
            box( metal, White, place( 0.8f, 1.65f + 1.18f * sinf( a ), 1.18f * cosf( a ) ), 0.07f, 0.05f, 0.05f );
        }
        soft( enamel, Deep, place( 0.8f, 2.95f, 0.0f ), 0.28f, 0.34f, 0.42f, 0.09f );
        for ( int i = 0; i < 16; ++i )
            glow( 0.55f - 1.0f * rnd( 760 + i ), 0.55f + 0.8f * rnd( 780 + i ) * rnd( 800 + i ),
                  0.3f * ( rnd( 820 + i ) - 0.5f ) + 0.4f, { 0.02f, 0.02f, 0.02f }, { 6.0f, 5.0f, 2.0f, 0.0f } );
        for ( int i = 0; i < 4; ++i )
        {
            const Matrix slab = place( 2.35f + i * 0.45f, 0.8f, -0.1f, 1.571f, 0.12f );
            soft( enamel, i % 2 ? Teal : ColorBrightness( Teal, 0.3f ), slab, 0.68f, 0.68f, 0.07f, 0.03f );
        }
        box( metal, Iron, place( 3.0f, 0.1f, -0.1f ), 1.15f, 0.08f, 0.85f );
        pipe( enamel, Black,
              { { 1.0f, 2.95f, 0.3f }, { 1.6f, 2.4f, 1.0f }, { 1.9f, 0.3f, 1.3f }, { 4.2f, 0.1f, 1.0f } }, 0.07f );
        light( 0.8f, 2.4f, 1.6f, "white", 4.0f, 4.2f );
        light( 0.4f, 1.0f, 0.6f, "amber", 3.0f, 2.8f, 0.8f );
        suns( -0.6f, 2.8f, 0.8f, 3.8f, 2.6f );
        for ( float x : { -3.4f, -2.0f, -0.6f, 0.8f, 2.4f, 3.6f } ) block( x, 0.0f, 0.95f );
    }
    else if ( name == "tm_tripods" )
    {
        // A field of survey tripods on their grid, all turned to the middle stake, their beams crossing.
        for ( int i = -3; i <= 3; ++i )
        {
            box( enamel, Color{ 236, 226, 200, 255 }, place( i * 1.15f, 0.006f, 0.0f ), 0.02f, 0.003f, 2.4f );
            if ( abs( i ) < 3 )
                box( enamel, Color{ 236, 226, 200, 255 }, place( 0.0f, 0.009f, i * 1.15f ), 3.45f, 0.003f, 0.02f );
        }
        const float at[6][2] = { { -3.2f, -1.6f }, { 0.2f, -2.2f }, { 3.3f, -1.4f },
                                 { 3.0f, 1.7f },   { -0.4f, 2.0f }, { -3.3f, 1.3f } };
        for ( int i = 0; i < 6; ++i )
        {
            tripod( at[i][0], at[i][1], 1.6f + 0.35f * ( i % 3 ), atan2f( -at[i][0], -at[i][1] ), i % 2 == 0 );
            block( at[i][0], at[i][1], 0.45f );
        }
        cyl( metal, Deep, 0.0f, 0.0f, 0.0f, 0.55f, 0.2f, 20 );
        cyl( metal, Steel, 0.0f, 0.2f, 0.0f, 0.08f, 3.0f, 10 );
        for ( int i = 0; i < 6; ++i )
            cyl( enamel, i % 2 ? White : Crimson, 0.0f, 0.3f + i * 0.45f, 0.0f, 0.11f, 0.22f, 10 );
        column( 0.0f, 3.35f, 0.0f, 0.16f, 0.14f, Seed );
        light( 0.0f, 3.0f, 0.5f, "teal", 4.0f, 5.0f );
        block( 0.0f, 0.0f, 0.55f );
        soft( enamel, Hullgrey, place( 1.7f, 0.22f, 0.7f, 0.5f ), 0.45f, 0.22f, 0.3f, 0.07f );
        show( "b2", place( 1.7f, 0.46f, 0.7f, 0.5f ), 0.0f, 0.3f, 0.18f, 0.0f, true );
        suns( 0.0f, 2.6f, 0.0f, 4.0f, 3.2f );
    }
    else if ( name == "tm_sledge" )
    {
        // The ore sledge: long runners, a bed heaped with cut crystal, the little tractor that drags it.
        for ( float z : { -0.95f, 0.95f } )
        {
            pipe( metal, Steel, { { -4.0f, 0.12f, z }, { 1.0f, 0.12f, z }, { 1.6f, 0.6f, z * 0.9f } }, 0.11f );
            for ( float x : { -3.4f, -1.4f, 0.6f } )
                box( metal, Iron, place( x, 0.36f, z * 0.85f ), 0.08f, 0.22f, 0.08f );
        }
        soft( enamel, Copper, place( -1.5f, 0.68f, 0.0f ), 2.6f, 0.12f, 1.05f, 0.06f );
        for ( float z : { -1.0f, 1.0f } ) soft( enamel, Amber4, place( -1.5f, 1.0f, z ), 2.6f, 0.24f, 0.07f, 0.03f );
        soft( enamel, Amber4, place( -4.1f, 1.05f, 0.0f ), 0.08f, 0.3f, 1.05f, 0.03f );
        const Color load[] = { Teal, Violet, Amber4, Pale, Rose };
        for ( int i = 0; i < 20; ++i )
        {
            const float x = -3.6f + 4.0f * rnd( 850 + i ), z = -0.6f + 1.2f * rnd( 880 + i );
            crystal( x, 0.82f, z, 0.17f + 0.12f * rnd( i ), 0.7f + 0.8f * rnd( 900 + i ), load[i % 5],
                     rnd( 920 + i ) * 6.28f, 0.4f + 0.9f * rnd( 940 + i ) );
        }
        pipe( metal, Black, { { 1.2f, 0.6f, 0.0f }, { 2.3f, 0.65f, 0.0f } }, 0.08f );
        for ( float z : { -0.75f, 0.75f } )
        {
            soft( enamel, Black, place( 3.3f, 0.45f, z ), 1.1f, 0.42f, 0.27f, 0.3f );
            for ( float x : { 2.5f, 3.3f, 4.1f } )
                drum( metal, Iron, x, 0.45f, z + ( z > 0 ? 0.27f : -0.27f ), 0.26f, 0.06f );
        }
        soft( enamel, Signal, place( 3.5f, 1.15f, 0.0f ), 0.95f, 0.4f, 0.62f, 0.14f );
        soft( enamel, Signal, place( 3.0f, 1.9f, 0.0f ), 0.5f, 0.42f, 0.55f, 0.14f );
        box( enamel, Deep, place( 3.0f, 2.0f, 0.56f ), 0.38f, 0.24f, 0.012f );
        for ( float z : { -0.35f, 0.35f } ) glow( 4.48f, 1.2f, z, { 0.03f, 0.08f, 0.1f }, { 6.0f, 5.6f, 4.0f, 0.0f } );
        cyl( metal, Iron, 3.9f, 1.55f, -0.4f, 0.09f, 0.8f, 10 );
        light( 4.6f, 1.3f, 0.9f, "white", 3.0f, 3.4f );
        suns( -1.0f, 2.6f, 0.8f, 3.6f, 3.4f );
        for ( float x : { -3.4f, -2.0f, -0.6f, 0.8f, 2.6f, 3.9f } ) block( x, 0.0f, 1.05f );
    }
    else if ( name == "tm_shelter" )
    {
        // The miners' shelter: a canvas roof on poles at the back, bunks, the water cask, cooling suits on their rack.
        for ( float x : { -2.8f, 0.0f, 2.8f } )
        {
            cyl( metal, Iron, x, 0.0f, 0.15f, 0.07f, 3.0f, 8 );
            cyl( metal, Iron, x, 0.0f, 1.55f, 0.07f, 2.55f, 8 );
        }
        for ( int i = 0; i < 8; ++i )
            box( cloth, i % 2 ? Amber4 : Canvas, place( -2.45f + 0.7f * i, 2.95f, 0.45f, 0.0f, 0.22f ), 0.36f, 0.025f,
                 0.6f );
        for ( int i = 0; i < 2; ++i )
        {
            const float y = 0.45f + i * 0.85f;
            soft( enamel, Hullgrey, place( -1.5f, y, 0.55f ), 1.1f, 0.06f, 0.45f, 0.02f );
            soft( cloth, i ? Teal : Rose, place( -1.4f, y + 0.14f, 0.55f ), 0.9f, 0.09f, 0.38f, 0.07f );
            soft( cloth, White, place( -2.3f, y + 0.17f, 0.55f ), 0.2f, 0.1f, 0.3f, 0.08f );
        }
        for ( float x : { -2.6f, -0.4f } ) box( metal, Iron, place( x, 0.75f, 0.55f ), 0.05f, 0.75f, 0.45f );
        rod( metal, Steel, 1.5f, 1.85f, 0.35f, 0.035f, 2.0f, 8 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = 0.85f + i * 0.65f;
            soft( cloth, White, place( x, 1.35f, 0.35f ), 0.22f, 0.42f, 0.13f, 0.1f );
            ball( enamel, Teal, x, 1.95f, 0.38f, { 0.15f, 0.16f, 0.15f }, 0.0f, 10 );
            for ( float s : { -0.11f, 0.11f } )
                soft( cloth, Deep, place( x + s, 0.62f, 0.35f ), 0.08f, 0.32f, 0.08f, 0.05f );
        }
        cyl( enamel, Color{ 64, 120, 160, 255 }, 3.4f, 0.0f, 0.7f, 0.45f, 1.0f, 18 );
        cyl( metal, Brass, 3.4f, 1.0f, 0.7f, 0.48f, 0.08f, 18 );
        light( -1.0f, 2.3f, 1.2f, "soft", 3.0f, 4.0f );
        suns( 0.0f, 2.4f, 1.0f, 3.0f, 1.8f );
        for ( float x : { -2.0f, -1.0f, 1.0f, 2.0f, 3.4f } ) block( x, 0.6f, 0.6f );
    }
    else if ( name == "tm_model" )
    {
        // The mine in light: a round table, over it the survey's picture of the field: every crystal a standing
        // stroke, the shafts below in lines, one spot in it that should not be there.
        cyl( metal, Deep, 0.0f, 0.0f, 0.0f, 2.3f, 0.2f, 40 );
        cyl( enamel, Hullgrey, 0.0f, 0.2f, 0.0f, 2.55f, 0.55f, 40 );
        cyl( enamel, Color{ 24, 30, 54, 255 }, 0.0f, 0.75f, 0.0f, 2.4f, 0.04f, 40 );
        for ( float r : { 2.55f, 1.6f, 0.8f } )
            arc( metal, r > 2.0f ? Brass : Teal, 0.0f, 0.81f, 0.0f, r, 0.0f, 2.0f * PI, r > 2.0f ? 0.05f : 0.015f );
        for ( int i = 0; i < 70; ++i )
        {
            const float   a = i * 2.399f, q = 2.25f * sqrtf( ( i + 0.5f ) / 70.0f ),
                          h = 0.06f + 0.5f * rnd( 960 + i ) * rnd( 1000 + i );
            const Vector4 k = i % 5 == 0 ? Sun : Vector4{ 0.3f, 1.6f, 3.0f, 0.0f };
            glow( q * cosf( a ), 0.9f + h, q * sinf( a ), { 0.025f, h, 0.025f }, k );
        }
        for ( int i = 0; i < 12; ++i )
        {
            const float a = i * 0.5236f;
            for ( int k = 1; k < 8; ++k )
                glow( 0.29f * k * cosf( a ), 0.82f, 0.29f * k * sinf( a ), { 0.035f, 0.008f, 0.035f },
                      { 0.2f, 1.4f, 1.8f, 0.0f } );
        }
        column( 0.0f, 1.9f, 0.0f, 0.14f, 0.85f, Seed );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * 1.5708f + 0.785f, x = 3.3f * cosf( a ), z = 3.3f * sinf( a ) * 0.82f;
            const float spin = atan2f( -x, -z );
            soft( enamel, Deep, place( x, 0.5f, z, spin ), 0.55f, 0.5f, 0.24f, 0.07f );
            const Matrix top = place( x, 1.06f, z, spin, -0.5f );
            soft( enamel, Hullgrey, top, 0.6f, 0.03f, 0.3f, 0.015f );
            show( board( i ), top, 0.0f, 0.45f, 0.2f, 0.036f, true );
            block( x, z, 0.5f );
        }
        light( 0.0f, 2.2f, 0.0f, "teal", 5.5f, 5.0f );
        light( -3.0f, 2.4f, 2.0f, "fire", 2.6f, 4.5f );
        light( 3.0f, 2.4f, 2.0f, "cold", 3.0f, 4.5f );
        block( 0.0f, 0.0f, 2.4f );
    }
    else if ( name == "tm_console" )
    {
        // The survey's console wall, and the seed grown out of it: crystal through the screens, the desk split, the
        // cables taken up into it.
        soft( enamel, Deep, place( 0.0f, 1.4f, 0.18f ), 4.4f, 1.4f, 0.18f, 0.06f );
        for ( int i = 0; i < 7; ++i )
        {
            if ( i == 3 ) continue;
            const float x = -3.6f + i * 1.2f;
            soft( enamel, Hullgrey, place( x, 1.95f, 0.4f ), 0.55f, 0.4f, 0.05f, 0.03f );
            show( board( i + v ), place( x, 1.95f, 0.4f ), 0.0f, 0.46f, 0.3f, 0.056f, false );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Hullgrey, place( s * 2.45f, 0.5f, 0.95f ), 1.6f, 0.5f, 0.4f, 0.1f );
            const Matrix top = place( s * 2.45f, 1.08f, 1.05f, s * 0.08f, 0.22f );
            soft( enamel, Slate, top, 1.65f, 0.04f, 0.45f, 0.02f );
            show( board( s > 0 ? 1 : 3 ), top, s * 0.3f, 0.6f, 0.26f, 0.048f, true );
        }
        // The growth.
        ball( rock, Color{ 120, 170, 168, 255 }, 0.0f, 0.2f, 0.9f, { 1.1f, 0.5f, 0.7f }, 0.35f, 8 );
        crystal( 0.0f, 0.3f, 0.65f, 0.55f, 3.5f, Teal, 0.0f, 0.1f, true );
        const float spike[8][4] = { { -0.55f, 0.9f, -1.0f, 0.6f }, { 0.55f, 0.8f, 0.9f, 0.55f },
                                    { -1.0f, 1.0f, -1.45f, 1.0f }, { 1.05f, 0.9f, 1.3f, 0.9f },
                                    { -0.2f, 1.1f, -0.3f, 0.75f }, { 0.35f, 1.2f, 0.5f, 0.85f },
                                    { -1.7f, 0.9f, -0.8f, 1.2f },  { 1.8f, 0.9f, 0.7f, 1.25f } };
        for ( int i = 0; i < 8; ++i )
            crystal( spike[i][0], 0.3f + 0.12f * i, spike[i][1], 0.16f + 0.02f * ( i % 4 ), 1.0f + 0.2f * ( i % 5 ),
                     i % 2 ? ColorBrightness( Teal, 0.35f ) : Teal, spike[i][2], spike[i][3] );
        for ( int i = 0; i < 10; ++i )
        {
            const float x = -3.8f + i * 0.85f;
            pipe( enamel, i % 2 ? Black : Deep,
                  { { x, 0.4f, 0.4f },
                    { x * 0.8f, 0.05f, 1.55f + 0.2f * rnd( i ) },
                    { x * 0.25f, 0.2f, 1.4f },
                    { 0.0f, 0.6f, 1.2f } },
                  0.04f );
        }
        for ( int i = 0; i < 22; ++i )
            glow( -3.0f + 6.0f * rnd( 1040 + i ), 0.04f, 1.4f + 1.4f * rnd( 1070 + i ), { 0.035f, 0.006f, 0.035f },
                  Seed );
        light( 0.0f, 1.8f, 1.9f, "teal", 6.0f, 5.5f, 0.2f );
        light( -3.2f, 2.6f, 1.6f, "fire", 2.4f, 4.2f );
        light( 3.2f, 2.6f, 1.6f, "cold", 3.0f, 4.2f );
        for ( float x : { -3.4f, -2.0f, -0.6f, 0.6f, 2.0f, 3.4f } ) block( x, 0.75f, 0.85f );
    }
    else if ( name == "tm_relay" )
    {
        // The Collegium's relay post: a dish on its mast, the sealed cases that send, cables to the field.
        cyl( metal, Black, 0.0f, 0.0f, 0.9f, 1.6f, 0.15f, 28 );
        cyl( enamel, White, 0.0f, 0.15f, 0.9f, 0.4f, 2.3f, 16 );
        const Matrix dish = place( 0.0f, 3.0f, 1.0f, 0.0f, 0.7f );
        enamel.m_color = tone( enamel, White );
        enamel.lathe( dish, { { 0.15f, 0.0f }, { 1.0f, 0.22f }, { 1.75f, 0.62f }, { 1.82f, 0.7f } }, 32 );
        pipe( metal, Steel, { { 0.0f, 3.1f, 1.05f }, { 0.0f, 3.85f, 1.7f } }, 0.035f );
        glow( 0.0f, 3.85f, 1.7f, { 0.09f, 0.09f, 0.09f }, { 6.0f, 0.5f, 0.3f, 0.0f } );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = i < 3 ? -4.2f + i * 0.95f : 2.3f + ( i - 3 ) * 0.95f;
            soft( enamel, Color{ 44, 46, 56, 255 }, place( x, 0.85f, 0.4f ), 0.42f, 0.85f, 0.34f, 0.07f );
            for ( int k = 0; k < 5; ++k )
                glow( x - 0.2f + 0.1f * k, 1.35f, 0.76f, { 0.025f, 0.025f, 0.008f }, { 5.0f, 0.5f, 0.2f, 0.0f } );
            show( board( i ), place( x, 0.9f, 0.4f ), 0.0f, 0.3f, 0.2f, 0.346f, false );
            block( x, 0.4f, 0.5f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            cluster( s * 5.3f, 0.8f, 0.9f, 3.2f, s < 0 ? Amber4 : Teal, s < 0 ? Rose : Violet, s < 0 ? 1100 : 1200 );
            pipe( enamel, Black, { { s * 0.4f, 0.2f, 0.9f }, { s * 1.8f, 0.08f, 2.0f }, { s * 4.8f, 0.08f, 1.4f } },
                  0.09f );
            block( s * 5.3f, 0.8f, 0.9f );
        }
        light( 0.0f, 2.6f, 2.6f, "white", 3.0f, 6.0f );
        light( 0.0f, 3.9f, 1.7f, "red", 3.0f, 4.0f, 0.5f );
        suns( 0.0f, 2.6f, 1.0f, 5.0f, 3.0f );
        block( 0.0f, 0.9f, 1.4f );
    }
    // What fills the walls left: each section's own.
    else if ( name == "tm_tanks" )
    {
        for ( int i = 0; i < 2; ++i )
        {
            const float x = -0.45f + i * 0.9f;
            cyl( enamel, i ? Color{ 64, 120, 160, 255 } : Hullgrey, x, 0.1f, 0.45f, 0.36f, 0.9f, 16 );
            cyl( metal, Copper, x, 0.5f, 0.45f, 0.38f, 0.07f, 16 );
            cyl( metal, Deep, x, 1.0f, 0.45f, 0.14f, 0.12f, 10 );
        }
        pipe( metal, Copper, { { -0.45f, 1.15f, 0.45f }, { 0.0f, 1.4f, 0.45f }, { 0.45f, 1.15f, 0.45f } }, 0.04f );
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "tm_seedbed" )
    {
        soft( enamel, Hullgrey, place( 0.0f, 0.28f, 0.45f ), 0.95f, 0.24f, 0.34f, 0.06f );
        box( rock, Color{ 96, 66, 46, 255 }, place( 0.0f, 0.53f, 0.45f ), 0.86f, 0.03f, 0.27f );
        for ( int i = 0; i < 7; ++i )
            ball( enamel, Leaf, -0.72f + i * 0.24f, 0.66f, 0.45f, { 0.11f, 0.17f, 0.11f }, 0.5f, 5 );
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "tm_shards" )
    {
        const Color a = v % 3 == 0 ? Amber4 : ( v % 3 == 1 ? Teal : Violet ), b = v % 2 ? Rose : Pale;
        cluster( 0.0f, 0.55f, 0.62f, 1.3f + 0.8f * rnd( 5 ), a, b, 1300 + (int)( v % 50u ), 5 );
        shadow( 0.0f, 0.55f, 0.35f, 1.4f );
        block( 0.0f, 0.55f, 0.6f );
    }
    else if ( name == "tm_orebin" )
    {
        soft( enamel, Copper, place( 0.0f, 0.42f, 0.55f ), 0.85f, 0.38f, 0.45f, 0.08f );
        for ( float x : { -0.6f, 0.6f } ) drum( metal, Black, x, 0.18f, 1.02f, 0.18f, 0.1f );
        for ( int i = 0; i < 8; ++i )
            crystal( -0.6f + 0.17f * i, 0.66f, 0.5f + 0.2f * ( rnd( i ) - 0.5f ), 0.11f, 0.35f + 0.3f * rnd( 20 + i ),
                     i % 2 ? Teal : Violet, rnd( 40 + i ) * 6.28f, 0.5f );
        block( 0.0f, 0.55f, 0.75f );
    }
    else if ( name == "tm_drills" )
    {
        soft( enamel, Deep, place( 0.0f, 0.9f, 0.1f ), 0.95f, 0.75f, 0.06f, 0.02f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.66f + i * 0.44f;
            soft( enamel, i % 2 ? Signal : Amber4, place( x, 1.25f, 0.28f ), 0.13f, 0.17f, 0.14f, 0.05f );
            cyl( metal, Steel, x, 0.3f, 0.28f, 0.05f, 0.8f, 8 );
            cyl( metal, Iron, x, 0.3f, 0.28f, 0.085f, 0.18f, 8 );
        }
        soft( enamel, Hullgrey, place( 0.0f, 0.15f, 0.4f ), 0.95f, 0.14f, 0.3f, 0.04f );
        block( 0.0f, 0.35f, 0.8f );
    }
    else if ( name == "tm_cases" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = i == 2 ? -0.2f : -0.5f + i * 0.95f, y = i == 2 ? 0.75f : 0.24f;
            soft( enamel, i == 1 ? Amber4 : Hullgrey, place( x, y, 0.45f, i * 0.15f ), 0.42f, 0.24f, 0.3f, 0.07f );
            box( metal, Deep, place( x, y + 0.1f, 0.76f, i * 0.15f ), 0.3f, 0.015f, 0.008f );
        }
        tripod( 0.95f, 0.45f, 0.95f, 2.6f, false );
        block( 0.0f, 0.45f, 0.85f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

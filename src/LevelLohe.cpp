/**
 * @file LevelLohe.cpp
 * @brief   What the rooms of the sulphur moon Lohe are known by (sets/lohe.txt): the colony's heat lock, the water
 *          ration tap, the sick miners' dormitory with its drip stands, the canteen, the colony doctor's table, the
 *          sulphur vent with its yellow cone, the cutters' sledge, the lava crack with its bridge, the retort row, the
 *          casting wheel, the dose board, the Concordance's line, its white ward with the doctor's empty arms, the row
 *          of empty capsules and the Inspectorate's raid.
 * @details Built with a piece's frame (LevelPieces.h). The colony is patched ochre and rust under warm lamps; the
 *          Concordance's station is seamless, white and cold.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::lohe( const std::string &name, unsigned v )
{
    if ( name.rfind( "lo_", 0 ) != 0 ) return false;
    const Color   Ochre = { 186, 142, 62, 255 }, Rust = { 142, 76, 46, 255 }, Sulphur = { 238, 208, 52, 255 };
    const Color   Deep = { 204, 150, 30, 255 }, Cream = { 222, 214, 190, 255 }, White = { 236, 242, 246, 255 };
    const Color   Pale = { 192, 204, 214, 255 }, Crimson = { 186, 48, 36, 255 }, Blue = { 74, 128, 168, 255 };
    const Color   Crust = { 92, 70, 44, 255 }, Night = { 26, 26, 30, 255 }, Silver = { 164, 172, 180, 255 };
    const Color   Sheet = { 214, 218, 206, 255 }, Wool = { 138, 62, 50, 255 }, Moss = { 88, 118, 92, 255 };
    const Color   Brass = { 188, 148, 82, 255 };
    const Vector4 Warm = { 4.6f, 2.4f, 0.7f, 0.0f }, Molten = { 6.0f, 1.8f, 0.2f, 0.0f },
                  Yolk = { 4.4f, 3.4f, 0.4f, 0.0f }, Clean = { 2.6f, 3.6f, 4.4f, 0.0f },
                  Water = { 0.5f, 2.4f, 3.6f, 0.0f }, Alarm = { 5.2f, 0.3f, 0.12f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    (void)v;

    // A yellow and black (or red and white) striped strip on the floor or along an edge.
    auto stripes = [&]( float x0, float x1, float y, float z, float hz, Color a, Color b )
    {
        const int   n = std::max( 2, (int)( ( x1 - x0 ) / 0.34f ) );
        const float w = ( x1 - x0 ) / n;
        for ( int i = 0; i < n; ++i )
            box( enamel, i % 2 ? b : a, place( x0 + ( i + 0.5f ) * w, y, z ), w * 0.5f, 0.012f, hz );
    };
    // A heap of sulphur: a few faceted lumps.
    auto heap = [&]( float x, float z, float r, unsigned k )
    {
        for ( int i = 0; i < 7; ++i )
        {
            const float a = 6.28f * rnd( k + i ), q = r * ( i == 0 ? 0.0f : 0.45f + 0.5f * rnd( k + i + 9 ) );
            ball( enamel, i % 3 == 2 ? Deep : Sulphur, x + q * cosf( a ), r * ( i == 0 ? 0.35f : 0.18f ),
                  z + q * sinf( a ), { r * 0.55f, r * ( i == 0 ? 0.6f : 0.34f ), r * 0.5f }, 0.45f, 6 );
        }
    };
    // Black basalt, broken.
    auto rock = [&]( float x, float y, float z, Vector3 r ) { ball( enamel, Crust, x, y, z, r, 0.45f, 6 ); };
    // A drip stand with its bag, its line to (tx, ty, tz).
    auto drip = [&]( float x, float z, float tx, float ty, float tz )
    {
        cyl( metal, Night, x, 0.0f, z, 0.2f, 0.05f, 12 );
        pipe( metal, Silver, { { x, 0.0f, z }, { x, 1.95f, z } }, 0.03f );
        rod( metal, Silver, x, 1.95f, z, 0.022f, 0.36f, 8 );
        soft( enamel, { 180, 222, 214, 255 }, place( x + 0.15f, 1.7f, z ), 0.1f, 0.19f, 0.05f, 0.04f );
        pipe( metal, Sheet, { { x + 0.15f, 1.5f, z }, { ( x + tx ) * 0.5f, 0.85f, ( z + tz ) * 0.5f }, { tx, ty, tz } },
              0.012f );
    };
    // A water canister.
    auto can = [&]( float x, float z, Color k )
    {
        soft( enamel, k, place( x, 0.24f, z, 0.3f * ( x - (int)x ) ), 0.14f, 0.24f, 0.19f, 0.06f );
        box( metal, Night, place( x, 0.52f, z ), 0.07f, 0.025f, 0.03f );
    };
    // A patched plate wall of the colony from x0 to x1, ribs before it.
    auto shield = [&]( float x0, float x1, float z, float high )
    {
        const int   n = std::max( 1, (int)( ( x1 - x0 ) / 1.3f ) );
        const float w = ( x1 - x0 ) / n;
        for ( int i = 0; i < n; ++i )
        {
            const float x = x0 + ( i + 0.5f ) * w, h = high * ( 0.9f + 0.14f * rnd( i + 200 ) );
            soft( enamel, i % 3 == 0 ? Ochre : ( i % 3 == 1 ? Rust : Deep ), place( x, h * 0.5f, z ), w * 0.49f,
                  h * 0.5f, 0.14f, 0.06f );
            for ( float y : { 0.35f, h - 0.3f } )
                for ( float s : { -0.35f, 0.35f } )
                    ball( metal, Silver, x + s * w, y, z + 0.16f, { 0.05f, 0.05f, 0.03f } );
        }
        for ( int i = 0; i <= n; ++i )
            soft( metal, Night, place( x0 + i * w, high * 0.55f, z + 0.14f ), 0.08f, high * 0.55f, 0.14f, 0.04f );
    };

    m_painted = true;
    if ( name == "lo_lock" )
    {
        // The heat lock: a round pressure door two men high in a shielded dome face, hazard ring round it, cooling
        // nozzles that blow mist, radiator fins on both flanks, the warning lamps over it.
        shield( -4.4f, 4.4f, 0.15f, 3.0f );
        drum( metal, Night, 0.0f, 1.85f, 0.3f, 2.15f, 0.45f, 0.0f, 40 );
        drum( enamel, Ochre, 0.0f, 1.85f, 0.55f, 1.95f, 0.2f, 0.0f, 40 );
        for ( int i = 0; i < 20; ++i )
        {
            const float a = 2.0f * PI * i / 20.0f;
            box( enamel, i % 2 ? Night : Sulphur, by( place( 0.0f, 1.85f, 0.78f ), 0, 0, 0, a ), 0.001f, 0.001f,
                 0.001f );
            soft( enamel, i % 2 ? Night : Sulphur, place( 1.78f * cosf( a ), 1.85f + 1.78f * sinf( a ), 0.76f ), 0.2f,
                  0.2f, 0.07f, 0.06f );
        }
        drum( metal, Silver, 0.0f, 1.85f, 0.82f, 1.45f, 0.18f, 0.0f, 40 );
        drum( enamel, Rust, 0.0f, 1.85f, 0.93f, 1.2f, 0.12f, 0.0f, 40 );
        for ( int i = 0; i < 3; ++i )
            box( metal, Night, by( place( 0.0f, 1.85f, 1.02f ), 0, 0, 0, i * PI / 3.0f ), 1.15f, 0.08f, 0.05f );
        wheel( Silver, 0.0f, 1.85f, 1.2f, 0.55f );
        glow( 0.0f, 2.62f, 1.04f, { 0.42f, 0.1f, 0.01f }, Warm );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int i = 0; i < 6; ++i )
                soft( metal, i % 2 ? Silver : Iron, place( s * ( 2.75f + i * 0.26f ), 1.3f, 0.75f ), 0.06f, 1.25f,
                      0.45f, 0.02f );
            rod( metal, Blue, s * 3.4f, 2.75f, 0.75f, 0.14f, 1.9f, 14 );
            pipe( metal, Blue, { { s * 2.55f, 2.75f, 0.8f }, { s * 2.05f, 3.35f, 1.1f }, { s * 1.2f, 3.45f, 1.5f } },
                  0.09f );
            for ( int i = 0; i < 6; ++i )
                ball( enamel, White, s * ( 1.2f + 0.16f * rnd( i ) ), 3.2f - i * 0.34f, 1.6f + 0.1f * i,
                      { 0.12f + i * 0.05f, 0.1f, 0.12f + i * 0.05f }, 0.6f, 6 );
            glow( s * 2.45f, 3.3f, 0.45f, { 0.16f, 0.12f, 0.1f }, Alarm );
            pipe( metal, Silver, { { s * 1.7f, 0.0f, 2.4f }, { s * 1.7f, 1.0f, 2.4f } }, 0.06f );
            glow( s * 1.7f, 1.08f, 2.4f, { 0.09f, 0.07f, 0.09f }, Warm );
        }
        soft( metal, Iron, place( 0.0f, 0.05f, 1.7f ), 1.5f, 0.05f, 0.95f, 0.02f );
        stripes( -1.6f, 1.6f, 0.11f, 2.55f, 0.14f, Sulphur, Night );
        light( 0.0f, 3.2f, 2.4f, "soft", 4.6f, 5.0f );
        light( -3.2f, 2.6f, 2.2f, "cold", 3.0f, 3.8f );
        light( 3.2f, 2.6f, 2.2f, "red", 2.6f, 3.6f );
        for ( float x = -3.8f; x <= 3.9f; x += 1.27f ) block( x, 0.6f, 0.75f );
    }
    else if ( name == "lo_tap" )
    {
        // The water ration: a great tank lying on its saddles, one tap with its ration clock, the queue rails before
        // it and everybody's canisters standing in line.
        for ( float x : { -2.3f, 0.2f } )
        {
            soft( enamel, Crust, place( x, 0.45f, 1.0f ), 0.3f, 0.45f, 0.85f, 0.1f );
            hoop( metal, Night, x, 1.7f, 1.95f, 0.0f, 0.0f, 1.0f, 0.01f );
        }
        rod( enamel, Cream, -1.05f, 1.75f, 1.0f, 1.15f, 4.4f, 28 );
        for ( float x : { -3.35f, 1.25f } ) ball( enamel, Cream, x, 1.75f, 1.0f, { 0.45f, 1.13f, 1.13f }, 0.0f, 16 );
        for ( float x : { -2.4f, -1.05f, 0.3f } ) rod( metal, Blue, x, 1.75f, 1.0f, 1.19f, 0.16f, 28 );
        glow( -1.05f, 1.75f, 2.17f, { 0.75f, 0.12f, 0.01f }, Water );
        for ( int i = 0; i < 7; ++i )
            box( metal, Night, place( -1.65f + i * 0.2f, 1.75f, 2.19f ), 0.012f, 0.14f, 0.008f );
        // The manifold and the one tap.
        pipe( metal, Brass,
              { { 1.4f, 1.75f, 1.0f }, { 2.3f, 1.75f, 1.0f }, { 2.3f, 1.2f, 1.7f }, { 2.3f, 0.85f, 1.9f } }, 0.11f );
        wheel( Crimson, 2.3f, 1.85f, 1.3f, 0.3f );
        soft( enamel, Ochre, place( 3.35f, 1.0f, 1.0f ), 0.55f, 1.0f, 0.35f, 0.08f );
        show( "lo_water", place( 3.35f, 1.4f, 1.0f ), 0.0f, 0.46f, 0.36f, 0.37f, false );
        gauge( 3.35f, 0.7f, 1.37f, 0.2f, -0.6f, true );
        cyl( metal, Silver, 2.3f, 0.0f, 2.05f, 0.42f, 0.2f, 20 );
        glow( 2.3f, 0.21f, 2.05f, { 0.24f, 0.005f, 0.24f }, Water );
        can( 2.3f, 2.05f, Blue );
        // The queue: rails in a zig and the canisters waiting.
        for ( float z : { 2.7f, 3.7f } )
        {
            for ( float x = -3.2f; x <= 1.3f; x += 1.5f )
                pipe( metal, Silver, { { x, 0.0f, z }, { x, 0.9f, z } }, 0.045f );
            rod( metal, Sulphur, -0.95f, 0.9f, z, 0.05f, 4.5f, 10 );
        }
        for ( int i = 0; i < 9; ++i )
            can( -2.9f + i * 0.5f, 3.2f + 0.08f * ( i % 2 ), i % 3 == 0 ? Blue : ( i % 3 == 1 ? Ochre : Cream ) );
        stripes( 1.5f, 3.1f, 0.012f, 2.75f, 0.12f, Sulphur, Night );
        light( -1.0f, 3.1f, 2.4f, "soft", 6.5f, 6.5f );
        light( 0.0f, 3.4f, 5.0f, "soft", 4.0f, 7.0f );
        light( 2.3f, 1.6f, 2.6f, "teal", 3.4f, 3.6f );
        for ( float x = -3.0f; x <= 1.0f; x += 1.3f ) block( x, 1.0f, 1.05f );
        block( 3.35f, 1.0f, 0.6f );
        for ( float x = -2.6f; x <= 1.0f; x += 1.2f ) block( x, 3.2f, 0.45f );
    }
    else if ( name == "lo_dorm" )
    {
        // The sick ward of the colony: four cots head to the wall, each with its drip stand, somebody in two of them;
        // curtains on a rail between, a monitor over every head.
        shield( -4.4f, 4.4f, 0.1f, 2.3f );
        rod( metal, Silver, 0.0f, 2.5f, 1.5f, 0.035f, 8.8f, 8 );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -3.15f + i * 2.1f;
            soft( metal, Iron, place( x, 0.32f, 1.45f ), 0.55f, 0.07f, 1.12f, 0.03f );
            for ( float sx : { -0.45f, 0.45f } )
                for ( float sz : { 0.45f, 2.45f } )
                    box( metal, Night, place( x + sx, 0.13f, sz ), 0.05f, 0.13f, 0.05f );
            soft( cloth, Sheet, place( x, 0.5f, 1.45f ), 0.5f, 0.12f, 1.06f, 0.09f );
            soft( cloth, White, place( x, 0.68f, 0.68f ), 0.34f, 0.09f, 0.24f, 0.08f );
            soft( cloth, i % 2 ? Moss : Wool, place( x, 0.64f, 1.88f, 0.05f * ( i - 1 ) ), 0.54f, 0.08f, 0.62f, 0.06f );
            if ( i == 0 || i == 2 )
            {
                soft( cloth, i ? Moss : Wool, place( x, 0.78f, 1.6f ), 0.3f, 0.13f, 0.8f, 0.13f );
                ball( enamel, { 214, 176, 130, 255 }, x, 0.88f, 0.7f, { 0.2f, 0.17f, 0.2f } );
            }
            drip( x + 0.78f, 0.75f, x + 0.3f, 0.72f, 1.3f );
            soft( enamel, Night, place( x, 1.75f, 0.33f ), 0.4f, 0.28f, 0.06f, 0.04f );
            show( "lo_pulse", place( x, 1.75f, 0.33f ), 0.0f, 0.34f, 0.22f, 0.07f, false );
            if ( i < 3 )
                for ( int k = 0; k < 4; ++k )
                    soft( cloth, k % 2 ? Cream : Sheet,
                          place( x + 1.05f + 0.04f * ( k % 2 ), 1.65f, 0.55f + k * 0.26f ), 0.035f, 0.82f, 0.14f,
                          0.03f );
            block( x, 1.0f, 0.6f );
            block( x, 1.95f, 0.6f );
        }
        light( -2.1f, 2.6f, 2.7f, "soft", 4.6f, 4.8f );
        light( 2.1f, 2.6f, 2.7f, "soft", 4.6f, 4.8f );
        light( 0.0f, 1.9f, 0.8f, "amber", 2.6f, 3.2f );
    }
    else if ( name == "lo_canteen" )
    {
        // The canteen: the counter with two great kettles under a hood, and before it two long tables with benches,
        // bowls and a water jug rationed.
        soft( enamel, Rust, place( 0.0f, 0.55f, 0.85f ), 3.3f, 0.55f, 0.42f, 0.08f );
        soft( metal, Silver, place( 0.0f, 1.13f, 0.88f ), 3.4f, 0.05f, 0.5f, 0.02f );
        for ( float x : { -2.0f, -0.5f } )
        {
            lathe( metal, Silver, x, 1.18f, 0.8f,
                   { { 0.42f, 0.0f }, { 0.55f, 0.18f }, { 0.55f, 0.62f }, { 0.58f, 0.68f } } );
            cyl( enamel, Deep, x, 1.76f, 0.8f, 0.5f, 0.05f, 24 );
            for ( int i = 0; i < 4; ++i )
                ball( enamel, White, x + 0.1f * rnd( i ), 2.0f + i * 0.2f, 0.8f,
                      { 0.1f + i * 0.04f, 0.1f, 0.1f + i * 0.04f }, 0.6f, 6 );
        }
        for ( int i = 0; i < 9; ++i )
            cyl( enamel, Cream, 0.6f + i * 0.28f, 1.18f, 0.95f + 0.06f * ( i % 2 ), 0.11f, 0.09f, 10 );
        soft( metal, Night, place( -1.25f, 2.85f, 0.7f ), 1.65f, 0.3f, 0.6f, 0.12f );
        box( metal, Iron, place( -1.25f, 3.4f, 0.45f ), 0.3f, 0.45f, 0.25f );
        glow( -1.25f, 2.54f, 0.8f, { 1.3f, 0.02f, 0.3f }, Warm );
        soft( enamel, Night, place( 2.1f, 2.1f, 0.35f ), 1.1f, 0.55f, 0.07f, 0.05f );
        show( "lo_water", place( 2.1f, 2.1f, 0.35f ), 0.0f, 0.9f, 0.45f, 0.08f, false );
        for ( float x : { -1.85f, 1.85f } )
        {
            soft( enamel, Ochre, place( x, 0.78f, 2.65f ), 1.45f, 0.06f, 0.5f, 0.03f );
            for ( float s : { -1.15f, 1.15f } ) box( metal, Night, place( x + s, 0.37f, 2.65f ), 0.07f, 0.37f, 0.36f );
            for ( float z : { 1.85f, 3.45f } )
            {
                soft( enamel, Moss, place( x, 0.45f, z ), 1.4f, 0.06f, 0.18f, 0.04f );
                for ( float s : { -1.1f, 1.1f } ) box( metal, Night, place( x + s, 0.2f, z ), 0.06f, 0.2f, 0.12f );
            }
            for ( int i = 0; i < 5; ++i )
                cyl( enamel, Cream, x - 1.1f + i * 0.52f, 0.84f, 2.65f + ( i % 2 ? 0.22f : -0.2f ), 0.13f, 0.09f, 10 );
            cyl( enamel, Blue, x + 0.2f, 0.84f, 2.65f, 0.11f, 0.34f, 12 );
            someone( cloth, x < 0 ? Moss : Wool, { 214, 176, 130, 255 }, x - 0.55f, 0.5f, 3.45f, PI, true );
            block( x - 0.9f, 2.65f, 0.6f );
            block( x + 0.9f, 2.65f, 0.6f );
        }
        light( -1.25f, 2.4f, 1.8f, "amber", 4.8f, 4.6f );
        light( 1.8f, 3.0f, 2.8f, "soft", 4.4f, 5.0f );
        for ( float x = -2.8f; x <= 2.9f; x += 1.4f ) block( x, 0.85f, 0.75f );
    }
    else if ( name == "lo_doctor" )
    {
        // The colony doctor's night table: an operating couch that was a kitchen table, her lamp on its arm, the
        // smuggled cold boxes with the Concordance's blue mark, the board with tonight's three names.
        shield( -3.4f, 3.4f, 0.1f, 2.5f );
        soft( enamel, Cream, place( -0.4f, 0.82f, 1.8f ), 1.35f, 0.07f, 0.6f, 0.04f );
        for ( float sx : { -1.6f, 0.8f } )
            for ( float sz : { 1.35f, 2.25f } ) box( metal, Iron, place( sx, 0.38f, sz ), 0.07f, 0.38f, 0.07f );
        soft( cloth, Sheet, place( -0.4f, 0.93f, 1.8f ), 1.25f, 0.05f, 0.52f, 0.04f );
        soft( cloth, White, place( -1.4f, 1.04f, 1.8f ), 0.24f, 0.09f, 0.34f, 0.08f );
        pipe( metal, Silver, { { 1.3f, 0.0f, 1.0f }, { 1.3f, 2.35f, 1.0f }, { -0.1f, 2.6f, 1.7f } }, 0.06f );
        lathe( enamel, Moss, -0.1f, 2.25f, 1.7f, { { 0.55f, 0.0f }, { 0.42f, 0.22f }, { 0.12f, 0.38f } }, 20 );
        glow( -0.1f, 2.27f, 1.7f, { 0.36f, 0.01f, 0.36f }, Warm );
        drip( -2.0f, 1.3f, -1.0f, 1.0f, 1.75f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = 2.0f + ( i % 3 ) * 0.62f, y = 0.27f + ( i / 3 ) * 0.55f, z = 0.75f + ( i % 2 ) * 0.1f;
            soft( enamel, White, place( x, y, z ), 0.29f, 0.26f, 0.34f, 0.07f );
            box( enamel, Blue, place( x, y, z + 0.35f ), 0.16f, 0.05f, 0.006f );
            box( enamel, Blue, place( x, y, z + 0.35f ), 0.05f, 0.16f, 0.006f );
        }
        soft( enamel, Night, place( -2.55f, 1.7f, 0.32f ), 0.7f, 0.55f, 0.07f, 0.05f );
        show( "lo_names", place( -2.55f, 1.7f, 0.32f ), 0.0f, 0.62f, 0.47f, 0.08f, false );
        // Her tray of instruments on a stool.
        cyl( metal, Silver, 1.0f, 0.0f, 2.75f, 0.28f, 0.62f, 16 );
        for ( int i = 0; i < 4; ++i )
            box( metal, Night, place( 0.85f + i * 0.1f, 0.65f, 2.75f, 0.2f * i ), 0.02f, 0.012f, 0.16f );
        light( -0.3f, 2.1f, 2.1f, "soft", 5.0f, 4.0f );
        light( 2.6f, 2.0f, 1.8f, "cold", 2.4f, 3.0f );
        block( -1.0f, 1.8f, 0.65f );
        block( 0.2f, 1.8f, 0.65f );
        block( 2.6f, 0.8f, 0.9f );
        for ( float x = -2.6f; x <= 1.0f; x += 1.2f ) block( x, 0.35f, 0.6f );
    }
    else if ( name == "lo_vent" )
    {
        // The vent: a cone of crusted sulphur higher than a house's storey, its throat burning, runnels down its
        // flanks, gas standing over it, black rock round the foot.
        lathe( enamel, Deep, 0.0f, 0.0f, 2.2f,
               { { 3.1f, 0.0f },
                 { 2.5f, 0.45f },
                 { 1.9f, 1.1f },
                 { 1.25f, 2.0f },
                 { 0.95f, 2.9f },
                 { 1.15f, 3.15f },
                 { 0.75f, 3.1f },
                 { 0.55f, 2.7f } },
               28 );
        for ( int i = 0; i < 26; ++i )
        {
            const float a = 6.28f * rnd( i ), t = rnd( i + 40 );
            const float r = 2.9f - 1.9f * t, y = 0.15f + 2.5f * t;
            ball( enamel, i % 3 == 0 ? Cream : ( i % 3 == 1 ? Sulphur : Ochre ), r * cosf( a ), y, 2.2f + r * sinf( a ),
                  { 0.42f, 0.24f, 0.4f }, 0.5f, 6 );
        }
        glow( 0.0f, 2.95f, 2.2f, { 0.55f, 0.03f, 0.55f }, Molten );
        for ( int k = 0; k < 3; ++k )
        {
            const float a = 0.7f + k * 0.85f;
            pipe( enamel, { 255, 120, 24, 255 },
                  { { 0.9f * cosf( a ), 3.0f, 2.2f + 0.9f * sinf( a ) },
                    { 1.6f * cosf( a + 0.1f ), 1.7f, 2.2f + 1.6f * sinf( a + 0.1f ) },
                    { 2.4f * cosf( a - 0.05f ), 0.75f, 2.2f + 2.4f * sinf( a - 0.05f ) },
                    { 3.2f * cosf( a ), 0.08f, 2.2f + 3.2f * sinf( a ) } },
                  0.09f );
            glow( 3.2f * cosf( a ), 0.04f, 2.2f + 3.2f * sinf( a ), { 0.4f, 0.01f, 0.34f }, Molten );
        }
        for ( int i = 0; i < 8; ++i )
            ball( enamel, i % 2 ? Cream : Sulphur, 0.5f * ( rnd( i + 7 ) - 0.5f ) + i * 0.12f, 3.4f + i * 0.33f,
                  2.2f - i * 0.18f, { 0.3f + i * 0.09f, 0.24f + i * 0.05f, 0.3f + i * 0.09f }, 0.6f, 7 );
        for ( int i = 0; i < 11; ++i )
        {
            const float a = 2.0f * PI * i / 11.0f;
            rock( 3.45f * cosf( a ), 0.18f, 2.2f + 2.6f * sinf( a ) * ( sinf( a ) > 0 ? 0.95f : 0.8f ),
                  { 0.4f + 0.2f * rnd( i ), 0.3f + 0.3f * rnd( i + 3 ), 0.38f } );
        }
        heap( -3.9f, 3.2f, 0.7f, 5 );
        heap( 4.0f, 1.2f, 0.9f, 25 );
        light( 0.0f, 4.0f, 2.6f, "fire", 6.0f, 6.5f, 0.3f );
        light( -3.2f, 2.0f, 3.6f, "key", 3.4f, 4.6f );
        light( 3.2f, 2.0f, 3.6f, "key", 3.4f, 4.6f );
        block( 0.0f, 2.2f, 2.6f );
        block( 4.0f, 1.2f, 0.8f );
        block( -3.9f, 3.2f, 0.6f );
    }
    else if ( name == "lo_sledge" )
    {
        // The cutters' sledge: a long sled on steel runners loaded with cut sulphur blocks, the towing winch ahead,
        // the block saw on its arm behind.
        for ( float z : { 1.1f, 2.9f } )
        {
            soft( metal, Silver, place( -0.3f, 0.16f, z ), 3.4f, 0.08f, 0.14f, 0.04f );
            pipe( metal, Silver, { { 3.0f, 0.16f, z }, { 3.7f, 0.35f, z }, { 3.85f, 0.8f, z } }, 0.1f );
            for ( float x = -3.0f; x <= 2.5f; x += 1.35f ) box( metal, Night, place( x, 0.4f, z ), 0.08f, 0.2f, 0.08f );
        }
        soft( enamel, Rust, place( -0.3f, 0.66f, 2.0f ), 3.45f, 0.1f, 1.12f, 0.04f );
        for ( float z : { 0.9f, 3.1f } )
            for ( float x = -3.6f; x <= 3.0f; x += 1.3f ) box( metal, Iron, place( x, 1.05f, z ), 0.06f, 0.34f, 0.06f );
        for ( int i = 0; i < 17; ++i )
        {
            const int   row = i < 10 ? 0 : 1, k = i < 10 ? i : i - 10;
            const float x = -3.2f + ( row ? k * 0.78f + 0.4f : ( k % 5 ) * 1.0f ),
                        z = row ? 2.0f + 0.1f * ( k % 2 ) : ( k < 5 ? 1.45f : 2.55f ), y = row ? 1.58f : 1.07f;
            soft( enamel, ( i % 3 ) ? Sulphur : Deep, place( x, y, z, 0.14f * ( rnd( i ) - 0.5f ) ),
                  row ? 0.36f : 0.45f, 0.27f, 0.48f, 0.06f );
        }
        // The saw: an arm with its toothed disc.
        soft( enamel, Ochre, place( -4.3f, 0.55f, 2.0f ), 0.55f, 0.45f, 0.6f, 0.12f );
        pipe( metal, Iron, { { -4.3f, 0.9f, 2.0f }, { -4.55f, 2.2f, 2.4f }, { -3.8f, 2.5f, 3.3f } }, 0.11f );
        drum( metal, Silver, -3.8f, 2.0f, 3.45f, 0.78f, 0.07f, 0.0f, 24 );
        for ( int i = 0; i < 16; ++i )
        {
            const float a = 2.0f * PI * i / 16.0f;
            box( metal, Night, by( place( -3.8f + 0.83f * cosf( a ), 2.0f + 0.83f * sinf( a ), 3.45f ), 0, 0, 0, a ),
                 0.1f, 0.04f, 0.03f );
        }
        drum( enamel, Crimson, -3.8f, 2.0f, 3.5f, 0.2f, 0.1f );
        drum( metal, Night, 4.35f, 0.75f, 2.0f, 0.55f, 0.9f, PI * 0.5f );
        soft( enamel, Ochre, place( 4.4f, 0.25f, 2.0f ), 0.4f, 0.25f, 0.65f, 0.08f );
        pipe( metal, Night, { { 4.3f, 0.95f, 2.0f }, { 3.7f, 0.55f, 1.6f }, { 3.0f, 0.72f, 1.5f } }, 0.035f );
        for ( float x : { -2.4f, 1.8f } )
        {
            pipe( metal, Night, { { x, 0.7f, 0.95f }, { x, 2.7f, 0.95f } }, 0.05f );
            glow( x, 2.8f, 0.95f, { 0.14f, 0.11f, 0.14f }, Warm );
            light( x, 2.9f, 2.2f, "amber", 3.8f, 4.4f );
        }
        heap( 3.0f, 3.9f, 0.55f, 60 );
        heap( -1.5f, 4.0f, 0.45f, 80 );
        light( 0.0f, 3.0f, 3.4f, "key", 3.0f, 4.6f );
        for ( float x = -3.6f; x <= 4.4f; x += 1.3f ) block( x, 2.0f, 1.0f );
    }
    else if ( name == "lo_crack" )
    {
        // The crack: lava running open across the ground between lips of black rock, a railed steel bridge over it,
        // the gauge post that warns of it.
        float prev = 1.6f;
        for ( int i = 0; i < 20; ++i )
        {
            const float x = -4.75f + i * 0.5f, z = 1.7f + 0.45f * sinf( i * 0.9f ) + 0.2f * ( rnd( i ) - 0.5f ),
                        w = 0.55f + 0.3f * rnd( i + 30 ) - ( i < 2 || i > 17 ? 0.25f : 0.0f );
            glow( x, 0.02f, ( z + prev ) * 0.5f, { 0.27f, 0.012f, w }, i % 3 == 0 ? Yolk : Molten );
            box( enamel, { 255, 96, 16, 255 }, place( x, 0.006f, z ), 0.28f, 0.006f, w + 0.1f );
            for ( float s : { -1.0f, 1.0f } )
                rock( x, 0.1f, z + s * ( w + 0.3f ), { 0.36f, 0.24f + 0.2f * rnd( i + 50 + ( s > 0 ) ), 0.3f } );
            if ( i % 4 == 1 ) rock( x + 0.1f, 0.05f, z + 0.2f, { 0.16f, 0.09f, 0.14f } );
            prev = z;
        }
        // The bridge.
        soft( metal, Silver, place( 0.6f, 0.34f, 1.85f ), 0.95f, 0.07f, 1.75f, 0.03f );
        for ( int i = -5; i <= 5; ++i )
            box( metal, Night, place( 0.6f, 0.42f, 1.85f + i * 0.3f ), 0.88f, 0.012f, 0.04f );
        for ( float s : { -0.95f, 0.95f } )
        {
            for ( float z : { 0.2f, 1.3f, 2.4f, 3.5f } )
                pipe( metal, Sulphur, { { 0.6f + s, 0.3f, z }, { 0.6f + s, 1.35f, z } }, 0.055f );
            pipe( metal, Sulphur, { { 0.6f + s, 1.35f, 0.2f }, { 0.6f + s, 1.35f, 3.5f } }, 0.065f );
        }
        for ( float z : { 0.1f, 3.6f } ) stripes( -0.35f, 1.55f, 0.012f, z, 0.14f, Sulphur, Night );
        pipe( metal, Silver, { { -2.4f, 0.0f, 3.5f }, { -2.4f, 1.9f, 3.5f } }, 0.08f );
        soft( enamel, Cream, place( -2.4f, 2.2f, 3.5f ), 0.42f, 0.34f, 0.12f, 0.06f );
        gauge( -2.4f, 2.2f, 3.65f, 0.28f, 0.75f, true );
        glow( -2.4f, 2.66f, 3.5f, { 0.14f, 0.1f, 0.1f }, Alarm );
        heap( 3.6f, 3.6f, 0.7f, 90 );
        for ( int i = 0; i < 6; ++i )
            ball( enamel, Cream, -3.0f + i * 1.3f, 1.1f + 0.5f * rnd( i + 3 ), 1.5f + 0.4f * rnd( i + 4 ),
                  { 0.22f, 0.16f, 0.22f }, 0.7f, 6 );
        light( -2.6f, 1.3f, 1.8f, "fire", 5.0f, 4.6f, 0.3f );
        light( 2.8f, 1.3f, 1.8f, "fire", 5.0f, 4.6f, 0.25f );
        light( 0.6f, 3.0f, 2.8f, "key", 3.6f, 4.6f );
        for ( float x : { -4.2f, -2.9f, -1.6f, 2.6f, 3.9f } ) block( x, 1.75f, 0.75f );
    }
    else if ( name == "lo_retorts" )
    {
        // The retort row: three great lying kettles bricked into their firing beds, mouths glowing, necks up into one
        // collecting main, the receivers catching yellow.
        soft( enamel, Crust, place( 0.0f, 0.4f, 1.1f ), 4.5f, 0.4f, 1.05f, 0.1f );
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.0f + k * 3.0f;
            drum( enamel, k == 1 ? Rust : Ochre, x, 1.75f, 1.05f, 1.12f, 1.9f, 0.0f, 32 );
            for ( float z : { 0.3f, 1.8f } ) drum( metal, Night, x, 1.75f, z, 1.17f, 0.14f, 0.0f, 32 );
            drum( metal, Night, x, 1.75f, 2.05f, 0.7f, 0.16f );
            glow( x, 1.75f, 2.15f, { 0.42f, 0.42f, 0.02f }, Molten );
            for ( float s : { -0.22f, 0.0f, 0.22f } )
                box( metal, Night, place( x + s, 1.75f, 2.19f ), 0.035f, 0.5f, 0.02f );
            glow( x, 0.3f, 2.17f, { 0.8f, 0.12f, 0.02f }, Molten );
            pipe( metal, Silver, { { x, 2.8f, 1.0f }, { x, 3.45f, 0.8f }, { x, 3.5f, 0.45f } }, 0.2f );
            cyl( enamel, Cream, x + 1.45f, 0.0f, 2.65f, 0.36f, 0.55f, 16 );
            cyl( enamel, Sulphur, x + 1.45f, 0.55f, 2.65f, 0.31f, 0.04f, 16 );
            pipe( metal, Brass, { { x + 0.8f, 2.4f, 1.9f }, { x + 1.45f, 2.0f, 2.4f }, { x + 1.45f, 0.8f, 2.65f } },
                  0.07f );
            light( x, 1.4f, 2.8f, "fire", 4.2f, 3.6f, 0.25f );
            block( x, 1.1f, 1.35f );
            block( x + 1.45f, 2.65f, 0.4f );
        }
        rod( metal, Iron, 0.0f, 3.55f, 0.45f, 0.26f, 9.2f, 18 );
        for ( float x : { -4.4f, -1.5f, 1.5f, 4.4f } ) box( metal, Night, place( x, 1.8f, 0.2f ), 0.1f, 1.8f, 0.1f );
        light( 0.0f, 3.6f, 3.0f, "soft", 3.6f, 5.6f );
    }
    else if ( name == "lo_wheel" )
    {
        // The casting wheel: a flat wheel five metres across with its moulds round the rim, yellow bars setting in
        // them, the launder that pours from the melt tank.
        cyl( metal, Night, 0.0f, 0.0f, 2.7f, 0.7f, 0.5f, 24 );
        cyl( enamel, Iron, 0.0f, 0.5f, 2.7f, 2.55f, 0.2f, 48 );
        arc( metal, Sulphur, 0.0f, 0.72f, 2.7f, 2.56f, 0.0f, 2.0f * PI, 0.07f );
        for ( int i = 0; i < 14; ++i )
        {
            const float a = 2.0f * PI * i / 14.0f, x = 1.92f * cosf( a ), z = 2.7f + 1.92f * sinf( a ), spin = -a;
            soft( metal, Night, place( x, 0.76f, z, spin ), 0.48f, 0.08f, 0.27f, 0.03f );
            if ( i == 3 )
                glow( x, 0.86f, z, { 0.24f, 0.02f, 0.24f }, Molten );
            else
                soft( enamel, i % 4 == 0 ? Deep : Sulphur, place( x, 0.87f, z, spin ), 0.4f, 0.07f, 0.19f, 0.04f );
        }
        cyl( enamel, Rust, 0.0f, 0.7f, 2.7f, 0.6f, 0.45f, 24 );
        wheel( Sulphur, 0.0f, 1.3f, 3.0f, 0.34f );
        // The melt tank behind and its launder to the rim.
        cyl( enamel, Ochre, -2.7f, 0.0f, 0.6f, 0.95f, 2.4f, 28 );
        for ( float y : { 0.4f, 1.3f, 2.2f } ) cyl( metal, Silver, -2.7f, y, 0.6f, 0.98f, 0.09f, 28 );
        cyl( enamel, Sulphur, -2.7f, 2.4f, 0.6f, 0.82f, 0.05f, 28 );
        pipe( metal, Silver, { { -2.1f, 2.0f, 1.0f }, { -0.9f, 1.55f, 1.0f }, { 0.35f, 1.35f, 0.9f } }, 0.16f );
        pipe( enamel, { 255, 150, 30, 255 }, { { 0.35f, 1.3f, 0.9f }, { 0.42f, 0.9f, 0.85f } }, 0.07f );
        glow( 0.42f, 1.05f, 0.86f, { 0.06f, 0.22f, 0.06f }, Molten );
        // The stack of bars taken off.
        for ( int i = 0; i < 12; ++i )
            soft( enamel, i % 3 ? Sulphur : Deep,
                  place( 3.4f + ( i % 3 ) * 0.02f, 0.1f + ( i / 3 ) * 0.2f, 0.6f + ( i % 3 ) * 0.42f ), 0.55f, 0.09f,
                  0.18f, 0.03f );
        light( 0.0f, 3.0f, 3.4f, "amber", 4.8f, 5.0f );
        light( 1.0f, 1.6f, 1.2f, "fire", 3.6f, 3.4f, 0.2f );
        light( -2.7f, 3.3f, 1.6f, "key", 2.6f, 3.6f );
        block( 0.0f, 2.7f, 2.5f );
        block( -2.7f, 0.6f, 1.0f );
        block( 3.4f, 1.0f, 0.75f );
    }
    else if ( name == "lo_dose" )
    {
        // The dose board of shift 4: forty names' bars, thirty-one of them red; the badge racks and the counter arch
        // beside it.
        soft( enamel, Night, place( 0.0f, 1.75f, 0.2f ), 2.2f, 1.35f, 0.14f, 0.08f );
        show( "lo_dose", place( 0.0f, 1.75f, 0.2f ), 0.0f, 2.05f, 1.2f, 0.16f, false );
        for ( float x : { -2.35f, 2.35f } )
        {
            soft( metal, Iron, place( x, 1.75f, 0.3f ), 0.12f, 1.5f, 0.24f, 0.05f );
            glow( x, 3.35f, 0.35f, { 0.12f, 0.1f, 0.12f }, Alarm );
        }
        soft( enamel, Ochre, place( 0.0f, 0.2f, 0.45f ), 2.3f, 0.2f, 0.3f, 0.06f );
        for ( int i = 0; i < 14; ++i )
            box( enamel, i % 3 == 2 ? Moss : Crimson, place( -1.95f + i * 0.3f, 0.45f, 0.7f ), 0.09f, 0.11f, 0.03f );
        // The counter arch one walks through.
        for ( float x : { -0.75f, 0.75f } )
        {
            soft( enamel, Cream, place( x, 1.0f, 2.3f ), 0.14f, 1.0f, 0.35f, 0.08f );
            glow( x - ( x > 0 ? 0.15f : -0.15f ), 1.1f, 2.3f, { 0.008f, 0.7f, 0.07f }, Yolk );
        }
        soft( enamel, Ochre, place( 0.0f, 2.1f, 2.3f ), 0.95f, 0.16f, 0.36f, 0.08f );
        stripes( -0.9f, 0.9f, 0.012f, 2.3f, 0.34f, Sulphur, Night );
        light( 0.0f, 2.8f, 1.8f, "key", 4.2f, 4.2f );
        light( 0.0f, 2.6f, 3.0f, "soft", 3.2f, 3.8f );
        for ( float x = -1.8f; x <= 1.9f; x += 1.2f ) block( x, 0.4f, 0.55f );
        block( -0.75f, 2.3f, 0.25f );
        block( 0.75f, 2.3f, 0.25f );
    }
    else if ( name == "lo_line" )
    {
        // The border: a broad red and white line across the whole floor, two white pylons with their eyes, the beam of
        // light between them at knee height, the Concordance's notice. Behind it the floor is theirs.
        stripes( -4.6f, 4.6f, 0.016f, 2.3f, 0.3f, Crimson, White );
        box( enamel, White, place( 0.0f, 0.008f, 1.1f ), 4.6f, 0.008f, 0.85f );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 3.6f;
            lathe( enamel, White, x, 0.0f, 1.55f,
                   { { 0.75f, 0.0f },
                     { 0.55f, 0.25f },
                     { 0.34f, 1.6f },
                     { 0.42f, 2.7f },
                     { 0.55f, 3.0f },
                     { 0.3f, 3.35f },
                     { 0.02f, 3.45f } },
                   24 );
            drum( metal, Night, x, 2.85f, 2.0f, 0.3f, 0.16f );
            drum( enamel, Pale, x, 2.85f, 2.05f, 0.22f, 0.14f );
            glow( x, 2.85f, 2.14f, { 0.1f, 0.1f, 0.01f }, Clean );
            glow( x, 1.6f, 1.97f, { 0.05f, 0.9f, 0.01f }, Clean );
            light( x, 2.6f, 2.6f, "white", 4.2f, 4.2f );
            block( x, 1.55f, 0.75f );
        }
        glow( 0.0f, 0.55f, 1.55f, { 3.2f, 0.016f, 0.016f }, Alarm );
        glow( 0.0f, 0.95f, 1.55f, { 3.2f, 0.016f, 0.016f }, Alarm );
        // The notice on a white slab behind.
        soft( enamel, White, place( 0.0f, 1.6f, 0.25f ), 2.1f, 1.4f, 0.16f, 0.14f );
        show( "lo_border", place( 0.0f, 1.75f, 0.25f ), 0.0f, 1.75f, 0.95f, 0.18f, false );
        glow( 0.0f, 0.3f, 0.43f, { 1.8f, 0.04f, 0.008f }, Clean );
        light( 0.0f, 3.2f, 1.6f, "white", 4.6f, 4.8f );
        for ( float x = -1.6f; x <= 1.7f; x += 1.07f ) block( x, 0.3f, 0.55f );
    }
    else if ( name == "lo_arms" )
    {
        // The station's doctor: a seamless white couch in a round dais, and over it a ring on a stem with six jointed
        // arms hanging still, their hands open and empty.
        lathe( enamel, White, 0.0f, 0.0f, 2.4f, { { 2.6f, 0.0f }, { 2.45f, 0.14f }, { 0.02f, 0.16f } }, 40 );
        arc( enamel, Pale, 0.0f, 0.17f, 2.4f, 2.1f, 0.0f, 2.0f * PI, 0.035f );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = 2.0f * PI * i / 12.0f;
            glow( 2.35f * cosf( a ), 0.17f, 2.4f + 2.35f * sinf( a ), { 0.09f, 0.008f, 0.09f }, Clean );
        }
        soft( enamel, Pale, place( 0.0f, 0.45f, 2.6f ), 0.42f, 0.3f, 0.9f, 0.2f );
        soft( enamel, White, place( 0.0f, 0.85f, 2.6f ), 0.6f, 0.13f, 1.35f, 0.12f );
        soft( cloth, { 190, 220, 232, 255 }, place( 0.0f, 1.0f, 2.8f ), 0.5f, 0.05f, 0.95f, 0.05f );
        // The stem behind and the ring.
        lathe( enamel, White, 0.0f, 0.0f, 0.55f,
               { { 0.85f, 0.0f }, { 0.55f, 0.4f }, { 0.4f, 3.0f }, { 0.5f, 3.7f }, { 0.02f, 3.95f } }, 28 );
        glow( 0.0f, 1.9f, 1.0f, { 0.04f, 1.25f, 0.01f }, Clean );
        pipe( enamel, White, { { 0.0f, 3.55f, 0.6f }, { 0.0f, 3.75f, 1.45f }, { 0.0f, 3.5f, 2.4f } }, 0.17f );
        arc( enamel, White, 0.0f, 3.35f, 2.4f, 1.25f, 0.0f, 2.0f * PI, 0.16f );
        arc( enamel, Pale, 0.0f, 3.19f, 2.4f, 1.25f, 0.0f, 2.0f * PI, 0.05f );
        glow( 0.0f, 3.3f, 2.4f, { 0.34f, 0.04f, 0.34f }, Clean );
        for ( int i = 0; i < 6; ++i )
        {
            const float   a = 2.0f * PI * ( i + 0.5f ) / 6.0f, c = cosf( a ), s = sinf( a );
            const Vector3 root = { 1.25f * c, 3.3f, 2.4f + 1.25f * s }, elbow = { 2.15f * c, 2.75f, 2.4f + 1.9f * s },
                          wrist = { 1.65f * c, 1.75f, 2.4f + 1.5f * s };
            pipe( enamel, White, { root, elbow }, 0.1f );
            pipe( enamel, Pale, { elbow, wrist }, 0.075f );
            ball( metal, Silver, elbow.x, elbow.y, elbow.z, { 0.15f, 0.15f, 0.15f } );
            ball( metal, Silver, wrist.x, wrist.y, wrist.z, { 0.1f, 0.1f, 0.1f } );
            for ( float f : { -0.4f, 0.0f, 0.4f } )
                pipe( metal, Silver,
                      { wrist,
                        { wrist.x + 0.2f * cosf( a + f * 3.0f ), 1.55f, wrist.z + 0.2f * sinf( a + f * 3.0f ) },
                        { wrist.x + 0.16f * cosf( a + f * 3.0f ), 1.38f, wrist.z + 0.16f * sinf( a + f * 3.0f ) } },
                      0.025f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, White, place( s * 3.3f, 0.75f, 0.8f ), 0.6f, 0.75f, 0.45f, 0.18f );
            show( "lo_ward", place( s * 3.3f, 1.05f, 0.8f ), 0.0f, 0.46f, 0.32f, 0.47f, false );
            block( s * 3.3f, 0.8f, 0.65f );
        }
        light( 0.0f, 2.8f, 2.8f, "white", 5.6f, 5.0f );
        light( -3.0f, 2.6f, 2.0f, "cold", 3.0f, 4.0f );
        light( 3.0f, 2.6f, 2.0f, "cold", 3.0f, 4.0f );
        block( 0.0f, 2.6f, 0.9f );
        block( 0.0f, 0.6f, 0.8f );
    }
    else if ( name == "lo_capsules" )
    {
        // Three healing capsules side by side, lids up, lit and empty: places for forty miners, unused.
        soft( enamel, White, place( 0.0f, 1.3f, 0.15f ), 4.4f, 1.3f, 0.18f, 0.15f );
        glow( 0.0f, 2.45f, 0.35f, { 4.0f, 0.04f, 0.01f }, Clean );
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -2.9f + k * 2.9f;
            soft( enamel, Pale, place( x, 0.25f, 1.7f ), 0.7f, 0.25f, 1.25f, 0.22f );
            soft( enamel, White, place( x, 0.62f, 1.7f ), 0.95f, 0.22f, 1.5f, 0.22f );
            glow( x, 0.85f, 1.75f, { 0.55f, 0.01f, 1.05f }, { 1.2f, 2.4f, 2.9f, 0.0f } );
            soft( cloth, White, place( x, 0.9f, 0.85f ), 0.3f, 0.07f, 0.2f, 0.06f );
            for ( float z : { 0.8f, 1.7f, 2.6f } )
                hoop( enamel, z == 1.7f ? Pale : White, x, 0.85f, z, 0.92f, PI * 0.5f, PI, 0.06f );
            pipe( enamel, White, { { x - 0.02f, 1.77f, 0.8f }, { x - 0.02f, 1.77f, 2.6f } }, 0.05f );
            soft( enamel, White, place( x, 1.9f, 0.45f ), 0.42f, 0.28f, 0.1f, 0.06f );
            show( "lo_ward", place( x, 1.9f, 0.45f ), 0.0f, 0.36f, 0.22f, 0.11f, false );
            light( x, 2.4f, 2.2f, "white", 3.4f, 3.6f );
            block( x, 1.1f, 0.95f );
            block( x, 2.4f, 0.95f );
        }
    }
    else if ( name == "lo_raid" )
    {
        // The raid: the Inspectorate's black crawler with its searchlights, the barred cage on its bed with the colony
        // doctor inside, the confiscated cold boxes on the ground.
        const Color Coat = { 62, 72, 96, 255 };
        const Mark  from = mark();
        for ( float z : { 0.55f, 2.25f } )
        {
            soft( metal, Night, place( -1.4f, 0.55f, z ), 3.4f, 0.55f, 0.36f, 0.3f );
            for ( float x = -4.2f; x <= 1.4f; x += 1.1f ) drum( metal, Iron, x, 0.55f, z + 0.3f, 0.4f, 0.16f );
        }
        soft( enamel, Coat, place( -1.4f, 1.3f, 1.4f ), 3.5f, 0.28f, 1.15f, 0.08f );
        // The cab.
        soft( enamel, Coat, place( -3.7f, 2.3f, 1.4f ), 1.1f, 0.75f, 1.05f, 0.25f );
        glow( -3.7f, 2.5f, 2.47f, { 0.82f, 0.22f, 0.01f }, Clean );
        stripes( -4.6f, -2.8f, 1.8f, 2.46f, 0.03f, White, Coat );
        for ( float x : { -4.4f, -3.0f } )
        {
            drum( metal, Silver, x, 3.25f, 1.8f, 0.3f, 0.4f );
            glow( x, 3.25f, 2.05f, { 0.2f, 0.2f, 0.02f }, { 6.0f, 6.4f, 7.0f, 0.0f } );
        }
        glow( -3.7f, 3.15f, 1.0f, { 0.5f, 0.09f, 0.14f }, Alarm );
        // The cage, the doctor in it.
        soft( metal, Iron, place( 0.25f, 1.65f, 1.4f ), 1.55f, 0.08f, 1.05f, 0.02f );
        for ( int i = 0; i <= 9; ++i )
            for ( float z : { 0.4f, 2.4f } )
                pipe( metal, Silver, { { -1.25f + i * 0.333f, 1.7f, z }, { -1.25f + i * 0.333f, 3.35f, z } }, 0.035f );
        for ( float x : { -1.25f, 1.75f } )
            for ( float z = 0.73f; z < 2.3f; z += 0.33f )
                pipe( metal, Silver, { { x, 1.7f, z }, { x, 3.35f, z } }, 0.035f );
        for ( float z : { 0.4f, 2.4f } ) rod( metal, Night, 0.25f, 3.38f, z, 0.07f, 3.1f, 10 );
        for ( float x : { -1.25f, 1.75f } ) box( metal, Night, place( x, 3.38f, 1.4f ), 0.07f, 0.07f, 1.0f );
        someone( cloth, White, { 214, 176, 130, 255 }, 0.3f, 1.73f, 1.5f );
        glow( 0.3f, 1.74f, 1.5f, { 0.9f, 0.008f, 0.7f }, { 1.6f, 1.8f, 2.2f, 0.0f } );
        // The seized boxes and the floodlight mast.
        for ( int i = 0; i < 7; ++i )
        {
            const float x = 2.9f + ( i % 3 ) * 0.66f, y = 0.27f + ( i / 3 ) * 0.54f, z = 2.4f + 0.14f * ( i % 2 );
            soft( enamel, White, place( x, y, z, 0.3f * ( rnd( i ) - 0.5f ) ), 0.3f, 0.26f, 0.34f, 0.07f );
            box( enamel, Crimson, place( x, y, z + 0.36f ), 0.22f, 0.04f, 0.006f );
        }
        truss( metal, Silver, { 4.3f, 0.0f, 0.7f }, { 4.3f, 4.2f, 0.7f }, 0.2f, 0.035f );
        soft( enamel, Coat, place( 4.3f, 4.35f, 0.8f ), 0.75f, 0.28f, 0.2f, 0.08f );
        for ( float x : { -0.45f, 0.0f, 0.45f } )
            glow( 4.3f + x, 4.35f, 1.02f, { 0.17f, 0.18f, 0.01f }, { 6.0f, 6.4f, 7.0f, 0.0f } );
        light( 0.3f, 4.2f, 2.8f, "white", 6.0f, 5.6f );
        light( -3.7f, 2.8f, 3.4f, "cold", 3.6f, 4.6f );
        light( -3.7f, 3.6f, 1.0f, "red", 3.0f, 3.6f, 0.5f );
        light( 3.8f, 3.6f, 2.4f, "white", 4.0f, 4.8f );
        for ( float x = -4.3f; x <= 1.5f; x += 1.15f ) block( x, 1.4f, 1.3f );
        block( 3.5f, 2.4f, 1.0f );
        block( 4.3f, 0.7f, 0.35f );
        // The floodlights over the whole hall's middle.
        for ( float x : { -4.5f, 0.0f, 4.5f } ) light( x, 4.5f, 6.0f, "white", 5.2f, 10.0f );
        grow( from, 1.2f );
    }

    // ---- what stands by the walls ----
    else if ( name == "lo_cans" )
    {
        for ( int i = 0; i < 6; ++i )
            can( -0.65f + ( i % 3 ) * 0.42f + 0.1f * ( i / 3 ), 0.28f + ( i / 3 ) * 0.42f,
                 i % 3 == 0 ? Blue : ( i % 3 == 1 ? Cream : Ochre ) );
        block( -0.2f, 0.45f, 0.55f );
    }
    else if ( name == "lo_suits" )
    {
        // Two silvered heat suits on their rail, the helmets above.
        rod( metal, Night, 0.0f, 1.95f, 0.4f, 0.04f, 1.8f, 8 );
        for ( float x : { -0.85f, 0.85f } ) pipe( metal, Night, { { x, 0.0f, 0.4f }, { x, 2.0f, 0.4f } }, 0.05f );
        for ( float x : { -0.42f, 0.42f } )
        {
            soft( cloth, Silver, place( x, 1.3f, 0.45f ), 0.3f, 0.45f, 0.17f, 0.13f );
            for ( float s : { -0.15f, 0.15f } )
                soft( cloth, Silver, place( x + s, 0.5f, 0.45f ), 0.11f, 0.38f, 0.13f, 0.08f );
            ball( enamel, Sulphur, x, 2.2f, 0.4f, { 0.23f, 0.21f, 0.23f }, 0.0f, 12 );
            box( enamel, Night, place( x, 2.2f, 0.62f ), 0.15f, 0.07f, 0.012f );
        }
        block( 0.0f, 0.4f, 0.55f );
    }
    else if ( name == "lo_bedside" )
    {
        // A crate for a night table: a basin, bottles, a dosimeter, a drip stand by it.
        soft( enamel, Moss, place( -0.2f, 0.3f, 0.45f ), 0.4f, 0.3f, 0.32f, 0.05f );
        cyl( enamel, Cream, -0.35f, 0.6f, 0.45f, 0.2f, 0.11f, 14 );
        for ( int i = 0; i < 3; ++i )
            cyl( enamel, i == 1 ? Blue : Wool, 0.0f + i * 0.09f, 0.6f, 0.3f + i * 0.14f, 0.045f, 0.2f, 8 );
        drip( 0.55f, 0.35f, 0.2f, 0.65f, 0.5f );
        block( 0.0f, 0.45f, 0.5f );
    }
    else if ( name == "lo_wash" )
    {
        // Grey washing over a rail above a tub.
        for ( float x : { -0.85f, 0.85f } ) pipe( metal, Silver, { { x, 0.0f, 0.45f }, { x, 1.7f, 0.45f } }, 0.045f );
        rod( metal, Silver, 0.0f, 1.7f, 0.45f, 0.035f, 1.8f, 8 );
        for ( int i = 0; i < 4; ++i )
            soft( cloth, i % 2 ? Sheet : ( i ? Moss : Wool ),
                  place( -0.6f + i * 0.4f, 1.35f - 0.07f * ( i % 2 ), 0.45f ), 0.17f, 0.34f + 0.07f * ( i % 2 ), 0.03f,
                  0.02f );
        cyl( metal, Iron, 0.1f, 0.0f, 0.75f, 0.36f, 0.34f, 18 );
        cyl( enamel, Blue, 0.1f, 0.33f, 0.75f, 0.31f, 0.02f, 18 );
        block( 0.0f, 0.55f, 0.6f );
    }
    else if ( name == "lo_lumps" )
    {
        heap( -0.35f, 0.55f, 0.55f, 11 );
        rock( 0.65f, 0.2f, 0.4f, { 0.4f, 0.34f, 0.36f } );
        rock( 0.4f, 0.1f, 0.95f, { 0.2f, 0.14f, 0.2f } );
        block( 0.0f, 0.55f, 0.65f );
    }
    else if ( name == "lo_picks" )
    {
        // The cutters' tools stuck in a heap, their lamp.
        heap( 0.1f, 0.5f, 0.42f, 33 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.5f + i * 0.4f;
            pipe( metal, Silver, { { x, 0.0f, 0.75f }, { x + 0.18f, 1.35f, 0.35f } }, 0.035f );
            box( metal, Night, place( x + 0.18f, 1.35f, 0.35f, 0.3f ), 0.24f, 0.05f, 0.05f );
        }
        pipe( metal, Night, { { 0.75f, 0.0f, 0.3f }, { 0.75f, 1.6f, 0.3f } }, 0.045f );
        glow( 0.75f, 1.68f, 0.3f, { 0.11f, 0.09f, 0.11f }, Warm );
        block( 0.0f, 0.55f, 0.6f );
    }
    else if ( name == "lo_bars" )
    {
        // Cast bars stacked crosswise on a pallet.
        soft( metal, Night, place( 0.0f, 0.06f, 0.55f ), 0.75f, 0.06f, 0.5f, 0.02f );
        for ( int l = 0; l < 4; ++l )
            for ( int i = 0; i < 3; ++i )
            {
                const float o = -0.42f + i * 0.42f;
                soft( enamel, ( l + i ) % 3 ? Sulphur : Deep,
                      place( l % 2 ? o : 0.0f, 0.22f + l * 0.2f, l % 2 ? 0.55f : 0.55f + o * 0.75f,
                             l % 2 ? PI * 0.5f : 0.0f ),
                      l % 2 ? 0.45f : 0.62f, 0.09f, 0.13f, 0.03f );
            }
        block( 0.0f, 0.55f, 0.75f );
    }
    else if ( name == "lo_valve" )
    {
        // A stub of the melt main with its valve and gauge.
        pipe( metal, Iron,
              { { -0.85f, 0.0f, 0.3f }, { -0.85f, 0.75f, 0.3f }, { 0.85f, 0.75f, 0.3f }, { 0.85f, 0.0f, 0.3f } },
              0.17f );
        wheel( Crimson, -0.2f, 1.25f, 0.45f, 0.3f );
        pipe( metal, Night, { { -0.2f, 0.75f, 0.3f }, { -0.2f, 1.25f, 0.4f } }, 0.05f );
        gauge( 0.45f, 1.2f, 0.42f, 0.18f, 0.5f, true );
        block( 0.0f, 0.35f, 0.55f );
    }
    else if ( name == "lo_trolley" )
    {
        // A white instrument trolley that drives itself, parked, a screen on it.
        soft( enamel, White, place( 0.0f, 0.6f, 0.45f ), 0.62f, 0.34f, 0.34f, 0.14f );
        for ( float s : { -0.45f, 0.45f } ) drum( metal, Night, s, 0.14f, 0.45f, 0.14f, 0.6f );
        soft( enamel, Pale, place( -0.2f, 1.25f, 0.35f ), 0.32f, 0.22f, 0.05f, 0.03f );
        show( "lo_ward", place( -0.2f, 1.25f, 0.35f ), 0.0f, 0.28f, 0.18f, 0.06f, false );
        pipe( metal, Silver, { { -0.2f, 0.9f, 0.35f }, { -0.2f, 1.1f, 0.35f } }, 0.035f );
        for ( int i = 0; i < 4; ++i )
            cyl( enamel, { 190, 220, 232, 255 }, 0.15f + i * 0.11f, 0.95f, 0.45f, 0.04f, 0.18f, 8 );
        block( 0.0f, 0.45f, 0.55f );
    }
    else if ( name == "lo_lamp" )
    {
        // The station's standing light: a white stem with a lit ring.
        lathe( enamel, White, 0.0f, 0.0f, 0.45f, { { 0.4f, 0.0f }, { 0.12f, 0.2f }, { 0.08f, 1.9f }, { 0.14f, 2.0f } },
               18 );
        arc( enamel, White, 0.0f, 2.1f, 0.45f, 0.34f, 0.0f, 2.0f * PI, 0.06f );
        glow( 0.0f, 2.06f, 0.45f, { 0.22f, 0.012f, 0.22f }, Clean );
        light( 0.0f, 2.0f, 1.0f, "white", 2.4f, 3.2f );
        block( 0.0f, 0.45f, 0.4f );
    }
    else if ( name == "lo_flood" )
    {
        // A raid's floodlight on a tripod.
        for ( float x : { -0.45f, 0.45f } )
            pipe( metal, Silver, { { x, 0.0f, 0.75f }, { 0.0f, 1.5f, 0.45f } }, 0.035f );
        pipe( metal, Silver, { { 0.0f, 0.0f, 0.15f }, { 0.0f, 2.1f, 0.45f } }, 0.04f );
        soft( enamel, { 40, 46, 60, 255 }, place( 0.0f, 2.2f, 0.45f ), 0.34f, 0.24f, 0.14f, 0.06f );
        glow( 0.0f, 2.2f, 0.62f, { 0.27f, 0.17f, 0.01f }, { 6.0f, 6.4f, 7.0f, 0.0f } );
        light( 0.0f, 2.2f, 1.4f, "white", 2.8f, 3.8f );
        block( 0.0f, 0.45f, 0.5f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

/**
 * @file LevelKehr.cpp
 * @brief   What the rooms of the ring town Kehr are known by (sets/kehr.txt): the anchor chain into the ice, the slide
 *          the ice blocks come down, the street between ice walls with its heated doors, the public warm bench, the
 *          water melter, the yard with the smashed care robot, the barracks bunks, the map table, the training spider
 *          on its target rig, the jetty that looks out on the ring, the ice saw, the tea table laid for two and the
 *          beacon gate of the meeting place.
 * @details Built with a piece's frame (LevelPieces.h). Doors and windows are warm orange against white-green ice.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::kehr( const std::string &name, unsigned v )
{
    const Color   Ice = { 182, 226, 214, 255 }, IceDeep = { 96, 160, 164, 255 }, Snow = { 228, 240, 244, 255 };
    const Color   Door = { 232, 128, 38, 255 }, DoorDark = { 164, 78, 30, 255 }, Slate = { 74, 92, 112, 255 };
    const Color   Silver = { 168, 180, 190, 255 }, Brass = { 190, 152, 90, 255 }, Night = { 26, 30, 40, 255 };
    const Color   Wool = { 150, 52, 46, 255 }, Canvas = { 140, 136, 110, 255 }, Olive = { 92, 108, 78, 255 };
    const Color   Cream = { 220, 210, 184, 255 }, Hazard = { 222, 168, 40, 255 }, Teal = { 46, 110, 112, 255 };
    const Vector4 Warm = { 4.6f, 2.3f, 0.6f, 0.0f }, Cool = { 0.9f, 2.6f, 3.0f, 0.0f },
                  Lamp = { 3.6f, 3.8f, 4.2f, 0.0f }, Stop = { 5.2f, 0.3f, 0.12f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    (void)v;

    // Snow lying on a top edge.
    auto snow = [&]( float x, float y, float z, float hx, float hz )
    { soft( enamel, Snow, place( x, y, z ), hx, 0.05f, hz, 0.045f ); };
    // An icicle hanging from y.
    auto icicle = [&]( float x, float y, float z, float len )
    { lathe( enamel, Snow, x, y - len, z, { { 0.0f, 0.0f }, { 0.03f, len * 0.45f }, { 0.09f, len } }, 8 ); };
    // A lump of ice, faceted.
    auto lump = [&]( float x, float y, float z, Vector3 r, int k )
    { ball( enamel, k % 3 == 0 ? Snow : ( k % 3 == 1 ? Ice : IceDeep ), x, y, z, r, 0.42f, 6 ); };
    // Puffs of steam rising from a point.
    auto steam = [&]( float x, float y, float z, float r )
    {
        for ( int i = 0; i < 5; ++i )
            ball( enamel, Snow, x + r * 0.8f * ( rnd( i + 60 ) - 0.5f ), y + i * r * 1.5f,
                  z + r * ( rnd( i + 70 ) - 0.5f ), { r * ( 0.55f + i * 0.14f ), r * 0.55f, r * ( 0.55f + i * 0.14f ) },
                  0.55f, 6 );
    };
    // A wall of ice from x0 to x1: stacked faceted blocks, snow on top, icicles down the face.
    auto icewall = [&]( float x0, float x1, float z, float high, int seed )
    {
        const int   cols = std::max( 1, (int)( ( x1 - x0 ) / 0.95f ) );
        const float wide = ( x1 - x0 ) / cols;
        for ( int c = 0; c < cols; ++c )
        {
            const float x = x0 + ( c + 0.5f ) * wide;
            const float top = high * ( 0.78f + 0.3f * rnd( seed * 31 + c ) );
            float       y = 0.0f;
            for ( int r = 0; y < top - 0.2f; ++r )
            {
                const float hh = 0.3f + 0.24f * rnd( seed * 71 + c * 9 + r );
                const float zz = z - 0.12f * r + 0.14f * ( rnd( seed + c * 5 + r * 3 ) - 0.5f );
                soft( enamel, ( c + r ) % 3 == 0 ? Snow : ( ( c * 2 + r ) % 5 == 0 ? IceDeep : Ice ),
                      place( x, y + hh, zz, 0.16f * ( rnd( seed * 3 + c + r * 11 ) - 0.5f ) ), wide * 0.54f, hh, 0.34f,
                      0.14f );
                y += hh * 1.96f;
            }
            snow( x, y + 0.04f, z - 0.25f, wide * 0.52f, 0.3f );
            if ( c % 2 == 0 ) icicle( x + 0.2f, y * 0.72f, z + 0.3f, 0.3f + 0.4f * rnd( seed + c ) );
        }
    };
    // A heated door in a frame, warm light round it, a lamp over it.
    auto door = [&]( float x, float z, float hw, float high, int k )
    {
        soft( enamel, Slate, place( x, high * 0.5f + 0.1f, z ), hw + 0.18f, high * 0.5f + 0.14f, 0.11f, 0.05f );
        glow( x, high * 0.5f, z + 0.115f, { hw + 0.035f, high * 0.5f + 0.035f, 0.006f }, { 1.6f, 0.8f, 0.2f, 0.0f } );
        soft( enamel, k % 2 ? Door : DoorDark, place( x, high * 0.5f, z + 0.14f ), hw, high * 0.5f, 0.045f, 0.03f );
        box( enamel, Night, place( x, high * 0.5f, z + 0.19f ), 0.012f, high * 0.46f, 0.004f );
        glow( x - hw * 0.45f, high * 0.68f, z + 0.19f, { hw * 0.24f, 0.16f, 0.008f }, Warm );
        glow( x + hw * 0.45f, high * 0.68f, z + 0.19f, { hw * 0.24f, 0.16f, 0.008f }, Warm );
        rod( metal, Brass, x + hw * 0.3f, high * 0.45f, z + 0.22f, 0.03f, hw * 0.45f, 8 );
        soft( enamel, Night, place( x, high + 0.36f, z + 0.2f ), hw * 0.6f, 0.08f, 0.14f, 0.03f );
        glow( x, high + 0.27f, z + 0.26f, { hw * 0.45f, 0.02f, 0.06f }, Warm );
        snow( x, high + 0.5f, z + 0.1f, hw + 0.26f, 0.2f );
    };
    // A short chain: links turned alternately, from a to b.
    auto chain = [&]( Vector3 a, Vector3 b, float r )
    {
        const int n = std::max( 2, (int)( Vector3Distance( a, b ) / ( r * 2.6f ) ) );
        for ( int i = 0; i < n; ++i )
        {
            const float   t = ( i + 0.5f ) / n;
            const Vector3 at = Vector3Lerp( a, b, t );
            const Vector3 along = Vector3Scale( Vector3Normalize( Vector3Subtract( b, a ) ), r * 1.7f );
            const Vector3 side = i % 2 ? Vector3{ r, 0.0f, 0.0f } : Vector3{ 0.0f, 0.0f, r };
            pipe( metal, i % 2 ? Iron : Silver,
                  { Vector3Add( Vector3Subtract( at, along ), side ), Vector3Add( Vector3Add( at, along ), side ),
                    Vector3Subtract( Vector3Add( at, along ), side ),
                    Vector3Subtract( Vector3Subtract( at, along ), side ),
                    Vector3Add( Vector3Subtract( at, along ), side ) },
                  r * 0.34f );
        }
    };

    m_painted = true;
    if ( name == "kr_anchor" )
    {
        // The town's anchor: a great winch drum on its bed, the chain paid out to an eye set deep into a hill of ice.
        icewall( -4.2f, -1.2f, 0.45f, 3.2f, 1 );
        for ( int i = 0; i < 12; ++i )
            lump( -3.9f + 3.4f * rnd( i ), 0.3f + 2.2f * rnd( i + 20 ) * ( i % 2 ), 0.8f + 0.5f * rnd( i + 40 ),
                  { 0.5f + 0.4f * rnd( i + 5 ), 0.45f + 0.3f * rnd( i + 11 ), 0.45f }, i );
        soft( metal, Night, place( -2.3f, 1.55f, 1.45f ), 0.55f, 0.55f, 0.12f, 0.08f );
        hoop( metal, Hazard, -2.3f, 1.55f, 1.62f, 0.42f, 0.0f, 2.0f * PI, 0.1f );
        soft( enamel, Slate, place( 2.1f, 0.2f, 1.9f ), 1.6f, 0.2f, 1.05f, 0.06f );
        for ( float x : { 0.85f, 3.35f } ) soft( enamel, Teal, place( x, 1.0f, 1.9f ), 0.14f, 0.75f, 0.7f, 0.07f );
        rod( metal, Iron, 2.1f, 1.25f, 1.9f, 0.55f, 2.3f, 28 );
        for ( int i = 0; i < 8; ++i ) rod( metal, Silver, 1.2f + i * 0.26f, 1.25f, 1.9f, 0.62f, 0.14f, 28 );
        rod( enamel, Door, 3.6f, 1.25f, 1.9f, 0.72f, 0.16f, 28 );
        for ( int i = 0; i < 6; ++i )
            box( metal, Night, by( place( 3.71f, 1.25f, 1.9f, PI * 0.5f ), 0, 0, 0, i * PI / 3.0f ), 0.6f, 0.05f,
                 0.03f );
        chain( { 1.05f, 1.6f, 1.9f }, { -2.1f, 1.55f, 1.7f }, 0.15f );
        soft( enamel, Hazard, place( 3.9f, 0.55f, 2.7f ), 0.3f, 0.55f, 0.3f, 0.07f );
        gauge( 3.9f, 0.9f, 3.02f, 0.16f, 0.4f );
        for ( int i = 0; i < 10; ++i )
            box( enamel, i % 2 ? Night : Hazard, place( 0.6f + i * 0.3f, 0.012f, 3.25f ), 0.15f, 0.012f, 0.12f );
        pipe( metal, Silver, { { -0.5f, 0.0f, 2.7f }, { -0.5f, 2.6f, 2.7f } }, 0.07f );
        glow( -0.5f, 2.72f, 2.7f, { 0.13f, 0.1f, 0.13f }, Warm );
        light( -2.3f, 2.4f, 2.6f, "cold", 3.6f, 4.6f );
        light( 2.1f, 2.9f, 3.0f, "soft", 4.4f, 4.6f );
        light( -0.5f, 2.8f, 2.9f, "fire", 2.8f, 3.6f );
        for ( float x : { -3.4f, -2.2f, -1.2f } ) block( x, 0.9f, 0.9f );
        for ( float x : { 1.3f, 2.6f, 3.7f } ) block( x, 1.9f, 0.85f );
    }
    else if ( name == "kr_slide" )
    {
        // The slide: a long steel chute down from the cut face, ribbed, on its trestle, ice blocks on it and stacked at
        // its foot with their tally lamps.
        icewall( -4.4f, -2.4f, 0.4f, 3.6f, 2 );
        const float  x0 = -3.0f, x1 = 2.0f, y0 = 2.7f, y1 = 0.35f;
        const float  slope = atan2f( y0 - y1, x1 - x0 ), len = hypotf( x1 - x0, y0 - y1 ) * 0.5f;
        const Matrix bed = by( place( ( x0 + x1 ) * 0.5f, ( y0 + y1 ) * 0.5f, 1.35f ), 0.0f, 0.0f, 0.0f, -slope );
        soft( metal, Silver, bed, len, 0.06f, 0.62f, 0.02f );
        for ( float z : { -0.66f, 0.66f } ) soft( enamel, Door, by( bed, 0.0f, 0.2f, z ), len, 0.2f, 0.06f, 0.03f );
        for ( int i = -5; i <= 5; ++i )
            box( metal, Night, by( bed, i * len / 5.5f, 0.07f, 0.0f ), 0.04f, 0.015f, 0.6f );
        for ( float t : { 0.12f, 0.5f, 0.88f } )
        {
            const float x = x0 + ( x1 - x0 ) * t, y = y0 + ( y1 - y0 ) * t;
            for ( float z : { 0.8f, 1.9f } )
                box( metal, Night, place( x, y * 0.5f - 0.08f, z ), 0.08f, y * 0.5f - 0.04f, 0.08f );
            box( metal, Iron, place( x, y * 0.5f, 1.35f ), 0.04f, 0.04f, 0.55f );
        }
        for ( float t : { 0.16f, 0.62f } )
            soft( enamel, Ice, by( bed, -len + 2.0f * len * t, 0.46f, 0.0f ), 0.46f, 0.38f, 0.45f, 0.09f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = 2.85f + ( i % 3 ) * 0.78f - ( i >= 3 ? 0.35f : 0.0f ), y = i < 3 ? 0.38f : 1.14f;
            if ( i == 5 ) continue;
            soft( enamel, i % 2 ? Ice : IceDeep, place( x, y, 1.4f, 0.25f * ( rnd( i ) - 0.5f ) ), 0.36f, 0.36f, 0.42f,
                  0.1f );
            box( enamel, Door, place( x, y, 1.84f ), 0.1f, 0.07f, 0.008f );
        }
        for ( int i = 0; i < 12; ++i )
            lump( 1.6f + 2.6f * rnd( i ), 0.06f, 2.2f + 0.6f * rnd( i + 9 ), { 0.14f, 0.09f, 0.13f }, i );
        pipe( metal, Silver, { { 4.4f, 0.0f, 0.8f }, { 4.4f, 3.1f, 0.8f }, { 3.6f, 3.2f, 1.2f } }, 0.08f );
        glow( 3.55f, 3.12f, 1.22f, { 0.18f, 0.05f, 0.14f }, Lamp );
        light( 3.4f, 2.8f, 2.0f, "white", 5.0f, 4.8f );
        light( -1.0f, 2.8f, 2.6f, "cold", 3.2f, 4.6f );
        light( 1.4f, 1.0f, 2.4f, "fire", 2.2f, 3.0f );
        for ( float x : { -3.6f, -2.4f, -1.0f, 0.4f, 1.8f } ) block( x, 1.35f, 0.75f );
        for ( float x : { 2.9f, 3.8f } ) block( x, 1.4f, 0.65f );
    }
    else if ( name == "kr_street" )
    {
        // The street front: a high wall of ice with three heated doors and their windows let into it, pipes running
        // along, a washing line, steam from the vents.
        icewall( -5.0f, 5.0f, 0.15f, 4.2f, 3 );
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.3f + k * 3.3f;
            door( x, 0.62f, 0.62f, 2.2f, k );
            for ( float s : { -1.0f, 1.0f } )
            {
                if ( k == 1 && s < 0.0f ) continue;
                soft( enamel, Slate, place( x + s * 1.3f, 1.75f, 0.62f ), 0.34f, 0.34f, 0.08f, 0.1f );
                glow( x + s * 1.3f, 1.75f, 0.71f, { 0.24f, 0.24f, 0.006f }, Warm );
                box( enamel, Night, place( x + s * 1.3f, 1.75f, 0.73f ), 0.014f, 0.25f, 0.004f );
                box( enamel, Night, place( x + s * 1.3f, 1.75f, 0.73f ), 0.25f, 0.014f, 0.004f );
            }
            light( x, 2.3f, 1.8f, "amber", 4.6f, 3.8f );
            box( cloth, k % 2 ? Wool : Teal, place( x, 0.02f, 1.35f ), 0.66f, 0.014f, 0.42f );
        }
        for ( float y : { 2.95f, 3.2f } ) rod( metal, y > 3.0f ? Door : Silver, 0.0f, y, 0.66f, 0.09f, 10.2f, 12 );
        for ( float x = -4.5f; x <= 4.6f; x += 1.8f ) box( metal, Night, place( x, 3.07f, 0.58f ), 0.05f, 0.24f, 0.1f );
        steam( -1.6f, 0.45f, 1.0f, 0.16f );
        steam( 4.5f, 0.5f, 1.05f, 0.18f );
        for ( float x : { -1.6f, 4.5f } ) soft( metal, Night, place( x, 0.2f, 0.9f ), 0.28f, 0.2f, 0.22f, 0.04f );
        // Washing strung between two posts.
        for ( float x : { -4.6f, -1.9f } ) pipe( metal, Silver, { { x, 0.0f, 2.3f }, { x, 2.1f, 2.3f } }, 0.045f );
        pipe( metal, Night, { { -4.6f, 2.05f, 2.3f }, { -3.2f, 1.9f, 2.3f }, { -1.9f, 2.05f, 2.3f } }, 0.012f );
        for ( int i = 0; i < 5; ++i )
            soft( cloth, i % 3 == 0 ? Wool : ( i % 3 == 1 ? Cream : Teal ),
                  place( -4.25f + i * 0.54f, 1.55f - 0.04f * ( i % 2 ), 2.3f ), 0.2f, 0.36f, 0.02f, 0.015f );
        for ( float x = -4.4f; x <= 4.5f; x += 1.45f ) block( x, 0.35f, 0.75f );
        for ( float x : { -4.6f, -1.9f } ) block( x, 2.3f, 0.2f );
    }
    else if ( name == "kr_bench" )
    {
        // The public warm bench: a curved seat of heated plates under a hood of red canvas, a brazier-like heat coil
        // at its middle, blankets, steam from a pot.
        cyl( metal, Night, 0.0f, 0.0f, 1.2f, 2.7f, 0.04f, 48 );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = PI * ( 1.06f + 0.88f * i / 8.0f ), x = 2.45f * cosf( a ), z = 2.0f + 1.95f * sinf( a ),
                        spin = atan2f( -x, 1.6f - z );
            soft( enamel, i % 2 ? Door : DoorDark, place( x, 0.48f, z, spin ), 0.48f, 0.09f, 0.34f, 0.07f );
            soft( enamel, Slate, place( x, 0.2f, z, spin ), 0.4f, 0.2f, 0.26f, 0.04f );
            const float bx = 2.85f * cosf( a ), bz = 2.0f + 2.3f * sinf( a );
            soft( enamel, i % 2 ? DoorDark : Door, place( bx, 0.98f, bz, spin ), 0.5f, 0.42f, 0.09f, 0.08f );
            glow( x, 0.36f, z + 0.0f, { 0.2f, 0.02f, 0.2f }, { 2.4f, 0.9f, 0.2f, 0.0f } );
            block( x, z, 0.45f );
        }
        // The hood.
        for ( float x : { -2.75f, 2.75f } ) pipe( metal, Silver, { { x, 0.0f, 0.9f }, { x, 2.75f, 0.9f } }, 0.075f );
        for ( int i = 0; i < 11; ++i )
        {
            const float x = -2.5f + i * 0.5f;
            soft( cloth, i % 2 ? Wool : Cream,
                  MatrixMultiply( MatrixRotateX( 0.28f ), place( x, 2.85f - 0.012f * ( i - 5 ) * ( i - 5 ), 0.55f ) ),
                  0.25f, 0.045f, 0.85f, 0.03f );
        }
        rod( metal, Brass, 0.0f, 2.78f, 1.34f, 0.05f, 5.5f, 10 );
        // The heat coil and the pot on it.
        cyl( metal, Night, 0.0f, 0.04f, 1.6f, 0.52f, 0.3f, 24 );
        for ( float r : { 0.16f, 0.3f, 0.43f } ) arc( metal, Door, 0.0f, 0.36f, 1.6f, r, 0.0f, 2.0f * PI, 0.035f );
        glow( 0.0f, 0.345f, 1.6f, { 0.34f, 0.01f, 0.34f }, Warm );
        ball( metal, Silver, 0.0f, 0.62f, 1.6f, { 0.27f, 0.24f, 0.27f }, 0.0f, 12 );
        steam( 0.0f, 0.95f, 1.6f, 0.11f );
        soft( cloth, Teal, place( -1.95f, 0.62f, 1.2f, 0.7f ), 0.4f, 0.07f, 0.3f, 0.06f );
        soft( cloth, Wool, place( 1.55f, 0.62f, 0.55f, -0.4f ), 0.32f, 0.08f, 0.26f, 0.07f );
        icewall( -3.6f, 3.6f, -0.45f, 1.5f, 4 );
        light( 0.0f, 1.2f, 2.2f, "fire", 5.0f, 4.4f, 0.25f );
        light( 0.0f, 2.4f, 1.2f, "soft", 4.0f, 4.4f );
        block( 0.0f, 1.6f, 0.6f );
        for ( float x = -3.2f; x <= 3.3f; x += 1.6f ) block( x, -0.4f, 0.7f );
    }
    else if ( name == "kr_melter" )
    {
        // The water melter: a great funnel of ice chunks fed by a belt, the warm drum under it, the tap with a queue of
        // cans and the meter with its strokes.
        cyl( enamel, Slate, -0.9f, 0.0f, 0.9f, 1.25f, 0.25f, 32 );
        cyl( enamel, Door, -0.9f, 0.25f, 0.9f, 1.1f, 1.15f, 32 );
        for ( float y : { 0.35f, 0.85f, 1.3f } ) cyl( metal, Silver, -0.9f, y, 0.9f, 1.13f, 0.07f, 32 );
        for ( int i = 0; i < 7; ++i )
            glow( -0.9f + 1.11f * cosf( 0.35f + i * 0.4f ), 0.6f, 0.9f + 1.11f * sinf( 0.35f + i * 0.4f ),
                  { 0.05f, 0.16f, 0.05f }, Warm );
        lathe( enamel, Teal, -0.9f, 1.4f, 0.9f, { { 0.55f, 0.0f }, { 0.75f, 0.2f }, { 1.5f, 1.1f }, { 1.6f, 1.2f } },
               24 );
        hoop( metal, Silver, -0.9f, 2.62f, 0.9f, 0.01f, 0.0f, 2.0f * PI, 0.02f );
        arc( metal, Brass, -0.9f, 2.6f, 0.9f, 1.6f, 0.0f, 2.0f * PI, 0.07f );
        for ( int i = 0; i < 18; ++i )
            lump( -0.9f + 2.2f * ( rnd( i ) - 0.5f ), 2.5f + 0.35f * rnd( i + 9 ),
                  0.9f + 1.9f * ( rnd( i + 30 ) - 0.5f ), { 0.28f, 0.24f, 0.27f }, i );
        // The belt up from the right.
        const Matrix belt = by( place( 1.85f, 1.65f, 0.9f ), 0.0f, 0.0f, 0.0f, 0.55f );
        soft( metal, Night, belt, 1.7f, 0.07f, 0.45f, 0.02f );
        for ( float z : { -0.48f, 0.48f } ) box( enamel, Hazard, by( belt, 0.0f, 0.09f, z ), 1.7f, 0.08f, 0.035f );
        for ( int i = 0; i < 4; ++i )
            soft( enamel, i % 2 ? Ice : IceDeep, by( belt, -1.2f + i * 0.8f, 0.25f, 0.0f ), 0.18f, 0.17f, 0.22f,
                  0.06f );
        for ( float x : { 1.4f, 2.9f } )
            box( metal, Iron, place( x, ( x < 2.0f ? 0.75f : 0.3f ), 0.9f ), 0.07f, ( x < 2.0f ? 0.75f : 0.3f ), 0.4f );
        soft( enamel, Slate, place( 3.4f, 0.25f, 0.9f ), 0.55f, 0.25f, 0.6f, 0.06f );
        // The tap, the basin, the cans waiting.
        pipe( metal, Brass, { { -0.9f, 0.9f, 2.0f }, { -0.9f, 0.9f, 2.45f }, { -0.9f, 0.62f, 2.45f } }, 0.07f );
        wheel( Hazard, -0.9f, 1.15f, 2.18f, 0.2f );
        cyl( metal, Silver, -0.9f, 0.0f, 2.5f, 0.45f, 0.16f, 20 );
        glow( -0.9f, 0.17f, 2.5f, { 0.28f, 0.006f, 0.28f }, Cool );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = 0.1f + i * 0.45f + 0.1f * rnd( i ), z = 2.5f + 0.25f * ( i % 2 );
            cyl( enamel, i % 3 == 0 ? Door : ( i % 3 == 1 ? Cream : Teal ), x, 0.0f, z, 0.19f, 0.46f, 12 );
            hoop( metal, Night, x, 0.46f, z, 0.11f, 0.0f, PI, 0.022f );
        }
        steam( -2.2f, 1.6f, 0.5f, 0.16f );
        soft( enamel, Cream, place( -3.0f, 1.3f, 0.7f ), 0.42f, 0.5f, 0.08f, 0.05f );
        show( "kr_meter", place( -3.0f, 1.32f, 0.7f ), 0.0f, 0.34f, 0.36f, 0.09f, false );
        pipe( metal, Iron, { { -3.0f, 0.0f, 0.7f }, { -3.0f, 0.8f, 0.7f } }, 0.05f );
        icewall( -4.2f, 4.2f, -0.55f, 2.4f, 5 );
        light( -0.9f, 1.4f, 2.8f, "fire", 4.6f, 4.2f );
        light( 1.6f, 3.0f, 2.0f, "white", 3.4f, 4.4f );
        light( -3.0f, 2.2f, 1.6f, "cold", 2.0f, 3.0f );
        block( -0.9f, 0.9f, 1.3f );
        for ( float x : { 0.9f, 2.2f, 3.4f } ) block( x, 0.9f, 0.62f );
        block( -0.9f, 2.5f, 0.45f );
        block( 1.2f, 2.6f, 0.5f );
        for ( float x = -3.6f; x <= 3.7f; x += 1.8f ) block( x, -0.45f, 0.65f );
    }
    else if ( name == "kr_robot" )
    {
        // The family's old care robot, smashed: its torso on its side with the chest plate torn, the head rolled away,
        // one arm still holding the cup, parts scattered round the chalk outline; the door behind it, the grandmother's
        // chair.
        icewall( -3.6f, 3.6f, 0.1f, 2.9f, 6 );
        door( -2.1f, 0.62f, 0.55f, 2.0f, 0 );
        cyl( enamel, Night, 0.55f, 0.0f, 2.2f, 1.7f, 0.012f, 40 );
        arc( enamel, Snow, 0.55f, 0.03f, 2.2f, 1.62f, 0.4f, 5.7f, 0.022f );
        const Matrix torso = place( 0.4f, 0.4f, 2.0f, 0.5f );
        soft( enamel, Cream, torso, 0.68f, 0.38f, 0.44f, 0.26f );
        soft( enamel, Teal, by( torso, 0.42f, 0.0f, 0.0f ), 0.14f, 0.4f, 0.46f, 0.1f );
        box( metal, Night, by( torso, -0.1f, 0.34f, 0.1f ), 0.28f, 0.05f, 0.22f );
        for ( int i = 0; i < 9; ++i )
            pipe( enamel, i % 3 == 0 ? Wool : ( i % 3 == 1 ? Hazard : Teal ),
                  { { 0.2f, 0.75f, 2.05f },
                    { 0.3f + 1.0f * ( rnd( i ) - 0.5f ), 0.95f, 2.3f + 0.6f * ( rnd( i + 4 ) - 0.5f ) },
                    { 0.2f + 1.8f * ( rnd( i + 8 ) - 0.5f ), 0.04f, 2.7f + 0.6f * rnd( i + 12 ) } },
                  0.022f );
        ball( enamel, Cream, -1.25f, 0.34f, 2.95f, { 0.36f, 0.34f, 0.36f }, 0.0f, 14 );
        ball( metal, Night, -1.12f, 0.37f, 3.24f, { 0.22f, 0.12f, 0.1f } );
        glow( -1.08f, 0.4f, 3.34f, { 0.04f, 0.022f, 0.01f }, Stop );
        pipe( metal, Silver, { { 0.95f, 0.35f, 1.8f }, { 1.8f, 0.12f, 1.55f }, { 2.25f, 0.14f, 2.3f } }, 0.11f );
        ball( metal, Iron, 1.8f, 0.14f, 1.55f, { 0.16f, 0.14f, 0.16f } );
        cyl( enamel, Door, 2.4f, 0.0f, 2.45f, 0.13f, 0.2f, 12 );
        for ( int i = 0; i < 16; ++i )
            box( metal, i % 2 ? Silver : Iron,
                 by( place( -0.9f + 3.2f * rnd( i + 20 ), 0.05f, 1.2f + 2.2f * rnd( i + 40 ), rnd( i ) * 6.0f ), 0, 0,
                     0, rnd( i + 9 ) * 0.6f ),
                 0.1f + 0.08f * rnd( i + 2 ), 0.03f, 0.05f );
        // The chair by the door, a blanket on it: she watched.
        soft( enamel, Slate, place( -2.55f, 0.46f, 1.8f, 0.6f ), 0.3f, 0.06f, 0.3f, 0.04f );
        soft( enamel, Slate, place( -2.75f, 0.95f, 1.62f, 0.6f ), 0.3f, 0.44f, 0.06f, 0.05f );
        box( metal, Iron, place( -2.55f, 0.22f, 1.8f, 0.6f ), 0.2f, 0.22f, 0.2f );
        soft( cloth, Wool, place( -2.5f, 0.6f, 1.86f, 0.6f ), 0.3f, 0.07f, 0.26f, 0.06f );
        light( 0.5f, 3.0f, 3.0f, "white", 5.2f, 4.8f );
        light( -2.1f, 2.0f, 1.7f, "amber", 3.2f, 3.4f );
        light( 1.5f, 0.6f, 2.6f, "red", 1.8f, 2.6f, 0.7f );
        for ( float x = -3.2f; x <= 3.3f; x += 1.6f ) block( x, 0.2f, 0.7f );
        block( 0.4f, 2.0f, 0.75f );
        block( -2.6f, 1.75f, 0.4f );
    }
    else if ( name == "kr_bunks" )
    {
        // The barracks: two tiers of bunks in a long row, kit hanging at each, helmets on the rail, boots below, the
        // duty board at the end.
        box( enamel, Slate, place( 0.0f, 1.5f, 0.05f ), 4.3f, 1.5f, 0.05f );
        for ( int k = 0; k < 4; ++k )
        {
            const float x = -3.0f + k * 1.95f;
            for ( float s : { -0.9f, 0.9f } ) box( metal, Silver, place( x + s, 1.25f, 1.05f ), 0.045f, 1.25f, 0.045f );
            for ( float y : { 0.42f, 1.55f } )
            {
                soft( enamel, Night, place( x, y, 0.62f ), 0.92f, 0.07f, 0.52f, 0.03f );
                soft( cloth, Olive, place( x + 0.1f, y + 0.14f, 0.64f ), 0.8f, 0.09f, 0.47f, 0.07f );
                soft( cloth, Cream, place( x - 0.66f, y + 0.24f, 0.62f ), 0.2f, 0.08f, 0.34f, 0.07f );
                if ( ( k + (int)y ) % 2 == 0 )
                    soft( cloth, Wool, place( x + 0.4f, y + 0.22f, 0.7f ), 0.34f, 0.05f, 0.46f, 0.05f );
            }
            soft( cloth, Canvas, place( x + 0.55f, 2.2f, 0.25f ), 0.24f, 0.34f, 0.16f, 0.1f );
            ball( enamel, Teal, x - 0.45f, 2.55f, 0.28f, { 0.2f, 0.17f, 0.22f }, 0.0f, 10 );
            glow( x - 0.45f, 2.55f, 0.5f, { 0.12f, 0.025f, 0.01f }, Cool );
            rod( metal, Door, x, 2.36f, 0.14f, 0.022f, 1.8f, 6 );
            for ( float s : { -0.18f, 0.18f } )
                soft( enamel, Night, place( x + s, 0.14f, 1.42f ), 0.11f, 0.14f, 0.2f, 0.06f );
            soft( enamel, Olive, place( x - 0.55f, 0.18f, 1.4f ), 0.26f, 0.18f, 0.2f, 0.03f );
            box( enamel, Cream, place( x - 0.55f, 0.24f, 1.61f ), 0.1f, 0.05f, 0.004f );
            block( x, 0.65f, 0.9f );
            light( x, 2.0f, 1.7f, "soft", 1.8f, 2.6f );
        }
        soft( enamel, Cream, place( 4.0f, 1.6f, 0.2f ), 0.45f, 0.7f, 0.04f, 0.02f );
        show( "kr_duty", place( 4.0f, 1.6f, 0.2f ), 0.0f, 0.38f, 0.6f, 0.05f, false );
        light( 0.0f, 3.0f, 2.2f, "white", 3.4f, 5.0f );
    }
    else if ( name == "kr_maptable" )
    {
        // The map table: a long lit top with the ring on it and pins with threads, maps rolled at the end, stools and a
        // hanging lamp on its arm.
        box( cloth, Night, place( 0.0f, 0.012f, 1.5f ), 3.3f, 0.012f, 1.45f );
        soft( enamel, Teal, place( 0.0f, 0.45f, 1.5f ), 1.7f, 0.45f, 0.72f, 0.1f );
        soft( enamel, Slate, place( 0.0f, 0.95f, 1.5f ), 2.2f, 0.07f, 1.0f, 0.04f );
        show( "kr_map", place( 0.0f, 1.025f, 1.5f ), 0.0f, 2.05f, 0.88f, 0.005f, true );
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -1.6f + 3.2f * rnd( i ), z = 0.85f + 1.3f * rnd( i + 7 );
            cyl( metal, Brass, x, 1.02f, z, 0.018f, 0.16f, 6 );
            ball( enamel, i % 3 ? Door : Wool, x, 1.2f, z, { 0.055f, 0.05f, 0.055f } );
        }
        for ( int i = 0; i < 4; ++i )
            rod( enamel, i % 2 ? Cream : Canvas, 1.75f, 1.08f + 0.02f * i, 0.75f + i * 0.16f, 0.07f, 0.7f, 10 );
        for ( float x : { -2.6f, 2.6f } )
        {
            cyl( metal, Iron, x, 0.0f, 1.9f, 0.06f, 0.55f, 8 );
            soft( cloth, Olive, place( x, 0.6f, 1.9f ), 0.3f, 0.07f, 0.3f, 0.07f );
            block( x, 1.9f, 0.34f );
        }
        for ( float x : { -0.9f, 0.9f } )
        {
            cyl( metal, Iron, x, 0.0f, 2.85f, 0.06f, 0.55f, 8 );
            soft( cloth, Olive, place( x, 0.6f, 2.85f ), 0.3f, 0.07f, 0.3f, 0.07f );
        }
        box( enamel, Night, place( 0.0f, 2.2f, 0.12f ), 2.6f, 0.95f, 0.08f );
        show( "kr_plan", place( 0.0f, 2.2f, 0.12f ), 0.0f, 2.45f, 0.82f, 0.09f, false );
        pipe( metal, Silver, { { -2.9f, 0.0f, 0.3f }, { -2.9f, 3.0f, 0.3f }, { -0.2f, 3.0f, 1.45f } }, 0.05f );
        lathe( enamel, Door, -0.1f, 2.7f, 1.48f, { { 0.5f, 0.0f }, { 0.22f, 0.24f }, { 0.0f, 0.28f } } );
        glow( -0.1f, 2.72f, 1.48f, { 0.28f, 0.012f, 0.28f }, Lamp );
        light( -0.1f, 2.5f, 1.6f, "soft", 6.0f, 4.4f );
        light( 2.6f, 2.4f, 1.0f, "teal", 2.4f, 3.6f );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, 1.5f, 0.95f );
    }
    else if ( name == "kr_target" )
    {
        // The training: a maintenance spider strapped to a turning target frame, rings painted behind, the trainees'
        // line on the floor with three cut-off tools on stands.
        soft( enamel, Slate, place( 0.0f, 2.0f, 0.2f ), 2.9f, 1.9f, 0.14f, 0.1f );
        for ( int i = 0; i < 4; ++i )
            hoop( enamel, i % 2 ? Cream : Wool, 0.0f, 2.0f, 0.4f + i * 0.012f, 1.7f - i * 0.4f, 0.0f, 2.0f * PI,
                  0.11f );
        hoop( metal, Hazard, 0.0f, 2.0f, 0.75f, 1.3f, 0.0f, 2.0f * PI, 0.09f );
        for ( int i = 0; i < 4; ++i )
            pipe( metal, Iron,
                  { { 0.0f, 2.0f, 0.75f },
                    { 1.3f * cosf( i * PI * 0.5f + 0.78f ), 2.0f + 1.3f * sinf( i * PI * 0.5f + 0.78f ), 0.75f } },
                  0.05f );
        ball( enamel, Cream, 0.0f, 2.0f, 1.0f, { 0.52f, 0.4f, 0.3f }, 0.0f, 14 );
        ball( enamel, Door, 0.0f, 2.02f, 1.27f, { 0.3f, 0.24f, 0.14f }, 0.0f, 12 );
        glow( 0.0f, 2.04f, 1.43f, { 0.08f, 0.06f, 0.015f }, Cool );
        for ( int i = 0; i < 8; ++i )
        {
            const float s = i < 4 ? -1.0f : 1.0f, y = 2.0f + ( i % 4 - 1.5f ) * 0.48f;
            pipe( metal, Night,
                  { { s * 0.4f, 2.0f + ( y - 2.0f ) * 0.4f, 1.0f },
                    { s * 0.95f, y + 0.35f, 1.2f },
                    { s * 1.28f, y, 0.85f } },
                  0.055f );
        }
        box( metal, Iron, place( 0.0f, 0.5f, 0.7f ), 0.12f, 0.5f, 0.12f );
        soft( enamel, Night, place( 0.0f, 0.12f, 0.8f ), 0.85f, 0.12f, 0.55f, 0.04f );
        for ( int i = 0; i < 14; ++i )
            box( enamel, i % 2 ? Night : Hazard, place( -2.6f + i * 0.4f, 0.012f, 2.75f ), 0.2f, 0.012f, 0.09f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.7f + i * 1.7f;
            cyl( metal, Silver, x, 0.0f, 3.2f, 0.06f, 0.95f, 8 );
            soft( enamel, Teal, place( x, 1.05f, 3.2f ), 0.3f, 0.09f, 0.12f, 0.04f );
            pipe( metal, Door, { { x + 0.3f, 1.05f, 3.2f }, { x + 0.55f, 1.1f, 3.05f } }, 0.035f );
            glow( x + 0.58f, 1.11f, 3.02f, { 0.035f, 0.035f, 0.035f }, Cool );
            block( x, 3.2f, 0.3f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Silver, { { s * 3.4f, 0.0f, 1.2f }, { s * 3.4f, 3.0f, 1.2f } }, 0.06f );
            soft( enamel, Night, place( s * 3.3f, 3.1f, 1.35f, -s * 0.5f ), 0.24f, 0.17f, 0.14f, 0.04f );
            glow( s * 3.18f, 3.08f, 1.5f, { 0.15f, 0.1f, 0.012f }, Lamp );
            light( s * 2.4f, 2.8f, 2.4f, "white", 4.0f, 4.4f );
        }
        light( 0.0f, 1.4f, 2.0f, "red", 2.0f, 3.0f );
        for ( float x : { -2.2f, -0.8f, 0.6f, 2.0f } ) block( x, 0.6f, 0.75f );
    }
    else if ( name == "kr_jetty" )
    {
        // The jetty out over the gap: ribbed planks of steel, rails with lamps, a brass telescope on its tripod aimed
        // at the ring, a windbreak of canvas, lumps of the ring floating close by.
        for ( int i = 0; i < 16; ++i )
            soft( metal, i % 2 ? Silver : Iron, place( -3.75f + i * 0.5f, 0.05f, 1.4f ), 0.23f, 0.05f, 1.25f, 0.015f );
        for ( float z : { 0.12f, 2.68f } ) soft( enamel, Door, place( 0.0f, 0.09f, z ), 4.05f, 0.09f, 0.1f, 0.03f );
        for ( float x = -3.8f; x <= 3.9f; x += 0.95f )
            box( metal, Silver, place( x, 0.55f, 0.12f ), 0.035f, 0.5f, 0.035f );
        rod( metal, Brass, 0.0f, 1.05f, 0.12f, 0.045f, 7.8f, 10 );
        for ( float x : { -3.8f, 0.0f, 3.8f } )
        {
            pipe( metal, Silver, { { x, 0.0f, 0.12f }, { x, 2.4f, 0.12f } }, 0.06f );
            ball( enamel, Night, x, 2.55f, 0.12f, { 0.14f, 0.17f, 0.14f } );
            glow( x, 2.55f, 0.26f, { 0.09f, 0.11f, 0.012f }, Warm );
            light( x, 2.3f, 1.1f, "amber", 3.0f, 3.8f );
        }
        // The telescope.
        for ( float a : { 0.6f, 2.7f, 4.6f } )
            pipe( metal, Iron, { { 1.6f, 1.15f, 1.1f }, { 1.6f + 0.5f * cosf( a ), 0.08f, 1.1f + 0.5f * sinf( a ) } },
                  0.04f );
        const Matrix tube = MatrixMultiply( MatrixRotateX( -0.45f ), place( 1.6f, 1.45f, 0.9f, -0.2f ) );
        soft( enamel, Brass, tube, 0.17f, 0.17f, 0.85f, 0.15f );
        soft( enamel, Night, by( tube, 0.0f, 0.0f, -0.92f ), 0.23f, 0.23f, 0.1f, 0.18f );
        soft( enamel, Night, by( tube, 0.0f, 0.0f, 0.95f ), 0.09f, 0.09f, 0.14f, 0.07f );
        for ( int i = 0; i < 6; ++i )
            soft( cloth, i % 2 ? Teal : Cream, place( -3.4f + i * 0.55f, 0.8f, 0.3f ), 0.27f, 0.55f, 0.04f, 0.03f );
        soft( enamel, DoorDark, place( -2.2f, 0.45f, 1.0f ), 0.95f, 0.08f, 0.26f, 0.05f );
        for ( float x : { -3.0f, -1.4f } ) box( metal, Iron, place( x, 0.24f, 1.0f ), 0.05f, 0.18f, 0.2f );
        cyl( enamel, Cream, -1.7f, 0.53f, 1.0f, 0.09f, 0.15f, 10 );
        for ( int i = 0; i < 12; ++i )
            lump( -5.5f + 11.0f * rnd( i ), 0.4f + 2.6f * rnd( i + 20 ), -1.6f - 2.2f * rnd( i + 40 ),
                  { 0.35f + 0.5f * rnd( i + 3 ), 0.3f + 0.4f * rnd( i + 7 ), 0.4f }, i );
        light( 0.0f, 1.8f, -1.4f, "teal", 4.5f, 5.5f );
        light( -2.2f, 1.6f, 1.8f, "soft", 2.0f, 3.0f );
        for ( float x = -3.6f; x <= 3.7f; x += 1.2f ) block( x, 0.2f, 0.4f );
        block( 1.6f, 1.1f, 0.5f );
        block( -2.2f, 1.0f, 0.6f );
    }
    else if ( name == "kr_saw" )
    {
        // The ice saw: a great toothed wheel in its guard on a carriage and rails, the block half cut with its kerf,
        // the motor, the chips flying.
        for ( float z : { 0.7f, 2.3f } ) box( metal, Iron, place( 0.0f, 0.06f, z ), 4.0f, 0.06f, 0.07f );
        for ( int i = 0; i < 9; ++i ) box( metal, Night, place( -3.6f + i * 0.9f, 0.03f, 1.5f ), 0.1f, 0.03f, 1.0f );
        soft( enamel, Ice, place( -2.0f, 0.95f, 1.1f ), 1.35f, 0.95f, 0.75f, 0.16f );
        soft( enamel, IceDeep, place( -2.9f, 2.2f, 1.0f, 0.3f ), 0.55f, 0.32f, 0.5f, 0.14f );
        snow( -1.8f, 1.95f, 1.1f, 1.1f, 0.6f );
        box( enamel, Night, place( -0.75f, 1.0f, 1.86f ), 0.05f, 0.95f, 0.02f );   // the kerf
        soft( enamel, Door, place( 1.45f, 0.45f, 1.55f ), 1.05f, 0.3f, 0.82f, 0.1f );
        for ( float x : { 0.65f, 2.25f } )
            for ( float z : { 0.7f, 2.3f } ) drum( metal, Night, x, 0.22f, z, 0.22f, 0.12f, 0.0f, 16 );
        drum( metal, Silver, 0.45f, 1.5f, 1.7f, 1.25f, 0.06f, 0.0f, 40 );
        for ( int i = 0; i < 24; ++i )
        {
            const float a = i * PI / 12.0f;
            box( metal, Silver, by( place( 0.45f + 1.28f * cosf( a ), 1.5f + 1.28f * sinf( a ), 1.7f ), 0, 0, 0, a ),
                 0.1f, 0.06f, 0.035f );
        }
        drum( metal, Night, 0.45f, 1.5f, 1.78f, 0.34f, 0.12f, 0.0f, 20 );
        hoop( enamel, Hazard, 0.45f, 1.5f, 1.66f, 1.42f, -0.2f, PI * 0.9f, 0.11f );
        soft( enamel, Teal, place( 2.15f, 1.3f, 1.45f ), 0.5f, 0.55f, 0.5f, 0.16f );
        for ( int i = 0; i < 5; ++i )
            box( metal, Silver, place( 2.15f, 0.9f + i * 0.2f, 1.45f ), 0.53f, 0.035f, 0.53f );
        pipe( metal, Night, { { 2.6f, 1.6f, 1.45f }, { 3.4f, 1.9f, 1.2f }, { 3.8f, 0.1f, 0.6f } }, 0.07f );
        gauge( 2.15f, 2.1f, 1.72f, 0.17f, 0.6f, true );
        for ( int i = 0; i < 26; ++i )
            ball( enamel, Snow, -0.8f - 0.9f * rnd( i ), 0.05f + 1.8f * rnd( i + 9 ) * rnd( i + 19 ),
                  1.9f + 0.7f * rnd( i + 29 ), { 0.05f, 0.04f, 0.05f }, 0.4f, 4 );
        icewall( -4.4f, 4.4f, -0.35f, 2.2f, 8 );
        light( -0.8f, 2.8f, 2.6f, "white", 4.8f, 4.8f );
        light( 2.2f, 1.8f, 2.6f, "fire", 3.0f, 3.6f );
        light( -3.0f, 2.4f, 2.2f, "cold", 2.8f, 4.0f );
        block( -2.0f, 1.1f, 1.3f );
        for ( float x : { 0.5f, 1.9f } ) block( x, 1.6f, 0.9f );
        for ( float x = -3.6f; x <= 3.7f; x += 1.8f ) block( x, -0.3f, 0.65f );
    }
    else if ( name == "kr_teatable" )
    {
        // The tea room: a round table laid for two under a warm hanging lamp, the two chairs, the samovar on the
        // sideboard, a window of the ring, the rug.
        soft( enamel, DoorDark, place( 0.0f, 1.6f, 0.14f ), 3.3f, 1.6f, 0.14f, 0.1f );
        for ( int i = 0; i < 11; ++i )
            soft( enamel, i % 2 ? Door : DoorDark, place( -2.75f + i * 0.55f, 0.55f, 0.32f ), 0.24f, 0.55f, 0.05f,
                  0.05f );
        soft( enamel, Night, place( -1.7f, 1.95f, 0.34f ), 0.92f, 0.62f, 0.06f, 0.14f );
        show( "kr_window", place( -1.7f, 1.95f, 0.34f ), 0.0f, 0.82f, 0.52f, 0.07f, false );
        cyl( cloth, Wool, 0.3f, 0.0f, 2.25f, 1.95f, 0.014f, 48 );
        cyl( cloth, Cream, 0.3f, 0.012f, 2.25f, 1.55f, 0.008f, 48 );
        cyl( cloth, Teal, 0.3f, 0.018f, 2.25f, 1.15f, 0.008f, 48 );
        cyl( metal, Brass, 0.3f, 0.0f, 2.25f, 0.11f, 0.85f, 12 );
        cyl( metal, Night, 0.3f, 0.0f, 2.25f, 0.45f, 0.05f, 24 );
        cyl( enamel, Cream, 0.3f, 0.85f, 2.25f, 0.9f, 0.07f, 40 );
        arc( metal, Brass, 0.3f, 0.9f, 2.25f, 0.9f, 0.0f, 2.0f * PI, 0.022f );
        for ( float s : { -1.0f, 1.0f } )
        {
            cyl( enamel, Snow, 0.3f + s * 0.48f, 0.92f, 2.25f, 0.2f, 0.02f, 20 );
            cyl( enamel, Teal, 0.3f + s * 0.48f, 0.94f, 2.25f, 0.09f, 0.12f, 12 );
            hoop( metal, Teal, 0.3f + s * 0.6f, 1.0f, 2.25f, 0.05f, 0.0f, 2.0f * PI, 0.012f );
            box( metal, Silver, place( 0.3f + s * 0.48f, 0.93f, 2.55f ), 0.12f, 0.006f, 0.012f );
            const float x = 0.3f + s * 1.55f;
            soft( enamel, Slate, place( x, 0.5f, 2.25f ), 0.3f, 0.06f, 0.3f, 0.05f );
            soft( cloth, Wool, place( x, 0.58f, 2.25f ), 0.26f, 0.05f, 0.26f, 0.045f );
            soft( enamel, Slate, place( x + s * 0.3f, 1.05f, 2.25f ), 0.06f, 0.5f, 0.3f, 0.05f );
            box( metal, Iron, place( x, 0.23f, 2.25f ), 0.06f, 0.23f, 0.06f );
            block( x, 2.25f, 0.4f );
        }
        lathe( metal, Brass, 0.3f, 0.92f, 2.25f,
               { { 0.12f, 0.0f }, { 0.19f, 0.12f }, { 0.08f, 0.26f }, { 0.11f, 0.3f }, { 0.0f, 0.33f } } );
        steam( 0.3f, 1.35f, 2.25f, 0.07f );
        // The lamp over the table.
        pipe( metal, Night, { { 0.3f, 3.5f, 0.3f }, { 0.3f, 3.5f, 2.25f }, { 0.3f, 2.85f, 2.25f } }, 0.03f );
        lathe( cloth, Door, 0.3f, 2.5f, 2.25f,
               { { 0.62f, 0.0f }, { 0.4f, 0.28f }, { 0.08f, 0.38f }, { 0.0f, 0.39f } } );
        glow( 0.3f, 2.51f, 2.25f, { 0.34f, 0.01f, 0.34f }, Warm );
        soft( enamel, Slate, place( 2.15f, 0.55f, 0.72f ), 0.85f, 0.55f, 0.36f, 0.06f );
        lathe(
            metal, Brass, 2.0f, 1.1f, 0.72f,
            { { 0.2f, 0.0f }, { 0.34f, 0.25f }, { 0.3f, 0.6f }, { 0.12f, 0.72f }, { 0.16f, 0.82f }, { 0.0f, 0.86f } } );
        for ( int i = 0; i < 4; ++i )
            cyl( enamel, i % 2 ? Cream : Teal, 2.55f + ( i % 2 ) * 0.2f, 1.1f, 0.62f + ( i / 2 ) * 0.22f, 0.07f, 0.11f,
                 10 );
        light( 0.3f, 2.2f, 2.4f, "soft", 7.0f, 4.6f );
        light( 2.1f, 2.0f, 1.6f, "amber", 2.6f, 3.4f );
        light( -1.7f, 2.0f, 1.3f, "teal", 2.4f, 3.2f );
        block( 0.3f, 2.25f, 0.95f );
        block( 2.15f, 0.72f, 0.8f );
    }
    else if ( name == "kr_gate" )
    {
        // The meeting place: the town's beacon gate, two pillars of ice bound with steel, a beam across with its lamps,
        // the Unbedingten's banner and the pair of signal fires.
        icewall( -6.6f, -3.3f, 0.25f, 3.0f, 9 );
        icewall( 3.3f, 6.6f, 0.25f, 3.0f, 10 );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Ice, place( s * 2.7f, 2.0f, 0.6f ), 0.55f, 2.0f, 0.55f, 0.24f );
            for ( float y : { 0.6f, 1.9f, 3.2f } )
                soft( metal, Night, place( s * 2.7f, y, 0.6f ), 0.6f, 0.11f, 0.6f, 0.04f );
            cyl( metal, Night, s * 2.7f, 4.0f, 0.6f, 0.4f, 0.25f, 16 );
            column( s * 2.7f, 4.6f, 0.6f, 0.24f, 0.32f, Warm );
            ball( enamel, Door, s * 2.7f, 4.35f, 0.6f, { 0.28f, 0.34f, 0.28f }, 0.4f );
            light( s * 2.7f, 3.8f, 1.9f, "fire", 6.0f, 5.0f, 0.3f );
            block( s * 2.7f, 0.6f, 0.7f );
        }
        girder( metal, Silver, 0.0f, 3.75f, 0.6f, 2.75f, 0.2f, 0.28f );
        for ( int i = -3; i <= 3; ++i )
        {
            glow( i * 0.66f, 3.45f, 0.78f, { 0.09f, 0.07f, 0.05f }, i % 2 ? Lamp : Cool );
            icicle( i * 0.66f + 0.3f, 3.5f, 0.6f, 0.35f );
        }
        soft( cloth, Wool, place( 0.0f, 2.45f, 0.45f ), 1.15f, 1.1f, 0.03f, 0.02f );
        hoop( enamel, Cream, 0.0f, 2.6f, 0.52f, 0.55f, 0.0f, 2.0f * PI, 0.09f );
        box( enamel, Cream, place( 0.0f, 2.6f, 0.52f ), 0.07f, 0.7f, 0.014f );
        for ( int i = 0; i < 3; ++i )
            soft( enamel, i % 2 ? Silver : Slate, place( 0.0f, 0.06f + ( 2 - i ) * 0.09f, 1.3f + i * 0.34f ),
                  2.0f + i * 0.25f, 0.06f + ( 2 - i ) * 0.09f, 0.2f, 0.03f );
        light( 0.0f, 3.2f, 2.2f, "white", 4.4f, 5.0f );
        light( -5.0f, 2.4f, 2.2f, "cold", 3.4f, 4.6f );
        light( 5.0f, 2.4f, 2.2f, "cold", 3.4f, 4.6f );
        for ( float x = -6.2f; x <= -3.3f; x += 1.4f ) block( x, 0.3f, 0.7f );
        for ( float x = 3.4f; x <= 6.3f; x += 1.4f ) block( x, 0.3f, 0.7f );
    }
    // Fillers, each section's own.
    else if ( name == "kr_bollard" )   // the landing: a bollard with a coil of line
    {
        cyl( metal, Night, 0.0f, 0.0f, 0.4f, 0.34f, 0.1f, 16 );
        cyl( enamel, Door, 0.0f, 0.1f, 0.4f, 0.2f, 0.6f, 14 );
        cyl( metal, Silver, 0.0f, 0.7f, 0.4f, 0.27f, 0.1f, 16 );
        for ( int i = 0; i < 4; ++i )
            arc( cloth, Canvas, 0.45f, 0.05f + i * 0.055f, 0.55f, 0.32f - i * 0.025f, 0.0f, 2.0f * PI, 0.04f );
        snow( 0.0f, 0.84f, 0.4f, 0.2f, 0.2f );
        block( 0.2f, 0.45f, 0.55f );
    }
    else if ( name == "kr_tongs" )   // the landing: ice tongs and hooks on a rack with a block
    {
        for ( float x : { -0.8f, 0.8f } ) box( metal, Iron, place( x, 0.75f, 0.2f ), 0.05f, 0.75f, 0.05f );
        rod( metal, Silver, 0.0f, 1.45f, 0.22f, 0.035f, 1.7f, 8 );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.5f + i * 0.5f;
            pipe( metal, i == 1 ? Hazard : Night,
                  { { x, 1.45f, 0.26f }, { x - 0.16f, 0.95f, 0.3f }, { x, 0.7f, 0.3f } }, 0.028f );
            pipe( metal, i == 1 ? Hazard : Night,
                  { { x, 1.45f, 0.26f }, { x + 0.16f, 0.95f, 0.3f }, { x, 0.7f, 0.3f } }, 0.028f );
        }
        soft( enamel, Ice, place( 0.1f, 0.24f, 0.55f, 0.3f ), 0.32f, 0.24f, 0.26f, 0.08f );
        block( 0.0f, 0.4f, 0.8f );
    }
    else if ( name == "kr_stall" )   // the street: a little heated stall of jars
    {
        soft( enamel, Teal, place( 0.0f, 0.45f, 0.45f ), 0.85f, 0.45f, 0.35f, 0.06f );
        for ( int i = 0; i < 5; ++i )
            cyl( enamel, i % 2 ? Door : Cream, -0.6f + i * 0.3f, 0.9f, 0.5f, 0.11f, 0.22f + 0.08f * ( i % 3 ), 10 );
        for ( float x : { -0.8f, 0.8f } ) pipe( metal, Silver, { { x, 0.9f, 0.2f }, { x, 1.75f, 0.2f } }, 0.035f );
        for ( int i = 0; i < 4; ++i )
            soft( cloth, i % 2 ? Cream : Wool,
                  MatrixMultiply( MatrixRotateX( 0.35f ), place( -0.62f + i * 0.41f, 1.78f, 0.45f ) ), 0.2f, 0.03f,
                  0.42f, 0.02f );
        glow( 0.0f, 1.66f, 0.5f, { 0.55f, 0.015f, 0.05f }, Warm );
        light( 0.0f, 1.5f, 1.0f, "amber", 1.8f, 2.4f );
        block( 0.0f, 0.45f, 0.8f );
    }
    else if ( name == "kr_heater" )   // the street: a warm post people stand by
    {
        cyl( metal, Night, 0.0f, 0.0f, 0.45f, 0.4f, 0.08f, 20 );
        cyl( enamel, Slate, 0.0f, 0.08f, 0.45f, 0.16f, 0.5f, 14 );
        for ( int i = 0; i < 6; ++i ) cyl( metal, Silver, 0.0f, 0.62f + i * 0.1f, 0.45f, 0.24f, 0.04f, 20 );
        column( 0.0f, 0.9f, 0.45f, 0.15f, 0.29f, { 3.6f, 1.4f, 0.3f, 0.0f } );
        lathe( enamel, Door, 0.0f, 1.24f, 0.45f, { { 0.34f, 0.0f }, { 0.16f, 0.14f }, { 0.0f, 0.17f } } );
        light( 0.0f, 1.0f, 1.0f, "fire", 2.4f, 2.8f, 0.3f );
        block( 0.0f, 0.45f, 0.45f );
    }
    else if ( name == "kr_locker" )   // the barracks: a row of lockers with stencils
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.62f + i * 0.62f;
            soft( enamel, i == 1 ? Teal : Olive, place( x, 0.98f, 0.3f ), 0.29f, 0.98f, 0.25f, 0.03f );
            box( enamel, Cream, place( x, 1.6f, 0.56f ), 0.14f, 0.08f, 0.004f );
            for ( int k = 0; k < 3; ++k )
                box( metal, Night, place( x, 0.3f + k * 0.08f, 0.56f ), 0.16f, 0.015f, 0.004f );
            box( metal, Silver, place( x + 0.18f, 1.0f, 0.57f ), 0.02f, 0.1f, 0.015f );
        }
        block( 0.0f, 0.3f, 0.95f );
    }
    else if ( name == "kr_dummy" )   // the barracks: a practice core on a stand
    {
        cyl( metal, Night, 0.0f, 0.0f, 0.45f, 0.3f, 0.06f, 16 );
        cyl( metal, Silver, 0.0f, 0.06f, 0.45f, 0.05f, 0.9f, 10 );
        soft( enamel, Slate, place( 0.0f, 1.15f, 0.45f, 0.4f ), 0.26f, 0.22f, 0.22f, 0.07f );
        glow( 0.08f, 1.18f, 0.7f, { 0.08f, 0.04f, 0.01f }, Cool );
        for ( int i = 0; i < 4; ++i )
            pipe( enamel, i % 2 ? Wool : Hazard,
                  { { -0.1f + i * 0.07f, 1.0f, 0.55f }, { -0.35f + i * 0.2f, 0.04f, 0.9f } }, 0.02f );
        block( 0.0f, 0.45f, 0.4f );
    }
    else if ( name == "kr_sled" )   // the jetty: a sledge with its crate, rope
    {
        for ( float z : { 0.25f, 0.75f } )
            pipe( metal, Silver, { { -0.8f, 0.08f, z }, { 0.65f, 0.08f, z }, { 0.85f, 0.3f, z } }, 0.04f );
        soft( enamel, DoorDark, place( -0.05f, 0.22f, 0.5f ), 0.72f, 0.05f, 0.32f, 0.02f );
        soft( enamel, Olive, place( -0.25f, 0.53f, 0.5f, 0.12f ), 0.34f, 0.26f, 0.28f, 0.04f );
        box( enamel, Cream, place( -0.23f, 0.56f, 0.8f, 0.12f ), 0.12f, 0.07f, 0.004f );
        for ( int i = 0; i < 3; ++i )
            arc( cloth, Canvas, 0.4f, 0.3f + i * 0.05f, 0.5f, 0.22f - i * 0.02f, 0.0f, 2.0f * PI, 0.03f );
        block( 0.0f, 0.5f, 0.85f );
    }
    else if ( name == "kr_drift" )   // the jetty and the meeting: a drift of broken ice
    {
        for ( int i = 0; i < 10; ++i )
            lump( -0.75f + 1.5f * rnd( i ), 0.1f + 0.3f * rnd( i + 20 ) * ( i < 4 ), 0.25f + 0.55f * rnd( i + 40 ),
                  { 0.22f + 0.26f * rnd( i + 3 ), 0.16f + 0.24f * rnd( i + 9 ), 0.2f + 0.18f * rnd( i + 17 ) }, i );
        block( 0.0f, 0.4f, 0.8f );
    }
    else
    {
        m_painted = false;
        return false;
    }
    m_painted = false;
    return true;
}

}   // namespace spaceopera

/**
 * @file LevelMill2.cpp
 * @brief   What the rooms of the Mill the night shift rebuilt are known by (sets/muehle2.txt): the gate with the names
 *          begun on it, the mess under the old ladle, the tomato beds in slag cars, the tree in the crucible, the washing
 *          lines, the burning glasshouse, the loom made of a roller stand, the school benches under the crane, the port
 *          on the small sun with its new shutters, the light conductors, the wall of names, the engraver's scaffold and
 *          the docking ring with the flagship behind it.
 * @details Built with a piece's frame (LevelPieces.h). The works' old iron is kept and put to new use: rust and black
 *          steel, green in it, the little sun's orange.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::mill2( const std::string &name, unsigned v )
{
    if ( name.rfind( "mu_", 0 ) != 0 ) return false;
    const Color   Rust = { 136, 78, 50, 255 }, Soot = { 44, 40, 40, 255 }, Plate = { 96, 86, 80, 255 };
    const Color   Gilt = { 214, 166, 86, 255 }, Leaf = { 78, 140, 62, 255 }, Young = { 132, 182, 74, 255 };
    const Color   Fruit = { 214, 58, 36, 255 }, Earth = { 84, 58, 40, 255 }, Trunk = { 112, 80, 54, 255 };
    const Color   Linen = { 228, 222, 204, 255 }, Indigo = { 70, 98, 160, 255 }, Madder = { 176, 66, 52, 255 };
    const Color   Saffron = { 222, 160, 48, 255 }, Teal = { 58, 126, 118, 255 }, Silver = { 158, 164, 170, 255 };
    const Color   Crane = { 224, 170, 40, 255 }, Slab = { 58, 54, 60, 255 }, Skin = { 208, 168, 126, 255 };
    const Vector4 Sun = { 7.0f, 3.4f, 0.8f, 0.0f }, Ember = { 6.0f, 1.6f, 0.2f, 0.0f },
                  Warm = { 4.6f, 2.6f, 0.9f, 0.0f }, Name = { 2.6f, 2.0f, 1.2f, 0.0f },
                  Grow = { 3.4f, 1.8f, 4.0f, 0.0f }, Sky = { 1.6f, 2.8f, 4.2f, 0.0f },
                  Alarm = { 5.2f, 0.3f, 0.12f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rust = m_kit.m_rust;
    (void)v;

    // A row of rivets along x.
    auto rivets = [&]( float x0, float x1, float y, float z, float step )
    {
        for ( float x = x0; x <= x1; x += step ) ball( metal, Silver, x, y, z, { 0.05f, 0.05f, 0.035f }, 0.0f, 6 );
    };
    // A tomato plant on its stake: leaves and red fruit.
    auto tomato = [&]( float x, float y, float z, unsigned k )
    {
        pipe( metal, Trunk, { { x, y, z }, { x, y + 0.85f, z } }, 0.022f );
        for ( int i = 0; i < 4; ++i )
            ball( enamel, i % 2 ? Leaf : Young, x + 0.16f * ( rnd( k + i ) - 0.5f ), y + 0.16f + i * 0.19f,
                  z + 0.16f * ( rnd( k + i + 5 ) - 0.5f ), { 0.21f - i * 0.02f, 0.14f, 0.2f - i * 0.02f }, 0.55f, 6 );
        for ( int i = 0; i < 3; ++i )
            ball( enamel, Fruit, x + 0.3f * ( rnd( k + i + 11 ) - 0.5f ), y + 0.22f + 0.45f * rnd( k + i + 17 ),
                  z + 0.17f, { 0.075f, 0.072f, 0.075f }, 0.0f, 8 );
    };
    // A leafy crown of lumps.
    auto crown = [&]( float x, float y, float z, float r, unsigned k )
    {
        ball( enamel, Leaf, x, y, z, { r, r * 0.62f, r }, 0.4f, 10 );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = 6.28f * rnd( k + i );
            ball( enamel, i % 3 == 0 ? Young : Leaf, x + r * 0.8f * cosf( a ),
                  y + r * 0.3f * ( rnd( k + i + 9 ) - 0.3f ), z + r * 0.8f * sinf( a ),
                  { r * 0.42f, r * 0.3f, r * 0.42f }, 0.5f, 7 );
        }
    };
    // A small lamp on a stem.
    auto lamp = [&]( float x, float y, float z )
    {
        pipe( metal, Soot, { { x, y, z }, { x, y + 0.14f, z } }, 0.018f );
        glow( x, y + 0.19f, z, { 0.04f, 0.055f, 0.04f }, Warm );
    };
    // A flame tongue of light boxes.
    auto flame = [&]( float x, float y, float z, float r, unsigned k )
    {
        for ( int i = 0; i < 4; ++i )
            column( x + r * ( rnd( k + i ) - 0.5f ), y + i * r * 0.55f, z + r * ( rnd( k + i + 3 ) - 0.5f ),
                    r * ( 0.55f - i * 0.11f ), r * 0.34f, i < 2 ? Ember : Sun );
    };

    m_painted = true;
    if ( name == "mu_gate" )
    {
        // The works' old gate, its two leaves swung half open, and on them the first of the names, row on row.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Soot, place( s * 4.3f, 2.1f, 0.6f ), 0.5f, 2.1f, 0.55f, 0.1f );
            soft( enamel, Crane, place( s * 4.3f, 0.45f, 0.65f ), 0.56f, 0.45f, 0.6f, 0.08f );
            const float swing = -s * 0.42f;
            const float cx = s * 2.55f;
            soft( rust, Rust, place( cx, 1.75f, 1.2f, swing ), 1.45f, 1.75f, 0.13f, 0.05f );
            for ( float y : { 0.2f, 3.3f } ) box( metal, Soot, place( cx, y, 1.2f, swing ), 1.5f, 0.14f, 0.17f );
            for ( int r = 0; r < 8; ++r )
                for ( int c = 0; c < 5; ++c )
                {
                    if ( r > 5 && c > 1 + ( s > 0 ? 2 : 0 ) ) continue;   // (not finished)
                    const float o = -1.1f + c * 0.55f;
                    const float w = 0.14f + 0.09f * rnd( r * 7 + c + (int)( s * 40 ) + 50 );
                    glow( cx + o * cosf( swing ), 2.95f - r * 0.33f, 1.34f - o * sinf( swing ), { w, 0.045f, 0.012f },
                          Name );
                }
        }
        soft( metal, Soot, place( 0.0f, 4.35f, 0.6f ), 4.9f, 0.28f, 0.45f, 0.08f );
        rivets( -4.6f, 4.7f, 4.35f, 1.08f, 0.55f );
        show( "mu_motto", place( 0.0f, 3.55f, 0.95f ), 0.0f, 2.1f, 0.42f, 0.03f, false );
        for ( float x : { -2.1f, 2.1f } ) pipe( metal, Soot, { { x, 4.1f, 0.95f }, { x, 3.9f, 0.95f } }, 0.04f );
        for ( int i = 0; i < 11; ++i ) lamp( -3.6f + i * 0.72f + 0.1f * rnd( i ), 0.0f, 2.2f + 0.2f * rnd( i + 4 ) );
        light( 0.0f, 3.0f, 2.8f, "soft", 4.6f, 5.0f );
        light( -3.2f, 2.0f, 2.4f, "amber", 3.6f, 3.8f );
        light( 3.2f, 2.0f, 2.4f, "amber", 3.6f, 3.8f );
        for ( float x : { -4.3f, -3.0f, -2.0f, 2.0f, 3.0f, 4.3f } ) block( x, 0.95f, 0.65f );
    }
    else if ( name == "mu_mess" )
    {
        // The mess: the old casting ladle hung as a soup kettle over its fire ring, a long curved table round it.
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Soot, { { s * 2.0f, 0.0f, 0.5f }, { s * 1.55f, 3.6f, 1.2f } }, 0.13f );
            pipe( metal, Soot, { { s * 2.0f, 0.0f, 2.0f }, { s * 1.55f, 3.6f, 1.2f } }, 0.13f );
        }
        rod( metal, Crane, 0.0f, 3.65f, 1.2f, 0.16f, 3.5f, 14 );
        for ( float s : { -0.9f, 0.9f } )
            pipe( metal, Silver, { { s * 1.15f, 2.0f, 1.2f }, { s * 0.55f, 3.6f, 1.2f } }, 0.045f );
        lathe( rust, Rust, 0.0f, 0.8f, 1.2f, { { 0.5f, 0.0f }, { 1.0f, 0.3f }, { 1.2f, 1.2f }, { 1.3f, 1.3f } }, 28 );
        cyl( enamel, Madder, 0.0f, 2.02f, 1.2f, 1.15f, 0.04f, 28 );
        cyl( metal, Soot, 0.0f, 0.0f, 1.2f, 1.2f, 0.18f, 28 );
        for ( int i = 0; i < 8; ++i )
            glow( 0.8f * cosf( i * 0.8f ), 0.42f, 1.2f + 0.8f * sinf( i * 0.8f ), { 0.09f, 0.22f, 0.09f }, Ember );
        for ( int i = 0; i < 6; ++i )
            ball( enamel, Linen, 0.3f * ( rnd( i ) - 0.5f ), 2.3f + i * 0.28f, 1.2f,
                  { 0.2f + i * 0.07f, 0.14f, 0.2f + i * 0.07f }, 0.6f, 6 );
        // The curved table with bowls and people.
        for ( int i = 0; i < 9; ++i )
        {
            const float a = PI * ( 0.1f + 0.8f * i / 8.0f ), x = 3.7f * cosf( a ), z = 1.2f + 2.6f * sinf( a ),
                        spin = atan2f( -x, -( z - 1.2f ) );
            soft( enamel, i % 2 ? Plate : Rust, place( x, 0.78f, z, spin ), 0.66f, 0.06f, 0.4f, 0.04f );
            box( metal, Soot, place( x, 0.37f, z, spin ), 0.08f, 0.37f, 0.28f );
            cyl( enamel, Linen, x, 0.84f, z, 0.15f, 0.09f, 10 );
            cyl( enamel, Madder, x, 0.93f, z, 0.11f, 0.01f, 10 );
            if ( i % 2 == 0 )
            {
                const float ox = x * 1.19f, oz = 1.2f + ( z - 1.2f ) * 1.22f;
                someone( cloth, i % 4 ? Teal : Indigo, Skin, ox, 0.48f, oz, spin, true );
                cyl( metal, Soot, ox, 0.0f, oz, 0.2f, 0.48f, 12 );
            }
            block( x, z, 0.55f );
        }
        light( 0.0f, 3.0f, 2.6f, "soft", 5.0f, 5.0f );
        light( 0.0f, 0.9f, 2.6f, "fire", 3.4f, 3.4f, 0.25f );
        block( 0.0f, 1.2f, 1.35f );
    }
    else if ( name == "mu_beds" )
    {
        // Three slag cars on their old rails, filled with earth now: tomatoes on stakes, a grow bar over each.
        for ( float z : { 0.9f, 2.0f, 3.4f, 4.5f } ) rod( metal, Silver, 0.0f, 0.06f, z, 0.06f, 9.6f, 8 );
        for ( float x = -4.6f; x <= 4.7f; x += 0.66f )
            for ( float z : { 1.45f, 3.95f } ) box( metal, Soot, place( x, 0.015f, z ), 0.11f, 0.015f, 0.8f );
        int k = 0;
        for ( float z : { 1.45f, 3.95f } )
            for ( float x : { -3.2f, 0.0f, 3.2f } )
            {
                if ( z > 2.0f && x == 0.0f ) continue;   // (the way between them)
                for ( float sx : { -0.85f, 0.85f } )
                    for ( float sz : { -0.58f, 0.58f } ) drum( metal, Soot, x + sx, 0.27f, z + sz, 0.27f, 0.14f );
                soft( rust, Rust, place( x, 0.75f, z ), 1.32f, 0.34f, 0.62f, 0.14f );
                for ( float sz : { -0.66f, 0.66f } )
                    soft( metal, Soot, place( x, 1.1f, z + sz ), 1.45f, 0.07f, 0.07f, 0.03f );
                for ( float sx : { -1.4f, 1.4f } )
                    soft( metal, Soot, place( x + sx, 1.1f, z ), 0.07f, 0.07f, 0.7f, 0.03f );
                box( enamel, Earth, place( x, 1.1f, z ), 1.3f, 0.03f, 0.58f );
                for ( int i = 0; i < 8; ++i )
                    tomato( x - 0.95f + ( i % 4 ) * 0.63f, 1.12f, z - 0.25f + ( i / 4 ) * 0.48f, ++k * 23 );
                block( x - 0.7f, z, 0.75f );
                block( x + 0.7f, z, 0.75f );
            }
        for ( float x : { -3.2f, 0.0f, 3.2f } )
        {
            pipe( metal, Silver, { { x, 0.0f, 0.25f }, { x, 2.75f, 0.25f }, { x, 2.75f, 1.5f } }, 0.06f );
            soft( enamel, Soot, place( x, 2.72f, 1.5f ), 1.05f, 0.08f, 0.16f, 0.04f );
            glow( x, 2.62f, 1.5f, { 0.95f, 0.015f, 0.1f }, Grow );
            light( x, 2.5f, 1.8f, "violet", 2.6f, 3.2f );
        }
        light( 0.0f, 3.6f, 3.2f, "amber", 5.0f, 6.0f );
        // A crate of the harvest.
        soft( enamel, Teal, place( 0.1f, 0.22f, 3.9f ), 0.55f, 0.22f, 0.36f, 0.05f );
        for ( int i = 0; i < 9; ++i )
            ball( enamel, Fruit, -0.22f + ( i % 3 ) * 0.32f, 0.5f, 3.7f + ( i / 3 ) * 0.2f, { 0.13f, 0.12f, 0.13f },
                  0.0f, 8 );
        block( 0.1f, 3.9f, 0.55f );
    }
    else if ( name == "mu_tree" )
    {
        // The tree in the old crucible: the great pot stands where it cooled, a tree grown out of it, a bench ring
        // round its foot and lamps hung in the boughs.
        cyl( metal, Soot, 0.0f, 0.0f, 2.6f, 2.7f, 0.1f, 40 );
        lathe( rust, Rust, 0.0f, 0.1f, 2.6f, { { 1.25f, 0.0f }, { 1.65f, 0.4f }, { 1.9f, 1.25f }, { 2.05f, 1.4f } },
               32 );
        arc( metal, Soot, 0.0f, 1.5f, 2.6f, 2.02f, 0.0f, 2.0f * PI, 0.09f );
        for ( int i = 0; i < 10; ++i )
        {
            const float a = 2.0f * PI * i / 10.0f;
            ball( metal, Silver, 1.83f * cosf( a ), 0.9f, 2.6f + 1.83f * sinf( a ), { 0.08f, 0.08f, 0.08f }, 0.0f, 8 );
        }
        cyl( enamel, Earth, 0.0f, 1.3f, 2.6f, 1.82f, 0.08f, 32 );
        pipe( enamel, Trunk, { { 0.0f, 1.3f, 2.6f }, { 0.15f, 2.2f, 2.5f }, { -0.05f, 3.0f, 2.6f } }, 0.27f );
        pipe( enamel, Trunk, { { 0.1f, 2.1f, 2.52f }, { 1.1f, 2.9f, 2.9f } }, 0.13f );
        pipe( enamel, Trunk, { { 0.05f, 2.4f, 2.55f }, { -1.15f, 3.05f, 2.2f } }, 0.12f );
        crown( 0.0f, 3.25f, 2.5f, 1.4f, 3 );
        crown( 1.5f, 2.85f, 3.0f, 0.85f, 31 );
        crown( -1.55f, 2.95f, 2.1f, 0.9f, 57 );
        for ( int i = 0; i < 7; ++i )
        {
            const float a = 0.9f * i + 0.3f, x = 1.7f * cosf( a ), z = 2.6f + 1.5f * sinf( a );
            pipe( metal, Soot, { { x, 3.1f, z }, { x, 2.45f, z } }, 0.008f );
            glow( x, 2.35f, z, { 0.075f, 0.1f, 0.075f }, Warm );
        }
        for ( int i = 0; i < 14; ++i )
        {
            const float a = 2.0f * PI * i / 14.0f, x = 2.95f * cosf( a ), z = 2.6f + 2.95f * sinf( a );
            if ( i % 7 == 3 ) continue;
            soft( enamel, i % 2 ? Teal : Plate, place( x, 0.45f, z, atan2f( x, z - 2.6f ) ), 0.56f, 0.07f, 0.24f,
                  0.04f );
            box( metal, Soot, place( x, 0.2f, z, atan2f( x, z - 2.6f ) ), 0.34f, 0.2f, 0.08f );
        }
        someone( cloth, Madder, Skin, -2.95f, 0.52f, 2.6f, -PI * 0.5f, true );
        light( 0.0f, 2.2f, 5.2f, "soft", 4.6f, 5.0f );
        light( -3.0f, 3.2f, 2.2f, "key", 3.2f, 4.6f );
        light( 3.0f, 3.2f, 2.2f, "key", 3.2f, 4.6f );
        block( 0.0f, 2.6f, 2.15f );
    }
    else if ( name == "mu_washing" )
    {
        // Washing day: lines between old rail posts, sheets and shirts in the night shift's colours, the tubs.
        const Color Cloths[5] = { Linen, Indigo, Madder, Saffron, Teal };
        for ( float x : { -4.4f, 4.4f } )
            for ( float z : { 0.8f, 2.9f } )
            {
                soft( rust, Rust, place( x, 1.3f, z ), 0.1f, 1.3f, 0.1f, 0.03f );
                box( metal, Soot, place( x, 2.55f, z ), 0.09f, 0.05f, 0.3f );
            }
        int k = 0;
        for ( float z : { 0.8f, 2.9f } )
        {
            pipe( metal, Silver, { { -4.4f, 2.55f, z }, { 0.0f, 2.35f, z }, { 4.4f, 2.55f, z } }, 0.018f );
            for ( float x = -3.8f; x < 3.9f; x += 1.12f, ++k )
            {
                const float w = 0.34f + 0.16f * rnd( k + 2 ), h = 0.42f + 0.34f * rnd( k + 9 );
                const float top = 2.36f + 0.19f * ( x * x ) / 19.4f;
                soft( cloth, Cloths[k % 5], place( x, top - h, z, 0.08f * ( rnd( k ) - 0.5f ) ), w, h, 0.03f, 0.02f );
                box( metal, Soot, place( x - w * 0.6f, top + 0.02f, z ), 0.035f, 0.06f, 0.035f );
                box( metal, Soot, place( x + w * 0.6f, top + 0.02f, z ), 0.035f, 0.06f, 0.035f );
            }
        }
        for ( float x : { -1.4f, 1.2f } )
        {
            cyl( metal, Silver, x, 0.0f, 3.9f, 0.62f, 0.5f, 24 );
            cyl( enamel, Sky.x > 0 ? Indigo : Teal, x, 0.47f, 3.9f, 0.56f, 0.04f, 24 );
            for ( int i = 0; i < 7; ++i )
                ball( enamel, Linen, x + 0.4f * ( rnd( i + (int)( x * 9 ) + 40 ) - 0.5f ), 0.56f,
                      3.9f + 0.4f * ( rnd( i + 50 ) - 0.5f ), { 0.11f, 0.08f, 0.11f }, 0.3f, 6 );
            block( x, 3.9f, 0.65f );
        }
        someone( cloth, Saffron, Skin, 0.0f, 0.0f, 3.8f, PI * 0.5f );
        light( 0.0f, 3.4f, 2.0f, "white", 4.6f, 5.6f );
        light( -3.2f, 2.8f, 3.6f, "key", 3.0f, 4.6f );
        light( 3.2f, 2.8f, 3.6f, "key", 3.0f, 4.6f );
        for ( float x : { -4.4f, 4.4f } )
            for ( float z : { 0.8f, 2.9f } ) block( x, z, 0.2f );
    }
    else if ( name == "mu_burnt" )
    {
        // What the Unbedingten set alight: the glasshouse, its ribs black and bent, the beds still burning.
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -4.0f + i * 1.6f, sag = i == 2 ? 0.75f : ( i == 3 ? 1.2f : 0.0f );
            pipe( metal, Soot,
                  { { x, 0.0f, 0.4f },
                    { x, 2.0f - sag * 0.4f, 0.55f },
                    { x + sag * 0.3f, 3.0f - sag, 1.7f },
                    { x, 2.0f - sag * 0.5f, 2.9f },
                    { x, i == 3 ? 0.9f : 0.0f, 3.1f } },
                  0.075f );
            block( x, 0.45f, 0.3f );
            if ( i != 3 ) block( x, 3.05f, 0.3f );
        }
        for ( float y : { 2.0f, 3.0f } )
            pipe( metal, Soot, { { -4.0f, y, y > 2.5f ? 1.7f : 0.55f }, { -0.8f, y, y > 2.5f ? 1.7f : 0.55f } },
                  0.05f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -3.1f + i * 2.05f;
            soft( rust, Soot, place( x, 0.3f, 1.75f, 0.06f * ( i - 2 ) ), 0.82f, 0.3f, 0.6f, 0.06f );
            for ( int j = 0; j < 5; ++j )
                pipe( metal, Soot,
                      { { x - 0.6f + j * 0.3f, 0.55f, 1.6f },
                        { x - 0.55f + j * 0.3f, 0.95f + 0.3f * rnd( i + j ), 1.65f } },
                      0.02f );
            flame( x + 0.2f * ( rnd( i ) - 0.5f ), 0.75f, 1.8f, 0.62f + 0.25f * rnd( i + 3 ), i * 13 );
            block( x, 1.75f, 0.75f );
        }
        for ( int i = 0; i < 22; ++i )
        {
            const float x = -4.2f + 8.4f * rnd( i + 70 ), z = 2.4f + 1.7f * rnd( i + 90 );
            box( enamel, Soot, place( x, 0.02f, z, 6.0f * rnd( i ) ), 0.16f + 0.14f * rnd( i + 2 ), 0.015f, 0.05f );
            if ( i % 4 == 0 ) glow( x + 0.2f, 0.03f, z, { 0.07f, 0.01f, 0.05f }, Ember );
        }
        light( -2.6f, 1.6f, 2.8f, "fire", 6.0f, 5.0f, 0.35f );
        light( 2.4f, 1.6f, 2.8f, "fire", 6.0f, 5.0f, 0.3f );
        light( 0.0f, 3.4f, 1.0f, "amber", 2.6f, 4.6f );
    }
    else if ( name == "mu_loom" )
    {
        // The loom made of a roller stand: the two great rolls in their black frames, the warp stretched between them,
        // the cloth coming off in stripes, spools on their rack.
        const Color Thread[5] = { Indigo, Madder, Saffron, Linen, Teal };
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Soot, place( s * 3.4f, 1.6f, 1.2f ), 0.42f, 1.6f, 0.9f, 0.14f );
            soft( enamel, Crane, place( s * 3.4f, 3.25f, 1.2f ), 0.5f, 0.14f, 0.96f, 0.05f );
            wheel( Crane, s * 3.4f, 1.9f, 2.25f, 0.42f );
        }
        rod( metal, Iron, 0.0f, 2.45f, 0.75f, 0.55f, 6.4f, 28 );
        rod( metal, Iron, 0.0f, 0.8f, 2.15f, 0.48f, 6.4f, 28 );
        const Matrix bed = place( 0.0f, 1.95f, 1.55f, 0.0f, 0.72f );
        for ( int i = 0; i < 30; ++i )
            box( cloth, Thread[( i / 3 ) % 5], by( bed, -2.9f + i * 0.2f, 0.0f, 0.0f ), 0.075f, 0.015f, 1.05f );
        rod( metal, Silver, 0.0f, 2.05f, 1.68f, 0.07f, 6.3f, 10 );
        // The woven cloth over the front roll and down.
        for ( int i = 0; i < 5; ++i )
            soft( cloth, Thread[i], place( -2.32f + i * 1.16f, 0.62f, 2.68f ), 0.57f, 0.55f, 0.035f, 0.02f );
        for ( int i = 0; i < 5; ++i ) rod( metal, Silver, 0.0f, 0.13f + i * 0.002f, 2.72f, 0.02f, 5.8f, 6 );
        // Spools.
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -4.45f + ( i % 2 ) * 0.42f, z = 2.7f + ( i / 2 ) * 0.2f;
            cyl( enamel, Thread[i % 5], x, i % 4 < 2 ? 0.0f : 0.34f, z, 0.17f, 0.32f, 14 );
        }
        someone( cloth, Teal, Skin, 1.6f, 0.0f, 3.35f, PI );
        light( 0.0f, 3.4f, 2.8f, "soft", 5.4f, 5.6f );
        light( -3.0f, 2.2f, 2.8f, "amber", 3.2f, 3.8f );
        light( 3.0f, 2.2f, 2.8f, "amber", 3.2f, 3.8f );
        for ( float x = -3.4f; x <= 3.5f; x += 1.13f ) block( x, 1.6f, 1.1f );
        block( -4.3f, 3.2f, 0.55f );
    }
    else if ( name == "mu_school" )
    {
        // School under the crane: the yellow gantry that lifted ladles holds the lamp now, the board chalked, three
        // rows of benches with children at them.
        for ( float s : { -1.0f, 1.0f } )
        {
            truss( metal, Crane, { s * 4.3f, 0.0f, 1.0f }, { s * 4.3f, 4.0f, 1.0f }, 0.24f, 0.045f );
            block( s * 4.3f, 1.0f, 0.4f );
        }
        truss( metal, Crane, { -4.3f, 4.0f, 1.0f }, { 4.3f, 4.0f, 1.0f }, 0.24f, 0.045f );
        soft( metal, Soot, place( 1.6f, 3.65f, 1.3f ), 0.45f, 0.25f, 0.45f, 0.08f );
        pipe( metal, Silver, { { 1.6f, 3.4f, 1.6f }, { 0.4f, 2.95f, 2.6f } }, 0.02f );
        lathe( enamel, Teal, 0.4f, 2.6f, 2.6f, { { 0.72f, 0.0f }, { 0.55f, 0.22f }, { 0.1f, 0.4f } }, 24 );
        glow( 0.4f, 2.62f, 2.6f, { 0.45f, 0.012f, 0.45f }, Warm );
        soft( metal, Soot, place( -0.6f, 1.7f, 0.35f ), 2.5f, 1.05f, 0.09f, 0.05f );
        show( "mu_lesson", place( -0.6f, 1.7f, 0.35f ), 0.0f, 2.35f, 0.92f, 0.1f, false );
        someone( cloth, Indigo, Skin, 2.5f, 0.0f, 0.85f, 0.0f );
        for ( int r = 0; r < 3; ++r )
        {
            const float z = 1.9f + r * 1.05f;
            for ( float x : { -2.1f, 1.6f } )
            {
                soft( enamel, r % 2 ? Rust : Gilt, place( x, 0.68f, z ), 1.4f, 0.05f, 0.24f, 0.02f );
                soft( enamel, Plate, place( x, 0.38f, z + 0.46f ), 1.4f, 0.05f, 0.15f, 0.03f );
                for ( float sx : { -1.2f, 1.2f } )
                {
                    box( metal, Soot, place( x + sx, 0.33f, z ), 0.06f, 0.33f, 0.18f );
                    box( metal, Soot, place( x + sx, 0.18f, z + 0.46f ), 0.06f, 0.18f, 0.1f );
                }
                for ( int i = 0; i < 2; ++i )
                {
                    box( enamel, Linen, place( x - 0.55f + i * 1.1f, 0.74f, z, 0.2f * ( i - r % 2 ) ), 0.2f, 0.012f,
                         0.15f );
                    if ( ( r + i + (int)( x > 0 ) ) % 3 != 0 )
                        someone( cloth, ( r + i ) % 2 ? Madder : Saffron, Skin, x - 0.55f + i * 1.1f, 0.42f, z + 0.46f,
                                 PI, true );
                }
                block( x - 0.7f, z + 0.2f, 0.6f );
                block( x + 0.7f, z + 0.2f, 0.6f );
            }
        }
        light( 0.4f, 2.5f, 2.8f, "soft", 5.4f, 4.8f );
        light( -3.0f, 3.0f, 1.8f, "white", 3.2f, 4.2f );
    }
    else if ( name == "mu_sun" )
    {
        // The port on the small sun: a ring of black steel three men across, the new shutters drawn back like petals,
        // the sun itself boiling behind the glass.
        soft( metal, Soot, place( 0.0f, 1.9f, 0.1f ), 4.3f, 2.3f, 0.14f, 0.08f );
        drum( metal, Iron, 0.0f, 2.2f, 0.3f, 2.5f, 0.35f, 0.0f, 48 );
        drum( enamel, Rust, 0.0f, 2.2f, 0.45f, 2.3f, 0.22f, 0.0f, 48 );
        for ( float r : { 1.85f, 1.5f, 1.1f, 0.7f } )
        {
            const float z = 0.58f + ( 1.85f - r ) * 0.035f;
            drum( enamel,
                  r > 1.6f ? Color{ 255, 120, 20, 255 }
                           : ( r > 1.2f ? Color{ 255, 150, 30, 255 }
                                        : ( r > 0.9f ? Color{ 255, 196, 60, 255 } : Color{ 255, 236, 150, 255 } ) ),
                  0.0f, 2.2f, z, r, 0.05f, 0.0f, 40 );
        }
        column( 0.0f, 2.2f, 0.66f, 0.62f, 0.62f, { 3.6f, 2.4f, 0.9f, 0.0f } );
        for ( int i = 0; i < 24; ++i )
        {
            const float a = 2.0f * PI * i / 24.0f, r = 1.5f + 0.45f * rnd( i );
            glow( r * cosf( a ), 2.2f + r * sinf( a ), 0.66f, { 0.07f, 0.07f, 0.01f }, Sun );
        }
        // The petals of the shutters, drawn back round the rim.
        for ( int i = 0; i < 8; ++i )
        {
            const float a = 2.0f * PI * i / 8.0f + 0.2f;
            const float x = 2.35f * cosf( a ), y = 2.2f + 2.35f * sinf( a );
            soft( metal, Silver, by( place( x, y, 0.74f ), 0, 0, 0, a ), 0.45f, 0.62f, 0.07f, 0.05f );
            box( metal, Soot, by( place( x, y, 0.83f ), 0, 0, 0, a ), 0.3f, 0.04f, 0.015f );
            pipe( metal, Crane, { { 2.95f * cosf( a ), 2.2f + 2.95f * sinf( a ), 0.5f }, { x, y, 0.75f } }, 0.06f );
        }
        for ( float x : { -3.6f, 3.6f } )
        {
            soft( enamel, Crane, place( x, 0.65f, 1.2f ), 0.5f, 0.65f, 0.4f, 0.1f );
            gauge( x, 1.05f, 1.62f, 0.24f, 0.5f, true );
            wheel( Silver, x, 0.5f, 1.66f, 0.26f );
            block( x, 1.2f, 0.65f );
        }
        for ( int i = -3; i <= 3; ++i ) box( metal, Iron, place( i * 0.9f, 0.012f, 2.3f ), 0.06f, 0.012f, 1.0f );
        light( 0.0f, 2.4f, 2.0f, "amber", 7.0f, 6.5f, 0.08f );
        light( -3.2f, 2.6f, 2.6f, "fire", 2.6f, 4.0f );
        light( 3.2f, 2.6f, 2.6f, "fire", 2.6f, 4.0f );
        for ( float x = -2.4f; x <= 2.5f; x += 1.2f ) block( x, 0.6f, 0.65f );
    }
    else if ( name == "mu_guides" )
    {
        // The light conductors: the sun's light led on through glass trunks, over a great prism and out in bars to the
        // gardens.
        for ( float x : { -3.4f, 3.4f } )
        {
            cyl( metal, Soot, x, 0.0f, 1.0f, 0.75f, 0.35f, 24 );
            cyl( enamel, Gilt, x, 0.35f, 1.0f, 0.55f, 0.2f, 24 );
            column( x, 2.1f, 1.0f, 0.3f, 1.55f, Sun );
            for ( float y : { 0.9f, 2.0f, 3.1f } ) arc( metal, Silver, x, y, 1.0f, 0.42f, 0.0f, 2.0f * PI, 0.06f );
            cyl( metal, Soot, x, 3.6f, 1.0f, 0.55f, 0.3f, 24 );
            block( x, 1.0f, 0.75f );
            light( x, 2.2f, 2.2f, "amber", 4.6f, 4.4f );
        }
        // The prism on its cradle.
        soft( metal, Soot, place( 0.0f, 0.35f, 1.6f ), 1.2f, 0.35f, 0.8f, 0.1f );
        for ( int i = 0; i < 6; ++i )
        {
            const float h = 0.2f, w = 1.05f - i * 0.16f;
            box( enamel, i % 2 ? Color{ 190, 232, 240, 255 } : Color{ 150, 204, 226, 255 },
                 place( 0.0f, 0.9f + i * h * 2.0f, 1.6f, 0.5f ), w, h, w * 0.55f );
        }
        glow( 0.0f, 3.3f, 1.6f, { 0.14f, 0.2f, 0.14f }, { 6.0f, 6.0f, 5.0f, 0.0f } );
        pipe( metal, Silver, { { -3.4f, 3.75f, 1.0f }, { -1.4f, 3.75f, 1.3f } }, 0.12f );
        glow( -1.75f, 2.0f, 1.45f, { 1.3f, 0.06f, 0.06f }, Sun );
        glow( 1.75f, 2.0f, 1.45f, { 1.3f, 0.06f, 0.06f }, Sun );
        // The rays on the floor.
        const Vector4 Rays[4] = { Sun, { 3.0f, 4.6f, 1.0f, 0.0f }, Sky, Grow };
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.8f + i * 1.2f;
            for ( int s = 0; s < 6; ++s )
                glow( x * ( 1.0f + s * 0.12f ), 0.012f, 2.6f + s * 0.34f, { 0.1f, 0.006f, 0.17f }, Rays[i] );
        }
        light( 0.0f, 3.2f, 3.2f, "white", 4.0f, 4.8f );
        for ( float x : { -0.7f, 0.7f } ) block( x, 1.6f, 0.8f );
    }
    else if ( name == "mu_names" )
    {
        // The wall of names: dark slabs side by side from the floor up, every line on them a name, a picture lamp over
        // each, little lamps left at the foot.
        for ( int c = 0; c < 6; ++c )
        {
            const float x = -4.0f + c * 1.6f, h = 3.5f + ( c == 2 || c == 3 ? 0.55f : 0.0f );
            soft( metal, Slab, place( x, h * 0.5f, 0.3f ), 0.76f, h * 0.5f, 0.14f, 0.05f );
            for ( float y = 0.45f; y < h - 0.55f; y += 0.19f )
                for ( float o : { -0.38f, 0.3f } )
                {
                    const float w = 0.17f + 0.14f * rnd( c * 97 + (int)( y * 31 ) + (int)( o * 10 ) );
                    glow( x + o, y, 0.45f, { w, 0.026f, 0.006f },
                          c < 5 || y < 2.0f ? Name : Vector4{ 0.9f, 0.7f, 0.4f, 0.0f } );
                }
            pipe( metal, Gilt, { { x, h - 0.12f, 0.3f }, { x, h + 0.08f, 0.85f } }, 0.035f );
            rod( enamel, Gilt, x, h + 0.08f, 0.88f, 0.09f, 0.8f, 10 );
            glow( x, h - 0.02f, 0.88f, { 0.34f, 0.012f, 0.05f }, Warm );
        }
        soft( enamel, Soot, place( 0.0f, 0.16f, 0.75f ), 4.85f, 0.16f, 0.3f, 0.06f );
        for ( int i = 0; i < 26; ++i )
            lamp( -4.6f + i * 0.36f + 0.1f * rnd( i ), 0.32f, 0.75f + 0.18f * ( rnd( i + 3 ) - 0.5f ) );
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -4.2f + 8.4f * rnd( i + 20 );
            ball( enamel, i % 2 ? Fruit : Saffron, x, 0.1f, 1.2f + 0.3f * rnd( i + 31 ), { 0.11f, 0.09f, 0.11f }, 0.3f,
                  6 );
            pipe( metal, Leaf, { { x, 0.08f, 1.2f }, { x - 0.25f, 0.05f, 1.45f } }, 0.02f );
        }
        for ( float x : { -3.0f, 0.0f, 3.0f } ) light( x, 2.9f, 2.2f, "soft", 3.6f, 4.0f );
        for ( float x = -4.2f; x <= 4.3f; x += 1.4f ) block( x, 0.55f, 0.75f );
    }
    else if ( name == "mu_scaffold" )
    {
        // The engraver's scaffold before a plate of the hull: two decks, a ladder, the engraver at work, sparks, the
        // list on its board.
        soft( rust, Plate, place( 0.0f, 2.2f, 0.15f ), 4.2f, 2.2f, 0.14f, 0.06f );
        for ( float y : { 0.3f, 4.2f } ) rivets( -4.0f, 4.1f, y, 0.32f, 0.5f );
        for ( int r = 0; r < 9; ++r )
            for ( int c = 0; c < 9; ++c )
                if ( r < 5 || c < 4 )
                    glow( -3.6f + c * 0.9f, 3.9f - r * 0.3f, 0.31f,
                          { 0.18f + 0.14f * rnd( r * 11 + c ), 0.035f, 0.006f }, Name );
        for ( float x : { -3.0f, -0.2f, 2.6f } )
            for ( float z : { 0.75f, 1.75f } )
            {
                pipe( metal, Silver, { { x, 0.0f, z }, { x, 3.0f, z } }, 0.06f );
                block( x, z, 0.2f );
            }
        for ( float y : { 1.35f, 2.55f } )
        {
            soft( metal, Crane, place( -0.2f, y, 1.25f ), 2.95f, 0.06f, 0.56f, 0.02f );
            rod( metal, Silver, -0.2f, y + 0.6f, 1.8f, 0.035f, 5.7f, 8 );
        }
        pipe( metal, Silver, { { -3.0f, 0.1f, 1.8f }, { -0.2f, 1.3f, 1.8f } }, 0.03f );
        pipe( metal, Silver, { { -0.2f, 1.45f, 1.8f }, { 2.6f, 2.5f, 1.8f } }, 0.03f );
        // The ladder.
        for ( float x : { 3.0f, 3.55f } ) pipe( metal, Silver, { { x, 0.0f, 2.2f }, { x, 2.9f, 1.4f } }, 0.045f );
        for ( int i = 1; i < 9; ++i ) rod( metal, Silver, 3.27f, i * 0.32f, 2.2f - i * 0.088f, 0.028f, 0.55f, 6 );
        someone( cloth, Indigo, Skin, 1.2f, 2.61f, 1.1f, PI );
        for ( int i = 0; i < 14; ++i )
            glow( 1.2f + 0.7f * ( rnd( i ) - 0.5f ), 3.4f + 0.5f * ( rnd( i + 7 ) - 0.6f ), 0.5f + 0.5f * rnd( i + 9 ),
                  { 0.025f, 0.025f, 0.025f }, Sun );
        light( 1.2f, 3.3f, 1.1f, "amber", 3.0f, 3.2f, 0.4f );
        // The list.
        pipe( metal, Soot, { { -4.0f, 0.0f, 2.6f }, { -4.0f, 1.0f, 2.6f } }, 0.06f );
        soft( enamel, Linen, place( -4.0f, 1.25f, 2.6f, 0.3f ), 0.55f, 0.36f, 0.05f, 0.02f );
        show( "mu_list", place( -4.0f, 1.25f, 2.6f, 0.3f ), 0.0f, 0.5f, 0.31f, 0.06f, false );
        block( -4.0f, 2.6f, 0.4f );
        block( 3.27f, 1.9f, 0.4f );
        light( -2.0f, 3.4f, 3.0f, "white", 4.4f, 5.2f );
        light( 2.4f, 1.0f, 2.8f, "soft", 3.0f, 3.8f );
        for ( float x = -3.0f; x <= 2.7f; x += 1.4f ) block( x, 1.25f, 0.6f );
    }
    else if ( name == "mu_dock" )
    {
        // The docking ring: a collar of hazard steel higher than two men, its four clamps closed on the flagship's
        // lock, the ship's cold light in it, the barrier of slag plate the night shift threw up.
        const Color Navy = { 66, 74, 98, 255 };
        soft( metal, Soot, place( 0.0f, 2.3f, 0.2f ), 4.8f, 2.6f, 0.2f, 0.1f );
        drum( metal, Iron, 0.0f, 2.5f, 0.5f, 2.75f, 0.6f, 0.0f, 48 );
        for ( int i = 0; i < 28; ++i )
        {
            const float a = 2.0f * PI * i / 28.0f;
            soft( enamel, i % 2 ? Soot : Crane, place( 2.5f * cosf( a ), 2.5f + 2.5f * sinf( a ), 0.84f ), 0.22f, 0.22f,
                  0.06f, 0.04f );
        }
        drum( enamel, Navy, 0.0f, 2.5f, 0.9f, 2.05f, 0.16f, 0.0f, 48 );
        drum( metal, Silver, 0.0f, 2.5f, 1.0f, 1.55f, 0.12f, 0.0f, 48 );
        drum( enamel, Navy, 0.0f, 2.5f, 1.09f, 1.3f, 0.1f, 0.0f, 48 );
        glow( 0.0f, 2.5f, 1.16f, { 0.05f, 1.2f, 0.01f }, Sky );
        glow( 0.0f, 2.5f, 1.16f, { 1.2f, 0.05f, 0.01f }, Sky );
        for ( int i = 0; i < 12; ++i )
        {
            const float a = 2.0f * PI * i / 12.0f;
            glow( 1.8f * cosf( a ), 2.5f + 1.8f * sinf( a ), 1.02f, { 0.09f, 0.09f, 0.01f }, i % 3 ? Sky : Alarm );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float a = PI * 0.25f + i * PI * 0.5f, x = 2.9f * cosf( a ), y = 2.5f + 2.9f * sinf( a );
            soft( enamel, Crane, by( place( x, y, 1.0f ), 0, 0, 0, a ), 0.72f, 0.3f, 0.3f, 0.1f );
            pipe( metal, Silver, { { x * 1.45f, 2.5f + ( y - 2.5f ) * 1.3f, 0.5f }, { x, y, 1.0f } }, 0.13f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( metal, Soot, place( s * 4.2f, 1.7f, 0.8f ), 0.4f, 1.7f, 0.5f, 0.12f );
            glow( s * 4.2f, 3.55f, 0.8f, { 0.2f, 0.13f, 0.2f }, Alarm );
            soft( rust, Rust, place( s * 3.1f, 0.55f, 3.2f, s * 0.3f ), 1.0f, 0.55f, 0.14f, 0.05f );
            box( enamel, Crane, place( s * 3.1f, 1.14f, 3.2f, s * 0.3f ), 1.0f, 0.05f, 0.16f );
            block( s * 3.1f, 3.2f, 0.85f );
            light( s * 3.4f, 3.2f, 2.6f, "red", 3.4f, 4.4f, 0.3f );
        }
        for ( int i = -5; i <= 5; ++i )
            box( enamel, i % 2 ? Soot : Crane, place( i * 0.45f, 0.012f, 2.0f ), 0.22f, 0.012f, 0.2f );
        light( 0.0f, 2.8f, 2.8f, "cold", 7.0f, 6.5f );
        for ( float x : { -4.5f, 0.0f, 4.5f } ) light( x, 4.5f, 6.0f, "white", 5.0f, 10.0f );
        light( 0.0f, 4.6f, 1.6f, "white", 3.6f, 5.0f );
        for ( float x = -4.2f; x <= 4.3f; x += 1.2f ) block( x, 0.75f, 0.75f );
    }

    // ---- what stands by the walls ----
    else if ( name == "mu_cask" )
    {
        for ( float x : { -0.45f, 0.4f } )
        {
            cyl( enamel, x < 0 ? Teal : Rust, x, 0.0f, 0.45f, 0.36f, 0.85f, 18 );
            for ( float y : { 0.18f, 0.66f } ) cyl( metal, Silver, x, y, 0.45f, 0.38f, 0.05f, 18 );
        }
        pipe( metal, Silver, { { -0.45f, 0.85f, 0.45f }, { -0.45f, 1.1f, 0.45f }, { 0.4f, 1.1f, 0.45f } }, 0.035f );
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "mu_pots" )
    {
        // Seedlings in cut-off cores on a plank of grating.
        soft( metal, Soot, place( 0.0f, 0.4f, 0.4f ), 0.85f, 0.05f, 0.28f, 0.02f );
        for ( float x : { -0.7f, 0.7f } ) box( metal, Soot, place( x, 0.19f, 0.4f ), 0.05f, 0.19f, 0.22f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -0.66f + i * 0.33f;
            cyl( enamel, i % 2 ? Rust : Gilt, x, 0.45f, 0.4f, 0.13f, 0.2f, 12 );
            ball( enamel, i % 3 ? Young : Leaf, x, 0.76f, 0.4f, { 0.15f, 0.13f, 0.15f }, 0.6f, 6 );
        }
        tomato( 0.25f, 0.0f, 0.95f, 71 );
        block( 0.0f, 0.45f, 0.7f );
    }
    else if ( name == "mu_tools" )
    {
        // Rakes and a barrow.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.7f + i * 0.28f;
            pipe( metal, Trunk, { { x, 0.0f, 0.5f }, { x + 0.05f, 1.55f, 0.15f } }, 0.03f );
            box( metal, i % 2 ? Silver : Rust, place( x + 0.05f, 1.55f, 0.15f ), 0.13f, 0.04f, 0.05f );
        }
        soft( enamel, Madder, place( 0.45f, 0.42f, 0.55f, 0.4f ), 0.42f, 0.2f, 0.3f, 0.08f );
        drum( metal, Soot, 0.85f, 0.18f, 0.55f, 0.18f, 0.12f, 0.4f );
        ball( enamel, Earth, 0.45f, 0.62f, 0.55f, { 0.33f, 0.14f, 0.22f }, 0.5f, 7 );
        block( 0.2f, 0.45f, 0.75f );
    }
    else if ( name == "mu_spools" )
    {
        const Color Thread[4] = { Indigo, Madder, Saffron, Teal };
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -0.6f + ( i % 4 ) * 0.4f + ( i / 4 ) * 0.2f, y = ( i / 4 ) * 0.42f;
            cyl( metal, Soot, x, y, 0.45f, 0.2f, 0.05f, 14 );
            cyl( enamel, Thread[i % 4], x, y + 0.05f, 0.45f, 0.16f, 0.3f, 14 );
            cyl( metal, Soot, x, y + 0.35f, 0.45f, 0.2f, 0.05f, 14 );
        }
        block( 0.0f, 0.45f, 0.7f );
    }
    else if ( name == "mu_crates" )
    {
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.45f + ( i % 2 ) * 0.85f, y = 0.27f + ( i / 2 ) * 0.52f;
            if ( i == 3 ) continue;
            soft( rust, i % 2 ? Plate : Rust, place( x, y, 0.45f, 0.14f * ( i - 1 ) ), 0.38f, 0.25f, 0.34f, 0.04f );
            box( enamel, Crane, place( x, y, 0.81f, 0.14f * ( i - 1 ) ), 0.3f, 0.035f, 0.01f );
        }
        block( 0.0f, 0.45f, 0.8f );
    }
    else if ( name == "mu_lamps" )
    {
        // Small lamps left on a step, a picture among them.
        soft( enamel, Soot, place( 0.0f, 0.15f, 0.45f ), 0.8f, 0.15f, 0.3f, 0.05f );
        for ( int i = 0; i < 8; ++i ) lamp( -0.66f + i * 0.19f, 0.3f, 0.42f + 0.18f * ( rnd( i ) - 0.5f ) );
        soft( enamel, Gilt, place( 0.0f, 0.55f, 0.24f ), 0.22f, 0.27f, 0.035f, 0.02f );
        box( enamel, Skin, place( 0.0f, 0.6f, 0.285f ), 0.1f, 0.12f, 0.005f );
        light( 0.0f, 0.8f, 0.9f, "soft", 1.6f, 2.4f );
        block( 0.0f, 0.4f, 0.6f );
    }
    else if ( name == "mu_bench" )
    {
        soft( enamel, Teal, place( 0.0f, 0.45f, 0.45f ), 0.9f, 0.06f, 0.26f, 0.04f );
        soft( enamel, Teal, place( 0.0f, 0.85f, 0.18f ), 0.9f, 0.18f, 0.045f, 0.03f );
        for ( float x : { -0.7f, 0.7f } )
        {
            box( metal, Soot, place( x, 0.2f, 0.45f ), 0.05f, 0.2f, 0.2f );
            box( metal, Soot, place( x, 0.62f, 0.17f ), 0.035f, 0.2f, 0.035f );
        }
        block( 0.0f, 0.4f, 0.65f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

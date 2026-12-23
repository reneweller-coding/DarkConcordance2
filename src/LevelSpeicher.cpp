/**
 * @file LevelSpeicher.cpp
 * @brief   What the rooms of the warehouse district are known by (sets/speicher.txt): the tally counter with the slate
 *          of the day, the harness racks, the canyon of containers in the colours of their home ports, the tipped
 *          container with its spilt goods, the watchman's cabin, the crane's trolley on its rail, the hoist winch with
 *          its cab, the customs cage, the wall of reefers, the weighing frame, the relay cabinet grown round with cables,
 *          and the end of the rail in the last hall.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::speicher( const std::string &name, unsigned v )
{
    using namespace sund;
    if ( name.rfind( "sp_", 0 ) != 0 ) return false;
    const Vector4 Sodium = { 5.6f, 2.6f, 0.5f, 0.0f }, Warm = { 4.6f, 3.0f, 1.4f, 0.0f },
                  Ice = { 0.7f, 2.6f, 3.6f, 0.0f }, Go = { 0.4f, 3.4f, 1.1f, 0.0f }, Stop = { 4.8f, 0.45f, 0.2f, 0.0f };
    // The paint of the home ports: Lohe's ochre, Hallig's turquoise, Brandt's copper, and the others.
    const Color  Ochre = { 214, 156, 52, 255 }, Turquoise = { 44, 160, 156, 255 }, Rust = { 178, 96, 60, 255 },
                 Cherry = { 186, 56, 50, 255 }, Azure = { 52, 100, 176, 255 }, Leaf = { 70, 140, 82, 255 },
                 Plum = { 128, 66, 140, 255 }, Rose = { 214, 106, 130, 255 };
    const Color  ports[8] = { Ochre, Turquoise, Rust, Cherry, Azure, Leaf, Plum, Rose };
    MeshBuilder &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &grate = m_kit.m_grate;
    MeshBuilder &rust = m_kit.m_rust;

    auto shade = []( Color k, float f )
    {
        return Color{ (unsigned char)std::min( 255.0f, k.r * f ), (unsigned char)std::min( 255.0f, k.g * f ),
                      (unsigned char)std::min( 255.0f, k.b * f ), 255 };
    };
    auto stripes = [&]( float x, float z, float half, float wide )
    {
        const int n = std::max( 2, (int)( half * 4.0f ) );
        for ( int i = 0; i < n; ++i )
            box( enamel, i % 2 ? Signal : Rubber, place( x - half + ( i + 0.5f ) * 2.0f * half / n, 0.008f, z ),
                 half / n, 0.008f, wide );
    };
    // One container: its middle on the floor at x, y, z, turned by spin, half its length, width and height; ribs on its
    // long sides and its roof, corner castings, the doors with their lock bars at its +x end.
    auto container = [&]( float x, float y, float z, float spin, Color k, float hl, float hw, float hh, int home = 0 )
    {
        const Matrix m = place( x, y + hh, z, spin );
        soft( enamel, k, m, hl, hh, hw, 0.03f );
        const int ribs = std::max( 4, (int)( hl * 4.5f ) );
        for ( int i = 0; i < ribs; ++i )
        {
            const float a = -hl + 0.16f + i * ( 2.0f * hl - 0.32f ) / ( ribs - 1 );
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, shade( k, 0.72f ), by( m, a, 0.0f, s * ( hw + 0.015f ) ), 0.055f, hh - 0.09f, 0.02f );
            box( enamel, shade( k, 1.18f ), by( m, a, hh + 0.012f, 0.0f ), 0.06f, 0.016f, hw - 0.08f );
        }
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } )
            {
                box( metal, Black, by( m, sx * ( hl - 0.05f ), 0.0f, sz * hw ), 0.07f, hh + 0.01f, 0.05f );
                for ( float sy : { -1.0f, 1.0f } )
                    box( metal, Steel, by( m, sx * ( hl - 0.06f ), sy * ( hh - 0.05f ), sz * ( hw + 0.01f ) ), 0.1f,
                         0.07f, 0.05f );
            }
        for ( float s : { -0.55f, -0.2f, 0.2f, 0.55f } )
            box( metal, Steel, by( m, hl + 0.03f, 0.0f, s * hw ), 0.015f, hh - 0.05f, 0.018f );
        box( enamel, White, by( m, -hl * 0.55f, hh * 0.45f, hw + 0.04f ), hl * 0.22f, hh * 0.16f, 0.005f );
        for ( int i = 0; i < 3; ++i )
            box( enamel, Black, by( m, -hl * 0.55f, hh * ( 0.52f - 0.08f * i ), hw + 0.047f ), hl * 0.17f, 0.012f,
                 0.003f );
        if ( home )   // someone lives in it: a window cut in, a curtain, the lamp behind
        {
            for ( int i = 0; i < home; ++i )
            {
                const float a = home == 1 ? hl * 0.3f : -hl * 0.1f + i * hl * 0.65f;
                box( metal, Black, by( m, a, 0.05f, hw + 0.035f ), 0.4f, 0.3f, 0.02f );
                const Vector3 w = Vector3Transform( { a, 0.05f, hw + 0.06f }, m );
                m_kit.m_glows.push_back( { w, { 0.32f, 0.22f, 0.02f }, Warm } );
                box( cloth, i % 2 ? Wine : Canvas, by( m, a - 0.24f, 0.05f, hw + 0.085f ), 0.11f, 0.27f, 0.008f );
                box( metal, Brass, by( m, a, 0.37f, hw + 0.09f ), 0.44f, 0.015f, 0.02f );
            }
        }
    };
    // A sodium lamp on its arm.
    auto sodium = [&]( float x, float y, float z, float power = 3.2f )
    {
        box( metal, Black, place( x, y + 0.11f, z ), 0.16f, 0.07f, 0.14f );
        glow( x, y, z, { 0.12f, 0.045f, 0.1f }, Sodium );
        light( x, y - 0.2f, z + 0.2f, "amber", power, 5.5f );
    };

    m_painted = true;
    const Mark from = mark();
    if ( name == "sp_tally" )
    {
        // The counter of the lock: behind it the slate of the day, eight columns under the ports' colours, chalked.
        box( metal, Dark, place( 0.0f, 1.65f, 0.08f ), 3.9f, 1.35f, 0.08f );
        box( enamel, { 30, 44, 42, 255 }, place( 0.0f, 1.65f, 0.17f ), 3.7f, 1.2f, 0.02f );
        for ( int c = 0; c < 8; ++c )
        {
            const float x = -3.24f + c * 0.925f;
            box( enamel, ports[c], place( x, 2.66f, 0.2f ), 0.4f, 0.13f, 0.015f );
            box( enamel, White, place( x + 0.45f, 1.55f, 0.2f ), 0.008f, 1.05f, 0.006f );
            const int rows = 2 + (int)( rnd( c ) * 4.0f );
            for ( int r = 0; r < rows; ++r )
            {
                const float y = 2.3f - r * 0.3f;
                for ( int i = 0; i < 4; ++i )
                    box( enamel, White, place( x - 0.24f + i * 0.11f, y, 0.2f ), 0.014f, 0.09f, 0.004f );
                if ( rnd( 20 + c * 7 + r ) > 0.35f )
                    box( enamel, White, by( place( x - 0.075f, y, 0.205f ), 0.0f, 0.0f, 0.0f, 0.5f ), 0.24f, 0.014f,
                         0.004f );
            }
        }
        for ( float s : { -3.95f, 3.95f } )
        {
            soft( enamel, Turquoise, place( s, 1.6f, 0.22f ), 0.16f, 1.6f, 0.2f, 0.04f );
            box( metal, Brass, place( s, 3.24f, 0.22f ), 0.2f, 0.04f, 0.24f );
        }
        rod( metal, Brass, 0.0f, 3.15f, 0.55f, 0.04f, 7.6f, 10 );
        for ( int i = -2; i <= 2; ++i ) sodium( i * 1.6f, 3.05f, 0.56f, 1.9f );
        // The counter: three stretches with a brass edge, ledgers, a brass balance, the chalk box.
        for ( int i = -1; i <= 1; ++i )
        {
            soft( enamel, i ? Azure : Turquoise, place( i * 2.3f, 0.48f, 1.55f ), 1.1f, 0.48f, 0.42f, 0.07f );
            box( enamel, Cream, place( i * 2.3f, 0.5f, 1.985f ), 0.85f, 0.28f, 0.012f );
            soft( enamel, Night, place( i * 2.3f, 1.02f, 1.55f ), 1.16f, 0.05f, 0.5f, 0.02f );
            box( metal, Brass, place( i * 2.3f, 1.02f, 2.06f ), 1.16f, 0.035f, 0.015f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.7f + i * 0.55f;
            box( cloth, White, place( x, 1.09f, 1.55f, 0.2f * i - 0.15f ), 0.2f, 0.015f, 0.26f );
            box( enamel, Wine, place( x, 1.083f, 1.55f, 0.2f * i - 0.15f ), 0.22f, 0.008f, 0.28f );
        }
        cyl( metal, Brass, 1.9f, 1.07f, 1.5f, 0.035f, 0.55f, 10 );
        rod( metal, Brass, 1.9f, 1.62f, 1.5f, 0.022f, 1.1f, 8 );
        for ( float s : { -0.5f, 0.5f } )
        {
            pipe( metal, Black, { { 1.9f + s, 1.62f, 1.5f }, { 1.9f + s, 1.22f, 1.5f } }, 0.008f );
            cyl( metal, Brass, 1.9f + s, 1.19f, 1.5f, 0.18f, 0.03f, 18 );
        }
        for ( float x : { -0.3f, 0.3f, 0.75f } )
            soft( enamel, x > 0.5f ? Signal : Slate, place( x, 1.14f, 1.45f ), 0.17f, 0.07f, 0.2f, 0.02f );
        stripes( 0.0f, 2.25f, 3.5f, 0.09f );
        light( -2.0f, 2.2f, 1.6f, "soft", 2.6f, 4.5f );
        light( 2.0f, 2.2f, 1.6f, "soft", 2.6f, 4.5f );
        for ( float x : { -3.0f, -1.8f, -0.6f, 0.6f, 1.8f, 3.0f } ) block( x, 1.55f, 0.55f );
        for ( float x : { -3.2f, -1.6f, 0.0f, 1.6f, 3.2f } ) block( x, 0.3f, 0.6f );
    }
    else if ( name == "sp_harness" )
    {
        // The racks of the weightless: a long frame, harnesses on their pegs, their lines drifting; the reel of tether.
        for ( float x : { -3.0f, -1.0f, 1.0f, 3.0f } )
        {
            box( metal, Iron, place( x, 1.2f, 0.25f ), 0.07f, 1.2f, 0.07f );
            box( metal, Dark, place( x, 0.04f, 0.5f ), 0.16f, 0.04f, 0.45f );
        }
        for ( float y : { 2.35f, 0.5f } ) rod( metal, Brass, 0.0f, y, 0.32f, 0.045f, 6.2f, 10 );
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -2.55f + i * 0.85f, sway = ( rnd( i ) - 0.5f ) * 0.35f;
            const Color k = ports[( i * 3 + 1 ) % 8];
            for ( float s : { -1.0f, 1.0f } )
                pipe( enamel, k,
                      { { x + s * 0.2f, 2.34f, 0.36f },
                        { x + s * 0.24f + sway * 0.3f, 1.75f, 0.5f },
                        { x - s * 0.14f + sway, 1.2f, 0.58f },
                        { x + s * 0.2f + sway, 0.85f, 0.56f } },
                      0.05f );
            hoop( metal, Steel, x + sway * 0.4f, 1.55f, 0.56f, 0.11f, 0.0f, 2.0f * PI, 0.028f );
            soft( enamel, shade( k, 0.7f ), place( x + sway, 0.92f, 0.56f ), 0.26f, 0.08f, 0.09f, 0.03f );
            pipe( enamel, Signal,
                  { { x + sway + 0.2f, 0.9f, 0.6f },
                    { x + sway + 0.4f, 0.6f, 0.9f },
                    { x + 0.2f, 1.0f, 1.2f },
                    { x + 0.5f + sway, 1.5f, 1.15f } },
                  0.015f );
        }
        for ( float s : { -0.2f, 0.2f } ) rod( enamel, Wine, 3.75f, 0.5f, 0.7f + s, 0.5f, 0.08f, 24 );
        rod( enamel, Signal, 3.75f, 0.5f, 0.7f, 0.34f, 0.46f, 18 );
        box( enamel, Turquoise, place( -3.75f, 0.5f, 0.45f ), 0.5f, 0.5f, 0.35f );
        for ( int i = 0; i < 3; ++i )
            ball( enamel, ports[i], -3.98f + i * 0.23f, 1.14f, 0.45f, { 0.13f, 0.13f, 0.13f } );
        sodium( 0.0f, 2.85f, 0.7f, 2.4f );
        light( 0.0f, 1.8f, 1.6f, "soft", 2.6f, 4.5f );
        for ( float x : { -3.6f, -2.2f, -0.8f, 0.6f, 2.0f, 3.6f } ) block( x, 0.4f, 0.55f );
    }
    else if ( name == "sp_canyon" )
    {
        // The block lane: three high on the far side, one high on the near one; homes cut into them, ladders, washing
        // across, the lashing chains, the crane's lamp over the lane.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -3.35f + i * 3.35f;
            for ( int f = 0; f < 3; ++f )
            {
                const float off = ( rnd( i * 5 + f ) - 0.5f ) * 0.22f;
                container( x + off, f * 1.18f, -2.35f - f * 0.12f, 0.0f, ports[( i * 3 + f * 2 + 1 ) % 8], 1.6f, 0.62f,
                           0.58f, f < 2 && ( i + f ) % 2 == 0 ? 2 : ( f == 1 ? 1 : 0 ) );
            }
        }
        container( -3.0f, 0.0f, 2.45f, 0.0f, ports[2], 1.55f, 0.55f, 0.5f );
        container( 2.6f, 0.0f, 2.55f, 0.04f, ports[0], 1.9f, 0.55f, 0.5f, 2 );
        // Two ladders up the far stack.
        for ( float x : { -1.7f, 1.75f } )
        {
            for ( float s : { -0.24f, 0.24f } )
                pipe( metal, Signal, { { x + s, 0.0f, -1.45f }, { x + s, 3.55f, -1.72f } }, 0.03f );
            for ( int i = 1; i < 11; ++i ) rod( metal, Signal, x, i * 0.32f, -1.45f - i * 0.025f, 0.02f, 0.48f, 6 );
        }
        // The washing between the stacks, and the chains down to the deck rings.
        pipe( metal, Black, { { -3.0f, 2.4f, -1.65f }, { -1.5f, 2.05f, 0.4f }, { -0.4f, 1.3f, 2.3f } }, 0.012f );
        for ( int i = 0; i < 5; ++i )
        {
            const float t = 0.15f + i * 0.17f;
            box( cloth, i % 2 ? White : ports[( i + 3 ) % 8],
                 place( -3.0f + 2.6f * t, 2.4f - 1.2f * t * t - 0.3f, -1.65f + 4.0f * t, -0.6f ), 0.2f, 0.26f, 0.008f );
        }
        for ( float x : { 0.4f, 3.9f } )
        {
            pipe( metal, Steel, { { x, 3.5f, -1.9f }, { x + 0.45f, 0.05f, -0.75f } }, 0.02f );
            pipe( metal, Steel, { { x + 0.5f, 3.5f, -1.9f }, { x - 0.1f, 0.05f, -0.75f } }, 0.02f );
            hoop( metal, Brass, x + 0.45f, 0.08f, -0.74f, 0.09f, 0.0f, PI, 0.03f );
        }
        // The lane's marking, a cooking plate before a door, a stool.
        stripes( 0.0f, -1.2f, 4.9f, 0.07f );
        stripes( 0.0f, 1.55f, 4.9f, 0.07f );
        box( metal, Black, place( -0.3f, 0.2f, -1.4f ), 0.3f, 0.2f, 0.2f );
        glow( -0.3f, 0.42f, -1.4f, { 0.14f, 0.012f, 0.14f }, Stop );
        cyl( metal, Steel, -0.3f, 0.42f, -1.4f, 0.15f, 0.18f, 14 );
        cyl( enamel, Canvas, 0.35f, 0.0f, -1.3f, 0.18f, 0.34f, 12 );
        sodium( -2.0f, 3.9f, -1.5f, 3.6f );
        sodium( 2.6f, 3.9f, -1.5f, 3.6f );
        light( 0.0f, 1.4f, 1.0f, "soft", 2.4f, 4.6f );
        light( 3.6f, 1.6f, 0.2f, "teal", 2.0f, 4.0f );
        for ( int i = 0; i < 9; ++i ) block( -4.4f + i * 1.1f, -2.4f, 0.65f );
        for ( float x : { -4.0f, -3.0f, -2.0f, 1.2f, 2.3f, 3.4f, 4.1f } ) block( x, 2.5f, 0.55f );
    }
    else if ( name == "sp_spill" )
    {
        // A container come down on its side, its doors sprung: tins, sacks of salt, coils of copper over the deck.
        const Matrix lie = place( -1.6f, 0.72f, -0.5f, 0.22f, -0.12f );
        soft( enamel, Turquoise, lie, 2.3f, 0.72f, 0.85f, 0.04f );
        for ( int i = 0; i < 11; ++i )
        {
            box( enamel, shade( Turquoise, 0.7f ), by( lie, -2.1f + i * 0.42f, 0.0f, 0.87f ), 0.07f, 0.62f, 0.02f );
            box( enamel, shade( Turquoise, 1.2f ), by( lie, -2.1f + i * 0.42f, 0.735f, 0.0f ), 0.07f, 0.016f, 0.77f );
        }
        box( metal, Black, by( lie, 2.31f, 0.0f, 0.0f ), 0.02f, 0.62f, 0.75f );
        for ( float s : { -1.0f, 1.0f } )   // the two leaves, one hanging out, one flat on the deck
        {
            const Matrix leaf =
                s > 0 ? place( 1.25f, 0.68f, 0.72f, -0.75f ) : place( 1.55f, 0.06f, -1.7f, 0.9f, 1.45f );
            box( enamel, Turquoise, leaf, 0.06f, 0.66f, 0.62f );
            for ( float z : { -0.35f, 0.2f } ) box( metal, Steel, by( leaf, 0.07f, 0.0f, z ), 0.02f, 0.62f, 0.02f );
        }
        for ( int i = 0; i < 46; ++i )
        {
            const float x = 1.0f + rnd( i ) * 3.0f, z = -1.1f + rnd( i + 60 ) * 3.0f - ( x - 1.0f ) * 0.15f;
            const float y = x < 2.0f && i % 3 == 0 ? 0.26f : 0.0f;
            cyl( enamel, ports[( i * 5 ) % 8], x, y, z, 0.13f, 0.26f, 10 );
            cyl( metal, Steel, x, y + 0.26f, z, 0.115f, 0.015f, 10 );
        }
        for ( int i = 0; i < 6; ++i )
            soft( cloth, i % 2 ? Canvas : White,
                  place( 0.4f + i * 0.45f, 0.14f + ( i % 3 ) * 0.07f, 1.5f + rnd( i + 9 ) * 0.5f, rnd( i ) * 3.0f ),
                  0.34f, 0.13f, 0.22f, 0.08f );
        ball( enamel, { 224, 204, 60, 255 }, 3.6f, 0.0f, 1.2f, { 0.85f, 0.32f, 0.7f }, 0.25f, 10 );
        for ( int i = 0; i < 3; ++i )
            for ( int k = 0; k < 4; ++k )
                arc( metal, Copper, -3.2f + i * 0.85f, 0.05f + k * 0.07f, 1.45f + ( i % 2 ) * 0.35f, 0.34f, 0.0f,
                     2.0f * PI, 0.035f );
        container( -2.2f, 0.0f, -2.6f, 0.0f, Ochre, 1.55f, 0.6f, 0.55f );
        container( 1.15f, 0.0f, -2.6f, 0.0f, Rose, 1.55f, 0.6f, 0.55f );
        container( -1.4f, 1.12f, -2.65f, 0.08f, Leaf, 1.55f, 0.6f, 0.55f, 1 );
        cyl( metal, Iron, 4.1f, 0.0f, -1.4f, 0.06f, 2.9f, 10 );
        sodium( 4.1f, 2.9f, -1.3f, 4.0f );
        light( -0.6f, 2.6f, 1.6f, "soft", 2.6f, 4.6f );
        light( 1.8f, 0.7f, -0.3f, "teal", 1.8f, 3.2f );
        for ( float x : { -3.4f, -2.1f, -0.8f, 0.4f } ) block( x, -0.35f, 0.8f );
        for ( float x : { -3.4f, -2.2f, -1.0f, 0.4f, 1.6f, 2.6f } ) block( x, -2.6f, 0.65f );
    }
    else if ( name == "sp_watch" )
    {
        // The night watchman's cabin: a short container with a long window, its stove pipe, a lamp that sweeps, the chair
        // he left and his kettle.
        container( -0.9f, 0.0f, -0.7f, 0.0f, Rust, 1.9f, 0.85f, 1.05f );
        box( metal, Black, place( -1.25f, 1.25f, 0.19f ), 1.05f, 0.42f, 0.03f );
        for ( int i = 0; i < 3; ++i ) glow( -1.9f + i * 0.65f, 1.25f, 0.23f, { 0.27f, 0.34f, 0.012f }, Warm );
        for ( float x : { -2.33f, -1.58f, -0.92f, -0.18f } )
            box( metal, Brass, place( x, 1.25f, 0.26f ), 0.035f, 0.44f, 0.02f );
        box( enamel, Cream, place( 0.45f, 0.85f, 0.19f ), 0.38f, 0.85f, 0.03f );
        ball( metal, Brass, 0.2f, 0.9f, 0.25f, { 0.05f, 0.05f, 0.05f } );
        box( enamel, Signal, place( -0.9f, 2.19f, 0.2f ), 2.0f, 0.06f, 0.2f );
        cyl( metal, Black, -2.3f, 2.1f, -0.9f, 0.14f, 0.9f, 12 );
        cyl( metal, Dark, -2.3f, 3.0f, -0.9f, 0.23f, 0.08f, 12 );
        cyl( metal, Steel, 0.0f, 2.1f, -0.7f, 0.3f, 0.12f, 18 );
        ball( enamel, Cream, 0.0f, 2.42f, -0.7f, { 0.26f, 0.22f, 0.26f } );
        glow( 0.0f, 2.42f, -0.43f, { 0.13f, 0.11f, 0.03f }, Warm );
        // His chair, a crate with the kettle and the radio, boots.
        soft( enamel, Wine, place( 1.75f, 0.45f, 0.55f, -0.5f ), 0.32f, 0.06f, 0.32f, 0.03f );
        soft( enamel, Wine, place( 1.9f, 0.82f, 0.3f, -0.5f ), 0.32f, 0.34f, 0.05f, 0.03f );
        cyl( metal, Iron, 1.75f, 0.0f, 0.55f, 0.06f, 0.4f, 8 );
        box( enamel, Turquoise, place( 2.7f, 0.3f, 0.5f ), 0.36f, 0.3f, 0.32f );
        lathe( metal, Steel, 2.55f, 0.6f, 0.5f, { { 0.14f, 0.0f }, { 0.16f, 0.1f }, { 0.08f, 0.22f }, { 0.0f, 0.24f } },
               14 );
        soft( enamel, Night, place( 2.88f, 0.74f, 0.45f ), 0.13f, 0.14f, 0.08f, 0.02f );
        glow( 2.88f, 0.78f, 0.54f, { 0.07f, 0.02f, 0.008f }, Go );
        for ( float x : { 1.1f, 1.3f } )
            soft( enamel, Black, place( x, 0.12f, 1.1f, 0.3f ), 0.08f, 0.12f, 0.15f, 0.04f );
        stripes( 0.0f, 1.55f, 3.0f, 0.08f );
        sodium( -0.9f, 2.6f, 0.4f, 3.0f );
        light( -1.4f, 1.3f, 1.0f, "soft", 3.0f, 4.0f );
        for ( float x : { -2.3f, -1.1f, 0.1f } ) block( x, -0.7f, 0.9f );
        block( 1.75f, 0.55f, 0.35f );
        block( 2.7f, 0.5f, 0.4f );
    }
    else if ( name == "sp_trolley" )
    {
        // The crane's trolley on its rail over the lane: two legs on bogies, the girder, the carriage with its drum, a
        // container swinging low on four ropes.
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 4.3f;
            for ( float z : { -0.75f, 0.75f } )
            {
                pipe( enamel, Signal, { { x, 0.3f, z * 1.5f }, { x, 3.6f, z * 0.45f } }, 0.13f );
                for ( float dz : { -0.22f, 0.22f } )
                    drum( metal, Black, x, 0.22f, z * 1.5f + dz, 0.22f, 0.12f, PI * 0.5f, 16 );
                box( enamel, Night, place( x, 0.36f, z * 1.5f ), 0.22f, 0.14f, 0.42f );
            }
            pipe( metal, Signal, { { x, 1.5f, -0.9f }, { x, 2.5f, 0.55f } }, 0.05f );
            box( metal, Iron, place( x, 0.03f, 0.0f ), 0.09f, 0.03f, 2.2f );
            block( x, -1.1f, 0.35f );
            block( x, 1.1f, 0.35f );
            sodium( x * 0.93f, 3.3f, 0.5f, 3.4f );
        }
        for ( float z : { -0.42f, 0.42f } )
        {
            girder( enamel, Signal, 0.0f, 3.75f, z, 4.6f, 0.22f, 0.12f );
            box( metal, Steel, place( 0.0f, 4.0f, z ), 4.55f, 0.03f, 0.05f );
        }
        for ( int i = 0; i < 12; ++i )
            box( enamel, i % 2 ? Signal : Rubber, place( -4.15f + i * 0.755f, 3.75f, 0.53f ), 0.37f, 0.09f, 0.012f );
        soft( enamel, Wine, place( -0.9f, 4.25f, 0.0f ), 0.85f, 0.2f, 0.66f, 0.06f );
        rod( metal, Black, -0.9f, 4.6f, 0.0f, 0.3f, 1.2f, 20 );
        for ( float x : { -1.5f, -0.3f } ) rod( enamel, Cream, x, 4.6f, 0.0f, 0.4f, 0.08f, 20 );
        for ( float x : { -2.0f, 0.2f } )
            for ( float z : { -0.45f, 0.45f } )
                pipe( metal, Black, { { -0.9f + ( x + 0.9f ) * 0.2f, 3.55f, z * 0.6f }, { x, 2.0f, z } }, 0.018f );
        box( enamel, Black, place( -0.9f, 2.0f, 0.0f ), 1.25f, 0.06f, 0.55f );
        container( -0.9f, 0.7f, 0.0f, 0.0f, Azure, 1.4f, 0.58f, 0.62f );
        // Its shadow's mark on the deck: stand clear.
        for ( float z : { -0.95f, 0.95f } ) stripes( -0.9f, z, 1.75f, 0.09f );
        container( 2.55f, 0.0f, -1.9f, 0.0f, Ochre, 1.25f, 0.55f, 0.55f );
        light( -0.9f, 2.9f, 1.6f, "soft", 3.0f, 4.6f );
        block( -1.7f, 0.0f, 0.75f );
        block( -0.2f, 0.0f, 0.75f );
        block( 1.9f, -1.9f, 0.6f );
        block( 3.1f, -1.9f, 0.6f );
    }
    else if ( name == "sp_winch" )
    {
        // The hoist: a drum wound full, its toothed wheel, the motor; beside it the crane's cab on stilts, lit.
        box( metal, Dark, place( -1.2f, 0.09f, 0.0f ), 2.3f, 0.09f, 1.1f );
        rod( metal, Black, -1.4f, 1.15f, 0.0f, 0.75f, 2.2f, 28 );
        for ( int i = 0; i < 17; ++i ) rod( metal, Steel, -2.4f + i * 0.125f, 1.15f, 0.0f, 0.79f, 0.055f, 28 );
        for ( float x : { -2.6f, -0.2f } )
        {
            rod( enamel, Signal, x, 1.15f, 0.0f, 1.02f, 0.13f, 32 );
            soft( enamel, Turquoise, place( x + ( x < -1.0f ? -0.19f : 0.19f ), 0.7f, 0.0f ), 0.09f, 0.7f, 0.7f,
                  0.05f );
        }
        for ( int i = 0; i < 24; ++i )
        {
            const float a = i * PI / 12.0f;
            box( metal, Brass, place( -3.0f, 1.15f + 0.94f * sinf( a ), 0.94f * cosf( a ), 0.0f, -a ), 0.08f, 0.07f,
                 0.09f );
        }
        rod( metal, Brass, -3.0f, 1.15f, 0.0f, 0.88f, 0.1f, 32 );
        soft( enamel, Azure, place( 0.45f, 0.7f, 0.0f ), 0.45f, 0.55f, 0.6f, 0.1f );
        for ( int i = 0; i < 6; ++i )
            box( metal, Night, place( 0.45f, 0.28f + i * 0.17f, 0.0f ), 0.48f, 0.025f, 0.63f );
        pipe( metal, Black, { { -1.4f, 1.9f, 0.1f }, { -1.5f, 3.2f, -0.6f }, { -1.55f, 4.3f, -1.1f } }, 0.035f );
        // The cab.
        for ( float x : { 1.55f, 3.35f } )
            for ( float z : { -0.8f, 0.6f } ) box( metal, Iron, place( x, 0.65f, z ), 0.07f, 0.65f, 0.07f );
        box( grate, Steel, place( 2.45f, 1.32f, -0.1f ), 1.15f, 0.03f, 0.95f );
        soft( enamel, Signal, place( 2.45f, 1.62f, -0.1f ), 1.0f, 0.28f, 0.8f, 0.08f );
        for ( float x : { 1.5f, 3.4f } )
            for ( float z : { -0.85f, 0.65f } ) box( metal, Black, place( x, 2.3f, z ), 0.04f, 0.42f, 0.04f );
        box( enamel, Night, place( 2.45f, 2.25f, -0.86f ), 0.95f, 0.4f, 0.02f );
        for ( int i = 0; i < 3; ++i ) glow( 1.9f + i * 0.55f, 2.2f, -0.82f, { 0.2f, 0.18f, 0.012f }, Warm );
        soft( enamel, Signal, place( 2.45f, 2.8f, -0.1f ), 1.08f, 0.1f, 0.9f, 0.05f );
        soft( enamel, Wine, place( 2.45f, 2.15f, -0.2f ), 0.25f, 0.3f, 0.08f, 0.04f );
        for ( float x : { 2.05f, 2.85f } )
        {
            pipe( metal, Black, { { x, 1.9f, 0.4f }, { x, 2.3f, 0.5f } }, 0.02f );
            ball( enamel, Crimson, x, 2.32f, 0.5f, { 0.06f, 0.06f, 0.06f } );
        }
        for ( int i = 0; i < 5; ++i ) box( metal, Signal, place( 3.9f, 0.25f * ( i + 1 ), 0.3f ), 0.28f, 0.02f, 0.05f );
        stripes( -0.4f, 1.35f, 3.9f, 0.1f );
        sodium( -1.4f, 3.3f, 0.6f, 3.6f );
        light( 2.45f, 2.2f, 1.2f, "soft", 2.6f, 3.8f );
        for ( float x : { -2.8f, -1.8f, -0.8f, 0.3f, 1.8f, 3.0f } ) block( x, 0.0f, 0.75f );
    }
    else if ( name == "sp_cage" )
    {
        // The customs cage: bars to the chest and above, its gate shut and sealed, the crates inside, the officer's desk.
        box( grate, Steel, place( -0.3f, 0.012f, -0.3f ), 3.5f, 0.012f, 1.5f );
        auto bars = [&]( float x0, float z0, float x1, float z1 )
        {
            const float len = hypotf( x1 - x0, z1 - z0 );
            const int   n = (int)( len / 0.26f );
            for ( int i = 0; i <= n; ++i )
            {
                const float t = (float)i / n;
                cyl( metal, i % 8 ? Slate : Signal, x0 + ( x1 - x0 ) * t, 0.0f, z0 + ( z1 - z0 ) * t,
                     i % 8 ? 0.025f : 0.07f, i % 8 ? 2.2f : 2.4f, 8 );
            }
            for ( float y : { 0.2f, 1.2f, 2.22f } ) pipe( metal, Signal, { { x0, y, z0 }, { x1, y, z1 } }, 0.035f );
        };
        bars( -3.8f, -1.8f, 3.2f, -1.8f );
        bars( -3.8f, -1.8f, -3.8f, 1.2f );
        bars( 3.2f, -1.8f, 3.2f, 1.2f );
        bars( -3.8f, 1.2f, -1.2f, 1.2f );
        bars( 0.6f, 1.2f, 3.2f, 1.2f );
        bars( -1.2f, 1.2f, 0.6f, 1.2f );
        soft( enamel, Crimson, place( -0.3f, 1.2f, 1.28f ), 0.22f, 0.22f, 0.05f, 0.03f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -3.0f + ( i % 5 ) * 1.4f + ( i / 5 ) * 0.6f, y = i < 5 ? 0.45f : 1.25f,
                        z = i < 5 ? -0.8f + ( i % 2 ) * 0.5f : -0.9f;
            soft( enamel, ports[( i * 3 ) % 8], place( x, y, z, ( rnd( i ) - 0.5f ) * 0.3f ), 0.52f,
                  i < 5 ? 0.45f : 0.34f, 0.42f, 0.04f );
            box( enamel, Cream, place( x, y, z + 0.45f ), 0.53f, 0.055f, 0.008f );
            ball( enamel, Crimson, x + 0.2f, y, z + 0.47f, { 0.09f, 0.09f, 0.035f } );
        }
        soft( enamel, Azure, place( 4.05f, 0.5f, 0.3f ), 0.45f, 0.5f, 0.8f, 0.06f );
        box( enamel, Night, place( 4.05f, 1.03f, 0.3f ), 0.5f, 0.03f, 0.85f );
        box( cloth, White, place( 3.95f, 1.08f, 0.55f, 0.2f ), 0.2f, 0.012f, 0.26f );
        cyl( metal, Brass, 4.15f, 1.06f, -0.1f, 0.07f, 0.18f, 10 );
        ball( enamel, Wine, 4.15f, 1.28f, -0.1f, { 0.08f, 0.08f, 0.08f } );
        show( "nav", place( 4.05f, 1.5f, -0.35f ), 0.0f, 0.4f, 0.26f, 0.02f, false );
        stripes( -0.3f, 1.65f, 3.5f, 0.1f );
        for ( float x : { -2.4f, 1.8f } )
        {
            box( metal, Black, place( x, 2.95f, -0.3f ), 0.4f, 0.07f, 0.16f );
            glow( x, 2.86f, -0.3f, { 0.34f, 0.02f, 0.1f }, Ice );
            light( x, 2.5f, 0.0f, "cold", 3.0f, 4.6f );
        }
        light( 4.0f, 1.9f, 1.0f, "soft", 2.2f, 3.2f );
        for ( float x = -3.6f; x <= 3.0f; x += 0.9f ) block( x, -1.7f, 0.4f ), block( x, 0.9f, 0.5f );
        for ( float x : { -3.6f, 3.1f } ) block( x, -0.5f, 0.55f );
        block( 4.05f, 0.3f, 0.65f );
    }
    else if ( name == "sp_reefer" )
    {
        // The cold store: five white reefers end on, their fans turning behind rings, frost at their feet, icy light.
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -3.4f + i * 1.7f;
            soft( enamel, White, place( x, 1.35f, 0.55f ), 0.8f, 1.35f, 0.55f, 0.05f );
            box( enamel, ports[( i * 3 + 1 ) % 8], place( x, 2.45f, 1.115f ), 0.78f, 0.16f, 0.012f );
            box( metal, Night, place( x, 1.75f, 1.11f ), 0.55f, 0.45f, 0.012f );
            hoop( metal, Steel, x, 1.75f, 1.15f, 0.4f, 0.0f, 2.0f * PI, 0.035f );
            hoop( metal, Steel, x, 1.75f, 1.16f, 0.2f, 0.0f, 2.0f * PI, 0.02f );
            for ( int k = 0; k < 5; ++k )
                box( metal, Black, by( place( x, 1.75f, 1.13f ), 0.0f, 0.0f, 0.0f, k * 1.256f + i ), 0.36f, 0.055f,
                     0.008f );
            box( enamel, Cream, place( x, 0.65f, 1.12f ), 0.58f, 0.42f, 0.012f );
            box( metal, Steel, place( x + 0.3f, 0.65f, 1.15f ), 0.03f, 0.32f, 0.02f );
            glow( x - 0.3f, 0.85f, 1.14f, { 0.16f, 0.07f, 0.008f }, i == 3 ? Stop : Ice );
            ball( enamel, { 214, 236, 246, 255 }, x + 0.4f, 0.0f, 1.2f, { 0.5f, 0.14f, 0.3f }, 0.3f );
            pipe( metal, Steel, { { x, 2.72f, 0.5f }, { x, 3.1f, 0.35f }, { x + 1.7f, 3.1f, 0.35f } }, 0.07f );
        }
        for ( int i = 0; i < 4; ++i )
            glow( -2.55f + i * 1.7f, 0.04f, 1.7f, { 0.55f, 0.006f, 0.03f }, { 0.3f, 1.2f, 1.8f, 0.0f } );
        for ( float x : { -2.8f, 0.0f, 2.8f } ) light( x, 1.8f, 2.2f, "cold", 2.8f, 4.2f );
        light( 0.0f, 3.2f, 0.9f, "teal", 2.0f, 4.0f );
        for ( int i = 0; i < 5; ++i ) block( -3.4f + i * 1.7f, 0.6f, 0.85f );
    }
    else if ( name == "sp_scale" )
    {
        // The weighing frame: a deck plate on its springs, the tall frame over it with chains and a crate half lifted, the
        // great dial.
        soft( enamel, Night, place( 0.0f, 0.1f, 0.3f ), 2.2f, 0.1f, 1.3f, 0.03f );
        for ( float z : { -0.98f, 1.58f } ) stripes( 0.0f, z, 2.2f, 0.12f );
        box( grate, Steel, place( 0.0f, 0.21f, 0.3f ), 1.95f, 0.012f, 1.05f );
        for ( float x : { -2.5f, 2.5f } )
        {
            soft( enamel, Signal, place( x, 1.7f, 0.0f ), 0.16f, 1.7f, 0.2f, 0.04f );
            box( metal, Black, place( x, 0.08f, 0.0f ), 0.35f, 0.08f, 0.5f );
            block( x, 0.0f, 0.4f );
        }
        girder( enamel, Signal, 0.0f, 3.45f, 0.0f, 2.75f, 0.2f, 0.18f );
        for ( float x : { -0.8f, 0.8f } )
        {
            pipe( metal, Steel, { { x * 0.3f, 3.3f, 0.1f }, { x, 1.75f, 0.4f } }, 0.022f );
            for ( int i = 0; i < 6; ++i )
                hoop( metal, Black, x * ( 0.35f + i * 0.11f ), 3.1f - i * 0.24f, 0.13f + i * 0.05f, 0.07f, 0.0f,
                      2.0f * PI, 0.018f );
        }
        soft( enamel, Turquoise, place( 0.0f, 1.2f, 0.4f, 0.12f ), 1.05f, 0.55f, 0.65f, 0.05f );
        for ( float x : { -0.6f, 0.6f } ) box( metal, Brass, place( x, 1.2f, 1.07f, 0.12f ), 0.05f, 0.56f, 0.012f );
        cyl( metal, Iron, 3.6f, 0.0f, 0.3f, 0.11f, 1.3f, 12 );
        drum( enamel, Brass, 3.6f, 1.95f, 0.26f, 0.75f, 0.14f, 0.0f, 32 );
        gauge( 3.6f, 1.95f, 0.42f, 0.66f, 0.35f, true );
        for ( int i = 0; i < 4; ++i )
            cyl( metal, Brass, -3.55f + ( i % 2 ) * 0.42f, 0.0f, 0.1f + ( i / 2 ) * 0.5f, 0.19f, 0.28f + 0.08f * i,
                 16 );
        sodium( -1.6f, 3.2f, 0.3f, 3.0f );
        sodium( 1.6f, 3.2f, 0.3f, 3.0f );
        light( 3.3f, 2.2f, 1.5f, "soft", 2.4f, 3.4f );
        block( 0.0f, 0.4f, 1.0f );
        block( 3.6f, 0.3f, 0.45f );
        block( -3.35f, 0.3f, 0.55f );
    }
    else if ( name == "sp_nest" )
    {
        // The knot of the net: a relay cabinet standing open, and about it the cables of the whole district, coiled and
        // woven into a nest, a few lamps of its own still going.
        for ( int i = 0; i < 26; ++i )
        {
            const float          a = i * 0.83f, r = 1.5f + rnd( i ) * 1.6f, y = 0.06f + ( i % 4 ) * 0.09f;
            const Color          k = i % 5 == 0 ? Signal : i % 3 == 0 ? Azure : i % 3 == 1 ? Rubber : Turquoise;
            std::vector<Vector3> path;
            for ( int s = 0; s <= 9; ++s )
            {
                const float t = a + s * 0.3f, q = r + 0.25f * sinf( s * 1.7f + i );
                path.push_back( { q * cosf( t ) * 1.35f, y + 0.12f * sinf( s + i ), q * sinf( t ) * 0.75f } );
            }
            pipe( enamel, k, path, 0.05f + 0.03f * rnd( i + 40 ) );
        }
        soft( enamel, Cream, place( 0.0f, 1.3f, -0.35f ), 0.85f, 1.3f, 0.4f, 0.07f );
        box( metal, Black, place( 0.0f, 1.35f, 0.06f ), 0.72f, 1.1f, 0.012f );
        for ( int r = 0; r < 9; ++r )
        {
            box( metal, Steel, place( 0.0f, 0.4f + r * 0.23f, 0.08f ), 0.7f, 0.012f, 0.01f );
            for ( int c = 0; c < 8; ++c )
                if ( rnd( r * 8 + c + 100 ) > 0.3f )
                    glow( -0.6f + c * 0.17f, 0.5f + r * 0.23f, 0.09f, { 0.03f, 0.028f, 0.006f },
                          rnd( r * 8 + c + 200 ) > 0.8f ? Sodium : ( rnd( r * 8 + c ) > 0.5f ? Go : Ice ) );
        }
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Cream, place( s * 1.25f, 1.3f, 0.2f, s * 0.9f ), 0.42f, 1.2f, 0.03f, 0.02f );
        for ( int i = 0; i < 14; ++i )
        {
            const float x = -0.65f + i * 0.1f, a = i * 0.47f - 3.0f;
            pipe( enamel,
                  i % 3 == 0   ? Signal
                  : i % 3 == 1 ? Turquoise
                               : Rubber,
                  { { x, 2.4f, -0.2f },
                    { x * 2.2f, 3.3f + 0.3f * sinf( i * 2.0f ), -0.3f },
                    { a * 1.2f, 2.0f, -0.9f },
                    { a * 1.3f, 0.1f, -0.7f + 0.3f * ( i % 4 ) } },
                  0.04f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int f = 0; f < 3; ++f )
                soft( enamel, f % 2 ? Night : Slate, place( s * 3.0f, 0.35f + f * 0.62f, -1.1f, s * 0.3f ), 0.5f, 0.29f,
                      0.35f, 0.04f );
            for ( int f = 0; f < 3; ++f )
                glow( s * 2.95f, 0.4f + f * 0.62f, -0.7f, { 0.2f, 0.02f, 0.02f }, f == 1 ? Go : Ice );
            block( s * 3.0f, -1.1f, 0.6f );
        }
        light( 0.0f, 1.8f, 1.0f, "green", 3.6f, 4.8f, 0.3f );
        light( -2.8f, 1.6f, 0.2f, "teal", 2.6f, 4.0f );
        light( 2.8f, 1.6f, 0.2f, "cold", 2.6f, 4.0f );
        block( 0.0f, -0.35f, 0.95f );
    }
    else if ( name == "sp_buffers" )
    {
        // The end of the main rail: its two lines, the buffer stops on their timbers of steel, stacks to either side.
        for ( float z : { 1.1f, 2.2f } )
        {
            box( metal, Steel, place( 0.0f, 0.04f, z ), 5.6f, 0.04f, 0.07f );
            for ( float x : { -1.6f, 1.6f } )
            {
                pipe( enamel, Signal, { { x - 0.7f, 0.05f, z }, { x, 0.85f, z }, { x, 0.05f, z } }, 0.09f );
                drum( enamel, Crimson, x + 0.05f, 0.85f, z, 0.2f, 0.16f, PI * 0.5f, 18 );
            }
        }
        for ( int i = 0; i < 15; ++i )
            box( metal, Dark, place( -5.4f + i * 0.77f, 0.015f, 1.65f ), 0.12f, 0.015f, 0.9f );
        for ( float s : { -1.0f, 1.0f } )
        {
            container( s * 4.1f, 0.0f, -0.2f, 0.0f, ports[s < 0 ? 1 : 0], 1.55f, 0.62f, 0.58f );
            container( s * 4.0f, 1.17f, -0.25f, 0.0f, ports[s < 0 ? 3 : 4], 1.55f, 0.62f, 0.58f );
            sodium( s * 2.2f, 3.3f, 0.3f, 3.6f );
            cyl( metal, Iron, s * 2.2f, 0.0f, -0.1f, 0.09f, 3.3f, 10 );
            for ( float x : { 3.0f, 4.2f, 5.2f } ) block( s * x, -0.2f, 0.65f );
        }
    }
    else if ( name == "sp_stack" )
    {
        // Two short boxes, one askew on the other.
        container( 0.0f, 0.0f, 0.6f, 0.0f, ports[v % 8], 1.25f, 0.55f, 0.52f );
        container( 0.2f, 1.06f, 0.55f, 0.1f, ports[( v + 3 ) % 8], 0.95f, 0.5f, 0.48f, v % 2 );
        for ( float x : { -0.7f, 0.0f, 0.7f } ) block( x, 0.6f, 0.6f );
    }
    else if ( name == "sp_home" )
    {
        // What stands before a home: a pot on a drum's plate, a tub of greens under a lamp, a child's kite of foil.
        cyl( enamel, ports[v % 8], -0.6f, 0.0f, 0.55f, 0.3f, 0.6f, 16 );
        cyl( metal, Black, -0.6f, 0.6f, 0.55f, 0.32f, 0.04f, 16 );
        lathe( metal, Steel, -0.6f, 0.64f, 0.55f, { { 0.18f, 0.0f }, { 0.22f, 0.16f }, { 0.0f, 0.18f } }, 16 );
        soft( enamel, Turquoise, place( 0.45f, 0.18f, 0.5f ), 0.55f, 0.18f, 0.3f, 0.05f );
        for ( int i = 0; i < 6; ++i )
            ball( cloth, { 80, 140, 60, 255 }, 0.05f + i * 0.17f, 0.45f, 0.5f, { 0.11f, 0.12f, 0.11f }, 0.4f, 6 );
        pipe( metal, Black, { { 0.95f, 0.0f, 0.2f }, { 0.95f, 1.6f, 0.2f }, { 0.55f, 1.75f, 0.5f } }, 0.025f );
        glow( 0.55f, 1.68f, 0.5f, { 0.08f, 0.05f, 0.08f }, Warm );
        light( 0.3f, 1.5f, 0.9f, "soft", 1.8f, 2.8f );
        block( -0.6f, 0.55f, 0.35f );
        block( 0.45f, 0.5f, 0.45f );
    }
    else if ( name == "sp_chains" )
    {
        // Lashing gear: a rack of turnbuckles, coils of chain on the deck.
        box( metal, Signal, place( 0.0f, 0.9f, 0.2f ), 0.9f, 0.04f, 0.04f );
        for ( float x : { -0.85f, 0.85f } ) box( metal, Signal, place( x, 0.45f, 0.2f ), 0.04f, 0.45f, 0.04f );
        for ( int i = 0; i < 6; ++i )
        {
            cyl( metal, Steel, -0.65f + i * 0.26f, 0.2f, 0.27f, 0.04f, 0.68f, 8 );
            cyl( metal, Black, -0.65f + i * 0.26f, 0.45f, 0.27f, 0.06f, 0.2f, 8 );
        }
        for ( float x : { -0.45f, 0.45f } )
            for ( int k = 0; k < 3; ++k )
                arc( rust, Iron, x, 0.05f + k * 0.08f, 0.75f, 0.34f - k * 0.05f, 0.0f, 2.0f * PI, 0.045f );
        block( 0.0f, 0.3f, 0.6f );
    }
    else if ( name == "sp_truck" )
    {
        // A hand truck with a port's parcels.
        for ( float x : { -0.32f, 0.32f } )
        {
            pipe( metal, Azure, { { x, 0.1f, 0.75f }, { x, 0.14f, 0.35f }, { x, 1.25f, 0.18f } }, 0.03f );
            drum( metal, Black, x * 1.3f, 0.17f, 0.35f, 0.17f, 0.08f, PI * 0.5f, 14 );
        }
        for ( int i = 0; i < 3; ++i )
            soft( enamel, ports[( v + i * 3 ) % 8], place( 0.0f, 0.34f + i * 0.34f, 0.55f - i * 0.05f, 0.1f * i ),
                  0.27f, 0.16f, 0.2f, 0.03f );
        block( 0.0f, 0.5f, 0.4f );
    }
    else
        return false;
    // Each landmark as large as its room asks (the camera sees 14 m of floor): lamps, blocks and pictures with it.
    static const struct
    {
        const char *m_name;
        float       m_factor;
    } Larger[] = { { "sp_tally", 1.20f },  { "sp_harness", 1.40f }, { "sp_canyon", 1.15f }, { "sp_spill", 1.35f },
                   { "sp_watch", 1.40f },  { "sp_trolley", 1.20f }, { "sp_winch", 1.30f },  { "sp_cage", 1.20f },
                   { "sp_reefer", 1.25f }, { "sp_scale", 1.30f },   { "sp_nest", 1.40f },   { "sp_buffers", 1.60f } };
    for ( const auto &large : Larger )
        if ( name == large.m_name ) grow( from, large.m_factor );
    return true;
}

}   // namespace spaceopera

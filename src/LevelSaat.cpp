/**
 * @file LevelSaat.cpp
 * @brief   What the rooms of the seeding station on the comet are known by (sets/saatstelle.txt): the old ice drill and
 *          the ore hoist of the mine, the seed cradles where machines grow in blocks of ice, the clean bench, the sample
 *          carousel, the waking bed with its hundred cables, the observation window, the dish on the comet, the gas
 *          breaking out of its cracks, the wall of plans, the laboratory computer and the automaton's gantry.
 * @details Built with a piece's frame (LevelPieces.h). Inside clean and white with the green of what grows; outside
 *          black dirty ice.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::saat( const std::string &name, unsigned v )
{
    const Color   White = { 232, 238, 236, 255 }, Grey = { 168, 180, 184, 255 }, Teal = { 54, 100, 120, 255 };
    const Color   Germ = { 42, 172, 84, 255 }, Ice = { 186, 220, 232, 255 }, IceDeep = { 108, 158, 184, 255 };
    const Color   Soot = { 36, 34, 40, 255 }, Rust = { 154, 92, 60, 255 };
    const Color   Silver = { 176, 186, 194, 255 }, Brass = { 190, 156, 96, 255 }, Night = { 24, 28, 36, 255 };
    const Color   Hazard = { 224, 170, 40, 255 }, Alarm = { 188, 50, 40, 255 }, Cream = { 222, 216, 196, 255 };
    const Vector4 Grow = { 0.5f, 4.2f, 1.2f, 0.0f }, Lamp = { 3.8f, 4.0f, 4.4f, 0.0f },
                  Cool = { 0.7f, 2.4f, 3.4f, 0.0f }, Warm = { 4.6f, 2.4f, 0.7f, 0.0f },
                  Stop = { 5.0f, 0.35f, 0.15f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rust = m_kit.m_rust;
    (void)v;

    // A lump of comet: black dirty ice, faceted; now and then a pale face.
    auto crust = [&]( float x, float y, float z, Vector3 r, int k )
    { ball( enamel, k % 5 == 0 ? IceDeep : ( k % 2 ? Soot : Color{ 58, 52, 54, 255 } ), x, y, z, r, 0.45f, 6 ); };
    // A cable from a to b that hangs.
    auto cable = [&]( Vector3 a, Vector3 b, float sag, Color k, float r )
    {
        const Vector3 m = { ( a.x + b.x ) * 0.5f, std::max( 0.04f, std::min( a.y, b.y ) - sag ), ( a.z + b.z ) * 0.5f };
        pipe( enamel, k, { a, Vector3Lerp( a, m, 0.7f ), m, Vector3Lerp( m, b, 0.3f ), b }, r );
    };
    // A block of ice with a machine curled up in it, as an embryo lies: the ice behind and about it, its edges, the
    // little body, the folded legs, its heart green, the cord that feeds it.
    auto embryo = [&]( float x, float y, float z, float s, int k )
    {
        soft( enamel, Ice, place( x, y, z - 0.36f * s ), 0.62f * s, 0.74f * s, 0.1f * s, 0.08f * s );
        for ( float ax : { -0.62f, 0.62f } )
        {
            soft( enamel, Ice, place( x + ax * s, y, z - 0.05f * s ), 0.07f * s, 0.74f * s, 0.34f * s, 0.05f * s );
            box( metal, Silver, place( x + ax * s, y, z + 0.31f * s ), 0.018f, 0.74f * s, 0.018f );
        }
        soft( enamel, IceDeep, place( x, y - 0.68f * s, z - 0.05f * s ), 0.66f * s, 0.14f * s, 0.4f * s, 0.07f * s );
        soft( enamel, Ice, place( x, y + 0.72f * s, z - 0.08f * s ), 0.66f * s, 0.07f * s, 0.34f * s, 0.05f * s );
        ball( enamel, Color{ 120, 126, 138, 255 }, x, y - 0.06f * s, z, { 0.3f * s, 0.34f * s, 0.22f * s }, 0.05f, 12 );
        ball( enamel, Cream, x + 0.06f * s, y + 0.3f * s, z + 0.1f * s, { 0.2f * s, 0.19f * s, 0.18f * s }, 0.0f, 12 );
        ball( metal, Night, x + 0.1f * s, y + 0.28f * s, z + 0.27f * s, { 0.07f * s, 0.06f * s, 0.035f * s } );
        for ( float side : { -1.0f, 1.0f } )
            for ( int i = 0; i < 2; ++i )
                pipe( metal, Night,
                      { { x + side * 0.2f * s, y - ( 0.02f + i * 0.18f ) * s, z },
                        { x + side * ( 0.48f - i * 0.08f ) * s, y + ( 0.08f - i * 0.34f ) * s, z + 0.14f * s },
                        { x + side * ( 0.2f - i * 0.1f ) * s, y - ( 0.3f + i * 0.2f ) * s, z + 0.26f * s } },
                      0.032f * s );
        glow( x - 0.04f * s, y - 0.04f * s, z + 0.22f * s, { 0.055f * s, 0.055f * s, 0.02f * s }, Grow );
        pipe( enamel, Germ,
              { { x, y - 0.3f * s, z + 0.12f * s },
                { x - 0.3f * s, y - 0.45f * s, z + 0.22f * s },
                { x - 0.2f * s, y - 0.68f * s, z + 0.3f * s } },
              0.035f * s );
        if ( k % 2 )
            ball( enamel, White, x + 0.4f * s, y + 0.5f * s, z + 0.16f * s, { 0.13f * s, 0.1f * s, 0.08f * s }, 0.5f );
    };
    // A screen on a stalk.
    auto monitor = [&]( float x, float y, float z, float spin, const char *what, float hw, float hh )
    {
        soft( enamel, Night, place( x, y, z, spin ), hw + 0.05f, hh + 0.05f, 0.04f, 0.02f );
        show( what, place( x, y, z, spin ), 0.0f, hw, hh, 0.046f, false );
    };

    m_painted = true;
    if ( name == "ss_drill" )
    {
        // The old ice drill: a tall derrick over its hole, the toothed bit on its string, the winch and the spoil.
        cyl( enamel, Night, -0.4f, 0.0f, 1.4f, 1.0f, 0.02f, 32 );
        arc( metal, Hazard, -0.4f, 0.05f, 1.4f, 1.12f, 0.0f, 2.0f * PI, 0.07f );
        for ( float sx : { -1.0f, 1.0f } )
            for ( float sz : { -1.0f, 1.0f } )
            {
                pipe( rust, Rust,
                      { { -0.4f + sx * 1.5f, 0.0f, 1.4f + sz * 1.0f }, { -0.4f + sx * 0.3f, 4.6f, 1.4f + sz * 0.25f } },
                      0.09f );
                block( -0.4f + sx * 1.5f, 1.4f + sz * 1.0f, 0.3f );
            }
        for ( float y : { 1.2f, 2.4f, 3.6f } )
        {
            const float k = 1.0f - y / 6.0f, hx = 0.3f + 1.2f * ( 1.0f - y / 4.6f ),
                        hz = 0.25f + 0.75f * ( 1.0f - y / 4.6f );
            (void)k;
            pipe( metal, Iron,
                  { { -0.4f - hx, y, 1.4f + hz },
                    { -0.4f + hx, y, 1.4f + hz },
                    { -0.4f + hx, y, 1.4f - hz },
                    { -0.4f - hx, y, 1.4f - hz },
                    { -0.4f - hx, y, 1.4f + hz } },
                  0.04f );
            pipe( metal, Iron, { { -0.4f - hx, y, 1.4f + hz }, { -0.4f + hx * 0.7f, y + 1.1f, 1.4f + hz * 0.8f } },
                  0.028f );
        }
        hoop( metal, Silver, -0.4f, 4.75f, 1.4f, 0.34f, 0.0f, 2.0f * PI, 0.07f );
        pipe( metal, Night, { { -0.4f, 4.6f, 1.4f }, { -0.4f, 0.9f, 1.4f } }, 0.055f );
        for ( int i = 0; i < 5; ++i ) cyl( metal, Silver, -0.4f, 0.9f + i * 0.55f, 1.4f, 0.16f, 0.14f, 14 );
        cyl( enamel, Hazard, -0.4f, 0.55f, 1.4f, 0.55f, 0.42f, 24 );
        lathe( metal, Silver, -0.4f, 0.03f, 1.4f, { { 0.06f, 0.0f }, { 0.5f, 0.52f } }, 12 );
        for ( int i = 0; i < 10; ++i )
        {
            const float a = i * PI / 5.0f;
            box( metal, Night, place( -0.4f + 0.56f * cosf( a ), 0.6f, 1.4f + 0.56f * sinf( a ), -a ), 0.09f, 0.11f,
                 0.06f );
        }
        // The winch on the right, and the spoil: cores of black ice in a rack.
        soft( enamel, Teal, place( 2.7f, 0.55f, 1.1f ), 0.75f, 0.55f, 0.55f, 0.1f );
        drum( metal, Silver, 2.7f, 0.95f, 1.72f, 0.45f, 0.3f, 0.0f, 24 );
        for ( int i = 0; i < 6; ++i )
            hoop( metal, Night, 2.7f, 0.95f, 1.78f + i * 0.02f, 0.38f - i * 0.045f, 0.0f, 2.0f * PI, 0.02f );
        cable( { 2.7f, 1.4f, 1.6f }, { -0.1f, 4.75f, 1.45f }, -0.3f, Night, 0.025f );
        gauge( 3.2f, 1.25f, 1.67f, 0.15f, 0.5f, true );
        for ( int i = 0; i < 5; ++i )
        {
            rod( enamel, i % 2 ? Soot : IceDeep, 3.0f, 0.18f + ( i > 2 ) * 0.3f, 2.2f + ( i % 3 ) * 0.34f, 0.15f, 1.5f,
                 14 );
        }
        for ( int i = 0; i < 22; ++i )
            crust( -3.6f + 1.9f * rnd( i ), 0.14f, 0.35f + 2.4f * rnd( i + 30 ),
                   { 0.2f + 0.34f * rnd( i + 5 ), 0.16f + 0.3f * rnd( i + 11 ), 0.2f + 0.24f * rnd( i + 17 ) }, i );
        glow( -0.4f, 5.05f, 1.4f, { 0.09f, 0.09f, 0.09f }, Stop );
        light( -0.4f, 3.4f, 3.0f, "white", 5.0f, 5.2f );
        light( 2.8f, 2.2f, 2.6f, "soft", 3.4f, 4.0f );
        light( -2.8f, 1.2f, 2.2f, "cold", 2.2f, 3.4f );
        block( -0.4f, 1.4f, 0.8f );
        block( 2.7f, 1.2f, 0.95f );
        block( 3.0f, 2.5f, 0.7f );
        for ( float z : { 0.6f, 1.8f } ) block( -3.0f, z, 0.8f );
    }
    else if ( name == "ss_hoist" )
    {
        // The ore hoist: the winding tower against the wall with its two sheave wheels, the cage half up with an ore tub,
        // the rails out to the tippler and a heap of ore.
        box( enamel, Night, place( -1.2f, 1.7f, 0.06f ), 1.55f, 1.7f, 0.05f );
        for ( float x : { -2.7f, 0.3f } )
        {
            box( rust, Rust, place( x, 2.1f, 0.6f ), 0.12f, 2.1f, 0.12f );
            pipe( rust, Rust, { { x, 4.0f, 0.6f }, { x + ( x < -1.0f ? -0.9f : 0.9f ), 0.0f, 1.3f } }, 0.09f );
        }
        girder( rust, Rust, -1.2f, 4.2f, 0.6f, 1.75f, 0.16f, 0.22f );
        for ( float x : { -1.9f, -0.5f } )
        {
            hoop( metal, Silver, x, 4.55f, 0.85f, 0.55f, 0.0f, 2.0f * PI, 0.07f );
            for ( int i = 0; i < 6; ++i )
                pipe( metal, Iron,
                      { { x, 4.55f, 0.85f },
                        { x + 0.52f * cosf( i * PI / 3.0f ), 4.55f + 0.52f * sinf( i * PI / 3.0f ), 0.85f } },
                      0.025f );
            pipe( metal, Night, { { x, 4.0f, 0.95f }, { x, 2.6f, 0.95f } }, 0.02f );
        }
        for ( float x : { -2.3f, -0.1f } )
            for ( float z : { 0.55f, 1.45f } ) box( metal, Hazard, place( x, 1.6f, z ), 0.05f, 1.0f, 0.05f );
        soft( metal, Iron, place( -1.2f, 0.68f, 1.0f ), 1.18f, 0.08f, 0.55f, 0.02f );
        soft( metal, Hazard, place( -1.2f, 2.66f, 1.0f ), 1.18f, 0.08f, 0.55f, 0.02f );
        soft( rust, Rust, place( -1.2f, 1.18f, 1.0f ), 0.82f, 0.4f, 0.42f, 0.08f );
        for ( int i = 0; i < 9; ++i )
            crust( -1.8f + 1.2f * rnd( i ), 1.62f + 0.14f * rnd( i + 9 ), 0.85f + 0.3f * rnd( i + 3 ),
                   { 0.22f, 0.18f, 0.2f }, i * 2 + 1 );
        for ( float z : { 1.75f, 2.55f } ) box( metal, Silver, place( 0.8f, 0.05f, z ), 3.0f, 0.05f, 0.045f );
        for ( int i = 0; i < 10; ++i ) box( metal, Night, place( -1.9f + i * 0.6f, 0.02f, 2.15f ), 0.09f, 0.02f, 0.6f );
        soft( rust, Rust, place( 1.4f, 0.62f, 2.15f ), 0.65f, 0.35f, 0.42f, 0.1f );
        for ( float x : { 0.95f, 1.85f } ) drum( metal, Night, x, 0.24f, 2.62f, 0.2f, 0.1f, 0.0f, 16 );
        for ( int i = 0; i < 8; ++i )
            crust( 0.95f + 0.9f * rnd( i + 20 ), 1.02f, 2.0f + 0.3f * rnd( i + 40 ), { 0.2f, 0.17f, 0.18f }, i + 1 );
        for ( int i = 0; i < 30; ++i )
        {
            const float a = rnd( i + 60 ) * 6.28f, r = rnd( i + 90 ) * 1.2f;
            crust( 2.95f + r * cosf( a ), 0.12f + ( 1.25f - r ) * 0.6f * rnd( i + 7 ), 0.95f + r * 0.6f * sinf( a ),
                   { 0.3f, 0.24f, 0.28f }, i );
        }
        for ( float x : { -2.7f, 0.3f } )
        {
            soft( enamel, Night, place( x, 3.3f, 0.82f ), 0.2f, 0.14f, 0.1f, 0.03f );
            glow( x, 3.3f, 0.94f, { 0.14f, 0.08f, 0.012f }, Warm );
        }
        light( -1.2f, 3.0f, 2.3f, "amber", 5.5f, 4.8f );
        light( 2.4f, 2.4f, 2.4f, "white", 3.4f, 4.4f );
        light( -1.2f, 0.9f, 1.9f, "soft", 2.0f, 3.0f );
        for ( float x : { -2.5f, -1.2f, 0.1f } ) block( x, 1.0f, 0.75f );
        block( 1.4f, 2.15f, 0.75f );
        block( 2.95f, 0.95f, 1.1f );
    }
    else if ( name == "ss_cradles" )
    {
        // The seed cradles: four blocks of ice in a white bay, a machine curled in each, the green nutrient tank and its
        // mains, a readout under every one.
        soft( enamel, White, place( 0.0f, 1.7f, 0.1f ), 4.4f, 1.7f, 0.12f, 0.06f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.85f + i * 1.9f;
            soft( enamel, Grey, place( x, 0.4f, 0.95f ), 0.78f, 0.4f, 0.52f, 0.08f );
            box( enamel, Germ, place( x, 0.64f, 1.48f ), 0.7f, 0.05f, 0.006f );
            embryo( x, 1.78f, 0.95f, 1.25f, i );
            monitor( x, 0.38f, 1.5f, 0.0f, "ss_pulse", 0.34f, 0.16f );
            glow( x, 3.06f, 0.75f, { 0.55f, 0.025f, 0.09f }, Grow );
            soft( enamel, White, place( x, 3.14f, 0.6f ), 0.66f, 0.08f, 0.4f, 0.03f );
            pipe( enamel, Germ, { { x - 0.25f, 0.95f, 1.35f }, { x - 0.9f, 0.3f, 1.55f }, { x - 0.95f, 0.1f, 0.3f } },
                  0.045f );
            light( x, 2.4f, 1.9f, i % 2 ? "green" : "white", 3.0f, 3.4f );
            block( x, 0.9f, 0.85f );
        }
        rod( metal, Silver, 0.0f, 3.45f, 0.35f, 0.13f, 8.4f, 14 );
        for ( float x : { -3.8f, -1.9f, 0.0f, 1.9f, 3.8f } )
            box( metal, Night, place( x, 3.45f, 0.3f ), 0.07f, 0.18f, 0.16f );
        for ( float x : { -4.15f, 4.15f } )
        {
            cyl( metal, Silver, x, 0.0f, 0.85f, 0.34f, 0.1f, 16 );
            cyl( enamel, Germ, x, 0.1f, 0.85f, 0.28f, 1.75f, 20 );
            for ( float y : { 0.55f, 1.2f, 1.85f } ) cyl( metal, Silver, x, y, 0.85f, 0.3f, 0.08f, 20 );
            glow( x, 0.9f, 1.14f, { 0.05f, 0.24f, 0.015f }, Grow );
            block( x, 0.85f, 0.35f );
        }
    }
    else if ( name == "ss_bench" )
    {
        // The clean bench: a long white hood with its sash up, the gloves, dishes of green culture, a microscope, a
        // frozen core waiting on its tray.
        soft( enamel, Grey, place( 0.0f, 0.42f, 0.6f ), 3.0f, 0.42f, 0.55f, 0.07f );
        soft( metal, Silver, place( 0.0f, 0.89f, 0.62f ), 3.1f, 0.05f, 0.62f, 0.02f );
        soft( enamel, White, place( 0.0f, 1.75f, 0.12f ), 3.0f, 0.82f, 0.1f, 0.05f );
        for ( float x : { -3.0f, -1.0f, 1.0f, 3.0f } )
            soft( enamel, White, place( x, 1.75f, 0.55f ), 0.08f, 0.82f, 0.5f, 0.04f );
        soft( enamel, White, place( 0.0f, 2.68f, 0.6f ), 3.1f, 0.14f, 0.62f, 0.06f );
        for ( float x : { -2.0f, 0.0f, 2.0f } )
        {
            glow( x, 2.53f, 0.62f, { 0.8f, 0.012f, 0.22f }, Lamp );
            light( x, 2.2f, 1.3f, "white", 3.0f, 3.2f );
        }
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -2.75f + i * 0.28f, z = 0.45f + 0.3f * ( i % 2 );
            cyl( enamel, White, x, 0.945f, z, 0.11f, 0.03f, 14 );
            cyl( enamel, i % 5 == 3 ? Alarm : Germ, x, 0.975f, z, 0.085f, 0.012f, 14 );
        }
        // The microscope.
        soft( enamel, Teal, place( 0.9f, 0.99f, 0.65f ), 0.22f, 0.05f, 0.3f, 0.03f );
        pipe( enamel, Teal, { { 0.9f, 1.0f, 0.45f }, { 0.9f, 1.5f, 0.45f }, { 0.9f, 1.65f, 0.65f } }, 0.075f );
        cyl( metal, Night, 0.9f, 1.3f, 0.7f, 0.07f, 0.32f, 10 );
        cyl( metal, Silver, 0.9f, 1.7f, 0.66f, 0.05f, 0.14f, 10 );
        // The tray with a core in ice.
        soft( metal, Silver, place( 2.0f, 0.97f, 0.7f ), 0.62f, 0.025f, 0.4f, 0.01f );
        embryo( 2.0f, 1.5f, 0.72f, 0.62f, 1 );
        monitor( -1.6f, 1.75f, 0.28f, 0.0f, "ss_genome", 0.95f, 0.45f );
        monitor( 1.85f, 2.0f, 0.28f, 0.0f, "ss_pulse", 0.55f, 0.26f );
        for ( float s : { -1.0f, 1.0f } )
            cable( { -0.5f + s * 0.3f, 1.85f, 0.3f }, { -0.5f + s * 0.45f, 0.95f, 0.95f }, -0.1f, Night, 0.09f );
        cyl( metal, Iron, -0.6f, 0.0f, 1.85f, 0.07f, 0.55f, 10 );
        soft( cloth, Teal, place( -0.6f, 0.6f, 1.85f ), 0.3f, 0.07f, 0.3f, 0.07f );
        light( -1.6f, 1.8f, 1.6f, "teal", 2.0f, 3.0f );
        for ( float x : { -2.2f, -0.75f, 0.75f, 2.2f } ) block( x, 0.65f, 0.78f );
    }
    else if ( name == "ss_carousel" )
    {
        // The sample carousel: a great ring of tubes in frost turning about its mast, two tiers, the arm that picks.
        cyl( enamel, Night, 0.0f, 0.0f, 0.0f, 1.9f, 0.1f, 40 );
        cyl( enamel, White, 0.0f, 0.1f, 0.0f, 1.65f, 0.5f, 40 );
        cyl( metal, Silver, 0.0f, 0.6f, 0.0f, 1.82f, 0.09f, 40 );
        cyl( metal, Silver, 0.0f, 1.55f, 0.0f, 1.25f, 0.08f, 40 );
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f;
            for ( int t = 0; t < 2; ++t )
            {
                const float r = t ? 1.02f : 1.55f, y = t ? 1.63f : 0.69f, x = r * cosf( a + t * 0.16f ),
                            z = r * sinf( a + t * 0.16f );
                if ( t && i % 2 ) continue;
                cyl( enamel, i % 7 == 3 ? Alarm : ( i % 2 ? Germ : Ice ), x, y, z, 0.11f, 0.5f, 12 );
                cyl( metal, Silver, x, y + 0.5f, z, 0.125f, 0.08f, 12 );
                if ( ( i + t ) % 3 == 0 ) glow( x * 1.09f, y + 0.22f, z * 1.09f, { 0.03f, 0.12f, 0.03f }, Grow );
                cyl( enamel, White, x, y - 0.04f, z, 0.15f, 0.05f, 12 );
            }
        }
        cyl( metal, Teal, 0.0f, 0.6f, 0.0f, 0.3f, 2.4f, 16 );
        ball( enamel, White, 0.0f, 3.1f, 0.0f, { 0.45f, 0.24f, 0.45f }, 0.0f, 14 );
        column( 0.0f, 2.45f, 0.0f, 0.34f, 0.14f, Cool );
        pipe( metal, Silver, { { 0.0f, 3.05f, 0.0f }, { 1.45f, 3.0f, 0.55f }, { 1.5f, 1.75f, 0.6f } }, 0.075f );
        soft( enamel, Hazard, place( 1.5f, 1.6f, 0.6f ), 0.16f, 0.16f, 0.16f, 0.05f );
        for ( float s : { -0.08f, 0.08f } ) box( metal, Night, place( 1.5f + s, 1.38f, 0.6f ), 0.02f, 0.11f, 0.02f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Grey, place( s * 2.7f, 0.55f, 0.0f ), 0.4f, 0.55f, 0.4f, 0.07f );
            const Matrix top = place( s * 2.7f, 1.2f, 0.0f, 0.0f, 0.6f );
            soft( enamel, White, top, 0.42f, 0.04f, 0.3f, 0.02f );
            show( "ss_genome", top, 0.0f, 0.34f, 0.23f, 0.048f, true );
            block( s * 2.7f, 0.0f, 0.45f );
        }
        light( 0.0f, 2.6f, 2.2f, "white", 5.0f, 4.6f );
        light( 0.0f, 1.0f, 2.2f, "green", 2.8f, 3.4f );
        block( 0.0f, 0.0f, 1.85f );
    }
    else if ( name == "ss_bed" )
    {
        // The waking bed: a tilted white cradle on its column with a machine strapped to it, a crown of arms over it,
        // a hundred cables running to the racks behind.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Grey, place( s * 3.0f, 1.3f, 0.45f ), 0.8f, 1.3f, 0.35f, 0.06f );
            for ( int r = 0; r < 8; ++r )
                for ( int c = 0; c < 6; ++c )
                    glow( s * 3.0f - 0.55f + c * 0.22f, 0.3f + r * 0.29f, 0.82f, { 0.045f, 0.028f, 0.008f },
                          rnd( r * 7 + c + ( s > 0.0f ? 99 : 0 ) ) > 0.82f ? Stop : ( r % 3 ? Grow : Cool ) );
        }
        cyl( enamel, Night, 0.0f, 0.0f, 1.9f, 1.3f, 0.1f, 40 );
        arc( metal, Germ, 0.0f, 0.12f, 1.9f, 1.42f, 0.0f, 2.0f * PI, 0.035f );
        cyl( metal, Silver, 0.0f, 0.1f, 1.9f, 0.38f, 0.65f, 24 );
        const Matrix bed = MatrixMultiply( MatrixRotateX( 0.42f ), place( 0.0f, 1.2f, 1.9f ) );
        soft( enamel, White, bed, 0.82f, 0.12f, 1.25f, 0.11f );
        for ( float x : { -0.86f, 0.86f } ) soft( metal, Silver, by( bed, x, 0.1f, 0.0f ), 0.07f, 0.07f, 1.2f, 0.05f );
        soft( cloth, Teal, by( bed, 0.0f, 0.14f, 0.05f ), 0.6f, 0.04f, 1.05f, 0.035f );
        soft( enamel, Color{ 118, 124, 136, 255 }, by( bed, 0.0f, 0.34f, -0.1f ), 0.34f, 0.18f, 0.5f, 0.16f );
        soft( enamel, Cream, by( bed, 0.0f, 0.36f, -0.82f ), 0.24f, 0.18f, 0.24f, 0.17f );
        box( metal, Night, by( bed, 0.0f, 0.55f, -0.82f ), 0.14f, 0.012f, 0.07f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Grey, by( bed, s * 0.55f, 0.26f, -0.05f ), 0.1f, 0.09f, 0.52f, 0.08f );
            soft( enamel, Grey, by( bed, s * 0.25f, 0.26f, 0.75f ), 0.13f, 0.1f, 0.42f, 0.09f );
        }
        for ( float z : { -0.35f, 0.3f } ) soft( cloth, Night, by( bed, 0.0f, 0.54f, z ), 0.78f, 0.015f, 0.07f, 0.01f );
        // The crown of arms.
        cyl( metal, Silver, 0.0f, 0.0f, 0.4f, 0.16f, 3.5f, 14 );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -1.5f + i * 0.75f, y = 2.45f + 0.18f * ( i % 2 );
            pipe( metal, Silver, { { 0.0f, 3.4f, 0.4f }, { x * 0.8f, 3.55f, 1.1f }, { x, y, 1.6f + 0.1f * i } },
                  0.06f );
            soft( enamel, White, place( x, y - 0.1f, 1.6f + 0.1f * i ), 0.13f, 0.1f, 0.13f, 0.06f );
            glow( x, y - 0.22f, 1.6f + 0.1f * i, { 0.05f, 0.018f, 0.05f }, i == 2 ? Lamp : Cool );
        }
        for ( int i = 0; i < 44; ++i )
        {
            const float side = i % 2 ? 1.0f : -1.0f;
            const Color k =
                i % 5 == 0 ? Germ : ( i % 5 == 1 ? Alarm : ( i % 5 == 2 ? Hazard : ( i % 5 == 3 ? Teal : Night ) ) );
            cable( { side * ( 0.25f + 0.55f * rnd( i ) ), 1.1f + 0.9f * rnd( i + 50 ), 1.0f + 1.6f * rnd( i + 9 ) },
                   { side * ( 2.4f + 1.1f * rnd( i + 20 ) ), 0.3f + 2.2f * rnd( i + 70 ), 0.82f },
                   0.7f * rnd( i + 33 ) + 0.2f, k, 0.018f );
        }
        light( 0.0f, 3.0f, 2.6f, "white", 7.0f, 5.0f );
        light( -3.0f, 1.6f, 1.8f, "teal", 3.0f, 3.6f );
        light( 3.0f, 1.6f, 1.8f, "green", 2.8f, 3.6f );
        block( 0.0f, 1.9f, 1.3f );
        for ( float x : { -3.0f, 3.0f } ) block( x, 0.45f, 0.85f );
        block( 0.0f, 0.4f, 0.3f );
    }
    else if ( name == "ss_window" )
    {
        // The observation window: a long leaded pane into the waking room next door, its own bed in there seen as a
        // picture, the desk of the watchers before it with their chairs.
        soft( enamel, White, place( 0.0f, 1.7f, 0.1f ), 4.0f, 1.7f, 0.14f, 0.07f );
        box( enamel, Night, place( 0.0f, 2.0f, 0.245f ), 3.45f, 1.12f, 0.008f );
        show( "ss_room", place( 0.0f, 2.0f, 0.245f ), 0.0f, 3.35f, 1.05f, 0.012f, false );
        for ( float x : { -3.5f, -1.17f, 1.17f, 3.5f } )
            box( metal, Silver, place( x, 2.0f, 0.3f ), 0.06f, 1.18f, 0.06f );
        for ( float y : { 0.82f, 3.18f } ) box( metal, Silver, place( 0.0f, y, 0.3f ), 3.56f, 0.07f, 0.09f );
        soft( enamel, Grey, place( 0.0f, 0.45f, 1.05f ), 3.0f, 0.45f, 0.4f, 0.1f );
        soft( enamel, White, place( 0.0f, 0.93f, 1.1f ), 3.15f, 0.04f, 0.5f, 0.02f );
        for ( int i = 0; i < 4; ++i )
        {
            const float  x = -2.25f + i * 1.5f;
            const Matrix top = place( x, 1.14f, 0.92f, 0.0f, 0.4f );
            soft( enamel, Night, top, 0.45f, 0.02f, 0.2f, 0.01f );
            show( i % 2 ? "ss_pulse" : "ss_genome", top, 0.0f, 0.4f, 0.16f, 0.026f, true );
            cyl( metal, Iron, x, 0.0f, 2.1f, 0.06f, 0.55f, 10 );
            soft( cloth, Teal, place( x, 0.6f, 2.1f ), 0.28f, 0.07f, 0.28f, 0.07f );
            soft( cloth, Teal, place( x, 1.02f, 2.4f, 0.0f, -0.12f ), 0.28f, 0.34f, 0.06f, 0.05f );
            block( x, 2.15f, 0.32f );
        }
        cyl( enamel, Germ, 0.75f, 0.97f, 1.25f, 0.08f, 0.14f, 10 );
        soft( enamel, Cream, place( -0.75f, 0.985f, 1.3f, 0.3f ), 0.2f, 0.012f, 0.27f, 0.004f );
        light( 0.0f, 2.4f, 1.3f, "teal", 4.6f, 4.8f );
        light( -2.6f, 2.8f, 2.2f, "white", 3.0f, 4.0f );
        light( 2.6f, 2.8f, 2.2f, "white", 3.0f, 4.0f );
        for ( float x = -3.3f; x <= 3.4f; x += 1.1f ) block( x, 0.5f, 0.65f );
    }
    else if ( name == "ss_dish" )
    {
        // The dish on the comet: a great white bowl tipped to the sky on its yoke, its feed horn, guy wires to pegs in
        // the black ice, the hut of its cable drum.
        cyl( enamel, Grey, -0.6f, 0.0f, 1.2f, 0.9f, 0.3f, 24 );
        cyl( metal, Silver, -0.6f, 0.3f, 1.2f, 0.3f, 1.4f, 16 );
        for ( float s : { -1.0f, 1.0f } )
            pipe( metal, Silver, { { -0.6f + s * 0.3f, 1.5f, 1.2f }, { -0.6f + s * 1.2f, 2.3f, 1.2f } }, 0.13f );
        const Matrix bowl = MatrixMultiply( MatrixRotateX( 0.75f ), place( -0.6f, 2.35f, 1.2f, 0.3f ) );
        enamel.m_color = tone( enamel, White );
        enamel.lathe( bowl,
                      { { 0.0f, 0.0f },
                        { 0.8f, 0.1f },
                        { 1.45f, 0.36f },
                        { 2.0f, 0.82f },
                        { 2.08f, 0.84f },
                        { 1.5f, 0.5f },
                        { 0.8f, 0.24f },
                        { 0.0f, 0.16f } },
                      32 );
        const Vector3 tip = { -0.6f - 0.35f, 3.6f, 2.55f };
        for ( float a : { 0.3f, 2.4f, 4.5f } )
            pipe( metal, Iron, { { -0.6f + 1.45f * cosf( a ), 2.7f, 1.55f + 0.9f * sinf( a ) }, tip }, 0.035f );
        ball( enamel, Alarm, tip.x, tip.y, tip.z, { 0.16f, 0.16f, 0.16f }, 0.0f, 10 );
        glow( tip.x, tip.y + 0.2f, tip.z, { 0.04f, 0.04f, 0.04f }, Stop );
        for ( float x : { -3.8f, 2.6f } )
            for ( float z : { 0.3f, 2.9f } )
            {
                cable( { -0.6f, 1.6f, 1.2f }, { x, 0.15f, z }, -0.1f, Night, 0.018f );
                cyl( metal, Hazard, x, 0.0f, z, 0.08f, 0.35f, 8 );
                block( x, z, 0.15f );
            }
        soft( enamel, Teal, place( 3.2f, 0.7f, 1.2f ), 0.75f, 0.7f, 0.55f, 0.1f );
        monitor( 3.2f, 0.95f, 1.76f, 0.0f, "ss_genome", 0.42f, 0.26f );
        drum( metal, Night, 2.25f, 0.5f, 1.8f, 0.45f, 0.35f, 0.0f, 20 );
        cable( { 2.25f, 0.5f, 2.0f }, { -0.2f, 0.4f, 1.6f }, 0.4f, Night, 0.045f );
        for ( int i = 0; i < 20; ++i )
            crust( -4.2f + 8.4f * rnd( i ), 0.1f, -0.2f + 0.5f * rnd( i + 30 ),
                   { 0.28f + 0.4f * rnd( i + 5 ), 0.2f + 0.4f * rnd( i + 11 ), 0.3f }, i );
        light( -0.6f, 4.0f, 3.4f, "white", 6.0f, 5.6f );
        light( 3.2f, 1.6f, 2.6f, "teal", 3.0f, 3.8f );
        light( -3.0f, 1.4f, 2.0f, "fire", 2.4f, 3.6f );
        block( -0.6f, 1.2f, 1.0f );
        block( 3.2f, 1.2f, 0.85f );
    }
    else if ( name == "ss_jets" )
    {
        // Gas breaking out: cracks in the black crust glowing, three columns of dust and vapour flung up and leaning
        // away from the sun, rims of frost, a marker pole with its flag.
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -2.7f + k * 2.7f, z = 1.1f + ( k == 1 ? -0.4f : 0.3f ), high = k == 1 ? 4.6f : 3.2f;
            cyl( enamel, Night, x, 0.0f, z, 0.5f, 0.02f, 24 );
            glow( x, 0.035f, z, { 0.34f, 0.012f, 0.1f }, Warm );
            glow( x + 0.1f, 0.036f, z + 0.1f, { 0.08f, 0.012f, 0.34f }, Warm );
            for ( int i = 0; i < 14; ++i )
            {
                const float a = i * PI / 7.0f;
                crust( x + 0.72f * cosf( a ), 0.14f, z + 0.56f * sinf( a ),
                       { 0.24f, 0.2f + 0.18f * rnd( k * 20 + i ), 0.22f }, i + k );
            }
            for ( int i = 0; i < 16; ++i )
            {
                const float t = i / 15.0f, r = 0.1f + 0.5f * t;
                ball( enamel, i % 3 == 0 ? Color{ 214, 208, 198, 255 } : Color{ 236, 242, 250, 255 },
                      x + 1.3f * t * t + 0.3f * t * ( rnd( k * 40 + i ) - 0.5f ), 0.2f + high * t,
                      z - 0.3f * t + 0.3f * t * ( rnd( k * 40 + i + 20 ) - 0.5f ), { r * 0.7f, r * 0.9f, r * 0.6f },
                      0.65f, 5 );
            }
            column( x, 0.8f, z, 0.12f, 0.7f, { 2.4f, 2.6f, 3.0f, 0.0f } );
            light( x, 1.4f, z + 0.9f, k == 1 ? "white" : "cold", 4.0f, 4.2f );
            light( x, 0.4f, z + 0.3f, "fire", 2.2f, 2.6f, 0.6f );
            block( x, z, 0.85f );
        }
        for ( int i = 0; i < 18; ++i )
            crust( -4.2f + 8.4f * rnd( i + 100 ), 0.06f, 2.0f + 0.8f * rnd( i + 130 ), { 0.13f, 0.09f, 0.12f }, i );
        pipe( metal, Silver, { { 4.3f, 0.0f, 1.9f }, { 4.3f, 2.6f, 1.9f } }, 0.045f );
        soft( cloth, Alarm, place( 4.65f, 2.35f, 1.9f ), 0.35f, 0.22f, 0.015f, 0.01f );
        block( 4.3f, 1.9f, 0.2f );
    }
    else if ( name == "ss_plans" )
    {
        // Lind's wall of plans: the drawing boards of the machines side by side, names strung with red thread, her desk
        // with its lamp and cup, the rolls in their rack.
        soft( enamel, Grey, place( 0.0f, 1.9f, 0.08f ), 4.1f, 1.7f, 0.1f, 0.05f );
        std::vector<Vector3> pins;
        for ( int r = 0; r < 3; ++r )
            for ( int c = 0; c < 8; ++c )
            {
                const float x = -3.5f + c * 1.0f + 0.12f * ( rnd( r * 8 + c ) - 0.5f ), y = 1.15f + r * 0.85f;
                box( enamel, White, place( x, y, 0.2f ), 0.42f, 0.34f, 0.006f );
                show( ( r * 8 + c ) % 5 == 2 ? "ss_genome" : "ss_sheet", place( x, y, 0.2f ), 0.0f, 0.38f, 0.3f, 0.012f,
                      false );
                ball( enamel, Alarm, x, y + 0.3f, 0.23f, { 0.035f, 0.035f, 0.02f } );
                pins.push_back( { x, y + 0.3f, 0.24f } );
            }
        for ( int i = 0; i < 16; ++i )
        {
            const Vector3 a = pins[(size_t)( rnd( i + 200 ) * 23.99f )], b = pins[(size_t)( rnd( i + 230 ) * 23.99f )];
            pipe( enamel, Alarm, { a, b }, 0.007f );
        }
        soft( enamel, White, place( -0.4f, 0.82f, 1.5f ), 1.5f, 0.045f, 0.6f, 0.03f );
        for ( float x : { -1.75f, 0.95f } ) soft( enamel, Teal, place( x, 0.4f, 1.5f ), 0.1f, 0.4f, 0.5f, 0.04f );
        pipe( metal, Brass, { { -1.45f, 0.87f, 1.2f }, { -1.45f, 1.55f, 1.2f }, { -1.05f, 1.65f, 1.45f } }, 0.025f );
        lathe( enamel, Germ, -1.0f, 1.48f, 1.48f, { { 0.24f, 0.0f }, { 0.11f, 0.18f }, { 0.0f, 0.2f } } );
        glow( -1.0f, 1.49f, 1.48f, { 0.13f, 0.012f, 0.13f }, Warm );
        show( "ss_sheet", place( -0.3f, 0.87f, 1.55f, 0.2f ), 0.0f, 0.4f, 0.3f, 0.004f, true );
        cyl( enamel, Cream, 0.55f, 0.87f, 1.35f, 0.08f, 0.13f, 10 );
        soft( cloth, Teal, place( -0.3f, 0.55f, 2.45f, -0.3f ), 0.32f, 0.07f, 0.32f, 0.07f );
        soft( cloth, Teal, place( -0.4f, 1.05f, 2.76f, -0.3f, -0.12f ), 0.32f, 0.44f, 0.08f, 0.07f );
        cyl( metal, Iron, -0.3f, 0.0f, 2.45f, 0.07f, 0.5f, 10 );
        soft( enamel, Night, place( 3.3f, 0.45f, 0.75f ), 0.6f, 0.45f, 0.45f, 0.04f );
        for ( int i = 0; i < 12; ++i )
            rod( enamel, i % 3 ? White : Cream, 3.3f, 0.95f + 0.13f * ( i / 4 ), 0.45f + ( i % 4 ) * 0.2f, 0.065f,
                 1.15f, 10 );
        light( 0.0f, 3.1f, 1.8f, "soft", 4.6f, 5.0f );
        light( -1.0f, 1.3f, 1.8f, "amber", 2.6f, 2.8f );
        light( 3.0f, 2.2f, 1.6f, "white", 2.2f, 3.4f );
        for ( float x = -3.3f; x <= 3.4f; x += 1.1f ) block( x, 0.3f, 0.55f );
        block( -0.4f, 1.5f, 0.95f );
        block( 3.3f, 0.75f, 0.65f );
    }
    else if ( name == "ss_computer" )
    {
        // The laboratory computer: three black racks in a white bay, a console with the open folder before it, a spider's
        // jack plugged in, a lamp on the floor.
        soft( enamel, White, place( 0.0f, 1.5f, 0.08f ), 3.0f, 1.5f, 0.1f, 0.06f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.9f + i * 1.9f;
            soft( enamel, Night, place( x, 1.35f, 0.55f ), 0.72f, 1.35f, 0.34f, 0.05f );
            for ( int r = 0; r < 9; ++r )
            {
                box( metal, Iron, place( x, 0.25f + r * 0.27f, 0.9f ), 0.66f, 0.05f, 0.008f );
                for ( int c = 0; c < 4; ++c )
                    glow( x - 0.45f + c * 0.14f, 0.25f + r * 0.27f, 0.915f, { 0.025f, 0.018f, 0.004f },
                          rnd( i * 40 + r * 4 + c ) > 0.6f ? Grow : Cool );
            }
            block( x, 0.55f, 0.75f );
        }
        soft( enamel, Grey, place( 0.0f, 0.45f, 1.85f ), 0.9f, 0.45f, 0.35f, 0.08f );
        const Matrix top = place( 0.0f, 1.08f, 1.85f, 0.0f, 0.55f );
        soft( enamel, White, top, 0.82f, 0.045f, 0.42f, 0.02f );
        show( "ss_folder", top, 0.0f, 0.72f, 0.33f, 0.052f, true );
        pipe( enamel, Hazard,
              { { 0.6f, 0.9f, 1.85f }, { 1.3f, 0.1f, 2.2f }, { 1.8f, 0.08f, 1.5f }, { 1.9f, 0.6f, 0.95f } }, 0.035f );
        cyl( metal, Silver, -1.7f, 0.0f, 2.1f, 0.2f, 0.08f, 14 );
        ball( enamel, White, -1.7f, 0.2f, 2.1f, { 0.16f, 0.13f, 0.16f } );
        glow( -1.7f, 0.2f, 2.26f, { 0.09f, 0.06f, 0.008f }, Warm );
        light( 0.0f, 2.4f, 2.2f, "white", 4.0f, 4.2f );
        light( 0.0f, 1.2f, 1.4f, "green", 2.6f, 3.0f );
        light( -1.8f, 0.6f, 2.4f, "amber", 2.0f, 2.6f );
        block( 0.0f, 1.85f, 0.75f );
    }
    else if ( name == "ss_automat" )
    {
        // The laboratory automaton's gantry: a rail across the hall on two towers, three jointed arms hanging from it
        // with their tools, the cold store drawers along the foot, two seed blocks in the racks.
        soft( enamel, White, place( 0.0f, 1.4f, 0.12f ), 5.4f, 1.4f, 0.14f, 0.07f );
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -4.95f + i * 0.9f;
            if ( i == 2 || i == 9 ) continue;
            soft( enamel, Grey, place( x, 0.5f, 0.4f ), 0.4f, 0.48f, 0.2f, 0.04f );
            for ( float y : { 0.3f, 0.7f } ) box( metal, Night, place( x, y, 0.61f ), 0.22f, 0.025f, 0.008f );
            glow( x, 0.92f, 0.61f, { 0.26f, 0.018f, 0.006f }, i % 3 ? Cool : Grow );
        }
        for ( float x : { -3.15f, 3.15f } ) embryo( x, 1.15f, 0.8f, 1.1f, 0 );
        for ( float x : { -5.5f, 5.5f } )
        {
            soft( enamel, Teal, place( x, 2.1f, 1.0f ), 0.28f, 2.1f, 0.35f, 0.08f );
            glow( x, 4.35f, 1.0f, { 0.1f, 0.1f, 0.1f }, Stop );
            block( x, 1.0f, 0.45f );
        }
        girder( metal, Silver, 0.0f, 4.0f, 1.0f, 5.5f, 0.2f, 0.28f );
        for ( int k = -1; k <= 1; ++k )
        {
            const float x = k * 2.3f;
            soft( enamel, Hazard, place( x, 3.7f, 1.05f ), 0.34f, 0.18f, 0.36f, 0.06f );
            pipe( metal, Silver, { { x, 3.6f, 1.1f }, { x + 0.55f, 2.8f, 1.5f }, { x + 0.1f, 1.95f, 1.9f } }, 0.11f );
            ball( enamel, White, x + 0.55f, 2.8f, 1.5f, { 0.19f, 0.19f, 0.19f }, 0.0f, 10 );
            ball( enamel, White, x + 0.1f, 1.95f, 1.9f, { 0.15f, 0.15f, 0.15f }, 0.0f, 10 );
            if ( k == 0 )
                lathe( metal, Silver, x + 0.1f, 1.45f, 1.9f, { { 0.015f, 0.0f }, { 0.11f, 0.4f } }, 10 );
            else
                for ( float s : { -0.13f, 0.13f } )
                    pipe( metal, Night,
                          { { x + 0.1f + s, 1.85f, 1.9f },
                            { x + 0.1f + s * 1.6f, 1.55f, 1.95f },
                            { x + 0.1f + s * 0.5f, 1.35f, 2.0f } },
                          0.035f );
            glow( x + 0.1f, 1.38f, 1.92f, { 0.035f, 0.035f, 0.035f }, k ? Cool : Stop );
        }
        monitor( 0.0f, 2.35f, 0.34f, 0.0f, "ss_genome", 1.5f, 0.6f );
        light( -3.2f, 2.6f, 2.6f, "white", 5.0f, 5.0f );
        light( 3.2f, 2.6f, 2.6f, "white", 5.0f, 5.0f );
        light( 0.0f, 1.4f, 2.6f, "green", 3.0f, 4.0f );
        for ( float x = -4.8f; x <= 4.9f; x += 1.2f ) block( x, 0.4f, 0.68f );
    }
    // Fillers, each section's own.
    else if ( name == "ss_lamp" )   // the mine: a miner's work lamp on a tripod
    {
        for ( float a : { 0.5f, 2.6f, 4.7f } )
            pipe( metal, Iron, { { 0.0f, 1.2f, 0.45f }, { 0.34f * cosf( a ), 0.02f, 0.45f + 0.34f * sinf( a ) } },
                  0.028f );
        soft( enamel, Hazard, place( 0.0f, 1.32f, 0.45f ), 0.22f, 0.16f, 0.14f, 0.04f );
        glow( 0.0f, 1.32f, 0.6f, { 0.16f, 0.11f, 0.012f }, Warm );
        light( 0.0f, 1.4f, 1.0f, "amber", 1.8f, 2.4f );
        block( 0.0f, 0.45f, 0.4f );
    }
    else if ( name == "ss_cans" )   // the mine: drums and a pick, sacks of ore
    {
        for ( float x : { -0.55f, 0.05f } )
        {
            cyl( rust, Rust, x, 0.0f, 0.38f, 0.28f, 0.85f, 16 );
            for ( float y : { 0.22f, 0.62f } ) cyl( metal, Iron, x, y, 0.38f, 0.295f, 0.05f, 16 );
        }
        for ( int i = 0; i < 4; ++i )
            crust( 0.62f + 0.2f * rnd( i ), 0.12f + 0.12f * i * ( i < 3 ), 0.45f, { 0.24f, 0.18f, 0.22f }, i + 1 );
        pipe( metal, Brass, { { -0.3f, 0.1f, 0.8f }, { 0.1f, 1.05f, 0.55f } }, 0.028f );
        pipe( metal, Iron, { { -0.2f, 1.0f, 0.58f }, { 0.1f, 1.08f, 0.55f }, { 0.4f, 0.96f, 0.52f } }, 0.035f );
        block( 0.0f, 0.4f, 0.85f );
    }
    else if ( name == "ss_dewar" )   // the labs: nitrogen flasks on a trolley
    {
        soft( enamel, Grey, place( 0.0f, 0.18f, 0.45f ), 0.8f, 0.05f, 0.34f, 0.02f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.5f + i * 0.5f;
            lathe( enamel, White, x, 0.23f, 0.45f,
                   { { 0.0f, 0.0f },
                     { 0.21f, 0.04f },
                     { 0.22f, 0.55f },
                     { 0.08f, 0.7f },
                     { 0.08f, 0.82f },
                     { 0.0f, 0.83f } } );
            cyl( enamel, Germ, x, 0.55f, 0.45f, 0.23f, 0.09f, 18 );
        }
        for ( float x : { -0.65f, 0.65f } ) drum( metal, Night, x, 0.09f, 0.8f, 0.09f, 0.07f, 0.0f, 12 );
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "ss_fridge" )   // the labs: a glazed cold cabinet of samples
    {
        soft( enamel, White, place( 0.0f, 0.98f, 0.32f ), 0.66f, 0.98f, 0.28f, 0.05f );
        box( metal, Night, place( 0.0f, 1.08f, 0.605f ), 0.56f, 0.76f, 0.006f );
        for ( int r = 0; r < 4; ++r )
        {
            box( metal, Silver, place( 0.0f, 0.45f + r * 0.37f, 0.62f ), 0.56f, 0.014f, 0.02f );
            for ( int c = 0; c < 6; ++c )
                box( enamel, ( r + c ) % 5 == 0 ? Alarm : Germ, place( -0.45f + c * 0.18f, 0.56f + r * 0.37f, 0.62f ),
                     0.045f, 0.09f, 0.01f );
        }
        glow( 0.0f, 1.9f, 0.62f, { 0.5f, 0.018f, 0.006f }, Grow );
        block( 0.0f, 0.32f, 0.7f );
    }
    else if ( name == "ss_cylinders" )   // the waking room: gas cylinders in their rack
    {
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.55f + i * 0.37f;
            cyl( enamel, i % 2 ? Teal : White, x, 0.05f, 0.3f, 0.15f, 1.35f, 14 );
            ball( enamel, i % 2 ? Teal : White, x, 1.4f, 0.3f, { 0.15f, 0.1f, 0.15f } );
            cyl( metal, Brass, x, 1.47f, 0.3f, 0.045f, 0.13f, 8 );
        }
        box( metal, Iron, place( 0.0f, 0.95f, 0.48f ), 0.76f, 0.035f, 0.02f );
        block( 0.0f, 0.3f, 0.8f );
    }
    else if ( name == "ss_stool" )   // the waking room: a drip stand and a stool
    {
        pipe( metal, Silver, { { -0.35f, 0.0f, 0.4f }, { -0.35f, 1.9f, 0.4f }, { -0.1f, 1.95f, 0.4f } }, 0.025f );
        soft( enamel, Germ, place( -0.1f, 1.7f, 0.4f ), 0.1f, 0.18f, 0.06f, 0.04f );
        cable( { -0.1f, 1.5f, 0.4f }, { 0.1f, 0.05f, 0.8f }, 0.2f, Germ, 0.012f );
        cyl( metal, Iron, 0.4f, 0.0f, 0.5f, 0.05f, 0.5f, 8 );
        soft( cloth, Teal, place( 0.4f, 0.55f, 0.5f ), 0.26f, 0.06f, 0.26f, 0.055f );
        block( 0.0f, 0.45f, 0.65f );
    }
    else if ( name == "ss_rock" )   // outside: a ridge of the comet
    {
        for ( int i = 0; i < 9; ++i )
            crust( -0.75f + 1.5f * rnd( i ), 0.12f + 0.45f * rnd( i + 20 ) * ( i < 4 ), 0.25f + 0.55f * rnd( i + 40 ),
                   { 0.24f + 0.3f * rnd( i + 3 ), 0.2f + 0.34f * rnd( i + 9 ), 0.22f + 0.2f * rnd( i + 17 ) }, i );
        block( 0.0f, 0.4f, 0.8f );
    }
    else if ( name == "ss_beacon" )   // outside: a light on a stake with its box
    {
        pipe( metal, Silver, { { 0.0f, 0.0f, 0.4f }, { 0.0f, 1.55f, 0.4f } }, 0.045f );
        soft( enamel, Hazard, place( 0.0f, 0.55f, 0.48f ), 0.18f, 0.2f, 0.1f, 0.03f );
        ball( enamel, White, 0.0f, 1.66f, 0.4f, { 0.11f, 0.13f, 0.11f } );
        glow( 0.0f, 1.66f, 0.52f, { 0.06f, 0.08f, 0.01f }, Lamp );
        light( 0.0f, 1.8f, 0.9f, "white", 1.8f, 2.8f );
        block( 0.0f, 0.4f, 0.25f );
    }
    else if ( name == "ss_files" )   // Lind's office: crates of files, sealed
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = i == 2 ? -0.2f : -0.45f + i * 0.9f, y = i == 2 ? 0.62f : 0.2f;
            soft( enamel, Grey, place( x, y, 0.45f, 0.12f * ( rnd( i ) - 0.5f ) ), 0.4f, 0.2f, 0.32f, 0.03f );
            box( enamel, Germ, place( x, y + 0.06f, 0.78f ), 0.3f, 0.03f, 0.004f );
        }
        for ( int i = 0; i < 6; ++i )
            box( enamel, Cream, place( 0.25f + i * 0.07f, 0.52f, 0.45f, 0.0f, 0.15f ), 0.016f, 0.14f, 0.24f );
        block( 0.0f, 0.45f, 0.8f );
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

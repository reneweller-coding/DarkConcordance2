/**
 * @file LevelTaleLotse.cpp
 * @brief   What the rooms of the night of the harbour festival are known by (sets/tale_lotse.txt): the core where LOTSE
 *          notices itself, the harbour picture of the traffic control, the spiders' dock with the one empty cradle, the
 *          festival stall under its lampions, the window on the fireworks, the portal crane over its load, the cable
 *          trunk, the store of files, the first examination's terminal and, in the last hall, the watch's stand.
 * @details Built with a piece's frame (LevelPieces.h). The station Sund is of enamelled steel in deep green, wine red
 *          and cream with brass; its lampions are lamps of paper on lines.
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::taleLotse( const std::string &name, unsigned v )
{
    using namespace sund;
    if ( name.rfind( "tl_", 0 ) != 0 ) return false;
    const Vector4 Cyan9 = { 0.5f, 2.8f, 3.6f, 0.0f }, Green9 = { 0.4f, 3.6f, 1.2f, 0.0f },
                  Amber9 = { 5.0f, 2.8f, 0.6f, 0.0f }, Stop = { 4.8f, 0.45f, 0.25f, 0.0f },
                  White9 = { 3.0f, 3.2f, 3.6f, 0.0f }, Rose = { 4.4f, 1.0f, 2.2f, 0.0f },
                  Violet = { 2.2f, 1.0f, 4.6f, 0.0f };
    const Color   Iron6 = { 92, 100, 108, 255 }, Deck = { 128, 136, 140, 255 }, Char = { 22, 24, 28, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A lampion on its line: ribbed paper, a cap and a tassel.
    auto lampion = [&]( float x, float y, float z, int k, float r = 0.22f )
    {
        const Vector4 g = k % 4 == 0 ? Amber9 : k % 4 == 1 ? Stop : k % 4 == 2 ? Green9 : Rose;
        glow( x, y, z, { r * 0.62f, r * 0.8f, r * 0.62f }, Vector4Scale( g, 0.55f ) );
        const Color c = k % 4 == 0 ? Signal : k % 4 == 1 ? Crimson : k % 4 == 2 ? Jade : Wine;
        for ( float a : { -0.66f, 0.0f, 0.66f } )
            arc( enamel, c, x, y + a * r, z, r * ( a == 0.0f ? 1.02f : 0.82f ), 0.0f, 2.0f * PI, r * 0.09f );
        cyl( metal, Brass, x, y + r * 0.82f, z, r * 0.32f, r * 0.18f, 10 );
        cyl( metal, Brass, x, y - r, z, r * 0.22f, r * 0.14f, 8 );
    };
    // A line of lampions from a to b, sagging.
    auto garland = [&]( Vector3 a, Vector3 b, int n, int first )
    {
        std::vector<Vector3> path;
        for ( int i = 0; i <= n + 1; ++i )
        {
            const float t = (float)i / ( n + 1 );
            const float sag = 4.0f * t * ( 1.0f - t ) * 0.45f;
            path.push_back( { a.x + ( b.x - a.x ) * t, a.y + ( b.y - a.y ) * t - sag, a.z + ( b.z - a.z ) * t } );
        }
        pipe( cloth, Rope, path, 0.015f );
        for ( int i = 1; i <= n; ++i ) lampion( path[i].x, path[i].y - 0.28f, path[i].z, first + i );
    };
    // A post of the station: a green stanchion with brass collars and a lamp head.
    auto post = [&]( float x, float z, float h, const char *colour = "white", float power = 3.0f )
    {
        cyl( enamel, JadeDark, x, 0.0f, z, 0.09f, h, 12 );
        for ( float y : { 0.2f, h - 0.2f } ) cyl( metal, Brass, x, y, z, 0.13f, 0.06f, 12 );
        soft( enamel, Cream, place( x, h + 0.1f, z ), 0.2f, 0.09f, 0.2f, 0.07f );
        glow( x, h - 0.01f, z, { 0.15f, 0.02f, 0.15f }, White9 );
        light( x, h - 0.2f, z + 0.3f, colour, power, 4.8f );
    };
    // A rack cabinet with its lights.
    auto rack = [&]( float x, float z, float h, unsigned salt, Vector4 main )
    {
        soft( enamel, Night, place( x, h * 0.5f, z ), 0.46f, h * 0.5f, 0.38f, 0.05f );
        for ( int r = 0; r < (int)( h / 0.2f ) - 1; ++r )
        {
            box( metal, Char, place( x, 0.2f + r * 0.2f, z + 0.385f ), 0.38f, 0.065f, 0.008f );
            for ( int i = 0; i < 4; ++i )
                if ( rnd( salt + r * 4 + i ) > 0.58f )
                    glow( x - 0.28f + i * 0.09f, 0.2f + r * 0.2f, z + 0.4f, { 0.022f, 0.022f, 0.004f },
                          rnd( salt + r + i + 77 ) > 0.85f ? Amber9 : main );
        }
        box( metal, Brass, place( x, h + 0.02f, z ), 0.47f, 0.025f, 0.39f );
    };

    m_painted = true;
    // The room's own mood: four broad lamps of its colour about its landmark, strong enough to tint floor and walls.
    static const struct
    {
        const char *m_piece, *m_colour;
        float       m_power;
    } Mood[] = {
        { "tl_core", "teal", 17.0f },   { "tl_picture", "amber", 10.0f }, { "tl_dock", "red", 13.0f },
        { "tl_window", "blue", 11.0f }, { "tl_crane", "soft", 11.0f },    { "tl_trunk", "violet", 16.0f },
        { "tl_files", "green", 15.0f }, { "tl_exam", "white", 7.0f },     { "tl_watch", "red", 9.0f },
    };
    for ( const auto &mood : Mood )
        if ( name == mood.m_piece )
            for ( float x : { -3.8f, 3.8f } )
                for ( float z : { -0.6f, 3.0f } ) light( x, 2.4f, z, mood.m_colour, mood.m_power, 7.0f );
    if ( name == "tl_core" )
    {
        // The core: a ring of racks about one column of light, and the line on the floor where the first question ran.
        for ( int i = 0; i < 4; ++i )
        {
            const float side = i < 2 ? -1.0f : 1.0f;
            const float x = side * ( 2.2f + ( i % 2 ) * 1.05f ), z = -0.8f + ( i % 2 ) * 0.55f;
            rack( x, z, 2.5f - ( i % 2 ) * 0.4f, i * 31, Green9 );
            block( x, z, 0.6f );
        }
        cyl( metal, Iron6, 0.0f, 0.0f, -0.4f, 1.15f, 0.25f, 32 );
        cyl( metal, Brass, 0.0f, 0.25f, -0.4f, 0.95f, 0.1f, 32 );
        column( 0.0f, 1.55f, -0.4f, 0.32f, 1.15f, Vector4Scale( Cyan9, 0.5f ) );
        for ( float y : { 0.75f, 1.35f, 1.95f, 2.55f } )
            arc( metal, Brass, 0.0f, y, -0.4f, 0.55f, 0.0f, 2.0f * PI, 0.055f );
        for ( int k = 0; k < 6; ++k )
        {
            const float a = k * PI / 3.0f + 0.5f;
            pipe( metal, Iron6,
                  { { 0.55f * cosf( a ), 0.4f, -0.4f + 0.55f * sinf( a ) },
                    { 0.55f * cosf( a ), 2.7f, -0.4f + 0.55f * sinf( a ) } },
                  0.04f );
        }
        lathe( enamel, Jade, 0.0f, 2.7f, -0.4f, { { 0.85f, 0.0f }, { 0.55f, 0.3f }, { 0.0f, 0.38f } }, 32 );
        for ( float x : { -3.6f, -1.8f, 0.0f, 1.8f, 3.6f } )
            pipe( enamel, x == 0.0f ? Signal : JadeDark,
                  { { x * 0.25f, 0.05f, 0.4f }, { x, 0.05f, 1.0f }, { x * 1.15f, 0.05f, 2.0f } }, 0.05f );
        light( 0.0f, 1.8f, 0.8f, "teal", 6.0f, 5.0f );
        post( -4.6f, 0.4f, 2.5f, "cold", 2.6f );
        post( 4.6f, 0.4f, 2.5f, "cold", 2.6f );
        block( 0.0f, -0.4f, 1.2f );
    }
    else if ( name == "tl_picture" )
    {
        // The harbour picture: the whole roads of Sund on a great lit wall, the desk before it with its paper strips and
        // the one tug that waits, blinking.
        soft( enamel, JadeDark, place( 0.0f, 1.9f, -0.9f ), 4.4f, 1.45f, 0.12f, 0.06f );
        show( "display_tl_harbour", place( 0.0f, 1.95f, -0.76f ), 0.0f, 4.15f, 1.23f, 0.012f, false );
        for ( float x : { -4.4f, 4.4f } ) cyl( metal, Brass, x, 0.0f, -0.8f, 0.1f, 3.4f, 12 );
        rod( metal, Brass, 0.0f, 3.42f, -0.8f, 0.08f, 8.8f, 12 );
        for ( int k = -2; k <= 2; ++k )
        {
            const float x = k * 1.55f, z = 0.45f + 0.16f * k * k;
            soft( enamel, Wine, place( x, 0.5f, z, -k * 0.2f ), 0.72f, 0.5f, 0.4f, 0.06f );
            soft( enamel, Cream, place( x, 1.04f, z, -k * 0.2f ), 0.76f, 0.045f, 0.45f, 0.02f );
            box( enamel, Night, place( x, 1.11f, z - 0.05f, -k * 0.2f ), 0.56f, 0.02f, 0.24f );
            glow( x, 1.14f, z - 0.05f, { 0.45f, 0.004f, 0.17f },
                  k == 1 ? Vector4{ 1.6f, 1.0f, 0.3f, 0.0f } : Vector4{ 0.2f, 0.9f, 1.2f, 0.0f } );
            for ( int i = 0; i < 5; ++i )
                box( enamel, i % 2 ? White : Signal, place( x - 0.45f + i * 0.2f, 1.095f, z + 0.3f, -k * 0.2f ), 0.07f,
                     0.008f, 0.1f );
            block( x, z, 0.72f );
        }
        ball( enamel, Crimson, 1.55f, 1.3f, 0.6f, { 0.09f, 0.09f, 0.09f } );
        glow( 1.55f, 1.3f, 0.6f, { 0.07f, 0.07f, 0.07f }, Stop );
        light( 0.0f, 2.4f, 0.6f, "teal", 4.2f, 5.5f );
        light( -2.6f, 1.8f, 1.6f, "soft", 2.4f, 3.6f );
        light( 2.6f, 1.8f, 1.6f, "soft", 2.4f, 3.6f );
        for ( int i = 0; i <= 8; ++i ) block( -4.2f + i * 1.05f, -0.85f, 0.45f );
    }
    else if ( name == "tl_dock" )
    {
        // The spiders' dock: three cradles on a charging rail, two maintenance spiders folded asleep, the third cradle
        // empty, its cable torn out, and its spider standing before it, awake.
        auto spider = [&]( float x, float y, float z, float s, bool awake )
        {
            soft( enamel, Signal, place( x, y, z ), 0.46f * s, 0.2f * s, 0.55f * s, 0.16f * s );
            soft( enamel, Night, place( x, y + 0.2f * s, z - 0.1f * s ), 0.3f * s, 0.09f * s, 0.34f * s, 0.07f * s );
            glow( x, y + 0.04f * s, z + 0.56f * s, { 0.14f * s, 0.045f * s, 0.012f },
                  awake ? Cyan9 : Vector4{ 0.5f, 0.2f, 0.1f, 0.0f } );
            for ( float side : { -1.0f, 1.0f } )
                for ( int k = 0; k < 3; ++k )
                {
                    const float dz = ( k - 1 ) * 0.5f * s;
                    pipe( metal, Iron6,
                          { { x + side * 0.42f * s, y, z + dz * 0.6f },
                            { x + side * 0.95f * s, y + 0.38f * s, z + dz },
                            { x + side * 1.2f * s, awake ? 0.05f : y - 0.3f * s, z + dz * 1.5f } },
                          0.055f * s );
                    ball( metal, Brass, x + side * 0.95f * s, y + 0.38f * s, z + dz,
                          { 0.08f * s, 0.08f * s, 0.08f * s } );
                }
        };
        soft( enamel, Slate, place( 0.0f, 1.4f, -1.1f ), 4.6f, 1.4f, 0.14f, 0.05f );
        rod( metal, Brass, 0.0f, 2.65f, -0.8f, 0.09f, 9.2f, 12 );
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.0f + k * 3.0f;
            soft( enamel, JadeDark, place( x, 1.2f, -0.9f ), 1.1f, 1.0f, 0.08f, 0.04f );
            for ( float s : { -0.85f, 0.85f } ) box( metal, Brass, place( x + s, 1.0f, -0.65f ), 0.05f, 0.9f, 0.18f );
            pipe( enamel, Night, { { x + 0.5f, 2.65f, -0.8f }, { x + 0.7f, 2.0f, -0.55f }, { x + 0.3f, 1.55f, -0.5f } },
                  0.05f );
            glow( x, 2.35f, -0.79f, { 0.3f, 0.03f, 0.012f }, k == 2 ? Stop : Green9 );
            block( x, -0.8f, 0.9f );
        }
        spider( -3.0f, 1.1f, -0.4f, 0.95f, false );
        spider( 0.0f, 1.1f, -0.4f, 0.95f, false );
        spider( 2.7f, 0.62f, 1.0f, 1.25f, true );
        for ( int i = 0; i < 8; ++i )
            glow( 3.35f + 0.6f * ( rnd( i ) - 0.5f ), 1.3f + 0.5f * rnd( i + 9 ), -0.5f + 0.3f * rnd( i + 19 ),
                  { 0.022f, 0.022f, 0.022f }, Amber9 );
        for ( int i = 0; i < 20; ++i )
            box( metal, i % 2 ? Signal : Char, place( 1.4f + i * 0.15f, 0.008f, 2.1f ), 0.075f, 0.008f, 0.08f );
        post( -4.7f, 0.9f, 2.6f, "amber", 2.8f );
        light( -1.5f, 2.6f, 0.4f, "white", 3.0f, 4.4f );
        light( 2.7f, 1.6f, 1.8f, "teal", 3.6f, 3.6f );
        block( 2.7f, 1.0f, 0.95f );
    }
    else if ( name == "tl_fest" )
    {
        const struct
        {
            float       x, z;
            const char *colour;
        } lamp[4] = {
            { -4.0f, 0.4f, "red" }, { 4.0f, 0.4f, "green" }, { -2.4f, 2.8f, "amber" }, { 2.4f, 2.8f, "violet" }
        };
        for ( const auto &l : lamp ) light( l.x, 1.9f, l.z, l.colour, 12.0f, 5.0f );
        // The festival: a stall in its striped canvas with the drinks and the dumplings, lines of lampions from mast to
        // mast over it, a little stand with a squeeze-box player, paper flags of the ports.
        soft( enamel, Wine, place( -1.6f, 0.55f, -0.2f ), 2.1f, 0.55f, 0.55f, 0.08f );
        soft( enamel, Cream, place( -1.6f, 1.14f, -0.2f ), 2.2f, 0.05f, 0.62f, 0.02f );
        for ( float s : { -2.1f, 2.1f } )
            for ( float z : { -0.75f, 0.35f } )
                cyl( metal, Brass, -1.6f + s, 1.1f, z, 0.04f, z > 0.0f ? 1.3f : 1.65f, 10 );
        for ( int i = 0; i < 13; ++i )
        {
            const float x = -3.76f + i * 0.36f;
            box( cloth, i % 2 ? Cream : Crimson, place( x, 2.7f, -0.2f, 0.0f, 0.3f ), 0.18f, 0.02f, 0.66f );
            box( cloth, i % 2 ? Cream : Crimson, place( x, 2.37f, 0.43f ), 0.18f, 0.12f, 0.012f );
        }
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -3.1f + i * 0.55f;
            cyl( metal, Copper, x, 1.19f, -0.3f, 0.2f, 0.3f, 16 );
            cyl( metal, Brass, x, 1.49f, -0.3f, 0.21f, 0.04f, 16 );
        }
        for ( int i = 0; i < 9; ++i )
            cyl( enamel,
                 i % 3 == 0   ? Jade
                 : i % 3 == 1 ? Signal
                              : Crimson,
                 -1.3f + i * 0.19f, 1.19f, 0.1f - 0.2f * ( i % 2 ), 0.06f, 0.2f, 10 );
        for ( int i = 0; i < 6; ++i )
            ball( enamel, Cream, -0.6f + ( i % 3 ) * 0.2f, 1.25f, -0.55f + ( i / 3 ) * 0.18f, { 0.09f, 0.07f, 0.09f } );
        someone( cloth, Jade, Color{ 210, 170, 140, 255 }, -1.7f, 0.0f, -1.0f, 0.0f );
        // The stand with the player.
        cyl( enamel, JadeDark, 2.8f, 0.0f, 0.0f, 1.45f, 0.3f, 28 );
        arc( metal, Brass, 2.8f, 0.31f, 0.0f, 1.4f, 0.0f, 2.0f * PI, 0.035f );
        someone( cloth, Crimson, Color{ 210, 170, 140, 255 }, 2.8f, 0.3f, -0.1f, 0.0f );
        for ( int i = 0; i < 6; ++i )
            box( enamel, i % 2 ? Night : Wine, place( 2.62f + i * 0.072f, 1.2f, 0.18f ), 0.035f, 0.2f, 0.16f );
        for ( float x : { -4.6f, 0.9f, 4.7f } )
        {
            cyl( enamel, JadeDark, x, 0.0f, -1.1f, 0.08f, 3.7f, 10 );
            ball( metal, Brass, x, 3.75f, -1.1f, { 0.12f, 0.12f, 0.12f } );
            block( x, -1.1f, 0.25f );
        }
        garland( { -4.6f, 3.6f, -1.1f }, { 0.9f, 3.6f, -1.1f }, 9, 0 );
        garland( { 0.9f, 3.6f, -1.1f }, { 4.7f, 3.6f, -1.1f }, 6, 2 );
        garland( { -4.6f, 3.3f, -1.1f }, { -3.9f, 2.6f, 1.6f }, 3, 1 );
        garland( { 4.7f, 3.3f, -1.1f }, { 4.3f, 2.6f, 1.6f }, 3, 3 );
        for ( float x : { -4.0f, 4.35f } ) cyl( enamel, JadeDark, x, 0.0f, 1.6f, 0.05f, 2.6f, 8 );
        for ( int i = 0; i < 70; ++i )
            box( cloth,
                 i % 4 == 0   ? Signal
                 : i % 4 == 1 ? Crimson
                 : i % 4 == 2 ? Jade
                              : White,
                 place( ( rnd( i ) - 0.5f ) * 8.6f, 0.012f, 0.4f + 1.8f * rnd( i + 200 ), rnd( i + 400 ) * 3.0f ),
                 0.05f, 0.003f, 0.03f );
        light( -1.6f, 2.0f, 0.6f, "amber", 4.0f, 4.0f );
        light( 2.8f, 2.4f, 1.0f, "accent", 3.4f, 4.2f );
        light( -3.4f, 3.0f, 0.6f, "red", 2.4f, 4.0f );
        light( 1.0f, 3.0f, 0.4f, "soft", 2.4f, 5.0f );
        for ( float x : { -3.2f, -2.0f, -0.8f, 0.2f } ) block( x, -0.3f, 0.7f );
        block( 2.8f, 0.0f, 1.45f );
    }
    else if ( name == "tl_window" )
    {
        // The window on the jump point: a broad pane in brass ribs, the fireworks bursting over the lanes, a bench and
        // the telescope of the harbour watch.
        soft( enamel, JadeDark, place( 0.0f, 0.4f, -1.0f ), 4.6f, 0.4f, 0.18f, 0.05f );
        box( enamel, Char, place( 0.0f, 2.0f, -1.1f ), 4.4f, 1.2f, 0.03f );
        for ( int i = 0; i < 50; ++i )
            glow( -4.25f + 8.5f * rnd( i ), 0.9f + 2.2f * rnd( i + 100 ), -1.05f, { 0.012f, 0.012f, 0.004f }, White9 );
        const struct
        {
            float   x, y, r;
            Vector4 c;
        } burst[4] = { { -2.8f, 2.35f, 0.75f, Rose },
                       { -0.5f, 1.85f, 0.95f, Amber9 },
                       { 1.7f, 2.45f, 0.65f, Green9 },
                       { 3.3f, 1.75f, 0.7f, Violet } };
        for ( const auto &b : burst )
        {
            glow( b.x, b.y, -1.03f, { 0.06f, 0.06f, 0.008f }, b.c );
            for ( int i = 0; i < 14; ++i )
                for ( int k = 2; k <= 5; ++k )
                {
                    const float a = i * PI / 7.0f, d = b.r * k / 5.0f;
                    glow( b.x + d * cosf( a ), b.y + d * sinf( a ) * 0.85f - 0.05f * k * k / 8.0f, -1.04f,
                          { 0.022f, 0.022f, 0.004f }, Vector4Scale( b.c, 1.2f - k * 0.14f ) );
                }
        }
        for ( float x : { -4.45f, -1.5f, 1.5f, 4.45f } )
            soft( metal, Brass, place( x, 2.0f, -0.98f ), 0.08f, 1.25f, 0.1f, 0.03f );
        soft( metal, Brass, place( 0.0f, 3.27f, -0.98f ), 4.55f, 0.09f, 0.12f, 0.03f );
        soft( enamel, Wine, place( -1.3f, 0.45f, 0.5f ), 1.6f, 0.1f, 0.34f, 0.08f );
        for ( float x : { -2.6f, 0.0f } ) box( metal, Brass, place( x, 0.18f, 0.5f ), 0.05f, 0.18f, 0.24f );
        cyl( metal, Brass, 2.6f, 0.0f, 0.3f, 0.35f, 0.08f, 18 );
        cyl( metal, Brass, 2.6f, 0.08f, 0.3f, 0.06f, 1.2f, 10 );
        {
            const Matrix m = place( 2.6f, 1.4f, 0.2f, PI, -0.3f );
            soft( metal, Copper, by( m, 0.0f, 0.0f, 0.1f ), 0.17f, 0.17f, 0.75f, 0.14f );
            soft( metal, Brass, by( m, 0.0f, 0.0f, 0.85f ), 0.21f, 0.21f, 0.08f, 0.17f );
            soft( metal, Brass, by( m, 0.0f, 0.0f, -0.72f ), 0.08f, 0.08f, 0.14f, 0.06f );
        }
        light( -2.6f, 2.4f, 0.2f, "accent", 3.0f, 5.0f );
        light( 0.0f, 2.0f, 0.2f, "amber", 3.0f, 5.0f );
        light( 3.0f, 2.2f, 0.2f, "violet", 3.0f, 5.0f );
        garland( { -4.5f, 3.6f, -0.8f }, { 4.5f, 3.6f, -0.8f }, 11, 0 );
        for ( int i = 0; i <= 9; ++i ) block( -4.2f + i * 0.93f, -0.95f, 0.45f );
        for ( float x : { -2.0f, -0.6f } ) block( x, 0.5f, 0.5f );
        block( 2.6f, 0.3f, 0.45f );
    }
    else if ( name == "tl_crane" )
    {
        // The portal crane: two latticed legs and the beam over the lane, the trolley with its hoist, a container slung
        // in it just above the deck.
        for ( float x : { -4.3f, 4.3f } )
        {
            for ( float z : { -1.0f, 0.3f } )
            {
                truss( metal, Signal, { x, 0.3f, z }, { x, 3.9f, -0.35f }, 0.14f, 0.035f );
                drum( metal, Char, x - 0.25f, 0.24f, z, 0.24f, 0.16f, 0.0f, 18 );
                drum( metal, Char, x + 0.25f, 0.24f, z, 0.24f, 0.16f, 0.0f, 18 );
            }
            box( metal, Char, place( x, 0.45f, -0.35f ), 0.5f, 0.1f, 0.85f );
            glow( x, 0.75f, 0.45f, { 0.1f, 0.1f, 0.05f }, Amber9 );
            light( x, 1.0f, 1.0f, "amber", 2.6f, 3.6f );
            block( x, -0.35f, 0.9f );
        }
        truss( metal, Signal, { -4.7f, 3.95f, -0.35f }, { 4.7f, 3.95f, -0.35f }, 0.24f, 0.05f );
        soft( enamel, Crimson, place( 0.6f, 3.55f, -0.35f ), 0.75f, 0.24f, 0.5f, 0.06f );
        for ( float s : { -0.55f, 0.55f } )
            for ( float z : { -0.6f, -0.1f } ) box( metal, Char, place( 0.6f + s, 2.55f, z ), 0.015f, 0.82f, 0.015f );
        soft( enamel, Slate, place( 0.6f, 1.55f, -0.35f ), 1.55f, 0.1f, 0.55f, 0.04f );
        soft( enamel, Jade, place( 0.6f, 0.95f, -0.35f ), 1.6f, 0.55f, 0.65f, 0.04f );
        for ( int i = 0; i < 15; ++i )
            box( enamel, Jade, place( -0.85f + i * 0.21f, 0.95f, 0.32f ), 0.04f, 0.45f, 0.02f );
        for ( int i = 0; i < 4; ++i )
            box( enamel, Cream, place( 0.0f + i * 0.2f, 1.1f, 0.345f ), 0.07f, 0.12f, 0.004f );
        arc( enamel, Signal, 0.6f, 0.02f, -0.35f, 2.1f, 0.0f, 2.0f * PI, 0.04f );
        for ( float x : { -2.6f, 2.6f } )
        {
            glow( x, 3.66f, -0.1f, { 0.22f, 0.04f, 0.14f }, White9 );
            light( x, 3.2f, 0.4f, "white", 3.6f, 5.5f );
        }
        light( 0.6f, 3.2f, 1.2f, "red", 2.6f, 4.0f );
        for ( float x : { -0.3f, 0.6f, 1.5f } ) block( x, -0.35f, 0.75f );
    }
    else if ( name == "tl_trunk" )
    {
        // The trunk of the harbour's lines: a bundle of cables as thick as a man rising out of the deck, clamped, one
        // grey splice box in it that hums with what is not its own.
        cyl( metal, Iron6, 0.0f, 0.0f, -0.5f, 1.9f, 0.14f, 36 );
        const Color k[5] = { Night, JadeDark, Wine, Signal, Blue };
        for ( int i = 0; i < 22; ++i )
        {
            const float a = i * 2.4f, r = 0.85f * sqrtf( ( i + 0.5f ) / 22.0f );
            pipe( enamel, k[i % 5],
                  { { r * cosf( a ) * 1.4f, 0.12f, -0.5f + r * sinf( a ) },
                    { r * cosf( a + 0.3f ), 1.6f, -0.5f + r * sinf( a + 0.3f ) },
                    { r * cosf( a + 0.6f ) * 1.1f, 2.9f, -0.5f + r * sinf( a + 0.6f ) },
                    { r * cosf( a ) * 3.6f, 3.6f + 0.3f * rnd( i ), -0.9f + r * sinf( a ) * 0.3f } },
                  0.09f );
        }
        for ( float y : { 0.7f, 2.35f } ) arc( metal, Brass, 0.0f, y, -0.5f, 1.08f, 0.0f, 2.0f * PI, 0.1f );
        soft( enamel, Slate, place( 0.0f, 1.45f, 0.55f ), 0.62f, 0.5f, 0.16f, 0.08f );
        show( "display_tl_order", place( 0.0f, 1.48f, 0.73f ), 0.0f, 0.5f, 0.34f, 0.012f, false );
        glow( 0.0f, 1.0f, 0.72f, { 0.44f, 0.016f, 0.008f }, Violet );
        for ( int i = 0; i < 7; ++i )
        {
            const float a = i * 0.9f + 0.2f;
            pipe( enamel, k[( i + 2 ) % 5],
                  { { 0.8f * cosf( a ), 0.1f, -0.5f + 0.8f * fabsf( sinf( a ) ) },
                    { 2.4f * cosf( a ), 0.07f, 0.4f + 1.2f * fabsf( sinf( a ) ) },
                    { 4.4f * cosf( a ), 0.07f, 0.2f + 1.6f * fabsf( sinf( a + 0.6f ) ) } },
                  0.075f );
        }
        for ( float x : { -4.0f, 4.0f } )
        {
            rack( x, -1.0f, 2.2f, (unsigned)( x + 40 ), Cyan9 );
            light( x * 0.8f, 2.4f, 0.4f, "teal", 3.0f, 4.4f );
            block( x, -1.0f, 0.6f );
        }
        light( 0.0f, 1.6f, 1.6f, "violet", 4.0f, 4.2f );
        light( 0.0f, 3.4f, 1.0f, "white", 2.6f, 5.0f );
        block( 0.0f, -0.4f, 1.45f );
    }
    else if ( name == "tl_files" )
    {
        // The store of files: a half ring of tape drums turning behind their glasses, the sorter arm, one drawer drawn
        // out with a glowing sheet: the request, filled in before anyone asked.
        for ( int i = -3; i <= 3; ++i )
        {
            const float a = i * 0.36f, x = 3.9f * sinf( a ), z = 1.9f - 3.1f * cosf( a );
            soft( enamel, i % 2 ? Cream : Slate, place( x, 1.2f, z, -a ), 0.6f, 1.2f, 0.32f, 0.05f );
            for ( float y : { 0.85f, 1.75f } )
            {
                box( enamel, Night, place( x, y, z + 0.33f * cosf( a ), -a ), 0.46f, 0.4f, 0.012f );
                for ( float s : { -0.21f, 0.21f } )
                {
                    drum( metal, Iron6, x + s * cosf( a ), y, z + 0.36f * cosf( a ) + s * sinf( a ), 0.18f, 0.03f, -a,
                          18 );
                    drum( metal, Brass, x + s * cosf( a ), y, z + 0.39f * cosf( a ) + s * sinf( a ), 0.06f, 0.03f, -a,
                          10 );
                }
                glow( x, y - 0.3f, z + 0.36f * cosf( a ), { 0.22f, 0.014f, 0.006f },
                      rnd( i + (int)y + 9 ) > 0.7f ? Amber9 : Green9 );
            }
            block( x, z, 0.6f );
        }
        soft( enamel, JadeDark, place( 0.0f, 0.5f, 0.9f ), 0.7f, 0.5f, 0.45f, 0.06f );
        box( metal, Brass, place( 0.0f, 1.02f, 1.1f ), 0.58f, 0.03f, 0.55f );
        box( enamel, White, place( 0.0f, 1.07f, 1.1f ), 0.4f, 0.008f, 0.42f );
        show( "display_tl_request", place( 0.0f, 1.082f, 1.1f ), 0.0f, 0.38f, 0.4f, 0.012f, true );
        glow( 0.0f, 1.02f, 1.62f, { 0.5f, 0.012f, 0.012f }, Cyan9 );
        pipe( metal, Iron6,
              { { 0.0f, 3.3f, -1.2f }, { 1.1f, 3.0f, -0.2f }, { 0.35f, 1.9f, 0.7f }, { 0.2f, 1.35f, 0.95f } }, 0.07f );
        for ( float s : { -0.12f, 0.12f } ) box( metal, Brass, place( 0.2f + s, 1.22f, 0.98f ), 0.025f, 0.13f, 0.05f );
        light( 0.0f, 2.2f, 1.2f, "white", 4.0f, 4.0f );
        light( -3.0f, 2.6f, 0.6f, "green", 2.4f, 4.0f );
        light( 3.0f, 2.6f, 0.6f, "amber", 2.4f, 4.0f );
        block( 0.0f, 0.9f, 0.75f );
    }
    else if ( name == "tl_exam" )
    {
        // The first examination: one terminal on a clean round floor, the examiner's chair with her coat over it, the
        // probe on its stand, and the reading lamp that shows nine per cent.
        cyl( enamel, Cream, 0.0f, 0.0f, 0.2f, 2.8f, 0.08f, 44 );
        arc( metal, Brass, 0.0f, 0.1f, 0.2f, 2.6f, 0.0f, 2.0f * PI, 0.045f );
        soft( enamel, Jade, place( -0.3f, 0.55f, -0.6f ), 1.1f, 0.55f, 0.5f, 0.1f );
        soft( enamel, Night, place( -0.3f, 1.75f, -0.75f ), 1.05f, 0.65f, 0.14f, 0.07f );
        show( "display_tl_exam", place( -0.3f, 1.75f, -0.58f ), 0.0f, 0.92f, 0.54f, 0.012f, false );
        box( enamel, Cream, place( -0.3f, 1.13f, -0.3f, 0.0f, 0.2f ), 0.65f, 0.03f, 0.22f );
        for ( int i = 0; i < 10; ++i )
            box( metal, Brass, place( -0.8f + i * 0.11f, 1.18f, -0.28f, 0.0f, 0.2f ), 0.038f, 0.015f, 0.06f );
        soft( enamel, Wine, place( 0.4f, 0.48f, 1.2f, 0.3f ), 0.32f, 0.06f, 0.3f, 0.05f );
        soft( enamel, Wine, place( 0.5f, 0.98f, 1.5f, 0.3f ), 0.3f, 0.36f, 0.06f, 0.04f );
        cyl( metal, Brass, 0.4f, 0.0f, 1.2f, 0.06f, 0.44f, 10 );
        soft( cloth, Color{ 150, 134, 104, 255 }, place( 0.52f, 1.0f, 1.57f, 0.3f ), 0.34f, 0.44f, 0.07f, 0.05f );
        cyl( metal, Brass, 1.9f, 0.0f, -0.1f, 0.28f, 0.06f, 16 );
        cyl( metal, Brass, 1.9f, 0.06f, -0.1f, 0.04f, 1.3f, 8 );
        lathe( enamel, Cream, 1.9f, 1.36f, -0.1f,
               { { 0.0f, 0.0f }, { 0.22f, 0.05f }, { 0.22f, 0.3f }, { 0.0f, 0.36f } }, 18 );
        glow( 1.9f, 1.55f, 0.13f, { 0.13f, 0.09f, 0.012f }, Amber9 );
        for ( float x : { -3.6f, 3.6f } )
        {
            soft( enamel, Cream, place( x, 1.3f, -0.8f ), 0.6f, 1.3f, 0.22f, 0.06f );
            glow( x, 1.9f, -0.56f, { 0.05f, 0.55f, 0.008f }, White9 );
            light( x * 0.7f, 2.5f, 0.2f, "white", 2.8f, 4.0f );
            block( x, -0.8f, 0.65f );
        }
        lathe( enamel, JadeDark, -0.3f, 3.0f, 0.2f, { { 0.7f, 0.0f }, { 0.4f, 0.25f }, { 0.08f, 0.35f } }, 28 );
        glow( -0.3f, 3.0f, 0.2f, { 0.42f, 0.012f, 0.42f }, White9 );
        light( -0.3f, 2.7f, 0.5f, "soft", 4.4f, 4.4f );
        light( -0.3f, 1.8f, 0.3f, "teal", 1.8f, 2.6f );
        block( -0.3f, -0.6f, 1.0f );
        block( 0.45f, 1.3f, 0.4f );
        block( 1.9f, -0.1f, 0.3f );
    }
    else if ( name == "tl_watch" )
    {
        // The stand of the watch automaton: a raised half round of consoles, its empty frame docked in the middle with
        // one red eye, the harbour's great beacon turning above.
        cyl( metal, Iron6, 0.0f, 0.0f, -0.2f, 2.9f, 0.22f, 48 );
        arc( metal, Brass, 0.0f, 0.24f, -0.2f, 2.75f, 0.0f, 2.0f * PI, 0.055f );
        for ( int i = -3; i <= 3; ++i )
        {
            if ( i == 0 ) continue;
            const float a = i * 0.48f, x = 2.35f * sinf( a ), z = 2.0f - 2.6f * cosf( a );
            soft( enamel, i % 2 ? Wine : JadeDark, place( x, 0.72f, z, -a ), 0.52f, 0.5f, 0.28f, 0.07f );
            box( enamel, Night, place( x, 1.42f, z, -a ), 0.46f, 0.22f, 0.05f );
            show( "display_tl_small", place( x, 1.42f, z + 0.07f * cosf( a ), -a ), 0.0f, 0.4f, 0.18f, 0.012f, false );
        }
        for ( float x : { -0.55f, 0.55f } )
        {
            pipe( metal, Iron6, { { x, 0.2f, -0.9f }, { x * 1.3f, 1.2f, -0.6f }, { x, 2.0f, -0.9f } }, 0.13f );
            ball( metal, Brass, x * 1.3f, 1.2f, -0.6f, { 0.18f, 0.18f, 0.18f } );
        }
        soft( enamel, Night, place( 0.0f, 2.35f, -0.9f ), 0.75f, 0.5f, 0.45f, 0.2f );
        soft( enamel, Crimson, place( 0.0f, 2.95f, -0.9f ), 0.5f, 0.12f, 0.35f, 0.08f );
        drum( metal, Brass, 0.0f, 2.35f, -0.43f, 0.3f, 0.08f, 0.0f, 24 );
        glow( 0.0f, 2.35f, -0.36f, { 0.16f, 0.16f, 0.012f }, Stop );
        cyl( metal, Brass, 0.0f, 0.2f, -1.9f, 0.14f, 3.8f, 14 );
        drum( enamel, Cream, 0.0f, 4.25f, -1.9f, 0.36f, 0.4f, 0.0f, 24 );
        glow( 0.0f, 4.25f, -1.45f, { 0.22f, 0.22f, 0.012f }, White9 );
        garland( { -4.8f, 3.4f, -1.7f }, { 0.0f, 3.9f, -1.9f }, 7, 0 );
        garland( { 0.0f, 3.9f, -1.9f }, { 4.8f, 3.4f, -1.7f }, 7, 2 );
        for ( float x : { -4.8f, 4.8f } )
        {
            post( x, -1.7f, 3.4f, "white", 4.4f );
            block( x, -1.7f, 0.3f );
        }
        light( 0.0f, 2.0f, 1.0f, "red", 3.6f, 4.4f );
        light( -2.4f, 2.6f, 1.6f, "teal", 3.4f, 5.0f );
        light( 2.4f, 2.6f, 1.6f, "amber", 3.4f, 5.0f );
        block( 0.0f, -0.6f, 1.4f );
        for ( float x : { -2.0f, 2.0f } ) block( x, 0.3f, 0.75f );
    }
    // Small things of the harbour's night.
    else if ( name == "tl_reel" )
    {
        for ( float s : { -0.3f, 0.3f } ) drum( metal, Brass, -0.3f, 0.5f, 0.45f + s, 0.5f, 0.07f, 0.0f, 24 );
        drum( enamel, Night, -0.3f, 0.5f, 0.45f, 0.32f, 0.52f, 0.0f, 20 );
        pipe( enamel, Signal, { { -0.3f, 0.82f, 0.45f }, { 0.4f, 0.4f, 0.55f }, { 0.75f, 0.05f, 0.5f } }, 0.045f );
        box( enamel, Jade, place( 0.75f, 0.2f, 0.35f ), 0.24f, 0.2f, 0.22f );
        block( -0.3f, 0.45f, 0.55f );
    }
    else if ( name == "tl_crates" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.45f + ( i % 2 ) * 0.9f, y = 0.3f + ( i / 2 ) * 0.6f;
            const Color k = ( i + v ) % 3 == 0 ? Jade : ( i + v ) % 3 == 1 ? Wine : Cream;
            soft( enamel, k, place( i == 2 ? -0.1f : x, y, 0.4f ), 0.4f, 0.29f, 0.34f, 0.04f );
            box( metal, Brass, place( i == 2 ? -0.1f : x, y, 0.745f ), 0.09f, 0.06f, 0.006f );
        }
        block( 0.0f, 0.4f, 0.75f );
    }
    else if ( name == "tl_lamps" )
    {
        // A crate of lampions not yet hung.
        box( enamel, Slate, place( 0.0f, 0.18f, 0.45f ), 0.6f, 0.18f, 0.34f );
        for ( int i = 0; i < 4; ++i ) lampion( -0.4f + i * 0.27f, 0.52f + 0.08f * ( i % 2 ), 0.45f, (int)v + i, 0.18f );
        block( 0.0f, 0.45f, 0.65f );
    }
    else if ( name == "tl_stanchion" )
    {
        for ( float x : { -0.65f, 0.65f } )
        {
            cyl( metal, Brass, x, 0.0f, 0.5f, 0.2f, 0.05f, 16 );
            cyl( metal, Brass, x, 0.05f, 0.5f, 0.04f, 0.9f, 8 );
            ball( metal, Brass, x, 1.0f, 0.5f, { 0.07f, 0.07f, 0.07f } );
        }
        pipe( cloth, Crimson, { { -0.65f, 0.9f, 0.5f }, { 0.0f, 0.66f, 0.5f }, { 0.65f, 0.9f, 0.5f } }, 0.035f );
    }
    else if ( name == "tl_box" )
    {
        for ( float x : { -0.45f, 0.45f } )
        {
            soft( enamel, Deck, place( x, 0.55f, 0.25f ), 0.34f, 0.55f, 0.2f, 0.05f );
            glow( x, 0.82f, 0.46f, { 0.14f, 0.03f, 0.008f }, x < 0.0f ? Green9 : Amber9 );
            for ( int i = 0; i < 3; ++i )
                box( metal, Char, place( x, 0.45f - i * 0.1f, 0.455f ), 0.22f, 0.018f, 0.008f );
            pipe( enamel, Night, { { x, 1.1f, 0.25f }, { x * 0.5f, 1.4f, 0.1f }, { 0.0f, 1.1f, 0.05f } }, 0.04f );
        }
        block( 0.0f, 0.3f, 0.75f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

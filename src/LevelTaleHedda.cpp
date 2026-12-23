/**
 * @file LevelTaleHedda.cpp
 * @brief   What the rooms of Hedda's first night shift are known by (sets/tale_hedda.txt): the rack with the harness too
 *          big for her, the shift board, the lane where the containers smell of their ports, the loading tractor, the
 *          thieves' opened container, the winch that lost its cable, the hut the Grete swings towards, the broken crane
 *          rail, the corner with the song and, in the last hall, the foot of the Lange Grete.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::taleHedda( const std::string &name, unsigned v )
{
    if ( name.rfind( "th_", 0 ) != 0 ) return false;
    const Vector4 Sodium = { 6.0f, 3.2f, 0.7f, 0.0f }, Flood = { 2.8f, 3.4f, 4.4f, 0.0f },
                  Stop = { 5.0f, 0.4f, 0.2f, 0.0f }, Go = { 0.4f, 3.6f, 1.2f, 0.0f },
                  Spark = { 8.0f, 6.0f, 3.0f, 0.0f }, Hot = { 6.0f, 2.0f, 0.4f, 0.0f },
                  Lamp = { 4.0f, 2.9f, 1.5f, 0.0f };
    const Color   Yellow7 = { 224, 172, 46, 255 }, Red7 = { 170, 56, 44, 255 }, Teal = { 40, 116, 112, 255 },
                  Blue7 = { 52, 90, 150, 255 }, Green7 = { 72, 122, 78, 255 }, Orange7 = { 210, 108, 40, 255 },
                  Cream = { 214, 204, 170, 255 }, Steel6 = { 132, 138, 146, 255 }, Deep = { 54, 62, 72, 255 },
                  Char = { 26, 28, 32, 255 }, Rope = { 170, 140, 92, 255 }, Leather = { 122, 80, 52, 255 },
                  Sack = { 176, 152, 108, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A strip of two colours in turn, let into the floor.
    auto stripes = [&]( float x, float z, float half, float wide )
    {
        const int n = std::max( 2, (int)( half * 4.0f ) );
        for ( int i = 0; i < n; ++i )
            box( enamel, i % 2 ? Yellow7 : Char, place( x - half + ( i + 0.5f ) * 2.0f * half / n, 0.008f, z ),
                 half / n, 0.008f, wide );
    };
    // A sodium flood on a lattice post.
    auto flood = [&]( float x, float z, float h, const char *colour = "amber", float power = 3.6f )
    {
        for ( float s : { -0.09f, 0.09f } ) box( metal, Deep, place( x + s, h * 0.5f, z ), 0.025f, h * 0.5f, 0.025f );
        for ( int i = 0; i < (int)( h / 0.35f ); ++i )
            pipe( metal, Deep, { { x - 0.09f, i * 0.35f, z }, { x + 0.09f, i * 0.35f + 0.35f, z } }, 0.014f );
        soft( metal, Char, place( x, h + 0.14f, z + 0.05f ), 0.34f, 0.17f, 0.15f, 0.05f );
        glow( x, h + 0.12f, z + 0.22f, { 0.26f, 0.11f, 0.012f }, colour[0] == 'a' ? Sodium : Flood );
        light( x, h - 0.1f, z + 0.8f, colour, power, 6.5f );
    };
    // A container of one port's colour: corrugated walls, corner posts, its doors with their bars, a port mark.
    auto container = [&]( float x, float y, float z, float hw, float hh, float hd, Color k, bool open = false )
    {
        box( enamel, k, place( x, y + hh, z ), hw, hh, hd - 0.04f );
        for ( int i = 0; i <= (int)( hw * 5 ); ++i )
        {
            const float rx = x - hw + 0.06f + i * ( 2.0f * hw - 0.12f ) / std::max( 1, (int)( hw * 5 ) );
            if ( !open || fabsf( rx - x ) > hw * 0.55f )
                box( enamel, k, place( rx, y + hh, z + hd - 0.02f ), 0.04f, hh - 0.1f, 0.025f );
        }
        for ( float s : { -hw, hw } ) box( metal, Deep, place( x + s, y + hh, z + hd - 0.05f ), 0.06f, hh, 0.07f );
        for ( float h : { 0.04f, 2.0f * hh - 0.04f } )
            box( metal, Deep, place( x, y + h, z + hd - 0.05f ), hw, 0.05f, 0.07f );
        for ( int i = 0; i < 5; ++i )
            box( enamel, Cream, place( x - hw * 0.6f + i * 0.17f, y + hh * 1.45f, z + hd + 0.012f ), 0.06f, 0.1f,
                 0.004f );
    };
    // A sack, a crate of goods.
    auto sack = [&]( float x, float z, float y, unsigned salt )
    {
        ball( cloth, rnd( salt ) > 0.5f ? Sack : Color{ 150, 120, 88, 255 }, x, y + 0.24f, z, { 0.32f, 0.26f, 0.24f },
              0.14f, 9 );
        box( cloth, Rope, place( x, y + 0.49f, z ), 0.07f, 0.05f, 0.04f );
    };

    m_painted = true;
    // The room's own mood: two broad lamps of its colour to either side of its landmark, that no two rooms look alike.
    static const std::pair<const char *, const char *> Mood[] = {
        { "th_harness", "soft" },   { "th_shiftboard", "teal" }, { "th_smell", "amber" }, { "th_tractor", "amber" },
        { "th_thieves", "violet" }, { "th_winch", "cold" },      { "th_hut", "red" },     { "th_rail", "red" },
        { "th_song", "fire" },      { "th_foot", "cold" }
    };
    for ( const auto &mood : Mood )
        if ( name == mood.first )
            for ( float x : { -3.6f, 3.6f } ) light( x, 2.4f, 2.0f, mood.second, 5.0f, 6.5f );
    if ( name == "th_harness" )
    {
        // The harness rack: four load harnesses on their pegs with shoulder shells and straps, helmets on the shelf, and
        // one, far too large, on its own stand in the middle.
        box( metal, Deep, place( 0.0f, 1.5f, -0.7f ), 4.2f, 1.5f, 0.08f );
        box( metal, Steel6, place( 0.0f, 2.72f, -0.45f ), 4.2f, 0.04f, 0.3f );
        for ( int i = 0; i < 9; ++i )
            ball( enamel, i % 3 == 0 ? Orange7 : Yellow7, -3.8f + i * 0.95f, 2.9f, -0.45f, { 0.24f, 0.18f, 0.24f } );
        for ( float x : { -3.3f, -2.0f, 2.0f, 3.3f } )
        {
            const Color k = fabsf( x ) > 2.5f ? Yellow7 : Orange7;
            for ( float s : { -0.22f, 0.22f } )
            {
                soft( enamel, k, place( x + s, 2.05f, -0.45f ), 0.17f, 0.15f, 0.16f, 0.09f );
                box( cloth, Leather, place( x + s * 0.8f, 1.45f, -0.5f ), 0.07f, 0.55f, 0.04f );
                box( metal, Steel6, place( x + s * 1.4f, 1.0f, -0.45f ), 0.04f, 0.5f, 0.04f );
                soft( enamel, k, place( x + s * 1.4f, 0.4f, -0.42f ), 0.1f, 0.2f, 0.12f, 0.04f );
            }
            soft( enamel, k, place( x, 1.55f, -0.45f ), 0.24f, 0.36f, 0.12f, 0.06f );
            box( cloth, Leather, place( x, 1.0f, -0.4f ), 0.3f, 0.07f, 0.1f );
        }
        // The big one.
        cyl( metal, Char, 0.0f, 0.0f, 0.4f, 0.7f, 0.1f, 24 );
        cyl( metal, Steel6, 0.0f, 0.1f, 0.3f, 0.07f, 1.7f, 10 );
        for ( float s : { -0.55f, 0.55f } )
        {
            soft( enamel, Red7, place( s, 2.45f, 0.4f ), 0.34f, 0.24f, 0.3f, 0.18f );
            box( cloth, Leather, place( s * 0.65f, 1.7f, 0.62f ), 0.11f, 0.7f, 0.05f );
            pipe( metal, Steel6, { { s * 1.5f, 2.3f, 0.4f }, { s * 1.9f, 1.55f, 0.5f }, { s * 1.7f, 0.85f, 0.75f } },
                  0.07f );
            soft( enamel, Red7, place( s * 1.7f, 0.75f, 0.8f ), 0.14f, 0.17f, 0.14f, 0.07f );
        }
        soft( enamel, Red7, place( 0.0f, 1.75f, 0.45f ), 0.42f, 0.55f, 0.2f, 0.1f );
        box( metal, Yellow7, place( 0.0f, 1.9f, 0.68f ), 0.3f, 0.07f, 0.02f );
        box( cloth, Leather, place( 0.0f, 1.12f, 0.5f ), 0.55f, 0.1f, 0.2f );
        // The bench with her things.
        soft( metal, Steel6, place( -2.6f, 0.45f, 0.95f ), 1.2f, 0.05f, 0.28f, 0.02f );
        for ( float x : { -3.6f, -1.6f } ) box( metal, Char, place( x, 0.2f, 0.95f ), 0.05f, 0.2f, 0.22f );
        ball( cloth, Teal, -2.4f, 0.66f, 0.95f, { 0.34f, 0.2f, 0.22f }, 0.2f, 9 );
        stripes( 0.0f, 1.45f, 4.0f, 0.1f );
        for ( float x : { -2.2f, 2.2f } )
        {
            box( metal, Char, place( x, 3.3f, -0.25f ), 0.7f, 0.08f, 0.2f );
            glow( x, 3.2f, -0.2f, { 0.6f, 0.02f, 0.12f }, Lamp );
            light( x, 2.8f, 0.6f, "soft", 3.6f, 4.4f );
        }
        light( 0.0f, 2.8f, 1.6f, "white", 3.0f, 4.0f );
        for ( int i = 0; i <= 8; ++i ) block( -3.9f + i * 0.98f, -0.5f, 0.5f );
        block( 0.0f, 0.4f, 0.75f );
        block( -2.6f, 0.95f, 0.55f );
    }
    else if ( name == "th_shiftboard" )
    {
        // The shift board: a broad lit plate with the gang's names, the time clock, the tokens on their hooks, a
        // foreman's lectern with his list.
        soft( enamel, Green7, place( 0.0f, 1.75f, -0.5f ), 3.3f, 1.35f, 0.1f, 0.05f );
        show( "display_th_shift", place( 0.0f, 1.95f, -0.38f ), 0.0f, 2.9f, 0.9f, 0.012f, false );
        for ( int i = 0; i < 22; ++i )
        {
            const float x = -2.9f + i * 0.276f;
            box( metal, Steel6, place( x, 0.98f, -0.37f ), 0.02f, 0.02f, 0.02f );
            if ( rnd( i ) > 0.25f ) drum( metal, i % 4 ? Yellow7 : Red7, x, 0.82f, -0.35f, 0.085f, 0.02f, 0.0f, 12 );
        }
        box( metal, Char, place( 0.0f, 3.2f, -0.35f ), 3.3f, 0.1f, 0.2f );
        for ( float x : { -1.8f, 0.0f, 1.8f } )
        {
            glow( x, 3.08f, -0.24f, { 0.6f, 0.015f, 0.06f }, Lamp );
            light( x, 2.8f, 0.6f, "soft", 2.6f, 3.8f );
        }
        for ( float x : { -4.1f, 4.1f } )
        {
            soft( enamel, Deep, place( x, 1.0f, -0.4f ), 0.45f, 1.0f, 0.22f, 0.06f );
            drum( enamel, Cream, x, 1.65f, -0.16f, 0.27f, 0.04f, 0.0f, 24 );
            box( metal, Char, place( x + 0.04f, 1.72f, -0.11f ), 0.014f, 0.1f, 0.006f );
            box( metal, Char, place( x + 0.08f, 1.65f, -0.11f ), 0.09f, 0.012f, 0.006f );
            box( metal, Char, place( x, 1.15f, -0.16f ), 0.2f, 0.025f, 0.02f );
            glow( x, 0.9f, -0.17f, { 0.05f, 0.03f, 0.008f }, x < 0.0f ? Go : Stop );
        }
        soft( enamel, Red7, place( 1.6f, 0.55f, 1.0f ), 0.4f, 0.55f, 0.28f, 0.05f );
        box( enamel, Cream, place( 1.6f, 1.14f, 1.02f, 0.0f, 0.4f ), 0.42f, 0.02f, 0.3f );
        for ( int i = 0; i < 5; ++i )
            box( enamel, Char, place( 1.6f, 1.2f - i * 0.035f, 0.85f + i * 0.085f, 0.0f, 0.4f ),
                 0.3f - 0.04f * ( i % 2 ), 0.004f, 0.01f );
        block( 1.6f, 1.0f, 0.5f );
        flood( -3.0f, 1.3f, 2.7f, "amber", 3.0f );
        for ( int i = 0; i <= 9; ++i ) block( -4.4f + i * 0.98f, -0.45f, 0.45f );
    }
    else if ( name == "th_smell" )
    {
        // The lane of full containers: three of three ports, the middle one open, spices and coffee spilling out of it,
        // drums and bales before the others.
        container( -3.3f, 0.0f, -0.7f, 1.4f, 1.25f, 0.8f, Teal );
        container( 3.3f, 0.0f, -0.7f, 1.4f, 1.25f, 0.8f, Red7 );
        container( 0.0f, 0.0f, -1.0f, 1.55f, 1.4f, 0.5f, Yellow7, true );
        container( -2.2f, 2.5f, -0.9f, 1.4f, 0.75f, 0.6f, Orange7 );
        box( enamel, Char, place( 0.0f, 1.2f, -0.48f ), 0.95f, 1.15f, 0.02f );
        for ( float s : { -1.0f, 1.0f } )
            box( enamel, Yellow7, place( s * 1.45f, 1.3f, -0.1f, s * 1.1f ), 0.55f, 1.2f, 0.04f );
        for ( int i = 0; i < 6; ++i )
            sack( -0.75f + ( i % 3 ) * 0.62f, -0.15f + 0.1f * ( i / 3 ), ( i / 3 ) * 0.4f, i );
        for ( int i = 0; i < 4; ++i ) sack( -0.9f + i * 0.55f, 0.5f + 0.25f * rnd( i ), 0.0f, i + 20 );
        const Color spice[3] = { { 196, 90, 34, 255 }, { 214, 170, 40, 255 }, { 120, 56, 36, 255 } };
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.8f + i * 0.8f;
            lathe( metal, Steel6, x, 0.0f, 1.25f, { { 0.0f, 0.0f }, { 0.3f, 0.01f }, { 0.33f, 0.4f }, { 0.0f, 0.4f } },
                   18 );
            ball( enamel, spice[i], x, 0.42f, 1.25f, { 0.29f, 0.16f, 0.29f }, 0.2f, 10 );
            block( x, 1.25f, 0.34f );
        }
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -4.3f + i * 0.55f;
            cyl( enamel, i % 2 ? Blue7 : Green7, x, 0.0f, 0.5f, 0.24f, 0.75f, 16 );
            for ( float y : { 0.18f, 0.55f } ) cyl( metal, Steel6, x, y, 0.5f, 0.255f, 0.04f, 16 );
        }
        for ( int i = 0; i < 6; ++i )
            soft( cloth, i % 2 ? Cream : Sack,
                  place( 2.4f + ( i % 3 ) * 0.75f, 0.2f + ( i / 3 ) * 0.4f, 0.55f, ( rnd( i ) - 0.5f ) * 0.3f ), 0.33f,
                  0.19f, 0.36f, 0.08f );
        flood( -4.8f, 1.2f, 3.2f );
        flood( 4.8f, 1.2f, 3.2f );
        light( 0.0f, 2.4f, 1.4f, "soft", 3.0f, 5.0f );
        for ( int i = 0; i <= 10; ++i ) block( -4.5f + i * 0.9f, -0.6f, 0.85f );
        for ( float x : { -3.7f, -2.6f, 2.8f, 3.8f } ) block( x, 0.5f, 0.5f );
        for ( float x : { -0.5f, 0.5f } ) block( x, 0.1f, 0.65f );
    }
    else if ( name == "th_tractor" )
    {
        // The loading tractor with its two trailers: a squat machine on fat wheels, a cab, a lamp that turns, the
        // trailers stacked with crates.
        auto wheelAt = [&]( float x, float z, float r )
        {
            drum( metal, Char, x, r, z, r, 0.28f, 0.0f, 24 );
            drum( metal, Yellow7, x, r, z + ( z > 0.0f ? 0.16f : -0.16f ), r * 0.45f, 0.04f, 0.0f, 14 );
        };
        soft( enamel, Yellow7, place( -2.9f, 0.85f, 0.0f ), 1.35f, 0.38f, 0.85f, 0.15f );
        soft( enamel, Yellow7, place( -3.7f, 1.45f, 0.0f ), 0.5f, 0.25f, 0.7f, 0.15f );
        soft( enamel, Char, place( -2.3f, 1.55f, 0.0f ), 0.6f, 0.35f, 0.75f, 0.1f );
        for ( float x : { -2.85f, -1.75f } )
            for ( float z : { -0.72f, 0.72f } ) box( metal, Deep, place( x, 1.95f, z ), 0.04f, 0.55f, 0.04f );
        soft( enamel, Yellow7, place( -2.3f, 2.55f, 0.0f ), 0.72f, 0.07f, 0.85f, 0.06f );
        ball( metal, Orange7, -2.3f, 2.74f, 0.0f, { 0.16f, 0.13f, 0.16f } );
        glow( -2.3f, 2.74f, 0.0f, { 0.1f, 0.09f, 0.1f }, Hot );
        glow( -4.22f, 1.35f, 0.45f, { 0.02f, 0.09f, 0.11f }, Flood );
        glow( -4.22f, 1.35f, -0.45f, { 0.02f, 0.09f, 0.11f }, Flood );
        wheelAt( -3.65f, 0.95f, 0.45f );
        wheelAt( -3.65f, -0.95f, 0.45f );
        wheelAt( -2.0f, 0.95f, 0.55f );
        wheelAt( -2.0f, -0.95f, 0.55f );
        someone( cloth, Orange7, Color{ 200, 158, 128, 255 }, -2.35f, 1.55f, 0.15f, -PI * 0.5f, true );
        for ( int t = 0; t < 2; ++t )
        {
            const float x = 0.6f + t * 2.8f;
            box( metal, Deep, place( x, 0.62f, 0.0f ), 1.25f, 0.09f, 0.85f );
            box( metal, Steel6, place( x - 1.45f, 0.6f, 0.0f ), 0.22f, 0.045f, 0.07f );
            for ( float s : { -0.8f, 0.8f } )
                for ( float z : { -0.9f, 0.9f } ) wheelAt( x + s, z, 0.34f );
            for ( int i = 0; i < 4; ++i )
            {
                const float cx = x - 0.55f + ( i % 2 ) * 1.1f, cz = -0.38f + ( i / 2 ) * 0.76f;
                const Color k = ( i + t ) % 3 == 0 ? Teal : ( i + t ) % 3 == 1 ? Red7 : Cream;
                soft( enamel, k, place( cx, 1.08f, cz ), 0.48f, 0.36f, 0.32f, 0.03f );
                box( metal, Char, place( cx, 1.08f, cz + 0.33f ), 0.04f, 0.36f, 0.006f );
                box( metal, Char, place( cx, 1.45f, cz ), 0.49f, 0.006f, 0.04f );
            }
            if ( t == 0 ) soft( enamel, Blue7, place( x, 1.75f, -0.1f, 0.2f ), 0.6f, 0.3f, 0.35f, 0.03f );
        }
        flood( -4.7f, -1.4f, 3.2f, "amber", 3.4f );
        flood( 4.7f, -1.4f, 3.2f, "cold", 3.4f );
        light( -2.3f, 3.0f, 1.4f, "fire", 2.2f, 4.0f );
        stripes( 0.0f, 1.7f, 4.6f, 0.1f );
        for ( int i = 0; i <= 8; ++i ) block( -3.8f + i * 0.95f, 0.0f, 0.95f );
    }
    else if ( name == "th_thieves" )
    {
        // The thieves' work: a container with a door cut out of its side, the edges still glowing, their cutter on its
        // bottle cart, a lamp on a stand, the goods they have loaded on a hand truck.
        container( -1.4f, 0.0f, -0.7f, 2.9f, 1.3f, 0.75f, Blue7, true );
        box( enamel, Char, place( -1.4f, 1.0f, 0.06f ), 0.95f, 0.95f, 0.012f );
        for ( float s : { -0.98f, 0.98f } ) glow( -1.4f + s, 1.0f, 0.085f, { 0.03f, 0.95f, 0.006f }, Hot );
        glow( -1.4f, 1.98f, 0.085f, { 0.98f, 0.03f, 0.006f }, Hot );
        box( enamel, Blue7, by( place( -2.7f, 0.12f, 0.9f, 0.35f ), 0.0f, 0.0f, 0.0f ), 0.9f, 0.05f, 0.85f );
        glow( -2.7f, 0.18f, 1.75f, { 0.8f, 0.008f, 0.02f }, Hot );
        for ( int i = 0; i < 22; ++i )
            glow( -0.5f + 0.9f * ( rnd( i ) - 0.3f ), 0.02f + 1.3f * rnd( i + 40 ) * rnd( i + 70 ),
                  0.25f + 0.8f * rnd( i + 9 ), { 0.02f, 0.02f, 0.02f }, Spark );
        for ( float x : { 1.95f, 2.45f } )
        {
            cyl( enamel, x < 2.2f ? Red7 : Green7, x, 0.2f, 0.4f, 0.2f, 1.3f, 16 );
            ball( metal, Steel6, x, 1.55f, 0.4f, { 0.14f, 0.1f, 0.14f } );
        }
        box( metal, Char, place( 2.2f, 0.16f, 0.45f ), 0.52f, 0.05f, 0.3f );
        for ( float x : { 1.75f, 2.65f } ) drum( metal, Char, x, 0.15f, 0.75f, 0.15f, 0.08f, 0.0f, 14 );
        pipe( metal, Char, { { 2.2f, 1.6f, 0.4f }, { 1.3f, 1.9f, 0.9f }, { 0.1f, 1.0f, 0.7f }, { -0.45f, 1.0f, 0.2f } },
              0.035f );
        box( metal, Steel6, place( 3.9f, 0.18f, 0.6f ), 0.75f, 0.05f, 0.5f );
        pipe( metal, Steel6, { { 4.6f, 0.2f, 0.6f }, { 4.9f, 1.15f, 0.6f } }, 0.045f );
        for ( int i = 0; i < 5; ++i )
            soft( enamel, i % 2 ? Cream : Teal,
                  place( 3.6f + ( i % 2 ) * 0.62f, 0.43f + ( i / 2 ) * 0.4f, 0.55f, ( rnd( i ) - 0.5f ) * 0.4f ), 0.3f,
                  0.19f, 0.34f, 0.03f );
        someone( cloth, Char, Color{ 190, 150, 120, 255 }, -0.55f, 0.0f, 0.95f, PI );
        cyl( metal, Steel6, -4.6f, 0.0f, 0.8f, 0.035f, 1.6f, 8 );
        soft( metal, Char, place( -4.6f, 1.72f, 0.8f, 0.7f ), 0.22f, 0.15f, 0.12f, 0.04f );
        glow( -4.45f, 1.72f, 0.92f, { 0.12f, 0.09f, 0.05f }, Flood );
        light( -4.0f, 1.8f, 1.3f, "cold", 3.4f, 4.5f );
        light( -1.0f, 1.3f, 0.8f, "fire", 4.6f, 4.0f );
        light( 3.4f, 2.6f, 1.2f, "red", 2.4f, 4.0f );
        for ( int i = 0; i <= 6; ++i ) block( -4.0f + i * 0.9f, -0.6f, 0.85f );
        block( 2.2f, 0.45f, 0.6f );
        block( 3.9f, 0.6f, 0.7f );
    }
    else if ( name == "th_winch" )
    {
        // The Grete's winch: a drum two metres thick with its cable torn and lashing about, the brake smoking red, the
        // gear wheel, the operator's lever stand.
        box( metal, Deep, place( 0.0f, 0.12f, 0.0f ), 4.0f, 0.12f, 1.35f );
        rod( metal, Steel6, -0.5f, 1.3f, -0.1f, 0.55f, 4.4f, 24 );
        for ( float x : { -2.7f, 1.7f } )
        {
            rod( enamel, Yellow7, x, 1.3f, -0.1f, 1.18f, 0.2f, 32 );
            box( metal, Char, place( x + ( x < 0 ? -0.35f : 0.35f ), 0.75f, -0.1f ), 0.16f, 0.65f, 0.6f );
        }
        for ( int i = 0; i < 13; ++i )
            rod( metal, i % 2 ? Char : Deep, -2.3f + i * 0.21f, 1.3f, -0.1f, 0.7f, 0.17f, 24 );
        // The torn end.
        pipe( metal, Char,
              { { 0.6f, 1.95f, 0.0f },
                { 1.0f, 2.7f, 0.5f },
                { 0.4f, 3.2f, 1.0f },
                { -0.5f, 2.5f, 1.4f },
                { -0.9f, 1.2f, 1.6f },
                { -0.3f, 0.3f, 1.9f },
                { 0.9f, 0.14f, 1.7f } },
              0.09f );
        for ( int i = 0; i < 6; ++i )
            pipe( metal, Steel6,
                  { { 0.9f, 0.14f, 1.7f },
                    { 1.35f + 0.25f * rnd( i ), 0.1f + 0.5f * rnd( i + 5 ), 1.3f + 0.7f * rnd( i + 9 ) } },
                  0.022f );
        // The gear.
        for ( int i = 0; i < 18; ++i )
        {
            const float a = i * PI / 9.0f;
            box( metal, Steel6, by( place( 2.5f, 1.3f, 0.45f ), 0.95f * cosf( a ), 0.95f * sinf( a ), 0.0f, a ), 0.14f,
                 0.09f, 0.1f );
        }
        drum( metal, Deep, 2.5f, 1.3f, 0.45f, 0.88f, 0.14f, 0.0f, 32 );
        drum( metal, Yellow7, 2.5f, 1.3f, 0.55f, 0.28f, 0.08f, 0.0f, 20 );
        glow( 1.75f, 2.5f, 0.0f, { 0.12f, 0.035f, 0.3f }, Hot );
        for ( int i = 0; i < 14; ++i )
            glow( 1.5f + 0.7f * rnd( i ), 2.2f + 0.9f * rnd( i + 20 ), -0.2f + 0.8f * rnd( i + 40 ),
                  { 0.022f, 0.022f, 0.022f }, Spark );
        // The lever stand.
        soft( enamel, Red7, place( 4.4f, 0.55f, 0.9f ), 0.4f, 0.55f, 0.35f, 0.06f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = 4.18f + i * 0.22f, lean = i == 1 ? 0.45f : -0.2f;
            box( metal, Steel6, place( x, 1.4f, 0.9f, 0.0f, lean ), 0.022f, 0.34f, 0.022f );
            ball( enamel, i == 1 ? Red7 : Cream, x, 1.73f, 0.9f + 0.33f * sinf( lean ), { 0.07f, 0.07f, 0.07f } );
        }
        stripes( -0.5f, 1.8f, 2.6f, 0.1f );
        flood( -4.6f, -0.9f, 3.2f, "cold", 3.8f );
        flood( 4.6f, -0.9f, 3.2f, "amber", 3.4f );
        light( 1.7f, 2.8f, 0.6f, "fire", 3.6f, 4.5f );
        light( -1.0f, 3.2f, 1.6f, "white", 3.0f, 5.0f );
        for ( int i = 0; i <= 7; ++i ) block( -2.9f + i * 0.9f, -0.1f, 1.15f );
        block( 4.4f, 0.9f, 0.5f );
    }
    else if ( name == "th_hut" )
    {
        // The crew hut the Grete swings towards: a welded cabin with three lit windows and people behind them, a door,
        // a stovepipe, and over its roof the shadow of the hook block on its torn rope.
        soft( enamel, Color{ 150, 92, 60, 255 }, place( -0.3f, 1.25f, -0.6f ), 3.4f, 1.25f, 0.85f, 0.1f );
        soft( enamel, Deep, place( -0.3f, 2.62f, -0.6f ), 3.6f, 0.12f, 1.0f, 0.08f );
        for ( int i = 0; i < 17; ++i )
            box( enamel, Color{ 132, 78, 52, 255 }, place( -3.5f + i * 0.4f, 1.25f, 0.27f ), 0.045f, 1.1f, 0.02f );
        for ( float x : { -2.6f, -1.1f, 1.7f } )
        {
            box( metal, Char, place( x, 1.6f, 0.3f ), 0.55f, 0.45f, 0.02f );
            glow( x, 1.6f, 0.33f, { 0.48f, 0.38f, 0.006f }, Lamp );
            box( enamel, Char, place( x - 0.14f, 1.45f, 0.345f ), 0.1f, 0.18f, 0.004f );
            ball( enamel, Char, x - 0.14f, 1.7f, 0.345f, { 0.09f, 0.1f, 0.006f } );
            box( metal, Deep, place( x, 1.6f, 0.35f ), 0.012f, 0.44f, 0.008f );
        }
        box( enamel, Teal, place( 0.35f, 0.95f, 0.3f ), 0.45f, 0.95f, 0.03f );
        drum( metal, Cream, 0.35f, 1.45f, 0.35f, 0.16f, 0.02f, 0.0f, 16 );
        glow( 0.35f, 1.45f, 0.37f, { 0.09f, 0.09f, 0.006f }, Lamp );
        cyl( metal, Char, -2.9f, 2.6f, -0.8f, 0.16f, 0.9f, 12 );
        lathe( metal, Steel6, -2.9f, 3.5f, -0.8f, { { 0.3f, 0.0f }, { 0.0f, 0.18f } }, 14 );
        // The hook block, hanging in from the side.
        pipe( metal, Char, { { 4.9f, 4.6f, 0.2f }, { 3.6f, 3.3f, 0.35f } }, 0.07f );
        soft( enamel, Yellow7, place( 3.55f, 2.85f, 0.4f, 0.0f ), 0.5f, 0.55f, 0.32f, 0.14f );
        for ( int i = 0; i < 4; ++i )
            box( enamel, Char, by( place( 3.55f, 2.85f, 0.735f ), -0.3f + i * 0.2f, 0.0f, 0.0f, 0.6f ), 0.04f, 0.4f,
                 0.006f );
        hoop( metal, Steel6, 3.55f, 1.85f, 0.4f, 0.38f, PI * 0.7f, PI * 2.2f, 0.12f );
        arc( enamel, Red7, 3.55f, 0.02f, 0.4f, 1.0f, 0.0f, 2.0f * PI, 0.035f );
        box( metal, Deep, place( 4.9f, 2.3f, -0.8f ), 0.14f, 2.3f, 0.14f );
        glow( 4.9f, 4.7f, -0.8f, { 0.12f, 0.12f, 0.12f }, Stop );
        light( 3.5f, 2.6f, 1.6f, "red", 4.2f, 4.5f );
        for ( float x : { -2.2f, 0.4f, 1.9f } ) light( x, 1.6f, 1.1f, "amber", 2.4f, 3.4f );
        flood( -4.7f, 0.3f, 3.0f, "cold", 3.0f );
        for ( int i = 0; i <= 8; ++i ) block( -3.5f + i * 0.82f, -0.6f, 0.95f );
        block( 4.9f, -0.8f, 0.3f );
    }
    else if ( name == "th_rail" )
    {
        // The crane rail where the Grete broke loose: two heavy rails on their sleepers, one bent up into the air, the
        // torn-off bogie on its side, the buffer block flattened, red warning lamps.
        for ( int i = 0; i < 14; ++i ) box( metal, Deep, place( -4.6f + i * 0.71f, 0.05f, 0.0f ), 0.16f, 0.05f, 1.2f );
        box( metal, Steel6, place( 0.0f, 0.2f, -0.8f ), 4.9f, 0.1f, 0.09f );
        box( metal, Steel6, place( -2.4f, 0.2f, 0.8f ), 2.5f, 0.1f, 0.09f );
        pipe( metal, Steel6,
              { { 0.1f, 0.22f, 0.8f }, { 1.6f, 0.45f, 0.95f }, { 2.7f, 1.35f, 1.15f }, { 3.3f, 2.5f, 1.2f } }, 0.11f );
        {
            const Matrix m = place( 1.9f, 0.95f, -0.1f, 0.3f );
            soft( enamel, Yellow7, by( m, 0.0f, 0.0f, 0.0f, 0.42f ), 1.45f, 0.45f, 0.6f, 0.1f );
            for ( float s : { -0.9f, 0.9f } )
            {
                drum( metal, Char, 1.9f + s * 0.9f, 0.62f + s * 0.45f, 0.68f, 0.55f, 0.22f, 0.3f, 24 );
                drum( metal, Steel6, 1.9f + s * 0.9f, 0.62f + s * 0.45f, 0.85f, 0.2f, 0.06f, 0.3f, 14 );
            }
            for ( int i = 0; i < 6; ++i )
                box( enamel, Char, by( by( m, 0.0f, 0.0f, 0.0f, 0.42f ), -1.1f + i * 0.44f, 0.0f, 0.615f, 0.6f ), 0.08f,
                     0.4f, 0.006f );
        }
        for ( float z : { -0.8f, 0.8f } )
        {
            soft( enamel, Red7, place( -4.6f, 0.55f, z ), 0.3f, 0.3f, 0.28f, 0.06f );
            drum( metal, Char, -4.22f, 0.55f, z, 0.18f, 0.12f, PI * 0.5f, 16 );
        }
        for ( int i = 0; i < 16; ++i )
            box( metal, i % 2 ? Deep : Steel6,
                 place( 0.2f + 2.4f * rnd( i ), 0.06f, 1.3f + 0.6f * rnd( i + 30 ), rnd( i + 60 ) * 3.0f ), 0.14f,
                 0.04f, 0.05f );
        for ( int i = 0; i < 16; ++i )
            glow( 0.0f + 1.0f * rnd( i ), 0.15f + 0.8f * rnd( i + 20 ) * rnd( i + 50 ), 0.55f + 0.5f * rnd( i + 40 ),
                  { 0.02f, 0.02f, 0.02f }, Spark );
        for ( float x : { -3.6f, 0.0f, 3.9f } )
        {
            cyl( metal, Char, x, 0.0f, -1.45f, 0.06f, 1.2f, 8 );
            ball( enamel, Red7, x, 1.3f, -1.45f, { 0.16f, 0.14f, 0.16f } );
            glow( x, 1.3f, -1.45f, { 0.11f, 0.1f, 0.11f }, Stop );
            light( x, 1.5f, -0.9f, "red", 2.6f, 3.8f );
        }
        flood( -4.6f, -1.5f, 3.3f, "cold", 3.6f );
        flood( 4.8f, -1.4f, 3.3f, "amber", 3.2f );
        light( 0.5f, 1.2f, 1.2f, "fire", 3.6f, 3.6f );
        for ( float x : { 0.9f, 1.9f, 2.9f } ) block( x, 0.1f, 0.85f );
        for ( float z : { -0.8f, 0.8f } ) block( -4.6f, z, 0.45f );
    }
    else if ( name == "th_song" )
    {
        // The break corner where the song is sung: a fat steel stove with a red mouth, benches about it, the kettle,
        // the pencilled sheet on its stand, a squeeze-box left on a crate.
        cyl( metal, Char, 0.0f, 0.0f, -0.2f, 0.62f, 0.12f, 24 );
        cyl( enamel, Deep, 0.0f, 0.12f, -0.2f, 0.48f, 1.15f, 24 );
        for ( float y : { 0.3f, 1.05f } ) cyl( metal, Steel6, 0.0f, y, -0.2f, 0.51f, 0.07f, 24 );
        box( metal, Char, place( 0.0f, 0.62f, 0.28f ), 0.24f, 0.2f, 0.02f );
        glow( 0.0f, 0.62f, 0.31f, { 0.19f, 0.14f, 0.006f }, Hot );
        for ( float y : { 0.55f, 0.65f, 0.75f } ) box( metal, Char, place( 0.0f, y, 0.325f ), 0.2f, 0.012f, 0.006f );
        cyl( metal, Char, 0.0f, 1.27f, -0.2f, 0.16f, 1.9f, 12 );
        lathe( enamel, Red7, 0.2f, 1.27f, -0.05f,
               { { 0.0f, 0.0f }, { 0.16f, 0.01f }, { 0.18f, 0.16f }, { 0.08f, 0.26f }, { 0.0f, 0.27f } }, 16 );
        for ( float x : { -2.5f, 2.5f } )
        {
            soft( metal, Steel6, place( x, 0.45f, 0.2f, x < 0 ? 0.5f : -0.5f ), 1.1f, 0.06f, 0.3f, 0.03f );
            soft( cloth, Leather, place( x, 0.55f, 0.2f, x < 0 ? 0.5f : -0.5f ), 1.0f, 0.05f, 0.24f, 0.04f );
            for ( float s : { -0.8f, 0.8f } )
                cyl( metal, Char, x + s * 0.88f, 0.0f, 0.2f - s * ( x < 0 ? 0.48f : -0.48f ), 0.06f, 0.42f, 8 );
            block( x - 0.55f, 0.25f, 0.45f );
            block( x + 0.55f, 0.25f, 0.45f );
        }
        someone( cloth, Orange7, Color{ 200, 158, 128, 255 }, -2.3f, 0.55f, 0.2f, 0.9f, true );
        someone( cloth, Teal, Color{ 200, 158, 128, 255 }, 2.2f, 0.55f, 0.2f, -0.9f, true );
        // The sheet on its stand, the squeeze-box.
        cyl( metal, Steel6, -1.1f, 0.0f, 1.4f, 0.03f, 1.0f, 8 );
        box( enamel, Cream, place( -1.1f, 1.18f, 1.4f, 0.0f, -0.5f ), 0.42f, 0.3f, 0.012f );
        show( "display_th_song", place( -1.1f, 1.18f, 1.4f, 0.0f, -0.5f ), 0.0f, 0.38f, 0.27f, 0.02f, false );
        soft( enamel, Green7, place( 1.3f, 0.3f, 1.3f ), 0.4f, 0.3f, 0.3f, 0.03f );
        for ( int i = 0; i < 7; ++i )
            box( cloth, i % 2 ? Char : Red7, place( 1.1f + i * 0.07f, 0.78f, 1.3f ), 0.034f, 0.18f - 0.01f * ( i % 2 ),
                 0.2f );
        for ( float x : { 1.03f, 1.61f } ) box( enamel, Red7, place( x, 0.78f, 1.3f ), 0.05f, 0.19f, 0.21f );
        // A locker wall behind.
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -3.6f + i * 0.9f;
            if ( i == 4 ) continue;
            soft( enamel, i % 2 ? Teal : Blue7, place( x, 1.05f, -1.35f ), 0.42f, 1.05f, 0.25f, 0.04f );
            for ( int k = 0; k < 3; ++k )
                box( metal, Char, place( x, 1.7f - k * 0.08f, -1.09f ), 0.2f, 0.012f, 0.006f );
        }
        for ( float x : { -2.2f, 2.2f } )
        {
            box( metal, Char, place( x, 2.55f, -1.2f ), 0.4f, 0.07f, 0.12f );
            glow( x, 2.45f, -1.15f, { 0.32f, 0.015f, 0.08f }, Lamp );
            light( x, 2.2f, -0.4f, "soft", 2.4f, 3.8f );
        }
        light( 0.0f, 0.9f, 0.9f, "fire", 4.8f, 4.6f );
        block( 0.0f, -0.2f, 0.65f );
        for ( int i = 0; i <= 8; ++i ) block( -3.6f + i * 0.9f, -1.35f, 0.45f );
    }
    else if ( name == "th_foot" )
    {
        // The foot the Grete tore herself from: a ring of bolts as broad as a room, the sheared stumps of her four legs,
        // cables snapped and curled back, the warning mast still turning.
        cyl( metal, Deep, 0.0f, 0.0f, 0.0f, 2.7f, 0.16f, 40 );
        arc( enamel, Yellow7, 0.0f, 0.19f, 0.0f, 2.5f, 0.0f, 2.0f * PI, 0.09f );
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f;
            cyl( metal, Steel6, 2.1f * cosf( a ), 0.16f, 2.1f * sinf( a ), 0.13f, 0.18f, 6 );
        }
        for ( float x : { -1.2f, 1.2f } )
            for ( float z : { -0.9f, 0.9f } )
            {
                const float h = 0.9f + 1.5f * rnd( (unsigned)( x * 3 + z * 7 + 20 ) );
                soft( enamel, Yellow7, place( x, h * 0.5f, z ), 0.32f, h * 0.5f, 0.32f, 0.04f );
                for ( int k = 0; k < 7; ++k )
                    box( metal, k % 2 ? Char : Steel6,
                         by( place( x, h, z ), -0.27f + k * 0.09f, 0.1f * rnd( k + 9 ), 0.0f,
                             ( rnd( k ) - 0.5f ) * 0.9f ),
                         0.035f, 0.1f + 0.2f * rnd( k + (unsigned)( x + 5 ) ), 0.3f );
                block( x, z, 0.45f );
            }
        for ( int k = 0; k < 5; ++k )
        {
            const float a = k * 1.25f + 0.4f;
            pipe( metal, Char,
                  { { 0.0f, 0.2f, 0.0f },
                    { 2.0f * cosf( a ), 0.25f, 2.0f * sinf( a ) },
                    { 3.4f * cosf( a ), 0.6f + 1.2f * rnd( k ), 2.4f * sinf( a ) },
                    { 3.0f * cosf( a + 0.5f ), 1.6f + 0.8f * rnd( k + 3 ), 2.0f * sinf( a + 0.5f ) } },
                  0.09f );
        }
        box( metal, Deep, place( -4.7f, 2.0f, -1.0f ), 0.2f, 2.0f, 0.2f );
        box( metal, Deep, place( 4.7f, 2.0f, -1.0f ), 0.2f, 2.0f, 0.2f );
        for ( float x : { -4.7f, 4.7f } )
        {
            ball( metal, Orange7, x, 4.25f, -1.0f, { 0.24f, 0.2f, 0.24f } );
            glow( x, 4.25f, -1.0f, { 0.16f, 0.14f, 0.16f }, Hot );
            light( x * 0.8f, 3.6f, 0.2f, "fire", 4.0f, 6.0f );
            block( x, -1.0f, 0.35f );
        }
        for ( int i = 0; i < 30; ++i )
            glow( ( rnd( i ) - 0.5f ) * 3.6f, 0.2f + 1.6f * rnd( i + 40 ) * rnd( i + 80 ),
                  ( rnd( i + 120 ) - 0.5f ) * 2.6f, { 0.022f, 0.022f, 0.022f }, Spark );
        flood( -3.6f, -2.0f, 3.4f, "cold", 4.2f );
        flood( 3.6f, -2.0f, 3.4f, "cold", 4.2f );
        light( 0.0f, 2.6f, 1.8f, "white", 4.0f, 6.0f );
    }
    // Small things of the night shift.
    else if ( name == "th_sacks" )
    {
        for ( int i = 0; i < 4; ++i )
            sack( -0.55f + ( i % 3 ) * 0.55f, 0.4f + 0.1f * ( i / 3 ), ( i / 3 ) * 0.4f, v + i );
        block( 0.0f, 0.4f, 0.7f );
    }
    else if ( name == "th_barrels" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.55f + i * 0.55f;
            const Color k = ( i + v ) % 3 == 0 ? Blue7 : ( i + v ) % 3 == 1 ? Red7 : Green7;
            cyl( enamel, k, x, 0.0f, 0.4f + 0.12f * ( i % 2 ), 0.26f, 0.85f, 16 );
            for ( float y : { 0.2f, 0.62f } ) cyl( metal, Steel6, x, y, 0.4f + 0.12f * ( i % 2 ), 0.28f, 0.045f, 16 );
        }
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "th_truck" )
    {
        box( metal, Steel6, place( 0.0f, 0.2f, 0.45f ), 0.7f, 0.05f, 0.38f );
        pipe( metal, Steel6, { { 0.7f, 0.2f, 0.45f }, { 0.95f, 1.05f, 0.45f } }, 0.04f );
        for ( float x : { -0.55f, 0.55f } ) drum( metal, Char, x, 0.12f, 0.78f, 0.12f, 0.06f, 0.0f, 12 );
        for ( int i = 0; i < 3; ++i )
            soft( enamel, i % 2 ? Cream : Teal,
                  place( -0.3f + ( i % 2 ) * 0.55f, 0.45f + ( i / 2 ) * 0.42f, 0.45f, ( rnd( v + i ) - 0.5f ) * 0.3f ),
                  0.26f, 0.2f, 0.3f, 0.03f );
        block( 0.0f, 0.45f, 0.7f );
    }
    else if ( name == "th_coil" )
    {
        for ( int k = 0; k < 3; ++k )
            arc( cloth, Rope, -0.35f, 0.07f + k * 0.09f, 0.55f, 0.42f - k * 0.03f, 0.0f, 2.0f * PI, 0.055f );
        hoop( metal, Steel6, 0.55f, 0.4f, 0.45f, 0.24f, PI * 0.7f, PI * 2.2f, 0.08f );
        box( metal, Char, place( 0.55f, 0.72f, 0.45f ), 0.1f, 0.14f, 0.08f );
        block( -0.35f, 0.55f, 0.45f );
    }
    else if ( name == "th_cone" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.55f + i * 0.55f, z = 0.35f + 0.3f * rnd( v + i );
            box( metal, Char, place( x, 0.025f, z ), 0.18f, 0.025f, 0.18f );
            lathe( enamel, Orange7, x, 0.05f, z, { { 0.14f, 0.0f }, { 0.03f, 0.55f }, { 0.0f, 0.56f } }, 14 );
            cyl( enamel, Cream, x, 0.25f, z, 0.092f, 0.09f, 14 );
        }
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

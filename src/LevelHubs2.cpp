/**
 * @file LevelHubs2.cpp
 * @brief   What this part's places between the missions and its three beginnings are known by (sets/hubs2.txt): the
 *          bridge, the mess and the galley of the Anna Brock, the ring line's halt and the test office's front at Sund,
 *          the speaker's table and the wall of evidence of the Hansetag, the bunks and the piano of the Gesine Hartmann,
 *          the arm of clamp nine; the pub's cask tables and the round bench under the ring line's hoop at Sund.
 * @details Built with a piece's frame (LevelPieces.h), in the colours of Sund's houses (LevelSundKit.h). What the old ship
 *          Unzu, the bar of the Seam's people and Kiri's workshop have been known by since part 1 is in LevelHub.cpp.
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::hubs2( const std::string &name, unsigned v )
{
    using namespace sund;
    const Color   Mugs[6] = { Wine, Jade, Signal, Blue, Cream, Copper };
    const Color   Skin[3] = { { 196, 150, 120, 255 }, { 120, 84, 62, 255 }, { 170, 126, 96, 255 } };
    const Vector4 Lamp = { 4.6f, 3.0f, 1.4f, 0.0f }, Pale = { 2.6f, 2.8f, 2.6f, 0.0f }, Ember = { 5.0f, 1.5f, 0.3f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    m_painted = true;

    if ( name == "hz_helm" )
    {
        // The Anna Brock's bridge: five narrow panes over one desk, two worn seats; in the right one, belted in like a
        // passenger, the case LOTSE flies the ship from.
        for ( int i = 0; i < 5; ++i )
        {
            const float  a = ( i - 2 ) * 0.2f, x = ( i - 2 ) * 1.32f, z = 0.18f + 0.22f * fabsf( (float)( i - 2 ) );
            const Matrix m = place( x, 2.0f, z, -a );
            soft( enamel, JadeDark, m, 0.68f, 0.72f, 0.08f, 0.05f );
            box( enamel, { 8, 12, 26, 255 }, by( m, 0.0f, 0.0f, 0.075f ), 0.58f, 0.6f, 0.02f );
            for ( int j = 0; j < 9; ++j )
            {
                const Vector3 q = Vector3Transform( { 1.1f * rnd( i * 9 + j ) - 0.55f, 1.1f * rnd( i * 9 + j + 50 ) - 0.55f, 0.1f }, m );
                const float   s = 0.008f + 0.012f * rnd( i + j * 7 );
                m_kit.m_glows.push_back( { q, { s, s, s }, j % 4 ? Vector4{ 2.6f, 2.8f, 3.4f, 0.0f } : Vector4{ 4.0f, 2.6f, 1.2f, 0.0f } } );
            }
            for ( float y : { -0.66f, 0.66f } ) box( metal, Brass, by( m, 0.0f, y, 0.09f ), 0.66f, 0.02f, 0.015f );
        }
        soft( enamel, Jade, place( 0.0f, 0.5f, 0.95f ), 2.9f, 0.45f, 0.34f, 0.08f );
        box( enamel, Night, place( 0.0f, 0.99f, 1.05f, 0.0f, 0.3f ), 2.8f, 0.03f, 0.34f );
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -2.4f + i * 0.8f;
            if ( i % 3 == 1 )
                show( "display_" + board( i + v ), place( x, 1.03f, 1.05f, 0.0f, 0.3f ), 0.0f, 0.34f, 0.24f, 0.012f, true );
            else
                for ( int j = 0; j < 5; ++j ) glow( x - 0.24f + j * 0.12f, 1.04f, 1.08f, { 0.03f, 0.012f, 0.03f }, j == i % 5 ? Red : j % 2 ? Green : Amber );
        }
        // The thrust levers, and the wheel some grandmother wanted to keep.
        for ( float x : { -0.16f, 0.0f, 0.16f } )
        {
            pipe( metal, Brass, { { x, 1.02f, 1.1f }, { x, 1.22f, 1.22f } }, 0.018f );
            ball( enamel, Wine, x, 1.24f, 1.23f, { 0.045f, 0.045f, 0.045f } );
        }
        for ( float x : { -1.25f, 1.25f } ) seat( x, 0.0f, 2.1f, 0.0f, 0.95f );
        soft( enamel, Cream, place( 1.25f, 0.82f, 2.0f ), 0.26f, 0.2f, 0.2f, 0.04f );
        for ( float x : { 1.12f, 1.38f } ) box( cloth, Night, place( x, 0.83f, 2.0f ), 0.03f, 0.21f, 0.215f );
        glow( 1.25f, 0.9f, 1.78f, { 0.09f, 0.05f, 0.012f }, Lamp );
        pipe( metal, Rubber, { { 1.45f, 0.75f, 1.9f }, { 1.7f, 0.45f, 1.7f }, { 1.6f, 0.6f, 1.3f } }, 0.03f );
        light( 1.25f, 1.3f, 1.6f, "amber", 1.6f, 2.8f );
        light( 0.0f, 2.2f, 1.5f, "cold", 2.4f, 5.0f );
        for ( float x : { -2.4f, -1.2f, 0.0f, 1.2f, 2.4f } ) block( x, 0.9f, 0.65f );
        for ( float x : { -1.25f, 1.25f } ) block( x, 2.15f, 0.42f );
    }
    else if ( name == "hz_mess" )
    {
        // A table for four and seats for nine: no two of a kind, no two mugs of one colour, elbow to elbow.
        cyl( enamel, Wine, 0.0f, 0.74f, 0.0f, 0.95f, 0.06f, 34 );
        arc( metal, Brass, 0.0f, 0.77f, 0.0f, 0.95f, 0.0f, 2.0f * PI, 0.028f );
        cyl( metal, Slate, 0.0f, 0.0f, 0.0f, 0.09f, 0.74f, 12 );
        cyl( metal, Slate, 0.0f, 0.0f, 0.0f, 0.42f, 0.05f, 24 );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = i * 2.0f * PI / 9 + 0.15f, x = 1.42f * cosf( a ), z = 1.42f * sinf( a );
            if ( i % 3 == 0 )
            {
                cyl( metal, Slate, x, 0.0f, z, 0.03f, 0.44f, 8 );
                cyl( cloth, Mugs[( i + v ) % 6], x, 0.44f, z, 0.2f, 0.07f, 18 );
                cyl( metal, Slate, x, 0.0f, z, 0.17f, 0.025f, 14 );
            }
            else if ( i % 3 == 1 )
            {
                soft( enamel, Mugs[( i + v ) % 6], place( x, 0.22f, z, -a ), 0.2f, 0.22f, 0.2f, 0.03f );
                soft( cloth, Canvas, place( x, 0.46f, z, -a ), 0.19f, 0.025f, 0.19f, 0.02f );
            }
            else
            {
                const Matrix m = place( x, 0.0f, z, -a + PI * 0.5f );
                for ( float sx : { -0.17f, 0.17f } )
                    for ( float sz : { -0.17f, 0.17f } ) box( metal, Brass, by( m, sx, 0.22f, sz ), 0.018f, 0.22f, 0.018f );
                soft( cloth, Jade, by( m, 0.0f, 0.46f, 0.0f ), 0.21f, 0.035f, 0.2f, 0.02f );
                soft( cloth, Jade, by( m, 0.0f, 0.78f, 0.19f ), 0.2f, 0.16f, 0.025f, 0.02f );
            }
            lathe( enamel, Mugs[( i * 5 + v ) % 6], 0.68f * cosf( a ), 0.77f, 0.68f * sinf( a ),
                   { { 0.0f, 0.0f }, { 0.045f, 0.0f }, { 0.05f, 0.11f }, { 0.04f, 0.11f }, { 0.035f, 0.02f } }, 12 );
            block( x, z, 0.24f );
        }
        // The pot everyone waits for, the cards nobody put away.
        lathe( metal, Steel, 0.0f, 0.77f, 0.0f, { { 0.0f, 0.0f }, { 0.22f, 0.0f }, { 0.24f, 0.2f }, { 0.22f, 0.22f }, { 0.05f, 0.27f }, { 0.0f, 0.3f } }, 24 );
        for ( int i = 0; i < 5; ++i ) box( cloth, White, place( 0.36f + 0.05f * i, 0.775f, -0.3f + 0.04f * i, 0.3f * i ), 0.035f, 0.003f, 0.05f );
        pipe( metal, Rubber, { { 0.0f, 3.1f, 0.0f }, { 0.0f, 2.0f, 0.0f } }, 0.014f );
        lathe( enamel, JadeDark, 0.0f, 1.78f, 0.0f, { { 0.36f, 0.0f }, { 0.37f, 0.02f }, { 0.12f, 0.22f }, { 0.04f, 0.26f } }, 26 );
        glow( 0.0f, 1.77f, 0.0f, { 0.15f, 0.02f, 0.15f }, Lamp );
        light( 0.0f, 1.6f, 0.0f, "soft", 4.2f, 5.0f );
        block( 0.0f, 0.0f, 0.95f );
    }
    else if ( name == "hz_galley" )
    {
        // Hedda's galley: a ship's range with three pots on, pans on a rail, forty jars and no label on any of them.
        soft( enamel, Cream, place( 0.0f, 0.45f, 0.5f ), 1.7f, 0.45f, 0.4f, 0.05f );
        box( metal, Night, place( 0.0f, 0.93f, 0.5f ), 1.72f, 0.03f, 0.42f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -1.2f + i * 0.62f, r = i == 1 ? 0.27f : 0.22f, h = i == 1 ? 0.42f : 0.28f;
            glow( x, 0.965f, 0.5f, { r * 0.9f, 0.008f, r * 0.9f }, Ember );
            lathe( enamel, Mugs[( i * 2 + v ) % 6], x, 0.98f, 0.5f, { { 0.0f, 0.0f }, { r, 0.0f }, { r, h }, { r + 0.02f, h }, { r - 0.02f, h - 0.03f }, { 0.0f, h - 0.06f } }, 24 );
            for ( float s : { -1.0f, 1.0f } ) box( metal, Brass, place( x + s * ( r + 0.04f ), 0.98f + h * 0.75f, 0.5f ), 0.05f, 0.02f, 0.05f );
            box( metal, Slate, place( x, 0.5f, 0.905f ), 0.25f, 0.26f, 0.015f );
            rod( metal, Brass, x, 0.7f, 0.94f, 0.018f, 0.36f, 8 );
        }
        glow( -0.58f, 0.45f, 0.925f, { 0.15f, 0.1f, 0.006f }, Ember );
        // The board of dough, the knife.
        soft( enamel, White, place( 1.05f, 0.985f, 0.55f ), 0.42f, 0.02f, 0.26f, 0.015f );
        ball( cloth, { 226, 208, 172, 255 }, 0.98f, 1.05f, 0.55f, { 0.2f, 0.09f, 0.16f }, 0.05f );
        box( metal, Steel, place( 1.33f, 1.01f, 0.55f, 0.3f ), 0.02f, 0.006f, 0.17f );
        for ( float y : { 1.65f, 1.98f } )
        {
            box( enamel, Jade, place( 0.55f, y - 0.03f, 0.16f ), 1.1f, 0.022f, 0.14f );
            for ( int i = 0; i < 13; ++i )
                cyl( enamel, i % 4 == 1 ? Copper : i % 4 == 2 ? Signal : i % 4 == 3 ? Crimson : Canvas, -0.45f + i * 0.165f, y, 0.16f, 0.055f, 0.13f + 0.06f * rnd( i ), 10 );
        }
        rod( metal, Brass, -1.0f, 2.2f, 0.4f, 0.022f, 1.5f, 8 );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.6f + i * 0.4f;
            pipe( metal, Night, { { x, 2.2f, 0.4f }, { x, 1.9f, 0.4f } }, 0.014f );
            drum( metal, i % 2 ? Copper : Night, x, 1.72f, 0.37f, 0.15f + 0.02f * ( i % 3 ), 0.05f, 0.0f, 20 );
        }
        soft( enamel, Cream, place( -0.6f, 2.75f, 0.45f ), 0.9f, 0.2f, 0.4f, 0.1f );
        light( -0.6f, 1.7f, 1.1f, "fire", 1.6f, 3.2f );
        light( 0.8f, 2.3f, 1.1f, "soft", 3.0f, 4.2f );
        for ( float x : { -1.3f, -0.4f, 0.5f, 1.4f } ) block( x, 0.5f, 0.5f );
    }
    else if ( name == "hz_hammocks" )
    {
        // Four hammocks between two posts, one of them somebody's: a sleeve hangs out.
        for ( float x : { -1.75f, 1.75f } )
        {
            box( metal, Slate, place( x, 1.25f, 0.6f ), 0.05f, 1.25f, 0.05f );
            box( metal, Slate, place( x, 2.45f, 0.35f ), 0.04f, 0.04f, 0.3f );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float y = i % 2 ? 1.72f : 0.72f, z = i < 2 ? 0.42f : 1.05f;
            for ( int j = 0; j < 9; ++j )
            {
                const float t = ( j - 4 ) / 4.0f, sag = 0.26f * ( 1.0f - t * t );
                soft( cloth, Mugs[( i * 2 + v + 1 ) % 6], place( t * 1.2f, y - sag, z, 0.0f, 0.0f ), 0.17f, 0.03f, 0.26f * ( 1.1f - 0.5f * t * t ), 0.02f );
            }
            for ( float s : { -1.0f, 1.0f } ) pipe( metal, Rope, { { s * 1.3f, y - 0.02f, z }, { s * 1.75f, y + 0.18f, 0.6f } }, 0.012f );
        }
        soft( cloth, Canvas, place( 0.1f, 1.6f, 1.05f, 0.1f ), 0.62f, 0.1f, 0.19f, 0.08f );
        ball( cloth, { 74, 54, 42, 255 }, -0.68f, 1.64f, 1.05f, { 0.13f, 0.11f, 0.12f } );
        pipe( cloth, Canvas, { { 0.15f, 1.55f, 1.25f }, { 0.2f, 1.3f, 1.33f }, { 0.18f, 1.1f, 1.33f } }, 0.045f );
        soft( enamel, JadeDark, place( -0.9f, 0.16f, 0.5f, 0.1f ), 0.36f, 0.16f, 0.22f, 0.03f );
        light( 0.0f, 2.3f, 1.2f, "soft", 2.4f, 4.0f );
        for ( float x : { -1.4f, -0.5f, 0.5f, 1.4f } ) block( x, 0.65f, 0.6f );
    }
    else if ( name == "hz_ringline" )
    {
        // The ring line: a gondola on its rail under the ceiling, its door open, the platform's brass edge, the dial of
        // the fourteen halts.
        girder( metal, Slate, 0.0f, 3.35f, 0.0f, 4.0f, 0.16f, 0.14f );
        for ( float x : { -3.7f, 3.7f } )
        {
            soft( enamel, JadeDark, place( x, 1.7f, -0.05f ), 0.18f, 1.7f, 0.18f, 0.06f );
            box( metal, Brass, place( x, 0.12f, -0.05f ), 0.24f, 0.12f, 0.24f );
        }
        for ( float x : { -1.5f, 1.5f } )
        {
            pipe( metal, Slate, { { x, 2.75f, 0.0f }, { x * 0.93f, 3.15f, 0.0f } }, 0.07f );
            for ( float s : { -0.2f, 0.2f } ) drum( metal, Brass, x * 0.93f + s, 3.27f, 0.17f, 0.11f, 0.06f, 0.0f, 16 );
        }
        soft( enamel, Wine, place( 0.0f, 0.86f, 0.0f ), 2.7f, 0.46f, 0.78f, 0.22f );
        soft( enamel, Cream, place( 0.0f, 1.95f, 0.0f ), 2.6f, 0.72f, 0.74f, 0.18f );
        soft( enamel, Wine, place( 0.0f, 2.68f, 0.0f ), 2.5f, 0.12f, 0.66f, 0.1f );
        box( metal, Brass, place( 0.0f, 1.32f, 0.02f ), 2.71f, 0.03f, 0.79f );
        for ( float x : { -2.0f, -1.2f, 1.2f, 2.0f } )
        {
            soft( enamel, Night, place( x, 1.95f, 0.735f ), 0.32f, 0.4f, 0.02f, 0.015f );
            glow( x, 1.95f, 0.757f, { 0.27f, 0.35f, 0.006f }, { 2.0f, 1.4f, 0.7f, 0.0f } );
        }
        // The open door: a lit bench inside.
        box( enamel, Night, place( 0.0f, 1.5f, 0.76f ), 0.6f, 1.02f, 0.03f );
        glow( 0.0f, 2.3f, 0.8f, { 0.45f, 0.03f, 0.01f }, Lamp );
        box( cloth, Jade, place( 0.0f, 0.98f, 0.8f ), 0.5f, 0.05f, 0.02f );
        box( cloth, Jade, place( 0.0f, 1.32f, 0.795f ), 0.5f, 0.2f, 0.015f );
        for ( float x : { -0.62f, 0.62f } ) box( metal, Brass, place( x, 1.5f, 0.8f ), 0.03f, 1.05f, 0.03f );
        box( metal, Brass, place( 0.0f, 0.035f, 1.12f ), 3.4f, 0.035f, 0.05f );
        box( metal, Slate, place( 0.0f, 0.02f, 0.95f ), 3.4f, 0.02f, 0.2f );
        // The dial.
        cyl( metal, Brass, 3.1f, 0.0f, 1.2f, 0.045f, 1.75f, 10 );
        drum( enamel, Cream, 3.1f, 2.05f, 1.2f, 0.4f, 0.07f, 0.0f, 30 );
        for ( int i = 0; i < 14; ++i )
            glow( 3.1f + 0.3f * cosf( i * PI / 7 ), 2.05f + 0.3f * sinf( i * PI / 7 ), 1.285f, { 0.022f, 0.022f, 0.006f }, i == 3 ? Ember : Vector4{ 0.5f, 0.45f, 0.3f, 0.0f } );
        box( metal, Wine, by( place( 3.1f, 2.05f, 1.285f ), 0.0f, 0.0f, 0.0f, 0.9f ), 0.014f, 0.24f, 0.008f );
        light( 0.0f, 2.0f, 1.7f, "soft", 4.2f, 5.6f );
        light( 3.1f, 2.4f, 1.7f, "white", 1.4f, 2.6f );
        for ( int i = 0; i < 7; ++i ) block( -2.4f + i * 0.8f, 0.1f, 0.85f );
        for ( float x : { -3.7f, 3.7f } ) block( x, 0.0f, 0.35f );
        block( 3.1f, 1.2f, 0.2f );
    }
    else if ( name == "hz_office" )
    {
        // The front of the test office: a tall clock over double doors, both leaves shut; two lamps, the ropes for a queue.
        soft( enamel, Cream, place( 0.0f, 1.9f, 0.12f ), 2.9f, 1.9f, 0.14f, 0.05f );
        for ( float x : { -2.6f, -1.25f, 1.25f, 2.6f } )
        {
            soft( enamel, Jade, place( x, 1.65f, 0.34f ), 0.2f, 1.65f, 0.14f, 0.05f );
            for ( float y : { 0.14f, 3.12f } ) box( metal, Brass, place( x, y, 0.36f ), 0.25f, 0.09f, 0.18f );
        }
        soft( enamel, Jade, place( 0.0f, 3.42f, 0.34f ), 2.95f, 0.2f, 0.22f, 0.06f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Wine, place( s * 0.5f, 1.2f, 0.28f ), 0.47f, 1.2f, 0.06f, 0.03f );
            for ( float y : { 0.55f, 1.65f } ) soft( enamel, { 92, 30, 40, 255 }, place( s * 0.5f, y, 0.34f ), 0.34f, 0.4f, 0.02f, 0.02f );
            cyl( metal, Brass, s * 0.12f, 1.0f, 0.42f, 0.025f, 0.5f, 8 );
            soft( enamel, Night, place( s * 1.92f, 1.7f, 0.27f ), 0.4f, 0.75f, 0.02f, 0.02f );
            glow( s * 1.92f, 1.7f, 0.295f, { 0.35f, 0.7f, 0.006f }, { 1.1f, 1.2f, 1.1f, 0.0f } );
            box( metal, Brass, place( s * 1.92f, 1.7f, 0.31f ), 0.012f, 0.7f, 0.008f );
            ball( enamel, White, s * 1.25f, 2.75f, 0.75f, { 0.17f, 0.17f, 0.17f } );
            glow( s * 1.25f, 2.75f, 0.75f, { 0.13f, 0.13f, 0.13f }, Pale );
            light( s * 1.25f, 2.6f, 1.2f, "white", 2.6f, 4.4f );
            // The posts and their ropes.
            for ( int i = 0; i < 3; ++i )
            {
                const float z = 1.1f + i * 0.75f;
                cyl( metal, Brass, s * 0.95f, 0.0f, z, 0.16f, 0.03f, 16 );
                cyl( metal, Brass, s * 0.95f, 0.03f, z, 0.025f, 0.9f, 8 );
                ball( metal, Brass, s * 0.95f, 0.96f, z, { 0.05f, 0.05f, 0.05f } );
                if ( i < 2 ) pipe( cloth, Wine, { { s * 0.95f, 0.88f, z }, { s * 0.95f, 0.68f, z + 0.375f }, { s * 0.95f, 0.88f, z + 0.75f } }, 0.028f );
                block( s * 0.95f, z, 0.16f );
            }
        }
        drum( enamel, White, 0.0f, 2.85f, 0.32f, 0.44f, 0.08f, 0.0f, 32 );
        hoop( metal, Brass, 0.0f, 2.85f, 0.41f, 0.45f, 0.0f, 2.0f * PI, 0.035f );
        for ( int i = 0; i < 12; ++i ) box( metal, Night, by( place( 0.0f, 2.85f, 0.41f ), 0.0f, 0.0f, 0.0f, i * PI / 6 ), 0.012f, 0.012f, 0.004f );
        for ( int i = 0; i < 12; ++i ) box( metal, Night, place( 0.36f * cosf( i * PI / 6 ), 2.85f + 0.36f * sinf( i * PI / 6 ), 0.41f ), 0.018f, 0.018f, 0.005f );
        box( metal, Night, place( 0.0f, 2.97f, 0.42f ), 0.014f, 0.14f, 0.005f );
        box( metal, Night, place( 0.09f, 2.85f, 0.42f ), 0.1f, 0.014f, 0.005f );
        for ( float x : { -2.4f, -1.4f, -0.5f, 0.5f, 1.4f, 2.4f } ) block( x, 0.2f, 0.5f );
    }
    else if ( name == "hz_speaker" )
    {
        // The speaker's table: a step, a long curved table for five, the bell, the lamp that is red while one may speak.
        soft( enamel, JadeDark, place( 0.0f, 0.09f, 0.0f ), 4.4f, 0.09f, 1.55f, 0.03f );
        box( metal, Brass, place( 0.0f, 0.185f, 1.52f ), 4.4f, 0.012f, 0.04f );
        for ( int i = 0; i < 9; ++i )
        {
            const float  a = ( i - 4 ) * 0.13f, x = 5.6f * sinf( a ), z = 5.6f * cosf( a ) - 5.0f;
            const Matrix m = place( x, 0.0f, z, a );
            soft( enamel, i % 2 ? Wine : Jade, by( m, 0.0f, 0.62f, 0.0f ), 0.38f, 0.44f, 0.1f, 0.03f );
            box( metal, Brass, by( m, 0.0f, 0.62f, 0.105f ), 0.3f, 0.34f, 0.006f );
            soft( enamel, i % 2 ? Wine : Jade, by( m, 0.0f, 0.62f, 0.112f ), 0.27f, 0.31f, 0.006f, 0.006f );
            soft( enamel, Night, by( m, 0.0f, 1.09f, -0.18f ), 0.39f, 0.03f, 0.34f, 0.02f );
            block( x, z - 0.1f, 0.5f );
        }
        for ( int i = -2; i <= 2; ++i )
        {
            const float x = i * 1.42f, z = -0.55f - 0.12f * i * i;
            soft( cloth, Wine, place( x, 0.66f, z ), 0.28f, 0.06f, 0.26f, 0.04f );
            soft( cloth, Wine, place( x, 1.16f + ( i ? 0.0f : 0.2f ), z - 0.25f ), 0.28f, 0.42f + ( i ? 0.0f : 0.2f ), 0.05f, 0.04f );
            cyl( metal, Brass, x, 0.18f, z, 0.05f, 0.42f, 8 );
            box( cloth, White, place( x, 1.125f, 0.42f - 0.1f * i * i, 0.1f * i ), 0.12f, 0.006f, 0.16f );
            if ( i ) block( x, z, 0.35f );
        }
        // The bell in its bow; the microphone; the lamp.
        hoop( metal, Brass, 0.62f, 1.12f, 0.35f, 0.24f, 0.0f, PI, 0.022f );
        lathe( enamel, Brass, 0.62f, 1.13f, 0.35f, { { 0.13f, 0.0f }, { 0.1f, 0.05f }, { 0.075f, 0.14f }, { 0.0f, 0.18f } }, 20 );
        pipe( metal, Rubber, { { 0.0f, 1.12f, 0.5f }, { 0.02f, 1.35f, 0.42f }, { 0.0f, 1.45f, 0.3f } }, 0.014f );
        ball( metal, Night, 0.0f, 1.47f, 0.28f, { 0.045f, 0.045f, 0.06f } );
        cyl( metal, Brass, -0.6f, 1.12f, 0.38f, 0.05f, 0.06f, 12 );
        glow( -0.6f, 1.24f, 0.38f, { 0.04f, 0.055f, 0.04f }, Red );
        light( 0.0f, 2.7f, 1.4f, "soft", 5.2f, 6.4f );
        light( -2.8f, 2.4f, 0.9f, "soft", 2.6f, 4.4f );
        light( 2.8f, 2.4f, 0.9f, "soft", 2.6f, 4.4f );
        block( 0.0f, -0.55f, 0.35f );
    }
    else if ( name == "hz_evidence" )
    {
        // Behind the speaker: three screens as tall as two people for what is laid before the house, the fourteen flags.
        soft( enamel, JadeDark, place( 0.0f, 2.1f, 0.1f ), 7.6f, 2.1f, 0.12f, 0.05f );
        for ( float y : { 0.35f, 4.05f } ) box( metal, Brass, place( 0.0f, y, 0.24f ), 7.6f, 0.04f, 0.03f );
        const char *Shown[3] = { "display_sk_file", "display_sk_plan", "display_bt_page" };
        for ( int i = 0; i < 3; ++i )
        {
            const float x = ( i - 1 ) * 2.5f, h = i == 1 ? 1.25f : 1.0f;
            soft( enamel, Night, place( x, 2.35f, 0.32f ), 1.18f, h + 0.1f, 0.1f, 0.05f );
            show( Shown[i], place( x, 2.35f, 0.43f ), 0.0f, 1.06f, h, 0.012f, false );
            light( x, 2.3f, 1.4f, "teal", 1.6f, 3.4f );
        }
        for ( int i = 0; i < 14; ++i )
        {
            const int   k = i % 7;
            const float x = ( i < 7 ? -1.0f : 1.0f ) * ( 4.35f + ( k % 4 ) * 0.92f );
            portFlag( i, x, k < 4 ? 3.05f : 1.45f, 0.27f, 0.36f, 0.62f );
        }
        for ( float x : { -5.6f, 5.6f } ) light( x, 3.2f, 1.6f, "soft", 3.4f, 5.4f );
        for ( int i = 0; i < 10; ++i ) block( -7.0f + i * 1.55f, 0.1f, 0.6f );
    }
    else if ( name == "hz_steerage" )
    {
        // Three tiers of berths where the freight used to be: curtains, cases, somebody asleep, a child's paper bird.
        for ( float x : { -1.95f, 0.0f, 1.95f } )
            for ( float z : { 0.12f, 1.05f } ) box( metal, Slate, place( x, 1.35f, z ), 0.045f, 1.35f, 0.045f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = i % 2 ? 0.98f : -0.98f, y = 0.42f + ( i / 2 ) * 0.88f;
            box( metal, Slate, place( x, y - 0.07f, 0.58f ), 0.93f, 0.03f, 0.46f );
            soft( cloth, Canvas, place( x, y, 0.58f ), 0.9f, 0.06f, 0.43f, 0.04f );
            soft( cloth, Mugs[( i + v ) % 6], place( x + 0.25f, y + 0.07f, 0.6f ), 0.55f, 0.035f, 0.42f, 0.03f );
            soft( cloth, White, place( x - 0.68f, y + 0.09f, 0.55f ), 0.17f, 0.05f, 0.28f, 0.04f );
            const unsigned who = ( m_seed + i * 5 + v ) % 4;
            if ( who == 0 )
            {
                soft( cloth, Mugs[( i + v + 2 ) % 6], place( x + 0.2f, y + 0.18f, 0.58f ), 0.6f, 0.12f, 0.2f, 0.1f );
                ball( enamel, Skin[i % 3], x - 0.6f, y + 0.2f, 0.58f, { 0.11f, 0.11f, 0.11f } );
                ball( cloth, { 58, 44, 36, 255 }, x - 0.65f, y + 0.22f, 0.57f, { 0.11f, 0.11f, 0.12f } );
            }
            else if ( who == 1 )
            {
                soft( cloth, Mugs[( i + 3 ) % 6], place( x + 0.35f, y + 0.4f, 1.04f ), 0.5f, 0.38f, 0.02f, 0.015f );
                rod( metal, Brass, x, y + 0.79f, 1.04f, 0.014f, 1.85f, 6 );
            }
            else
                soft( enamel, who == 2 ? Copper : JadeDark, place( x + 0.5f, y + 0.2f, 0.5f, 0.2f ), 0.3f, 0.13f, 0.18f, 0.03f );
        }
        for ( int i = 0; i < 3; ++i )
            soft( enamel, Mugs[( i * 2 + v ) % 6], place( -1.5f + i * 0.72f, 0.16f + 0.04f * i, 1.38f, 0.3f * rnd( i ) ), 0.3f, 0.16f + 0.04f * i, 0.16f, 0.03f );
        pipe( metal, Rope, { { -1.95f, 2.5f, 1.08f }, { 0.0f, 2.35f, 1.08f }, { 1.95f, 2.5f, 1.08f } }, 0.01f );
        box( cloth, White, by( place( 0.5f, 2.3f, 1.08f ), 0.0f, 0.0f, 0.0f, 0.6f ), 0.09f, 0.03f, 0.003f );
        box( cloth, White, by( place( 0.62f, 2.32f, 1.08f ), 0.0f, 0.0f, 0.0f, -0.6f ), 0.09f, 0.03f, 0.003f );
        light( 0.0f, 2.2f, 1.8f, "soft", 3.0f, 4.6f );
        for ( float x : { -1.6f, -0.8f, 0.0f, 0.8f, 1.6f } ) block( x, 0.65f, 0.62f );
    }
    else if ( name == "hz_piano" )
    {
        // Lashed to the deck among the copper wire: a piano for a Mrs. E. Thal; one corner of its tarpaulin has come off.
        soft( enamel, { 44, 26, 22, 255 }, place( 0.0f, 0.72f, 0.0f ), 0.85f, 0.62f, 0.32f, 0.03f );
        soft( enamel, { 44, 26, 22, 255 }, place( 0.0f, 0.78f, 0.42f ), 0.82f, 0.05f, 0.2f, 0.02f );
        box( enamel, White, place( 0.0f, 0.84f, 0.46f ), 0.72f, 0.012f, 0.11f );
        for ( int i = 0; i < 25; ++i )
            if ( i % 7 != 2 && i % 7 != 6 ) box( enamel, Rubber, place( -0.68f + i * 0.0565f, 0.858f, 0.42f ), 0.014f, 0.01f, 0.065f );
        for ( float x : { -0.74f, 0.74f } ) box( enamel, { 44, 26, 22, 255 }, place( x, 0.4f, 0.55f ), 0.05f, 0.4f, 0.05f );
        for ( float x : { -0.7f, 0.7f } )
            for ( float z : { -0.2f, 0.5f } ) drum( metal, Brass, x, 0.05f, z, 0.05f, 0.04f, 0.0f, 10 );
        soft( cloth, Canvas, place( -0.4f, 1.36f, 0.0f, 0.0f, 0.03f ), 0.52f, 0.035f, 0.38f, 0.03f );
        soft( cloth, Canvas, place( -0.4f, 0.95f, 0.36f, 0.0f, 0.08f ), 0.52f, 0.4f, 0.02f, 0.015f );
        soft( cloth, Canvas, place( -0.92f, 0.85f, 0.02f ), 0.025f, 0.5f, 0.38f, 0.02f );
        for ( float x : { -0.45f, 0.35f } )
            pipe( cloth, Signal, { { x, 0.02f, 0.95f }, { x, 1.0f, 0.5f }, { x, 1.42f, 0.32f }, { x, 1.42f, -0.34f }, { x, 0.02f, -0.8f } }, 0.022f );
        for ( float z : { -0.8f, 0.95f } )
            for ( float x : { -0.45f, 0.35f } ) hoop( metal, Steel, x, 0.05f, z, 0.06f, 0.0f, PI, 0.014f );
        // The drums of copper wire beside it.
        for ( float x : { -1.75f, 1.75f } )
        {
            for ( float z : { -0.4f, 0.4f } ) drum( metal, Slate, x, 0.6f, z - 0.03f, 0.6f, 0.06f, 0.0f, 26 );
            drum( metal, Copper, x, 0.6f, -0.36f, 0.46f, 0.74f, 0.0f, 26 );
            block( x, 0.0f, 0.65f );
        }
        light( 0.3f, 2.4f, 1.2f, "soft", 2.8f, 4.2f );
        block( -0.4f, 0.1f, 0.6f );
        block( 0.45f, 0.1f, 0.6f );
    }
    else if ( name == "hz_seal" )
    {
        // Bulkhead four, shut on eleven people: its rim glows at one side, soot above, four bolts, a small thick window.
        soft( enamel, Signal, place( 0.0f, 1.45f, 0.08f ), 1.8f, 1.45f, 0.08f, 0.05f );
        for ( int i = 0; i < 6; ++i ) box( metal, Rubber, by( place( 0.0f, 0.22f, 0.17f ), -1.5f + i * 0.6f, 0.0f, 0.0f, 0.7f ), 0.09f, 0.22f, 0.006f );
        soft( metal, Slate, place( 0.0f, 1.55f, 0.18f ), 1.15f, 1.05f, 0.1f, 0.06f );
        for ( float x : { -0.95f, 0.95f } )
            for ( float y : { 0.8f, 2.3f } )
            {
                drum( metal, Brass, x, y, 0.28f, 0.13f, 0.1f, 0.0f, 18 );
                glow( x, y, 0.4f, { 0.035f, 0.035f, 0.01f }, Red );
            }
        drum( metal, Brass, 0.0f, 1.75f, 0.27f, 0.36f, 0.08f, 0.0f, 28 );
        for ( Vector2 q : { Vector2{ 0.26f, 0.12f }, Vector2{ 0.2f, 0.2f }, Vector2{ 0.12f, 0.26f } } ) glow( 0.0f, 1.75f, 0.35f, { q.x, q.y, 0.012f }, Ember );
        wheel( Crimson, 0.0f, 1.0f, 0.3f, 0.26f );
        soft( cloth, Rubber, place( 0.4f, 2.86f, 0.14f ), 0.9f, 0.14f, 0.05f, 0.04f );
        light( 0.0f, 1.7f, 1.0f, "fire", 3.6f, 5.0f, 0.4f );
        for ( float x : { -1.4f, -0.5f, 0.5f, 1.4f } ) block( x, 0.1f, 0.4f );
    }
    else if ( name == "hz_clamp" )
    {
        // Clamp nine's arm, folded back over the bay: a turntable, two booms of lattice, the claw that holds a ship.
        cyl( enamel, Signal, 0.0f, 0.0f, 0.0f, 1.35f, 0.5f, 34 );
        for ( int i = 0; i < 16; ++i )
            box( metal, Rubber, place( 1.36f * cosf( i * PI / 8 ), 0.25f, 1.36f * sinf( i * PI / 8 ), -i * PI / 8 + PI * 0.5f ), 0.12f, 0.24f, 0.012f );
        cyl( metal, Slate, 0.0f, 0.5f, 0.0f, 0.95f, 0.3f, 30 );
        for ( float x : { -0.55f, 0.55f } ) soft( enamel, Signal, place( x, 1.35f, 0.0f ), 0.14f, 0.75f, 0.55f, 0.08f );
        rod( metal, Steel, 0.0f, 1.75f, 0.0f, 0.22f, 1.5f, 20 );
        truss( metal, Signal, { 0.0f, 1.75f, 0.0f }, { 0.0f, 4.1f, -2.6f }, 0.3f, 0.07f );
        rod( metal, Steel, 0.0f, 4.15f, -2.65f, 0.26f, 1.1f, 20 );
        truss( metal, Signal, { 0.0f, 4.1f, -2.6f }, { 0.0f, 2.3f, -5.6f }, 0.26f, 0.06f );
        for ( float x : { -0.42f, 0.42f } )
        {
            pipe( metal, Steel, { { x, 1.1f, -0.5f }, { x, 2.9f, -1.9f } }, 0.09f );
            pipe( metal, Rubber, { { x * 1.3f, 1.2f, 0.2f }, { x * 1.6f, 2.8f, -1.0f }, { x * 1.3f, 4.2f, -2.4f }, { x * 1.2f, 3.4f, -4.2f } }, 0.045f );
        }
        // The claw: three fingers with rubber pads, open.
        ball( metal, Slate, 0.0f, 2.25f, -5.65f, { 0.42f, 0.42f, 0.42f } );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.0f * PI / 3 + PI * 0.5f, x = cosf( a ), y = sinf( a );
            pipe( metal, Signal, { { 0.3f * x, 2.25f + 0.3f * y, -5.7f }, { 1.15f * x, 2.25f + 1.05f * y, -6.1f }, { 1.05f * x, 2.25f + 0.95f * y, -7.0f } }, 0.15f );
            soft( enamel, Rubber, place( 0.92f * x, 2.25f + 0.82f * y, -7.0f ), 0.22f, 0.22f, 0.3f, 0.06f );
        }
        glow( 0.0f, 4.5f, -2.65f, { 0.09f, 0.09f, 0.09f }, Ember );
        light( 0.0f, 4.3f, -2.4f, "fire", 3.0f, 6.0f, 0.5f );
        light( 0.0f, 2.6f, 1.6f, "key", 3.4f, 5.6f );
        block( 0.0f, 0.0f, 1.4f );
    }
    else if ( name == "hz_stamm" )
    {
        // A table of the pub: the lid of a cask on the cask, four stools round it, mugs, a hand of cards somebody has just
        // put down, a lamp under a sheet-metal hat.
        lathe( enamel, Copper, 0.0f, 0.0f, 0.0f, { { 0.34f, 0.0f }, { 0.42f, 0.22f }, { 0.44f, 0.42f }, { 0.41f, 0.62f }, { 0.34f, 0.84f }, { 0.0f, 0.84f } }, 26 );
        for ( float y : { 0.14f, 0.7f } ) arc( metal, Slate, 0.0f, y, 0.0f, y < 0.4f ? 0.4f : 0.395f, 0.0f, 2.0f * PI, 0.022f );
        cyl( enamel, { 70, 26, 28, 255 }, 0.0f, 0.84f, 0.0f, 0.78f, 0.05f, 34 );
        arc( metal, Brass, 0.0f, 0.865f, 0.0f, 0.78f, 0.0f, 2.0f * PI, 0.024f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + 0.45f + 0.3f * rnd( i + v ), d = 1.22f + 0.12f * rnd( i + v + 9 ), x = d * cosf( a ), z = d * sinf( a );
            cyl( cloth, i % 2 ? Jade : Signal, x, 0.6f, z, 0.2f, 0.07f, 20 );
            cyl( metal, Slate, x, 0.05f, z, 0.032f, 0.56f, 10 );
            cyl( metal, Slate, x, 0.0f, z, 0.2f, 0.035f, 18 );
            arc( metal, Brass, x, 0.26f, z, 0.15f, 0.0f, 2.0f * PI, 0.014f );
            block( x, z, 0.2f );
            const float mx = 0.52f * cosf( a + 0.25f ), mz = 0.52f * sinf( a + 0.25f );
            lathe( enamel, Mugs[( i + v ) % 6], mx, 0.89f, mz, { { 0.0f, 0.0f }, { 0.05f, 0.0f }, { 0.055f, 0.13f }, { 0.046f, 0.13f }, { 0.042f, 0.03f }, { 0.0f, 0.03f } }, 16 );
            for ( int k = 0; k < 3; ++k )
                box( cloth, k == 1 ? Crimson : Cream, place( 0.36f * cosf( a - 0.35f ) + 0.05f * k, 0.893f + 0.002f * k, 0.36f * sinf( a - 0.35f ), a + 0.25f * k ), 0.035f, 0.001f, 0.05f );
        }
        pipe( metal, Rubber, { { 0.0f, 3.1f, 0.0f }, { 0.0f, 2.2f, 0.0f } }, 0.012f );
        lathe( metal, JadeDark, 0.0f, 2.02f, 0.0f, { { 0.36f, 0.0f }, { 0.37f, 0.015f }, { 0.12f, 0.17f }, { 0.05f, 0.24f } }, 26 );
        glow( 0.0f, 2.01f, 0.0f, { 0.12f, 0.02f, 0.12f }, Lamp );
        light( 0.0f, 1.8f, 0.0f, "soft", 1.8f, 3.8f );
        block( 0.0f, 0.0f, 0.62f );
    }
    else if ( name == "hz_stop" )
    {
        // Where one waits for the ring line: a round bench about a post, over it the ring itself as a hoop with its fourteen
        // halts, this one lit; what people have put down beside the bench.
        lathe( enamel, JadeDark, 0.0f, 0.0f, 0.0f, { { 0.62f, 0.0f }, { 0.62f, 0.08f }, { 0.5f, 0.12f }, { 0.46f, 0.36f }, { 0.0f, 0.36f } }, 34 );
        for ( int i = 0; i < 18; ++i )
        {
            const float a = i * PI / 9;
            soft( enamel, Wine, place( 0.98f * cosf( a ), 0.45f, 0.98f * sinf( a ), -a ), 0.28f, 0.025f, 0.155f, 0.018f );
            if ( i % 3 == 0 ) pipe( metal, Brass, { { 0.55f * cosf( a ), 0.1f, 0.55f * sinf( a ) }, { 1.1f * cosf( a ), 0.08f, 1.1f * sinf( a ) }, { 1.14f * cosf( a ), 0.42f, 1.14f * sinf( a ) } }, 0.024f );
        }
        arc( metal, Brass, 0.0f, 0.44f, 0.0f, 1.26f, 0.0f, 2.0f * PI, 0.02f );
        lathe( enamel, Jade, 0.0f, 0.36f, 0.0f, { { 0.3f, 0.0f }, { 0.13f, 0.2f }, { 0.1f, 1.0f }, { 0.09f, 2.2f }, { 0.16f, 2.34f }, { 0.0f, 2.42f } }, 24 );
        for ( float y : { 0.75f, 1.6f } ) arc( metal, Brass, 0.0f, y, 0.0f, 0.13f, 0.0f, 2.0f * PI, 0.02f );
        // The hoop, a little tilted, so that one reads it from below.
        auto halt = [&]( float a ) { return Vector3{ 0.95f * cosf( a ), 2.32f - 0.22f * sinf( a ), 0.9f * sinf( a ) }; };
        std::vector<Vector3> round;
        for ( int i = 0; i <= 42; ++i ) round.push_back( halt( i * PI / 21 ) );
        pipe( metal, Brass, round, 0.034f );
        for ( int i = 0; i < 4; ++i ) pipe( metal, Slate, { { 0.0f, 2.55f, 0.0f }, halt( i * PI * 0.5f + 0.2f ) }, 0.012f );
        for ( int i = 0; i < 14; ++i )
        {
            const Vector3 p = halt( i * PI / 7 );
            ball( enamel, Cream, p.x, p.y, p.z, { 0.06f, 0.06f, 0.06f } );
            glow( p.x, p.y + 0.05f, p.z, i == 3 ? Vector3{ 0.06f, 0.03f, 0.06f } : Vector3{ 0.02f, 0.02f, 0.02f }, i == 3 ? Ember : Vector4{ 1.6f, 1.3f, 0.7f, 0.0f } );
        }
        soft( enamel, Canvas, place( 1.6f, 0.22f, 0.5f, 0.5f ), 0.3f, 0.2f, 0.12f, 0.04f );
        arc( metal, Rubber, 1.6f, 0.43f, 0.5f, 0.07f, 0.0f, 2.0f * PI, 0.012f );
        soft( enamel, Blue, place( 1.45f, 0.13f, -0.55f, -0.3f ), 0.24f, 0.12f, 0.17f, 0.05f );
        light( 0.0f, 2.1f, 0.7f, "soft", 3.0f, 4.4f );
        block( 0.0f, 0.0f, 1.2f );
        block( 1.6f, 0.5f, 0.24f );
    }
    else if ( name == "hz_scope" )
    {
        // On the promenade: a brass spyglass for the ships in their lanes, and the bench of those who wait for one.
        cyl( metal, Brass, 0.0f, 0.0f, 0.0f, 0.24f, 0.04f, 20 );
        cyl( enamel, JadeDark, 0.0f, 0.04f, 0.0f, 0.07f, 1.05f, 14 );
        pipe( metal, Brass, { { 0.0f, 1.12f, 0.35f }, { 0.0f, 1.3f, -0.1f } }, 0.05f );
        pipe( metal, Brass, { { 0.0f, 1.28f, -0.05f }, { 0.0f, 1.5f, -0.6f } }, 0.075f );
        glow( 0.0f, 1.515f, -0.64f, { 0.045f, 0.045f, 0.01f }, Cold );
        soft( enamel, Wine, place( 1.35f, 0.44f, 0.1f ), 0.75f, 0.035f, 0.22f, 0.03f );
        soft( enamel, Wine, place( 1.35f, 0.8f, 0.34f, 0.0f, 0.12f ), 0.75f, 0.2f, 0.03f, 0.025f );
        for ( float x : { 0.75f, 1.95f } ) pipe( metal, Brass, { { x, 0.0f, -0.05f }, { x, 0.42f, -0.05f }, { x, 0.42f, 0.3f }, { x, 0.95f, 0.38f } }, 0.03f );
        block( 0.0f, 0.0f, 0.3f );
        block( 1.0f, 0.15f, 0.34f );
        block( 1.7f, 0.15f, 0.34f );
    }
    else
    {
        m_painted = false;
        return false;
    }
    return true;
}

}   // namespace spaceopera

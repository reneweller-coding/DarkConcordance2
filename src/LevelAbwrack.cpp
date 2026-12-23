/**
 * @file LevelAbwrack.cpp
 * @brief   What the rooms of the breakers' field are known by (sets/abwrack.txt): the tug's stern winch, the looters'
 *          camp round their fire drums, the hull cut open like a fish, the plasma cutter on its frame, the scrap press,
 *          the field of dead maintenance spiders, the ship's bridge torn off, the number tags of the Great Audit, the
 *          cell cage of the prison barge, the guards' mess, the interrogation chair, and the looters' king's seat.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::abwrack( const std::string &name, unsigned v )
{
    using namespace sund;
    if ( name.rfind( "aw_", 0 ) != 0 ) return false;
    const Vector4 Fire = { 5.6f, 1.8f, 0.2f, 0.0f }, Flame = { 6.0f, 3.4f, 0.5f, 0.0f },
                  Arc = { 1.6f, 4.6f, 6.4f, 0.0f }, Ice = { 0.8f, 2.4f, 3.6f, 0.0f },
                  Stop = { 4.8f, 0.45f, 0.2f, 0.0f }, Go = { 0.4f, 3.2f, 1.0f, 0.0f },
                  Glim = { 4.6f, 2.5f, 0.7f, 0.0f };
    const Color   Oxide = { 148, 78, 48, 255 }, Ochre = { 170, 128, 58, 255 }, Teal = { 56, 108, 110, 255 },
                  Bilge = { 72, 82, 90, 255 }, Brick = { 140, 50, 44, 255 }, Olive = { 108, 112, 68, 255 },
                  Pale = { 156, 164, 172, 255 }, Char = { 30, 28, 28, 255 }, Plate = { 96, 100, 108, 255 };
    const Color   paints[6] = { Oxide, Ochre, Teal, Bilge, Brick, Olive };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &grate = m_kit.m_grate,
                &rust = m_kit.m_rust;

    auto stripes = [&]( float x, float z, float half, float wide )
    {
        const int n = std::max( 2, (int)( half * 4.0f ) );
        for ( int i = 0; i < n; ++i )
            box( enamel, i % 2 ? Signal : Rubber, place( x - half + ( i + 0.5f ) * 2.0f * half / n, 0.008f, z ),
                 half / n, 0.008f, wide );
    };
    // A burning drum, holes cut in its side.
    auto fire = [&]( float x, float z, float power = 4.0f )
    {
        cyl( rust, Oxide, x, 0.0f, z, 0.34f, 0.85f, 18 );
        for ( float y : { 0.02f, 0.42f, 0.83f } ) arc( metal, Char, x, y, z, 0.35f, 0.0f, 2.0f * PI, 0.022f );
        for ( int i = 0; i < 3; ++i ) glow( x - 0.15f + i * 0.15f, 0.3f, z + 0.335f, { 0.035f, 0.07f, 0.012f }, Fire );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = i * 0.77f, r = i ? 0.2f * rnd( i ) + 0.04f : 0.0f, h = 0.16f + 0.38f * rnd( i + 9 );
            glow( x + r * cosf( a ), 0.82f + h * 0.5f, z + r * sinf( a ), { 0.055f, h * 0.5f, 0.055f },
                  i % 3 ? Fire : Flame );
        }
        light( x, 1.4f, z + 0.1f, "fire", power, 4.6f, 0.7f );
        block( x, z, 0.42f );
    };
    // A torn plate of hull: centre, half sizes, turn, lean, paint; its ribs behind and a ragged edge on top.
    auto torn = [&]( float x, float y, float z, float hw, float hh, float spin, float lean, Color k )
    {
        const Matrix m = place( x, y, z, spin, lean );
        box( enamel, k, m, hw, hh, 0.06f );
        for ( int i = 0; i <= (int)( hw * 2.2f ); ++i )
            box( rust, Oxide, by( m, -hw + 0.1f + i * 0.45f, 0.0f, 0.09f ), 0.035f, hh - 0.04f, 0.035f );
        for ( float s : { -0.45f, 0.45f } ) box( metal, Bilge, by( m, 0.0f, s * hh, 0.11f ), hw, 0.04f, 0.04f );
        for ( int i = 0; i < (int)( hw * 3.5f ); ++i )
        {
            const float a = -hw + 0.14f + i * 0.29f;
            const float h = 0.06f + 0.22f * rnd( (unsigned)( i * 13 + (int)( x * 10 ) + 300 ) );
            box( rust, i % 3 ? k : Char, by( m, a, hh + h * 0.6f, 0.0f, ( rnd( i + 77 ) - 0.5f ) * 1.1f ), 0.09f, h,
                 0.05f );
        }
    };
    auto flood = [&]( float x, float z, float h, const char *colour = "white", float power = 3.6f )
    {
        cyl( metal, Bilge, x, 0.0f, z, 0.07f, h, 8 );
        box( metal, Char, place( x, h + 0.1f, z ), 0.26f, 0.12f, 0.12f );
        glow( x, h + 0.08f, z + 0.14f, { 0.2f, 0.08f, 0.01f }, Ice );
        light( x, h - 0.2f, z + 0.5f, colour, power, 5.5f );
        block( x, z, 0.25f );
    };
    // A dead maintenance spider: its round body slumped, eight legs folded, one lens dark, its number on a tag.
    auto spider = [&]( float x, float z, float spin, unsigned salt )
    {
        const Color k = paints[( salt * 5u + 1u ) % 6];
        const float c = cosf( spin ), s = sinf( spin );
        ball( enamel, k, x, 0.45f, z, { 0.45f, 0.3f, 0.45f }, 0.0f, 12 );
        ball( metal, Bilge, x + 0.42f * s, 0.42f, z + 0.42f * c, { 0.24f, 0.2f, 0.24f }, 0.0f, 10 );
        ball( metal, Char, x + 0.6f * s, 0.45f, z + 0.6f * c, { 0.09f, 0.09f, 0.09f } );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = spin + 0.5f + ( i % 4 ) * 0.7f + ( i < 4 ? 0.0f : PI ),
                        r = 0.85f + 0.2f * rnd( salt * 9u + i ), up = 0.55f + 0.25f * rnd( salt * 3u + i );
            const float ex = x + r * sinf( a ), ez = z + r * cosf( a ) * 0.85f;
            pipe( metal, Pale,
                  { { x + 0.3f * sinf( a ), 0.45f, z + 0.3f * cosf( a ) },
                    { x + 0.68f * r * sinf( a ), up, z + 0.68f * r * cosf( a ) * 0.85f },
                    { ex, 0.04f, ez } },
                  0.04f );
        }
        box( cloth, { 222, 208, 160, 255 }, place( x + 0.1f, 0.78f, z + 0.1f, spin, 0.4f ), 0.13f, 0.08f, 0.008f );
        box( metal, Black, place( x + 0.1f, 0.79f, z + 0.11f, spin, 0.4f ), 0.09f, 0.012f, 0.006f );
    };

    m_painted = true;
    const Mark from = mark();
    if ( name == "aw_winch" )
    {
        // The tug's stern winch: two great drums of hawser on a bed, the bits and the hook block lying, the tug's own
        // stern plate behind with its name half scraped off.
        torn( 0.0f, 1.5f, -1.45f, 3.9f, 1.3f, 0.0f, -0.06f, Teal );
        for ( int i = 0; i < 7; ++i )
            box( enamel, Cream, place( -1.6f + i * 0.5f, 1.85f, -1.3f ), 0.16f, 0.22f, 0.01f );
        box( metal, Char, place( 0.0f, 0.14f, 0.0f ), 3.4f, 0.14f, 1.05f );
        stripes( 0.0f, 1.2f, 3.4f, 0.11f );
        for ( float x : { -1.75f, 1.45f } )
        {
            rod( rust, Ochre, x, 1.05f, 0.0f, 0.7f, 2.0f, 28 );
            for ( int i = 0; i < 12; ++i ) rod( metal, Bilge, x - 0.84f + i * 0.153f, 1.05f, 0.0f, 0.76f, 0.085f, 24 );
            for ( float s : { -1.08f, 1.08f } )
            {
                rod( enamel, Brick, x + s, 1.05f, 0.0f, 0.98f, 0.12f, 30 );
                soft( enamel, Bilge, place( x + s * 1.17f, 0.62f, 0.0f ), 0.09f, 0.6f, 0.6f, 0.05f );
            }
            block( x, 0.0f, 1.1f );
        }
        pipe( metal, Char,
              { { -1.2f, 1.75f, 0.2f }, { -0.6f, 0.9f, 1.3f }, { 0.4f, 0.12f, 1.75f }, { 1.6f, 0.1f, 1.9f } }, 0.09f );
        hoop( metal, Signal, 2.25f, 0.45f, 1.8f, 0.36f, PI * 0.6f, PI * 2.1f, 0.11f );
        soft( enamel, Signal, place( 1.85f, 0.25f, 1.85f, 0.3f ), 0.3f, 0.2f, 0.24f, 0.06f );
        for ( float x : { -3.6f, -3.1f } )
        {
            cyl( metal, Char, x, 0.0f, 1.0f, 0.18f, 0.8f, 14 );
            ball( metal, Char, x, 0.82f, 1.0f, { 0.24f, 0.1f, 0.24f } );
            block( x, 1.0f, 0.25f );
        }
        flood( -4.0f, -0.6f, 3.0f );
        flood( 4.0f, -0.6f, 3.0f, "amber" );
        light( 0.0f, 2.6f, 1.3f, "cold", 3.2f, 5.0f );
    }
    else if ( name == "aw_camp" )
    {
        // The looters' camp: a lean-to of torn plates and sailcloth, three fire drums, their haul heaped, sleeping bags,
        // a stripped console playing music.
        torn( -2.2f, 1.25f, -1.6f, 1.7f, 1.15f, 0.12f, -0.1f, Ochre );
        torn( 1.6f, 1.45f, -1.75f, 2.0f, 1.3f, -0.1f, -0.08f, Brick );
        box( cloth, Olive, place( -0.3f, 2.45f, -1.05f, 0.0f, 0.32f ), 2.7f, 0.025f, 0.8f );
        for ( float x : { -2.9f, 2.3f } ) cyl( metal, Bilge, x, 0.0f, -0.4f, 0.06f, 2.2f, 8 );
        fire( 0.0f, 0.55f, 5.0f );
        fire( -3.55f, 0.6f, 3.0f );
        fire( 3.5f, 0.2f, 3.0f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.3f + i * 0.9f + ( i > 1 ? 1.5f : 0.0f );
            soft( cloth, i % 2 ? Teal : Wine, place( x, 0.1f, -0.8f, 0.15f * ( i - 2 ) ), 0.3f, 0.1f, 0.7f, 0.08f );
            soft( cloth, Canvas, place( x, 0.2f, -1.35f, 0.1f * i ), 0.24f, 0.08f, 0.18f, 0.07f );
        }
        for ( int i = 0; i < 24; ++i )
        {
            const float x = 1.4f + rnd( i ) * 2.0f, z = 0.9f + rnd( i + 30 ) * 1.0f;
            const float y = rnd( i + 60 ) * 0.3f * ( 1.0f - fabsf( x - 2.4f ) );
            if ( i % 3 == 0 )
                rod( metal, Copper, x, 0.09f + y, z, 0.08f, 0.55f, 10 );
            else if ( i % 3 == 1 )
                hoop( metal, Pale, x, 0.14f + y, z, 0.14f, 0.0f, 2.0f * PI, 0.04f );
            else
                box( enamel, paints[i % 6], place( x, 0.13f + y, z, rnd( i + 90 ) * 3.0f ), 0.2f, 0.12f, 0.14f );
        }
        soft( enamel, Bilge, place( -1.9f, 0.45f, 1.35f, 0.25f ), 0.55f, 0.45f, 0.28f, 0.05f );
        show( "cams", place( -1.9f, 0.62f, 1.35f, 0.25f ), 0.0f, 0.4f, 0.22f, 0.3f, false );
        for ( float x : { -1.05f, 1.0f } ) cyl( enamel, Ochre, x, 0.0f, 1.45f, 0.24f, 0.42f, 14 );
        light( 0.0f, 2.3f, -0.8f, "amber", 2.6f, 4.0f );
        block( 2.4f, 1.35f, 0.8f );
        block( -1.9f, 1.35f, 0.55f );
        for ( float x = -3.6f; x <= 3.4f; x += 1.2f ) block( x, -1.6f, 0.6f );
    }
    else if ( name == "aw_hull" )
    {
        // A hull cut open like a fish: its spine along the back, the ribs standing curved out of it, the skin peeled to
        // both sides in different paints, the insides spilling.
        rod( rust, Oxide, 0.0f, 0.55f, -1.5f, 0.38f, 8.6f, 18 );
        for ( int i = 0; i < 9; ++i )
        {
            const float          x = -4.0f + i * 1.0f, h = 2.0f + 1.7f * sinf( PI * ( i + 0.6f ) / 9.4f );
            std::vector<Vector3> rib;
            for ( int k = 0; k <= 9; ++k )
            {
                const float a = PI * 0.56f * k / 9.0f;
                rib.push_back( { x, 0.45f + h * sinf( a ),
                                 -1.5f - 0.2f - 0.75f * sinf( a * 2.0f ) + 1.5f * ( 1.0f - cosf( a ) ) } );
            }
            pipe( rust, i % 2 ? Oxide : Bilge, rib, 0.13f );
            pipe( rust, Oxide, { { x, 0.5f, -1.4f }, { x, 0.18f, -0.4f }, { x, 0.12f, 0.5f + 0.3f * rnd( i ) } },
                  0.1f );
            box( metal, Char, place( x, 0.55f, -1.5f ), 0.07f, 0.46f, 0.46f );
            block( x, -1.45f, 0.6f );
        }
        for ( float y : { 1.5f, 2.5f } ) rod( metal, Bilge, 0.0f, y, -2.45f + ( y - 1.5f ) * 0.25f, 0.09f, 7.4f, 10 );
        torn( -2.55f, 0.35f, 1.35f, 1.6f, 0.75f, 0.14f, 1.35f, Teal );
        torn( 2.4f, 0.3f, 1.45f, 1.7f, 0.7f, -0.18f, 1.4f, Brick );
        for ( int i = 0; i < 10; ++i )
        {
            const float x = -3.4f + i * 0.75f;
            pipe( enamel, paints[( i * 2 + 1 ) % 6],
                  { { x, 1.2f, -1.6f },
                    { x + 0.3f, 0.5f, -0.9f },
                    { x - 0.1f, 0.08f, -0.3f },
                    { x + 0.5f * ( i % 2 ? 1 : -1 ), 0.07f, 0.35f } },
                  0.05f + 0.02f * ( i % 3 ) );
        }
        for ( int i = 0; i < 6; ++i )
            glow( -3.0f + i * 1.2f, 0.42f + 0.3f * ( i % 2 ), -1.05f, { 0.05f, 0.03f, 0.03f }, i % 3 ? Stop : Glim );
        glow( 0.6f, 2.0f, -1.9f, { 0.05f, 0.05f, 0.05f }, Arc );
        light( 0.6f, 2.0f, -1.4f, "cold", 3.2f, 4.0f, 0.8f );
        flood( -4.7f, 0.6f, 3.2f, "amber", 4.0f );
        flood( 4.7f, 0.6f, 3.2f, "white", 4.0f );
        light( 0.0f, 2.6f, 0.8f, "soft", 2.8f, 5.0f );
    }
    else if ( name == "aw_cutter" )
    {
        // The plasma cutter on its frame: a gantry over a plate half cut through, the torch's blue-white jet, sparks in a
        // fan, the glowing seam, the gas bottles and the power unit.
        soft( enamel, Char, place( 0.0f, 0.16f, 0.0f ), 3.0f, 0.16f, 1.35f, 0.04f );
        for ( int i = 0; i < 8; ++i ) box( rust, Oxide, place( -2.7f + i * 0.77f, 0.36f, 0.0f ), 0.06f, 0.04f, 1.25f );
        box( enamel, Ochre, place( -1.45f, 0.45f, 0.0f, 0.02f ), 1.4f, 0.05f, 1.1f );
        box( enamel, Ochre, place( 1.55f, 0.45f, 0.05f, -0.05f ), 1.35f, 0.05f, 1.1f );
        for ( int i = 0; i < 11; ++i )
            glow( 0.04f + 0.03f * ( i % 3 ), 0.49f, 0.1f - i * 0.11f, { 0.03f, 0.012f, 0.06f }, i < 3 ? Flame : Fire );
        for ( float x : { -3.3f, 3.3f } )
        {
            for ( float z : { -0.9f, 0.9f } ) pipe( enamel, Signal, { { x, 0.0f, z }, { x, 2.9f, z * 0.25f } }, 0.11f );
            box( enamel, Signal, place( x, 2.95f, 0.0f ), 0.18f, 0.14f, 0.45f );
            block( x, -0.8f, 0.3f );
            block( x, 0.8f, 0.3f );
        }
        girder( enamel, Signal, 0.0f, 2.95f, -0.2f, 3.3f, 0.16f, 0.14f );
        soft( enamel, Teal, place( 0.08f, 2.7f, 0.0f ), 0.42f, 0.34f, 0.34f, 0.07f );
        cyl( metal, Steel, 0.08f, 1.25f, 0.1f, 0.11f, 1.15f, 14 );
        lathe( metal, Copper, 0.08f, 0.85f, 0.1f, { { 0.03f, 0.0f }, { 0.11f, 0.2f }, { 0.15f, 0.42f } }, 14 );
        column( 0.08f, 0.66f, 0.1f, 0.05f, 0.2f, Arc );
        glow( 0.08f, 0.52f, 0.1f, { 0.14f, 0.025f, 0.14f }, Arc );
        for ( int i = 0; i < 46; ++i )
        {
            const float a = rnd( i ) * 2.0f * PI, r = 0.25f + 1.3f * rnd( i + 50 ),
                        y = 0.5f + 0.9f * sinf( PI * rnd( i + 100 ) ) * ( 1.0f - r / 1.8f );
            glow( 0.08f + r * cosf( a ), y, 0.1f + r * sinf( a ) * 0.7f, { 0.016f, 0.016f, 0.016f },
                  i % 3 ? Flame : Arc );
        }
        pipe( metal, Black,
              { { 0.3f, 2.9f, 0.2f }, { 1.6f, 3.4f, -0.4f }, { 3.6f, 1.2f, -1.2f }, { 3.95f, 0.8f, -1.0f } }, 0.06f );
        for ( int i = 0; i < 3; ++i )
        {
            cyl( enamel, i == 1 ? Brick : Teal, -4.1f + i * 0.34f, 0.0f, -1.0f, 0.15f, 1.35f, 14 );
            ball( metal, Steel, -4.1f + i * 0.34f, 1.4f, -1.0f, { 0.08f, 0.08f, 0.08f } );
        }
        soft( enamel, Olive, place( 4.05f, 0.55f, -0.8f ), 0.5f, 0.55f, 0.45f, 0.08f );
        for ( int i = 0; i < 2; ++i ) gauge( 3.85f + i * 0.4f, 0.8f, -0.32f, 0.14f, 0.6f, true );
        block( -3.75f, -1.0f, 0.55f );
        block( 4.05f, -0.8f, 0.6f );
        light( 0.08f, 0.9f, 0.5f, "cold", 5.0f, 5.0f, 0.8f );
        light( -2.0f, 2.8f, 0.8f, "amber", 2.6f, 4.0f );
        light( 2.0f, 2.8f, 0.8f, "soft", 2.4f, 4.0f );
        for ( float x : { -2.2f, -0.9f, 0.4f, 1.7f } ) block( x, 0.0f, 1.0f );
    }
    else if ( name == "aw_press" )
    {
        // The scrap press: the bed between two toothed walls, the great ram on its pistons, a ship's bit half crushed in
        // it, bales of crushed metal stacked in colours.
        soft( enamel, Bilge, place( -1.3f, 0.2f, -0.2f ), 2.6f, 0.2f, 1.15f, 0.05f );
        for ( float z : { -1.4f, 1.0f } )
        {
            soft( enamel, Ochre, place( -1.3f, z < 0.0f ? 1.05f : 0.65f, z ), 2.6f, z < 0.0f ? 0.85f : 0.45f, 0.14f,
                  0.04f );
            for ( int i = 0; i < 9; ++i )
                box( rust, Char, place( -3.5f + i * 0.55f, z < 0.0f ? 1.95f : 1.14f, z ), 0.11f, 0.08f, 0.16f );
        }
        stripes( -1.3f, 1.16f, 2.6f, 0.02f );
        soft( enamel, Brick, place( 0.5f, 1.05f, -0.2f ), 0.28f, 0.82f, 1.0f, 0.05f );
        for ( float z : { -0.7f, 0.3f } )
        {
            rod( metal, Pale, 1.35f, 1.05f, z, 0.14f, 1.5f, 16 );
            rod( enamel, Teal, 2.5f, 1.05f, z, 0.28f, 1.2f, 20 );
        }
        soft( enamel, Teal, place( 3.3f, 0.9f, -0.2f ), 0.4f, 0.9f, 0.9f, 0.1f );
        for ( int i = 0; i < 2; ++i ) gauge( 3.12f + i * 0.36f, 1.4f, 0.73f, 0.14f, 0.5f - i, i == 0 );
        for ( int i = 0; i < 26; ++i )
        {
            const float x = -3.4f + rnd( i ) * 3.4f, z = -0.9f + rnd( i + 40 ) * 1.4f;
            box( rust, paints[i % 6],
                 by( place( x, 0.5f + 0.5f * rnd( i + 80 ), z, rnd( i + 9 ) * 3.0f ), 0.0f, 0.0f, 0.0f,
                     rnd( i + 7 ) - 0.5f ),
                 0.25f + 0.25f * rnd( i + 3 ), 0.04f, 0.14f );
        }
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -3.3f + ( i % 4 ) * 0.95f + ( i / 4 ) * 0.45f, y = 0.36f + ( i / 4 ) * 0.66f;
            soft( rust, paints[( i * 5 ) % 6], place( x, y, 1.85f, ( rnd( i ) - 0.5f ) * 0.2f ), 0.42f, 0.32f, 0.36f,
                  0.06f );
            for ( float s : { -0.2f, 0.2f } ) box( metal, Char, place( x + s, y, 1.85f ), 0.025f, 0.34f, 0.38f );
            if ( i < 4 ) block( x, 1.85f, 0.5f );
        }
        pipe( metal, Black, { { 2.6f, 1.35f, -0.7f }, { 3.0f, 2.4f, -0.8f }, { 3.5f, 1.8f, -0.4f } }, 0.07f );
        flood( -4.3f, -1.0f, 3.0f, "amber", 3.6f );
        flood( 4.2f, 1.2f, 2.6f, "white", 3.0f );
        light( -1.3f, 2.6f, 0.4f, "soft", 3.0f, 4.6f );
        glow( 3.3f, 1.86f, -0.2f, { 0.14f, 0.05f, 0.14f }, Stop );
        for ( float x = -3.4f; x <= 3.4f; x += 0.95f ) block( x, -0.2f, 1.1f );
    }
    else if ( name == "aw_spiders" )
    {
        // The field of dead machines: maintenance spiders set down in two rows, numbered, their legs folded under them; a
        // single lens still blinks.
        box( grate, Bilge, place( 0.0f, 0.01f, 0.0f ), 4.6f, 0.01f, 2.3f );
        for ( int r = 0; r < 2; ++r )
            for ( int i = 0; i < 4; ++i )
            {
                const float x = -3.3f + i * 2.2f + r * 0.2f, z = -1.2f + r * 2.3f;
                spider( x, z, ( rnd( r * 4 + i ) - 0.5f ) * 0.9f, (unsigned)( r * 4 + i ) );
                block( x, z, 0.75f );
            }
        glow( 1.1f + 0.6f * sinf( 0.0f ), 0.46f, -0.58f, { 0.05f, 0.05f, 0.012f }, Go );
        for ( float z : { -2.45f, 0.0f, 2.45f } )
            for ( int i = 0; i < 18; ++i )
                box( enamel, i % 2 ? Cream : Char, place( -4.4f + i * 0.52f, 0.014f, z ), 0.2f, 0.008f, 0.04f );
        flood( -4.8f, -1.8f, 3.4f, "cold", 4.0f );
        flood( 4.8f, -1.8f, 3.4f, "cold", 4.0f );
        light( 0.0f, 3.0f, 0.0f, "white", 3.0f, 5.5f );
        light( 1.1f, 0.8f, -0.4f, "green", 2.2f, 2.6f, 0.5f );
    }
    else if ( name == "aw_bridge" )
    {
        // The bridge of a ship torn off: its curved row of windows, two still lit, the roof with its aerials, cables
        // hanging from where it was wrenched away, a captain's chair thrown out on the deck.
        for ( int i = -3; i <= 3; ++i )
        {
            const float  x = i * 1.18f, z = -1.25f + 0.11f * i * i, spin = -i * 0.17f;
            const Matrix m = place( x, 0.0f, z, spin, 0.0f );
            soft( enamel, Pale, by( m, 0.0f, 0.55f, 0.0f ), 0.61f, 0.55f, 0.2f, 0.05f );
            box( enamel, Brick, by( m, 0.0f, 0.82f, 0.21f ), 0.6f, 0.09f, 0.008f );
            box( metal, Char, by( m, 0.0f, 1.62f, 0.02f ), 0.56f, 0.5f, 0.08f );
            for ( float s : { -0.57f, 0.57f } ) box( metal, Bilge, by( m, s, 1.65f, 0.12f ), 0.05f, 0.55f, 0.06f );
            if ( i == -1 || i == 2 )
            {
                const Vector3 w = Vector3Transform( { 0.0f, 1.65f, 0.12f }, m );
                m_kit.m_glows.push_back( { w, { 0.34f, 0.3f, 0.06f }, i < 0 ? Glim : Ice } );
            }
            else
                pipe( metal, Pale,
                      { { x - 0.3f, 1.3f, z + 0.14f }, { x + 0.1f, 1.7f, z + 0.14f }, { x + 0.35f, 2.05f, z + 0.14f } },
                      0.008f );
            soft( enamel, Pale, by( m, 0.0f, 2.3f, 0.08f ), 0.62f, 0.14f, 0.42f, 0.05f );
            box( rust, Oxide, by( m, 0.0f, 0.06f, 0.24f ), 0.6f, 0.06f, 0.04f );
            block( x, z, 0.7f );
        }
        for ( float x : { -2.0f, -0.3f, 1.7f } )
        {
            cyl( metal, Steel, x, 2.4f, -1.0f, 0.03f, 1.0f + 0.4f * rnd( (unsigned)( x + 5 ) ), 8 );
            hoop( metal, Pale, x, 3.2f, -1.0f, 0.3f, 0.0f, PI, 0.025f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            torn( s * 4.45f, 0.95f, -0.1f, 0.85f, 0.85f, s * -0.75f, 0.1f, Teal );
            for ( int i = 0; i < 6; ++i )
                pipe( enamel, paints[( i + (int)s + 1 ) % 6],
                      { { s * 3.8f, 2.2f - i * 0.2f, -0.3f },
                        { s * ( 4.4f + 0.14f * i ), 0.9f, 0.3f + 0.12f * i },
                        { s * ( 4.0f + 0.2f * i ), 0.05f, 0.9f + 0.1f * i } },
                      0.04f );
            block( s * 4.4f, -0.2f, 0.8f );
        }
        // The chair thrown out, charts, a fallen screen.
        soft( enamel, Wine, place( 1.1f, 0.3f, 1.0f, 0.7f, 1.2f ), 0.36f, 0.45f, 0.1f, 0.05f );
        soft( enamel, Wine, place( 1.3f, 0.12f, 1.45f, 0.7f ), 0.34f, 0.1f, 0.32f, 0.05f );
        for ( int i = 0; i < 9; ++i )
            box( cloth, Cream,
                 place( -2.0f + rnd( i ) * 2.4f, 0.012f + 0.001f * i, 0.4f + rnd( i + 9 ) * 1.3f, rnd( i + 4 ) * 3.0f ),
                 0.16f, 0.005f, 0.22f );
        box( metal, Char, place( -2.6f, 0.34f, 1.1f, 0.4f, 1.1f ), 0.62f, 0.4f, 0.05f );
        show( "nav", place( -2.6f, 0.34f, 1.1f, 0.4f, 1.1f ), 0.0f, 0.55f, 0.34f, 0.06f, false );
        light( -1.2f, 1.7f, 0.0f, "amber", 3.0f, 4.2f );
        light( 2.4f, 1.7f, 0.0f, "cold", 3.0f, 4.2f, 0.4f );
        flood( 3.4f, 1.6f, 2.8f, "white", 3.0f );
        block( 1.2f, 1.2f, 0.55f );
    }
    else if ( name == "aw_tags" )
    {
        // The number tags of the Great Audit: a wall of hooks, hundreds of pale tags in rows, one column stamped red, the
        // stamping table and the ledger.
        box( enamel, Bilge, place( 0.0f, 1.55f, 0.08f ), 4.0f, 1.55f, 0.08f );
        for ( int r = 0; r < 6; ++r )
        {
            rod( metal, Steel, 0.0f, 2.85f - r * 0.43f, 0.22f, 0.018f, 7.7f, 8 );
            for ( int i = 0; i < 26; ++i )
            {
                if ( rnd( r * 26 + i ) < 0.07f ) continue;
                const float x = -3.7f + i * 0.296f, y = 2.66f - r * 0.43f;
                const bool  red = i == 17 || rnd( r * 26 + i + 400 ) > 0.95f;
                box( cloth, red ? Color{ 190, 70, 56, 255 } : Color{ 216, 208, 180, 255 },
                     by( place( x, y, 0.23f ), 0.0f, 0.0f, 0.0f, ( rnd( r * 26 + i + 200 ) - 0.5f ) * 0.3f ), 0.1f,
                     0.15f, 0.006f );
                box( metal, Black, place( x, y - 0.02f, 0.24f ), 0.065f, 0.012f, 0.003f );
                box( metal, Black, place( x, y - 0.07f, 0.24f ), 0.05f, 0.009f, 0.003f );
            }
        }
        for ( float x : { -4.05f, 4.05f } ) soft( enamel, Ochre, place( x, 1.6f, 0.2f ), 0.14f, 1.6f, 0.2f, 0.04f );
        soft( enamel, Olive, place( -1.4f, 0.86f, 1.35f ), 1.4f, 0.06f, 0.5f, 0.02f );
        for ( float x : { -2.6f, -0.2f } ) box( metal, Bilge, place( x, 0.4f, 1.35f ), 0.08f, 0.4f, 0.42f );
        cyl( metal, Char, -2.0f, 0.92f, 1.35f, 0.14f, 0.35f, 12 );
        ball( enamel, Brick, -2.0f, 1.36f, 1.35f, { 0.13f, 0.1f, 0.13f } );
        box( cloth, Cream, place( -0.9f, 0.94f, 1.35f, 0.1f ), 0.4f, 0.02f, 0.3f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = 1.3f + i * 0.9f;
            box( enamel, paints[i + 1], place( x, 0.25f, 1.3f, 0.1f * i ), 0.38f, 0.25f, 0.32f );
            for ( int k = 0; k < 8; ++k )
                box( cloth, Cream,
                     place( x - 0.25f + rnd( i * 8 + k ) * 0.5f, 0.52f + 0.008f * k,
                            1.15f + rnd( i * 8 + k + 40 ) * 0.3f, rnd( k ) * 3.0f ),
                     0.08f, 0.006f, 0.12f );
            block( x, 1.3f, 0.5f );
        }
        for ( float x : { -2.2f, 0.0f, 2.2f } )
        {
            box( metal, Char, place( x, 3.3f, 0.45f ), 0.34f, 0.07f, 0.14f );
            glow( x, 3.22f, 0.45f, { 0.3f, 0.02f, 0.09f }, Ice );
            light( x, 2.7f, 1.3f, x == 0.0f ? "soft" : "cold", 3.0f, 4.0f );
        }
        for ( float x = -3.6f; x <= 3.6f; x += 1.2f ) block( x, 0.2f, 0.45f );
        for ( float x : { -2.2f, -0.8f } ) block( x, 1.35f, 0.6f );
    }
    else if ( name == "aw_cage" )
    {
        // The cell cage of the barge: bars to head height, three bunks inside, chains of zip ties hung on the bars, the
        // open hatch with its lock, frost.
        box( grate, Bilge, place( 0.0f, 0.012f, -0.2f ), 3.9f, 0.012f, 1.6f );
        auto bars = [&]( float x0, float z0, float x1, float z1 )
        {
            const float len = hypotf( x1 - x0, z1 - z0 );
            const int   n = (int)( len / 0.24f );
            for ( int i = 0; i <= n; ++i )
            {
                const float t = (float)i / n;
                cyl( metal, Pale, x0 + ( x1 - x0 ) * t, 0.0f, z0 + ( z1 - z0 ) * t, i % 9 ? 0.024f : 0.07f,
                     i % 9 ? 2.3f : 2.45f, 8 );
            }
            for ( float y : { 0.15f, 1.3f, 2.3f } ) pipe( metal, Bilge, { { x0, y, z0 }, { x1, y, z1 } }, 0.04f );
        };
        bars( -3.9f, -1.8f, 3.9f, -1.8f );
        bars( -3.9f, -1.8f, -3.9f, 1.35f );
        bars( 3.9f, -1.8f, 3.9f, 1.35f );
        bars( -3.9f, 1.35f, -0.9f, 1.35f );
        bars( 0.9f, 1.35f, 3.9f, 1.35f );
        bars( -1.3f, -1.8f, -1.3f, -0.2f );
        bars( 1.3f, -1.8f, 1.3f, -0.2f );
        for ( float s : { -1.0f, 1.0f } )   // the hatch's leaf standing open
            if ( s > 0.0f ) bars( 0.9f, 1.35f, 1.55f, 2.35f );
        soft( enamel, Brick, place( -0.9f, 1.3f, 1.4f ), 0.14f, 0.2f, 0.07f, 0.03f );
        glow( -0.9f, 1.38f, 1.49f, { 0.04f, 0.04f, 0.008f }, Stop );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.6f + i * 2.6f;
            soft( enamel, Bilge, place( x, 0.42f, -1.35f ), 0.95f, 0.06f, 0.36f, 0.02f );
            soft( cloth, i == 1 ? Wine : Canvas, place( x, 0.53f, -1.33f ), 0.88f, 0.07f, 0.3f, 0.05f );
            soft( cloth, Pale, place( x - 0.62f, 0.63f, -1.35f ), 0.2f, 0.07f, 0.24f, 0.06f );
            for ( float s : { -0.85f, 0.85f } ) box( metal, Steel, place( x + s, 0.18f, -1.35f ), 0.04f, 0.18f, 0.3f );
            cyl( metal, Steel, x + 0.7f, 0.0f, -0.55f, 0.13f, 0.3f, 12 );
        }
        for ( int c = 0; c < 5; ++c )
        {
            const float x = -3.4f + c * 0.55f + ( c > 2 ? 3.4f : 0.0f );
            for ( int i = 0; i < 6; ++i )
                hoop( enamel, Color{ 226, 226, 214, 255 }, x + 0.03f * ( i % 2 ), 1.95f - i * 0.17f, 1.41f, 0.1f, 0.0f,
                      2.0f * PI, 0.017f );
        }
        for ( int i = 0; i < 12; ++i )
            ball( enamel, Color{ 214, 232, 244, 255 }, -3.7f + i * 0.67f, 0.0f, 1.5f + 0.2f * rnd( i ),
                  { 0.24f, 0.04f, 0.17f }, 0.4f );
        for ( float x : { -2.6f, 0.0f, 2.6f } )
        {
            box( metal, Char, place( x, 2.95f, -0.2f ), 0.4f, 0.07f, 0.16f );
            glow( x, 2.87f, -0.2f, { 0.34f, 0.02f, 0.1f }, Ice );
            light( x, 2.4f, 0.1f, "cold", 2.8f, 3.8f, x == 0.0f ? 0.5f : 0.0f );
        }
        light( -0.9f, 1.4f, 2.0f, "red", 1.8f, 2.6f );
        for ( float x = -3.8f; x <= 3.8f; x += 0.85f ) block( x, -1.6f, 0.5f );
        for ( float x = -3.6f; x <= -1.2f; x += 0.8f ) block( x, 1.3f, 0.4f );
        for ( float x = 1.2f; x <= 3.8f; x += 0.8f ) block( x, 1.3f, 0.4f );
        for ( float x : { -3.9f, 3.9f } ) block( x, -0.3f, 0.5f );
    }
    else if ( name == "aw_mess" )
    {
        // The guards' mess: a long bolted table with its benches, tins and cards, the urn steaming, the weapons rack, a
        // screen with the barge's cameras.
        soft( enamel, Olive, place( 0.0f, 0.82f, 0.4f ), 2.2f, 0.06f, 0.55f, 0.02f );
        for ( float x : { -1.6f, 1.6f } ) cyl( metal, Steel, x, 0.0f, 0.4f, 0.1f, 0.78f, 10 );
        for ( float z : { -0.55f, 1.35f } )
        {
            soft( enamel, Bilge, place( 0.0f, 0.46f, z ), 2.1f, 0.06f, 0.22f, 0.02f );
            for ( float x : { -1.7f, 0.0f, 1.7f } ) box( metal, Steel, place( x, 0.2f, z ), 0.05f, 0.2f, 0.16f );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.9f + i * 0.47f, z = 0.4f + ( rnd( i ) - 0.5f ) * 0.7f;
            if ( i % 2 )
                cyl( metal, i % 3 ? Steel : Brick, x, 0.88f, z, 0.1f, 0.14f, 12 );
            else
                box( cloth, Cream, place( x, 0.885f, z, rnd( i + 9 ) * 3.0f ), 0.08f, 0.005f, 0.12f );
        }
        box( metal, Char, place( 0.0f, 1.6f, -1.1f ), 1.35f, 0.75f, 0.07f );
        show( "cams", place( 0.0f, 1.6f, -1.1f ), 0.0f, 1.2f, 0.62f, 0.09f, false );
        for ( float x : { -1.2f, 1.2f } ) box( metal, Steel, place( x, 0.45f, -1.1f ), 0.05f, 0.45f, 0.05f );
        cyl( metal, Copper, 2.9f, 0.0f, -0.7f, 0.34f, 1.2f, 18 );
        ball( metal, Copper, 2.9f, 1.22f, -0.7f, { 0.34f, 0.16f, 0.34f } );
        for ( int i = 0; i < 3; ++i )
            ball( cloth, Pale, 2.9f + 0.1f * i, 1.5f + 0.25f * i, -0.7f, { 0.1f + 0.05f * i, 0.09f, 0.1f }, 0.5f, 5 );
        soft( enamel, Bilge, place( -3.0f, 1.0f, -0.8f ), 0.6f, 1.0f, 0.2f, 0.04f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -3.4f + i * 0.27f;
            box( metal, Char, place( x, 1.1f, -0.54f ), 0.035f, 0.6f, 0.04f );
            box( enamel, Olive, place( x, 0.75f, -0.54f ), 0.055f, 0.17f, 0.06f );
        }
        for ( float x : { -1.3f, 1.3f } )
        {
            box( metal, Char, place( x, 2.8f, 0.4f ), 0.3f, 0.07f, 0.14f );
            glow( x, 2.72f, 0.4f, { 0.24f, 0.02f, 0.09f }, Glim );
            light( x, 2.3f, 0.8f, "soft", 2.8f, 3.6f );
        }
        for ( float x = -1.7f; x <= 1.7f; x += 0.85f ) block( x, 0.4f, 0.8f );
        block( 0.0f, -1.1f, 0.8f );
        block( 2.9f, -0.7f, 0.45f );
        block( -3.0f, -0.8f, 0.65f );
    }
    else if ( name == "aw_chair" )
    {
        // The interrogation chair on its round plate under one hard lamp: straps, the arm with the recorder, the table
        // with the evidence crates, the chain ring.
        cyl( enamel, Char, 0.0f, 0.0f, 0.0f, 2.0f, 0.03f, 40 );
        arc( enamel, Signal, 0.0f, 0.04f, 0.0f, 2.0f, 0.0f, 2.0f * PI, 0.05f );
        cyl( metal, Bilge, 0.0f, 0.03f, 0.0f, 0.55f, 0.18f, 24 );
        cyl( metal, Steel, 0.0f, 0.2f, 0.0f, 0.18f, 0.45f, 14 );
        soft( enamel, Pale, place( 0.0f, 0.72f, 0.05f ), 0.5f, 0.09f, 0.45f, 0.05f );
        soft( enamel, Pale, place( 0.0f, 1.45f, -0.45f, 0.0f, -0.18f ), 0.45f, 0.7f, 0.09f, 0.05f );
        soft( enamel, Pale, place( 0.0f, 2.3f, -0.62f ), 0.24f, 0.18f, 0.1f, 0.05f );
        for ( float s : { -0.6f, 0.6f } )
        {
            soft( enamel, Bilge, place( s, 1.0f, 0.05f ), 0.11f, 0.05f, 0.45f, 0.03f );
            box( cloth, Wine, place( s, 1.07f, 0.3f ), 0.12f, 0.02f, 0.07f );
            box( metal, Steel, place( s, 0.85f, -0.2f ), 0.04f, 0.14f, 0.04f );
        }
        for ( float y : { 1.25f, 1.75f } )
            box( cloth, Wine, place( 0.0f, y, -0.36f, 0.0f, -0.18f ), 0.47f, 0.055f, 0.02f );
        pipe( metal, Steel, { { -2.3f, 0.0f, -0.9f }, { -2.2f, 2.3f, -0.9f }, { -0.9f, 2.2f, -0.2f } }, 0.07f );
        soft( enamel, Char, place( -0.82f, 2.12f, -0.15f, 0.6f ), 0.2f, 0.13f, 0.14f, 0.04f );
        glow( -0.72f, 2.12f, -0.01f, { 0.035f, 0.035f, 0.035f }, Stop );
        pipe( metal, Bilge, { { 1.6f, 0.0f, -1.6f }, { 1.3f, 3.3f, -1.1f }, { 0.0f, 3.45f, 0.0f } }, 0.08f );
        lathe( metal, Char, 0.0f, 3.1f, 0.0f, { { 0.5f, 0.0f }, { 0.36f, 0.14f }, { 0.1f, 0.3f }, { 0.0f, 0.32f } },
               24 );
        glow( 0.0f, 3.1f, 0.0f, { 0.3f, 0.02f, 0.3f }, { 4.0f, 4.4f, 5.0f, 0.0f } );
        light( 0.0f, 2.7f, 0.3f, "white", 5.0f, 4.6f );
        soft( enamel, Olive, place( 2.9f, 0.8f, 0.3f ), 0.95f, 0.06f, 0.55f, 0.02f );
        for ( float x : { 2.2f, 3.6f } ) box( metal, Bilge, place( x, 0.38f, 0.3f ), 0.07f, 0.38f, 0.45f );
        for ( int i = 0; i < 3; ++i )
        {
            box( enamel, i == 1 ? Teal : Ochre, place( 2.4f + i * 0.5f, 1.04f, 0.2f, 0.2f * ( i - 1 ) ), 0.2f, 0.17f,
                 0.22f );
            box( cloth, Cream, place( 2.4f + i * 0.5f, 1.05f, 0.43f, 0.2f * ( i - 1 ) ), 0.11f, 0.07f, 0.004f );
        }
        for ( int i = 0; i < 5; ++i )
            soft( enamel, paints[( i * 2 ) % 6],
                  place( -3.0f + ( i % 3 ) * 0.7f, 0.28f + ( i / 3 ) * 0.56f, 0.9f, 0.1f * i ), 0.32f, 0.28f, 0.3f,
                  0.03f );
        hoop( metal, Steel, 0.9f, 0.14f, 1.2f, 0.16f, 0.0f, 2.0f * PI, 0.035f );
        pipe( metal, Char, { { 0.9f, 0.07f, 1.25f }, { 0.6f, 0.05f, 0.8f }, { 0.55f, 0.1f, 0.3f } }, 0.03f );
        light( -2.6f, 1.8f, 1.2f, "cold", 2.0f, 3.4f );
        light( 2.9f, 2.0f, 1.0f, "soft", 2.2f, 3.4f );
        block( 0.0f, -0.1f, 0.75f );
        block( 2.9f, 0.3f, 0.95f );
        block( -2.3f, 0.9f, 0.8f );
        block( -2.3f, -0.9f, 0.2f );
    }
    else if ( name == "aw_throne" )
    {
        // The looters' king's seat: a ship's command couch up on a heap of stripped plate, banners of torn hull paint,
        // fire drums in a row, his haul in heaps.
        torn( 0.0f, 2.0f, -1.3f, 2.0f, 1.8f, 0.0f, -0.05f, Brick );
        for ( float s : { -1.0f, 1.0f } )
        {
            torn( s * 3.4f, 1.4f, -1.2f, 1.25f, 1.25f, -s * 0.2f, -0.08f, s < 0.0f ? Teal : Ochre );
            fire( s * 2.0f, 0.7f, 4.0f );
            fire( s * 4.6f, 0.3f, 3.0f );
            cyl( metal, Bilge, s * 1.7f, 0.0f, -0.7f, 0.06f, 3.3f, 8 );
            box( cloth, s < 0.0f ? Wine : Olive, place( s * 1.7f + 0.3f, 2.8f, -0.7f ), 0.3f, 0.55f, 0.012f );
        }
        for ( int i = 0; i < 3; ++i )
            soft( rust, paints[( i + 3 ) % 6], place( 0.0f, 0.14f + i * 0.26f, -0.4f - i * 0.12f ), 1.7f - i * 0.35f,
                  0.13f, 0.9f - i * 0.18f, 0.04f );
        soft( enamel, Wine, place( 0.0f, 1.0f, -0.6f ), 0.55f, 0.13f, 0.45f, 0.08f );
        soft( enamel, Wine, place( 0.0f, 1.75f, -0.95f, 0.0f, -0.1f ), 0.55f, 0.72f, 0.13f, 0.1f );
        for ( float s : { -0.68f, 0.68f } ) soft( enamel, Ochre, place( s, 1.25f, -0.6f ), 0.13f, 0.14f, 0.45f, 0.06f );
        for ( float s : { -0.3f, 0.3f } ) ball( metal, Copper, s, 2.6f, -0.95f, { 0.14f, 0.14f, 0.14f } );
        for ( int i = 0; i < 40; ++i )
        {
            const float s = i % 2 ? 1.0f : -1.0f, x = s * ( 2.4f + rnd( i ) * 2.0f ), z = -0.7f + rnd( i + 50 ) * 0.8f;
            if ( i % 4 < 2 )
                rod( metal, Copper, x, 0.08f + 0.22f * rnd( i + 9 ), z, 0.07f, 0.6f, 8 );
            else
                box( rust, paints[i % 6], place( x, 0.14f + 0.25f * rnd( i + 7 ), z, rnd( i + 3 ) * 3.0f ), 0.22f,
                     0.11f, 0.16f );
        }
        light( 0.0f, 2.8f, 0.6f, "amber", 4.0f, 5.0f );
        for ( float x = -4.4f; x <= 4.4f; x += 1.1f ) block( x, -0.9f, 0.75f );
    }
    else if ( name == "aw_fire" )
    {
        fire( -0.3f, 0.45f, 3.2f );
        for ( int i = 0; i < 4; ++i )
            box( rust, paints[( i + v ) % 6], place( 0.45f + 0.04f * i, 0.07f + i * 0.09f, 0.45f, 0.4f * i ), 0.36f,
                 0.04f, 0.18f );
    }
    else if ( name == "aw_scrap" )
    {
        // A heap of cut-offs in the ships' colours.
        for ( int i = 0; i < 26; ++i )
        {
            const float a = i * 2.4f, r = 1.1f * sqrtf( rnd( i + v ) ), y = 0.55f * ( 1.0f - r / 1.25f );
            if ( i % 4 == 0 )
                pipe( metal, Plate,
                      { { r * cosf( a ) - 0.4f, y + 0.05f, 0.6f + r * sinf( a ) * 0.4f },
                        { r * cosf( a ) + 0.4f, y + 0.25f, 0.6f + r * sinf( a ) * 0.4f } },
                      0.07f );
            else
                box( rust, paints[( i + v ) % 6],
                     by( place( r * cosf( a ), y + 0.06f, 0.6f + r * sinf( a ) * 0.45f, a ), 0.0f, 0.0f, 0.0f,
                         ( rnd( i + 5 ) - 0.5f ) * 0.9f ),
                     0.28f, 0.035f, 0.18f );
        }
        for ( float x : { -0.6f, 0.6f } ) block( x, 0.6f, 0.65f );
    }
    else if ( name == "aw_gas" )
    {
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.6f + i * 0.4f;
            cyl( enamel, ( i + v ) % 2 ? Brick : Teal, x, 0.0f, 0.35f, 0.16f, 1.3f, 14 );
            ball( metal, Steel, x, 1.35f, 0.35f, { 0.08f, 0.08f, 0.08f } );
        }
        box( metal, Signal, place( 0.0f, 0.85f, 0.53f ), 0.85f, 0.035f, 0.02f );
        for ( float x : { -0.45f, 0.45f } ) block( x, 0.35f, 0.42f );
    }
    else if ( name == "aw_husk" )
    {
        // One dead spider by itself.
        spider( 0.0f, 0.8f, 0.4f + 0.7f * ( v % 4 ), v + 11u );
        block( 0.0f, 0.8f, 0.7f );
    }
    else
        return false;
    // Each landmark as large as its room asks (the camera sees 14 m of floor): lamps, blocks and pictures with it.
    static const struct
    {
        const char *m_name;
        float       m_factor;
    } Larger[] = { { "aw_winch", 1.15f }, { "aw_camp", 1.15f },    { "aw_hull", 1.15f },   { "aw_cutter", 1.20f },
                   { "aw_press", 1.20f }, { "aw_spiders", 1.15f }, { "aw_bridge", 1.25f }, { "aw_tags", 1.20f },
                   { "aw_cage", 1.20f },  { "aw_mess", 1.30f },    { "aw_chair", 1.35f },  { "aw_throne", 1.20f } };
    for ( const auto &large : Larger )
        if ( name == large.m_name ) grow( from, large.m_factor );
    return true;
}

}   // namespace spaceopera

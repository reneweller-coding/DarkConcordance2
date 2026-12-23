/**
 * @file LevelSkerra.cpp
 * @brief   What the rooms of the aurora world Skerra are known by (sets/skerra.txt): the lander standing in its own
 *          reflection, the guyed antenna, the split ridge of black glass, the mast the aurora crawls down, the snow fence
 *          with the shielded hut, the screened box LOTSE waits out the storms in, the great ear, the listeners' desk, the
 *          tape wall, the file carousel, the paper burner, Varn's room with the copy in its case, and the shelter of
 *          black glass with one table.
 * @details Built with a piece's frame (LevelPieces.h). Outside black glass under green and violet light, inside the warm
 *          brown and amber of old recorders.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::skerra( const std::string &name, unsigned v )
{
    if ( name.rfind( "sk_", 0 ) != 0 ) return false;
    const Color   Glass = { 30, 36, 52, 255 }, GlassLit = { 62, 84, 110, 255 }, Frost = { 196, 214, 228, 255 };
    const Color   Hullc = { 176, 186, 196, 255 }, Slate = { 70, 82, 102, 255 }, Night = { 22, 24, 32, 255 };
    const Color   Gold = { 196, 160, 88, 255 }, Olive = { 98, 110, 90, 255 }, Teak = { 122, 92, 70, 255 };
    const Color   Cream = { 218, 208, 184, 255 }, Brick = { 172, 74, 54, 255 }, Paper = { 232, 226, 208, 255 };
    const Color   Silver = { 160, 170, 182, 255 }, Char = { 46, 40, 38, 255 };
    const Vector4 Aurora = { 0.5f, 4.6f, 2.0f, 0.0f }, Violet = { 2.6f, 0.9f, 4.6f, 0.0f },
                  Warm = { 4.6f, 2.5f, 0.8f, 0.0f }, Fire = { 6.0f, 2.0f, 0.3f, 0.0f },
                  White = { 3.4f, 3.8f, 4.4f, 0.0f }, Alarm = { 5.2f, 0.3f, 0.12f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    (void)v;

    // A blade of black glass: a leaning pointed body, a thread of the sky's light up one edge.
    auto shard = [&]( float x, float z, float r, float h, float lean, unsigned k )
    {
        const float dx = lean * h * ( rnd( k ) - 0.3f ), dz = 0.25f * h * ( rnd( k + 1 ) - 0.5f );
        pipe( enamel, k % 3 == 0 ? GlassLit : Glass, { { x, 0.0f, z }, { x + dx * 0.5f, h * 0.55f, z + dz * 0.5f } },
              r );
        pipe( enamel, Glass,
              { { x + dx * 0.5f, h * 0.55f, z + dz * 0.5f }, { x + dx * 0.8f, h * 0.82f, z + dz * 0.8f } }, r * 0.66f );
        pipe( enamel, GlassLit, { { x + dx * 0.8f, h * 0.82f, z + dz * 0.8f }, { x + dx, h, z + dz } }, r * 0.28f );
        pipe( enamel, k % 2 ? Color{ 80, 230, 170, 255 } : Color{ 170, 110, 240, 255 },
              { { x + r * 0.85f, h * 0.1f, z + r * 0.5f },
                { x + dx * 0.8f + r * 0.4f, h * 0.8f, z + dz * 0.8f + r * 0.3f } },
              0.022f );
    };
    // A headset on a desk or a hook.
    auto headset = [&]( float x, float y, float z )
    {
        hoop( metal, Night, x, y + 0.06f, z, 0.15f, 0.0f, PI, 0.022f );
        for ( float s : { -0.15f, 0.15f } )
            ball( enamel, Night, x + s, y + 0.06f, z, { 0.07f, 0.09f, 0.07f }, 0.0f, 8 );
    };
    // A reel of tape facing the front.
    auto reel = [&]( float x, float y, float z, float r, float turn )
    {
        drum( metal, Silver, x, y, z, r, 0.07f, 0.0f, 24 );
        drum( enamel, Char, x, y, z + 0.025f, r * 0.76f, 0.04f, 0.0f, 24 );
        drum( metal, Silver, x, y, z + 0.06f, r * 0.28f, 0.05f, 0.0f, 16 );
        for ( int i = 0; i < 3; ++i )
            box( metal, Silver, by( place( x, y, z + 0.075f ), 0, 0, 0, turn + i * PI / 3.0f ), r * 0.82f, r * 0.07f,
                 0.008f );
    };
    // A shielded hut's face: ribbed slate plate with a round hatch and its lamp.
    auto hutface = [&]( float x0, float x1, float z, float high )
    {
        const int   n = std::max( 1, (int)( ( x1 - x0 ) / 0.7f ) );
        const float w = ( x1 - x0 ) / n;
        for ( int i = 0; i < n; ++i )
            soft( metal, i % 2 ? Slate : Olive, place( x0 + ( i + 0.5f ) * w, high * 0.5f, z - ( i % 2 ) * 0.05f ),
                  w * 0.48f, high * 0.5f, 0.12f, 0.06f );
        soft( metal, Night, place( ( x0 + x1 ) * 0.5f, high + 0.08f, z ), ( x1 - x0 ) * 0.52f, 0.1f, 0.24f, 0.04f );
    };

    m_painted = true;
    if ( name == "sk_lander" )
    {
        // The boat that brought one down, on four legs on the black glass; under it, faint and upside down, its picture.
        for ( float sx : { -2.6f, 2.6f } )
            for ( float sz : { 0.9f, 3.5f } )
            {
                pipe( metal, Silver, { { sx * 0.7f, 1.6f, 2.2f + ( sz - 2.2f ) * 0.5f }, { sx, 0.1f, sz } }, 0.11f );
                cyl( metal, Gold, sx, 0.0f, sz, 0.45f, 0.1f, 16 );
                block( sx, sz, 0.45f );
            }
        soft( enamel, Hullc, place( 0.0f, 2.1f, 2.2f ), 2.5f, 0.75f, 1.35f, 0.55f );
        soft( enamel, Hullc, place( -2.9f, 1.95f, 2.2f ), 0.85f, 0.5f, 0.85f, 0.42f );
        soft( metal, Gold, place( 0.0f, 1.35f, 2.2f ), 2.1f, 0.2f, 1.2f, 0.1f );
        for ( float z : { 3.56f, 0.85f } ) glow( -0.3f, 2.3f, z, { 1.5f, 0.13f, 0.01f }, White );
        glow( -3.75f, 2.05f, 2.2f, { 0.01f, 0.16f, 0.45f }, White );
        for ( float z : { 1.3f, 3.1f } )
        {
            drum( metal, Night, 2.75f, 2.1f, z, 0.5f, 0.7f, PI * 0.5f );
            drum( enamel, Slate, 2.6f, 2.1f, z, 0.56f, 0.2f, PI * 0.5f );
        }
        box( enamel, Brick, place( 0.0f, 2.86f, 2.2f ), 2.0f, 0.03f, 0.2f );
        // The ramp, down to the front.
        soft( metal, Slate, by( place( 0.9f, 0.62f, 4.1f ), 0, 0, 0 ), 0.75f, 0.05f, 0.02f, 0.01f );
        for ( int i = 0; i < 9; ++i )
            box( metal, i % 2 ? Night : Silver, place( 0.9f, 1.3f - i * 0.15f, 3.55f + i * 0.14f ), 0.7f, 0.05f,
                 0.08f );
        // The reflection: the hull's light lying in the glass.
        for ( int i = 0; i < 7; ++i )
            glow( -2.4f + i * 0.8f, 0.008f, 4.9f + 0.18f * rnd( i ), { 0.34f - 0.02f * i, 0.004f, 0.07f },
                  i % 2 ? Vector4{ 1.0f, 1.4f, 2.0f, 0.0f } : Vector4{ 0.3f, 1.8f, 1.0f, 0.0f } );
        // Its stores put out.
        for ( int i = 0; i < 5; ++i )
            soft( enamel, i % 2 ? Olive : Cream, place( -3.9f + ( i % 3 ) * 0.7f, 0.28f + ( i / 3 ) * 0.52f, 4.2f ),
                  0.32f, 0.26f, 0.34f, 0.06f );
        block( -3.2f, 4.2f, 0.85f );
        for ( float x : { -1.2f, 0.4f, 1.8f } ) block( x, 2.2f, 1.1f );
        light( 0.0f, 3.6f, 4.0f, "white", 5.0f, 6.0f );
        light( -4.0f, 2.2f, 2.0f, "teal", 3.6f, 4.6f );
        light( 4.0f, 2.4f, 2.0f, "violet", 3.6f, 4.6f );
        light( 0.0f, 0.9f, 2.2f, "amber", 2.6f, 3.2f );
    }
    else if ( name == "sk_guy" )
    {
        // The long antenna: a lattice mast held by guys to three anchors let into the glass, lamps up it, the lead to
        // its cabinet.
        truss( metal, Silver, { 0.0f, 0.0f, 2.0f }, { 0.0f, 5.6f, 2.0f }, 0.34f, 0.05f );
        for ( float y : { 2.2f, 3.8f, 5.4f } )
        {
            rod( metal, Silver, 0.0f, y, 2.0f, 0.04f, 2.6f - y * 0.22f, 8 );
            glow( 0.0f, y + 0.14f, 2.3f, { 0.07f, 0.07f, 0.07f }, y > 5.0f ? Alarm : Aurora );
        }
        const Vector3 Feet[4] = {
            { -4.3f, 0.0f, 0.7f }, { 4.3f, 0.0f, 0.7f }, { -3.0f, 0.0f, 4.3f }, { 3.0f, 0.0f, 4.3f }
        };
        for ( const Vector3 &f : Feet )
        {
            for ( float y : { 3.2f, 5.2f } ) pipe( metal, Frost, { { 0.0f, y, 2.0f }, { f.x, 0.3f, f.z } }, 0.022f );
            soft( enamel, Gold, place( f.x, 0.18f, f.z ), 0.38f, 0.18f, 0.38f, 0.08f );
            drum( metal, Night, f.x, 0.42f, f.z, 0.17f, 0.18f );
            glow( f.x, 0.4f, f.z + 0.4f, { 0.06f, 0.06f, 0.01f }, Warm );
            block( f.x, f.z, 0.45f );
        }
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            shard( 0.9f * cosf( a ), 2.0f + 0.9f * sinf( a ), 0.18f, 0.55f + 0.5f * rnd( i ), 0.6f, i + 3 );
        }
        soft( enamel, Olive, place( 2.0f, 0.65f, 1.2f ), 0.55f, 0.65f, 0.34f, 0.08f );
        show( "sk_wave", place( 2.0f, 0.95f, 1.2f ), 0.0f, 0.44f, 0.26f, 0.36f, false );
        pipe( metal, Night, { { 1.45f, 0.3f, 1.3f }, { 0.8f, 0.05f, 1.7f }, { 0.2f, 0.3f, 2.0f } }, 0.06f );
        light( 0.0f, 4.0f, 3.4f, "teal", 5.0f, 6.0f );
        light( 2.0f, 1.8f, 2.4f, "soft", 3.0f, 3.6f );
        light( -3.0f, 2.2f, 2.8f, "violet", 3.0f, 4.2f );
        block( 0.0f, 2.0f, 0.8f );
        block( 2.0f, 1.2f, 0.65f );
    }
    else if ( name == "sk_ridge" )
    {
        // The split ridge: a wall of black glass blades twice a man's height, cleft in the middle, green fire of the
        // sky standing in the cleft.
        for ( int i = 0; i < 46; ++i )
        {
            const float side = i % 2 ? 1.0f : -1.0f;
            const float o = 0.75f + 4.0f * rnd( i );
            const float h = ( 3.8f - o * 0.52f ) * ( 0.55f + 0.6f * rnd( i + 9 ) );
            shard( side * o, 0.5f + 2.0f * rnd( i + 21 ), 0.24f + 0.26f * rnd( i + 5 ), h, side * 0.45f, i * 7 + 2 );
        }
        for ( int i = 0; i < 16; ++i )
            ball( enamel, i % 3 ? Glass : GlassLit, -4.4f + 8.8f * rnd( i + 80 ), 0.1f, 2.9f + 1.1f * rnd( i + 90 ),
                  { 0.2f + 0.2f * rnd( i ), 0.12f, 0.2f }, 0.5f, 6 );
        for ( int i = 0; i < 9; ++i )
            glow( 0.35f * sinf( i * 1.3f ), 0.012f, 0.5f + i * 0.42f, { 0.2f - 0.012f * i, 0.008f, 0.22f }, Aurora );
        column( 0.0f, 1.5f, 0.7f, 0.09f, 1.4f, Aurora );
        light( 0.0f, 1.8f, 1.6f, "teal", 6.5f, 5.0f, 0.12f );
        light( -3.0f, 3.0f, 3.6f, "violet", 4.0f, 5.0f );
        light( 3.0f, 3.0f, 3.6f, "cold", 4.0f, 5.0f );
        for ( float x : { -3.8f, -2.6f, -1.4f, 1.4f, 2.6f, 3.8f } ) block( x, 1.4f, 0.85f );
    }
    else if ( name == "sk_mast" )
    {
        // The collector the aurora crawls down: a tall spindle in three hoops on a tripod, curtains of green and violet
        // light standing from it, the cables into the ground.
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.094f + 0.5f;
            pipe( metal, Silver, { { 2.3f * cosf( a ), 0.0f, 2.4f + 2.0f * sinf( a ) }, { 0.0f, 2.3f, 2.4f } }, 0.13f );
            cyl( metal, Gold, 2.3f * cosf( a ), 0.0f, 2.4f + 2.0f * sinf( a ), 0.34f, 0.2f, 14 );
            block( 2.3f * cosf( a ), 2.4f + 2.0f * sinf( a ), 0.36f );
        }
        lathe( enamel, Hullc, 0.0f, 0.0f, 2.4f,
               { { 0.7f, 0.0f }, { 0.35f, 0.5f }, { 0.24f, 3.8f }, { 0.4f, 4.3f }, { 0.05f, 5.4f } }, 20 );
        for ( int i = 0; i < 3; ++i )
        {
            const float y = 2.6f + i * 0.85f, r = 1.55f - i * 0.36f;
            arc( metal, Gold, 0.0f, y, 2.4f, r, 0.0f, 2.0f * PI, 0.08f );
            for ( int k = 0; k < 10; ++k )
                glow( r * cosf( k * 0.628f ), y, 2.4f + r * sinf( k * 0.628f ), { 0.07f, 0.04f, 0.07f },
                      i == 1 ? Violet : Aurora );
        }
        column( 0.0f, 5.35f, 2.4f, 0.22f, 0.22f, Aurora );
        for ( float s : { -1.0f, 1.0f } )
            for ( int i = 0; i < 11; ++i )
            {
                const float x = s * ( 1.3f + i * 0.3f ), z = 1.2f + 0.5f * sinf( i * 0.9f + s );
                const float h = 0.45f + 0.6f * rnd( i + (int)( s * 9 ) + 30 );
                glow( x, 4.6f - i * 0.17f - h, z, { 0.045f, h, 0.02f }, i % 3 == 2 ? Violet : Aurora );
            }
        for ( float a : { 0.2f, 1.9f, 4.1f } )
            pipe( metal, Night,
                  { { 0.5f * cosf( a ), 0.2f, 2.4f + 0.5f * sinf( a ) },
                    { 2.2f * cosf( a + 0.3f ), 0.06f, 2.4f + 1.9f * sinf( a + 0.3f ) },
                    { 4.2f * cosf( a ), 0.04f, 2.4f + 2.4f * sinf( a ) } },
                  0.07f );
        light( 0.0f, 4.4f, 3.6f, "green", 5.0f, 6.5f, 0.15f );
        light( -3.4f, 2.6f, 2.6f, "violet", 4.0f, 5.0f );
        light( 3.4f, 2.6f, 2.6f, "teal", 4.0f, 5.0f );
        block( 0.0f, 2.4f, 0.75f );
    }
    else if ( name == "sk_fence" )
    {
        // The snow fence in front of a shielded hut: slat panels staggered, drifts behind them, the hut's hatch and its
        // storm lamp.
        hutface( -2.6f, 2.6f, 0.2f, 2.5f );
        drum( metal, Night, -0.3f, 1.2f, 0.36f, 0.95f, 0.14f );
        drum( enamel, Brick, -0.3f, 1.2f, 0.45f, 0.78f, 0.1f );
        wheel( Cream, -0.3f, 1.2f, 0.56f, 0.34f );
        soft( enamel, Night, place( 1.5f, 1.6f, 0.36f ), 0.5f, 0.3f, 0.06f, 0.04f );
        glow( 1.5f, 1.6f, 0.43f, { 0.4f, 0.2f, 0.006f }, Warm );
        glow( -0.3f, 2.85f, 0.3f, { 0.2f, 0.13f, 0.16f }, Alarm );
        for ( int k = 0; k < 4; ++k )
        {
            const float x = -3.5f + k * 2.35f, z = k % 2 ? 3.2f : 2.6f;
            for ( float s : { -0.95f, 0.95f } )
                pipe( metal, Silver, { { x + s, 0.0f, z }, { x + s, 1.45f, z } }, 0.055f );
            for ( int i = 0; i < 5; ++i )
                box( metal, k % 2 ? Teak : Brick, place( x, 0.3f + i * 0.26f, z + 0.04f ), 0.98f, 0.075f, 0.025f );
            for ( int i = 0; i < 4; ++i )
                ball( enamel, Frost, x - 0.7f + i * 0.45f, 0.05f, z - 0.34f,
                      { 0.36f, 0.17f + 0.08f * rnd( k * 5 + i ), 0.3f }, 0.3f, 7 );
            block( x - 0.5f, z, 0.4f );
            block( x + 0.5f, z, 0.4f );
        }
        light( -0.3f, 2.8f, 1.4f, "amber", 5.0f, 4.4f );
        light( -3.4f, 2.4f, 4.0f, "cold", 3.6f, 4.8f );
        light( 3.4f, 2.4f, 4.0f, "teal", 3.6f, 4.8f );
        for ( float x = -2.2f; x <= 2.3f; x += 1.1f ) block( x, 0.3f, 0.55f );
    }
    else if ( name == "sk_box" )
    {
        // The screened box: a cage of copper mesh with a metal chest in it, a drone's parts laid out, a counter of
        // seconds.
        soft( metal, Night, place( 0.0f, 0.07f, 1.5f ), 1.9f, 0.07f, 1.15f, 0.03f );
        for ( float x : { -1.85f, -0.62f, 0.62f, 1.85f } )
        {
            pipe( metal, Gold, { { x, 0.1f, 0.4f }, { x, 2.4f, 0.4f }, { x, 2.4f, 2.6f }, { x, 0.1f, 2.6f } }, 0.045f );
        }
        for ( float y : { 0.7f, 1.3f, 1.9f, 2.4f } ) rod( metal, Gold, 0.0f, y, 0.4f, 0.022f, 3.7f, 6 );
        rod( metal, Gold, 0.0f, 2.4f, 2.6f, 0.04f, 3.7f, 6 );
        soft( enamel, Olive, place( -0.5f, 0.55f, 1.2f ), 0.75f, 0.42f, 0.5f, 0.12f );
        for ( float x : { -1.0f, 0.0f } ) box( metal, Silver, place( x, 0.55f, 1.73f ), 0.07f, 0.44f, 0.02f );
        glow( -0.5f, 0.75f, 1.74f, { 0.14f, 0.05f, 0.01f }, Aurora );
        // The fallen drone.
        ball( enamel, Hullc, 1.1f, 0.34f, 1.8f, { 0.36f, 0.2f, 0.36f }, 0.0f, 12 );
        for ( float a : { 0.6f, 2.4f, 4.0f } )
        {
            pipe( metal, Night, { { 1.1f, 0.34f, 1.8f }, { 1.1f + 0.6f * cosf( a ), 0.2f, 1.8f + 0.6f * sinf( a ) } },
                  0.03f );
            cyl( metal, Silver, 1.1f + 0.6f * cosf( a ), 0.2f, 1.8f + 0.6f * sinf( a ), 0.18f, 0.02f, 12 );
        }
        soft( enamel, Night, place( 1.2f, 1.55f, 0.42f ), 0.5f, 0.28f, 0.05f, 0.03f );
        show( "sk_wave", place( 1.2f, 1.55f, 0.42f ), 0.0f, 0.44f, 0.22f, 0.06f, false );
        light( -0.4f, 2.1f, 1.9f, "soft", 7.5f, 6.0f );
        light( 0.0f, 3.5f, 4.0f, "amber", 6.0f, 8.0f );
        for ( float x : { -2.5f, 2.5f } ) light( x, 3.0f, 3.0f, "soft", 4.0f, 6.0f );
        light( 1.4f, 1.0f, 2.6f, "teal", 2.4f, 2.8f );
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, 1.3f, 0.75f );
    }
    else if ( name == "sk_ear" )
    {
        // The great ear: a dish as wide as a house front tipped at the sky on its yoke, the feed horn on three struts,
        // the drive with its gears.
        cyl( enamel, Slate, 0.0f, 0.0f, 1.7f, 1.6f, 0.45f, 32 );
        cyl( metal, Silver, 0.0f, 0.45f, 1.7f, 1.35f, 0.16f, 32 );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Olive, place( s * 0.95f, 1.5f, 1.3f ), 0.22f, 0.95f, 0.34f, 0.1f );
            drum( metal, Gold, s * 1.22f, 2.3f, 1.3f, 0.32f, 0.3f, PI * 0.5f );
        }
        // The dish: rings of a shallow bowl, leaning back.
        const Matrix bowl = place( 0.0f, 2.85f, 1.7f, 0.0f, 0.75f );
        metal.m_color = tone( metal, Hullc );
        const float Ring[6] = { 0.45f, 1.05f, 1.65f, 2.2f, 2.75f, 3.2f };
        for ( int k = 0; k < 6; ++k )
        {
            const float r = Ring[k], o = 0.02f * r * r * 4.0f;
            const int   n = 10 + k * 6;
            for ( int i = 0; i < n; ++i )
            {
                const float a = 2.0f * PI * i / n;
                box( enamel, ( i + k ) % 2 ? Hullc : Frost,
                     MatrixMultiply(
                         MatrixMultiply( MatrixRotateY( -a ), MatrixTranslate( r * cosf( a ), o, r * sinf( a ) ) ),
                         bowl ),
                     0.31f, 0.05f, PI * r / n * 1.04f );
            }
        }
        const Vector3 Focus = Vector3Transform( { 0.0f, 1.9f, 0.0f }, bowl );
        const Vector3 Local = { Vector3DotProduct( Vector3Subtract( Focus, m_at ), R ), Focus.y - m_at.y,
                                Vector3DotProduct( Vector3Subtract( Focus, m_at ), F ) };
        for ( float a : { 0.5f, 2.6f, 4.7f } )
        {
            const Vector3 rim = Vector3Transform( { 3.1f * cosf( a ), 0.75f, 3.1f * sinf( a ) }, bowl );
            const Vector3 l = { Vector3DotProduct( Vector3Subtract( rim, m_at ), R ), rim.y - m_at.y,
                                Vector3DotProduct( Vector3Subtract( rim, m_at ), F ) };
            pipe( metal, Silver, { l, Local }, 0.05f );
        }
        ball( metal, Gold, Local.x, Local.y, Local.z, { 0.24f, 0.24f, 0.24f }, 0.0f, 12 );
        glow( Local.x, Local.y + 0.3f, Local.z, { 0.08f, 0.08f, 0.08f }, Alarm );
        soft( enamel, Olive, place( 3.4f, 0.75f, 1.6f ), 0.55f, 0.75f, 0.45f, 0.1f );
        show( "sk_wave", place( 3.4f, 1.1f, 1.6f ), 0.0f, 0.45f, 0.28f, 0.47f, false );
        pipe( metal, Night, { { 2.85f, 0.4f, 1.6f }, { 2.0f, 0.1f, 2.4f }, { 1.2f, 0.4f, 2.2f } }, 0.08f );
        light( 0.0f, 3.4f, 4.6f, "white", 5.0f, 6.0f );
        light( -3.6f, 2.4f, 2.6f, "violet", 4.0f, 4.8f );
        light( 3.4f, 2.2f, 2.8f, "teal", 4.0f, 4.4f );
        block( 0.0f, 1.7f, 1.65f );
        block( 3.4f, 1.6f, 0.65f );
    }
    else if ( name == "sk_desks" )
    {
        // The listeners' desk: a long bent console, three places with headphones and needles, the spectrum over it all.
        soft( enamel, Night, place( 0.0f, 2.1f, 0.22f ), 3.1f, 0.8f, 0.1f, 0.06f );
        show( "sk_wave", place( 0.0f, 2.1f, 0.22f ), 0.0f, 2.95f, 0.7f, 0.11f, false );
        for ( int k = -2; k <= 2; ++k )
        {
            const float x = k * 1.55f, z = 1.1f + 0.14f * k * k, spin = -0.14f * k;
            soft( enamel, Teak, place( x, 0.45f, z, spin ), 0.76f, 0.45f, 0.4f, 0.07f );
            soft( enamel, Olive, MatrixMultiply( MatrixRotateX( 0.35f ), place( x, 1.0f, z - 0.12f, spin ) ), 0.72f,
                  0.05f, 0.34f, 0.03f );
            for ( float o : { -0.36f, 0.0f, 0.36f } )
                gauge( x + o, 1.14f, z - 0.1f, 0.11f, rnd( k * 3 + (int)( o * 9 ) + 30 ) - 0.5f );
            headset( x + 0.2f, 0.92f, z + 0.32f );
            glow( x - 0.5f, 0.95f, z + 0.3f, { 0.04f, 0.04f, 0.04f }, k % 2 ? Aurora : Warm );
            block( x, z, 0.7f );
        }
        for ( float x : { -1.55f, 1.55f } )
        {
            cyl( metal, Night, x, 0.0f, 2.45f, 0.24f, 0.45f, 12 );
            someone( cloth, x < 0 ? Olive : Slate, { 206, 170, 130, 255 }, x, 0.46f, 2.45f, PI, true );
            headset( x, 1.32f, 2.45f );
            block( x, 2.45f, 0.4f );
        }
        for ( float x : { -3.6f, 3.6f } )
        {
            pipe( metal, Gold, { { x, 0.0f, 0.5f }, { x, 2.2f, 0.5f } }, 0.05f );
            lathe( enamel, Brick, x, 2.1f, 0.5f, { { 0.3f, 0.0f }, { 0.2f, 0.2f }, { 0.04f, 0.28f } }, 16 );
            glow( x, 2.11f, 0.5f, { 0.19f, 0.008f, 0.19f }, Warm );
        }
        light( -2.2f, 2.4f, 2.4f, "amber", 5.4f, 5.0f );
        light( 2.2f, 2.4f, 2.4f, "amber", 5.4f, 5.0f );
        light( 0.0f, 3.2f, 1.2f, "teal", 2.4f, 4.0f );
    }
    else if ( name == "sk_tapes" )
    {
        // The tape wall: tall recorders side by side, their reels, their meters and lamps, boxes of tape before them.
        for ( int k = 0; k < 6; ++k )
        {
            const float x = -3.9f + k * 1.56f;
            soft( enamel, k % 2 ? Teak : Olive, place( x, 1.6f, 0.4f ), 0.75f, 1.6f, 0.34f, 0.08f );
            reel( x, 2.65f, 0.78f, 0.42f, k * 0.5f );
            reel( x, 1.7f, 0.78f, 0.42f, k * 0.9f + 0.4f );
            box( metal, Night, place( x + 0.55f, 2.17f, 0.77f ), 0.012f, 0.5f, 0.008f );
            soft( enamel, Cream, place( x, 0.82f, 0.76f ), 0.58f, 0.26f, 0.03f, 0.02f );
            for ( float o : { -0.28f, 0.28f } )
                gauge( x + o, 0.84f, 0.8f, 0.16f, rnd( k * 5 + (int)( o * 9 ) + 40 ) - 0.5f );
            for ( int i = 0; i < 4; ++i )
                glow( x - 0.36f + i * 0.24f, 0.38f, 0.76f, { 0.05f, 0.035f, 0.01f },
                      ( k + i ) % 4 == 0 ? Alarm : ( ( k + i ) % 3 ? Warm : Aurora ) );
        }
        for ( int i = 0; i < 12; ++i )
            soft( enamel, i % 3 ? Cream : Brick,
                  place( -3.7f + ( i % 6 ) * 0.34f + ( i / 6 ) * 4.6f, 0.08f + ( i % 3 ) * 0.15f, 1.5f ), 0.15f, 0.07f,
                  0.2f, 0.02f );
        light( -2.6f, 3.0f, 2.2f, "amber", 4.6f, 4.6f );
        light( 2.6f, 3.0f, 2.2f, "amber", 4.6f, 4.6f );
        light( 0.0f, 1.4f, 2.4f, "soft", 2.8f, 3.6f );
        for ( float x = -3.9f; x <= 4.0f; x += 1.3f ) block( x, 0.5f, 0.7f );
    }
    else if ( name == "sk_carousel" )
    {
        // The file carousel: the whole operation in one drum of hanging folders that turns, two decks of them, the one
        // drawn out lying lit on the reading flap.
        cyl( metal, Night, 0.0f, 0.0f, 2.3f, 2.3f, 0.18f, 40 );
        cyl( metal, Silver, 0.0f, 0.18f, 2.3f, 0.45f, 2.7f, 20 );
        for ( int d = 0; d < 2; ++d )
        {
            const float y = 0.75f + d * 1.15f, r = 2.0f - d * 0.45f;
            arc( metal, Gold, 0.0f, y + 0.38f, 2.3f, r, 0.0f, 2.0f * PI, 0.06f );
            const int n = 40 - d * 10;
            for ( int i = 0; i < n; ++i )
            {
                if ( d == 0 && i % n == 10 ) continue;
                const float a = 2.0f * PI * i / n;
                soft( enamel, i % 7 == 3 ? Brick : ( i % 2 ? Cream : Teak ),
                      place( ( r - 0.3f ) * cosf( a ), y, 2.3f + ( r - 0.3f ) * sinf( a ), PI * 0.5f - a ), 0.06f,
                      0.34f, 0.32f, 0.02f );
            }
        }
        cyl( enamel, Olive, 0.0f, 2.9f, 2.3f, 1.2f, 0.14f, 32 );
        glow( 0.0f, 3.1f, 2.3f, { 0.3f, 0.07f, 0.3f }, Warm );
        soft( enamel, Olive, place( 0.0f, 0.85f, 4.75f ), 0.8f, 0.05f, 0.4f, 0.02f );
        box( metal, Night, place( 0.0f, 0.42f, 4.75f ), 0.1f, 0.42f, 0.1f );
        show( "sk_file", place( 0.0f, 0.92f, 4.75f ), 0.0f, 0.55f, 0.34f, 0.0f, true );
        for ( float x : { -3.4f, 3.4f } )
        {
            soft( enamel, Slate, place( x, 1.1f, 0.9f ), 0.65f, 1.1f, 0.4f, 0.06f );
            for ( int i = 0; i < 4; ++i )
            {
                box( metal, Night, place( x, 0.35f + i * 0.5f, 1.31f ), 0.55f, 0.2f, 0.008f );
                box( metal, Gold, place( x, 0.42f + i * 0.5f, 1.34f ), 0.18f, 0.03f, 0.015f );
            }
            block( x, 0.9f, 0.75f );
        }
        light( 0.0f, 3.6f, 3.6f, "amber", 5.4f, 5.6f );
        light( -3.2f, 2.4f, 2.6f, "soft", 3.4f, 4.0f );
        light( 3.2f, 2.4f, 2.6f, "soft", 3.4f, 4.0f );
        block( 0.0f, 2.3f, 2.1f );
        block( 0.0f, 4.75f, 0.45f );
    }
    else if ( name == "sk_burner" )
    {
        // The paper burner, stopped half way: the squat furnace with its door open and the fire low, the hopper still
        // full, sacks and drifts of paper waiting.
        soft( enamel, Slate, place( -0.4f, 1.15f, 1.1f ), 1.45f, 1.15f, 0.85f, 0.25f );
        for ( float x : { -1.5f, 0.7f } ) box( metal, Night, place( x, 1.15f, 1.98f ), 0.07f, 1.05f, 0.03f );
        drum( metal, Night, -0.4f, 0.95f, 1.98f, 0.68f, 0.1f );
        glow( -0.4f, 0.95f, 2.05f, { 0.46f, 0.4f, 0.01f }, Fire );
        for ( int i = -2; i <= 2; ++i )
            box( metal, Night, place( -0.4f + i * 0.18f, 0.95f, 2.08f ), 0.03f, 0.52f, 0.012f );
        drum( metal, Iron, -1.35f, 0.95f, 2.3f, 0.66f, 0.08f, 1.15f );
        pipe( metal, Iron, { { -1.2f, 2.3f, 0.8f }, { -1.2f, 3.6f, 0.6f }, { -1.2f, 4.1f, 0.3f } }, 0.28f );
        lathe( metal, Silver, 0.35f, 2.3f, 1.1f, { { 0.34f, 0.0f }, { 0.75f, 0.62f }, { 0.8f, 0.66f } }, 4 );
        for ( int i = 0; i < 14; ++i )
            box( enamel, i % 4 ? Paper : Cream,
                 by( place( 0.35f + 0.8f * ( rnd( i ) - 0.5f ), 2.98f + 0.2f * rnd( i + 3 ),
                            1.1f + 0.7f * ( rnd( i + 5 ) - 0.5f ), 6.0f * rnd( i + 7 ) ),
                     0, 0, 0, 0.5f * ( rnd( i + 9 ) - 0.5f ) ),
                 0.19f, 0.012f, 0.14f );
        gauge( 0.6f, 1.6f, 2.0f, 0.2f, 0.7f, true );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = 2.0f + ( i % 3 ) * 0.8f, z = 0.8f + ( i / 3 ) * 0.9f;
            ball( cloth, i % 2 ? Cream : Teak, x, 0.42f, z, { 0.4f, 0.46f, 0.38f }, 0.25f, 9 );
            box( enamel, Paper, place( x, 0.9f, z, rnd( i ) * 3.0f ), 0.17f, 0.03f, 0.12f );
        }
        for ( int i = 0; i < 40; ++i )
            box( enamel, i % 9 == 4 ? Char : Paper,
                 place( -3.8f + 7.6f * rnd( i + 100 ), 0.012f + 0.001f * i, 2.4f + 1.5f * rnd( i + 140 ),
                        6.0f * rnd( i + 180 ) ),
                 0.15f, 0.006f, 0.11f );
        for ( int i = 0; i < 5; ++i )
            soft( enamel, i % 2 ? Teak : Brick,
                  place( -3.2f + 0.02f * i, 0.1f + i * 0.19f, 1.1f, 0.1f * ( i % 3 - 1 ) ), 0.42f, 0.09f, 0.32f,
                  0.03f );
        light( -0.4f, 1.3f, 2.9f, "fire", 6.0f, 4.8f, 0.3f );
        light( 1.8f, 3.2f, 2.6f, "soft", 4.0f, 4.6f );
        block( -0.4f, 1.1f, 1.45f );
        for ( float x : { 2.2f, 3.3f } ) block( x, 1.2f, 0.75f );
        block( -3.2f, 1.1f, 0.5f );
    }
    else if ( name == "sk_varn" )
    {
        // Varn's room: her narrow bed made square, the desk with one cup, and on its plinth in a glass case the copy of
        // a man, nineteen years old, lit from beneath.
        soft( cloth, Slate, place( -3.0f, 0.5f, 1.6f ), 0.62f, 0.14f, 1.3f, 0.1f );
        soft( metal, Night, place( -3.0f, 0.25f, 1.6f ), 0.66f, 0.12f, 1.34f, 0.04f );
        soft( cloth, Paper, place( -3.0f, 0.7f, 0.6f ), 0.42f, 0.09f, 0.24f, 0.08f );
        soft( cloth, Brick, place( -3.0f, 0.67f, 2.3f ), 0.64f, 0.05f, 0.55f, 0.04f );
        // The case.
        lathe( enamel, Night, 0.0f, 0.0f, 1.5f, { { 1.05f, 0.0f }, { 0.85f, 0.2f }, { 0.6f, 0.95f }, { 0.75f, 1.1f } },
               32 );
        glow( 0.0f, 1.12f, 1.5f, { 0.45f, 0.012f, 0.45f }, White );
        soft( enamel, Gold, place( 0.0f, 1.48f, 1.5f, 0.6f ), 0.22f, 0.3f, 0.22f, 0.04f );
        for ( float y : { 1.35f, 1.55f } ) glow( 0.0f, y, 1.5f, { 0.19f, 0.025f, 0.19f }, Aurora );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI * 0.5f + PI * 0.25f;
            pipe( metal, Silver,
                  { { 0.68f * cosf( a ), 1.1f, 1.5f + 0.68f * sinf( a ) },
                    { 0.68f * cosf( a ), 2.25f, 1.5f + 0.68f * sinf( a ) } },
                  0.028f );
        }
        arc( metal, Silver, 0.0f, 2.25f, 1.5f, 0.68f, 0.0f, 2.0f * PI, 0.035f );
        cyl( enamel, Night, 0.0f, 2.95f, 1.5f, 0.55f, 0.16f, 24 );
        glow( 0.0f, 2.94f, 1.5f, { 0.3f, 0.01f, 0.3f }, White );
        arc( enamel, Gold, 0.0f, 0.03f, 1.5f, 1.45f, 0.0f, 2.0f * PI, 0.035f );
        // The desk and the wall of the operation.
        soft( enamel, Teak, place( 2.9f, 0.8f, 1.9f ), 1.1f, 0.06f, 0.55f, 0.03f );
        for ( float x : { 1.95f, 3.85f } ) box( metal, Night, place( x, 0.38f, 1.9f ), 0.06f, 0.38f, 0.45f );
        cyl( enamel, Cream, 2.4f, 0.86f, 2.0f, 0.09f, 0.14f, 12 );
        show( "sk_file", place( 3.2f, 0.87f, 1.9f ), 0.0f, 0.45f, 0.28f, 0.0f, true );
        soft( enamel, Night, place( 2.7f, 2.0f, 0.22f ), 1.55f, 0.88f, 0.08f, 0.05f );
        show( "sk_plan", place( 2.7f, 2.0f, 0.22f ), 0.0f, 1.45f, 0.8f, 0.09f, false );
        soft( enamel, Slate, place( 2.9f, 0.5f, 3.0f ), 0.34f, 0.07f, 0.32f, 0.05f );
        soft( enamel, Slate, place( 2.9f, 1.05f, 3.32f ), 0.34f, 0.45f, 0.07f, 0.05f );
        box( metal, Night, place( 2.9f, 0.23f, 3.0f ), 0.08f, 0.22f, 0.08f );
        light( 0.0f, 2.6f, 2.8f, "white", 4.6f, 4.4f );
        light( 3.0f, 2.4f, 2.4f, "soft", 4.4f, 4.2f );
        light( -3.0f, 2.2f, 2.4f, "amber", 3.4f, 3.8f );
        for ( float z : { 0.8f, 1.8f } ) block( -3.0f, z, 0.7f );
        block( 0.0f, 1.5f, 0.95f );
        block( 2.4f, 1.9f, 0.6f );
        block( 3.4f, 1.9f, 0.6f );
        block( 2.9f, 3.0f, 0.4f );
    }
    else if ( name == "sk_shelter" )
    {
        // The shelter of black glass: slabs stood and leaned into a half round, green light in their joints, and in it
        // one long table with a lamp and two chairs.
        const Mark from = mark();
        for ( int i = 0; i < 9; ++i )
        {
            const float a = PI * ( 1.08f + 0.84f * i / 8.0f ), x = 4.4f * cosf( a ), z = 3.4f + 3.0f * sinf( a ),
                        spin = atan2f( -x, 3.4f - z ), h = 3.0f + 1.3f * sinf( PI * i / 8.0f );
            soft( enamel, i % 2 ? Glass : GlassLit,
                  MatrixMultiply( MatrixRotateX( 0.14f ), place( x, h * 0.5f, z, spin ) ), 0.62f, h * 0.5f, 0.17f,
                  0.06f );
            pipe( enamel, GlassLit, { { x * 1.02f, h, z + 0.2f }, { x * 0.82f, h + 0.55f, z + 0.85f } }, 0.13f );
            if ( i < 8 )
            {
                const float b = PI * ( 1.08f + 0.84f * ( i + 0.5f ) / 8.0f );
                column( 4.35f * cosf( b ), 1.3f, 3.4f + 2.95f * sinf( b ), 0.05f, 1.2f, i % 2 ? Violet : Aurora );
            }
            block( x, z, 0.65f );
        }
        soft( enamel, Night, place( 0.0f, 0.9f, 2.4f ), 2.0f, 0.08f, 0.6f, 0.04f );
        for ( float x : { -1.6f, 1.6f } ) soft( enamel, Glass, place( x, 0.42f, 2.4f ), 0.16f, 0.42f, 0.4f, 0.05f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Teak, place( s * 2.6f, 0.5f, 2.4f ), 0.32f, 0.07f, 0.34f, 0.05f );
            soft( enamel, Teak, place( s * 2.92f, 1.1f, 2.4f ), 0.07f, 0.55f, 0.34f, 0.04f );
            box( metal, Night, place( s * 2.6f, 0.22f, 2.4f ), 0.08f, 0.22f, 0.08f );
            block( s * 2.6f, 2.4f, 0.35f );
        }
        pipe( metal, Gold, { { 0.0f, 0.98f, 2.4f }, { 0.0f, 1.55f, 2.4f } }, 0.035f );
        lathe( enamel, Brick, 0.0f, 1.45f, 2.4f, { { 0.42f, 0.0f }, { 0.28f, 0.25f }, { 0.05f, 0.36f } }, 20 );
        glow( 0.0f, 1.46f, 2.4f, { 0.26f, 0.01f, 0.26f }, Warm );
        cyl( enamel, Cream, -0.8f, 0.98f, 2.5f, 0.09f, 0.14f, 10 );
        cyl( enamel, Cream, 0.8f, 0.98f, 2.3f, 0.09f, 0.14f, 10 );
        show( "sk_file", place( 0.6f, 0.99f, 2.55f ), 0.0f, 0.36f, 0.22f, 0.0f, true );
        light( 0.0f, 1.9f, 2.8f, "soft", 7.5f, 6.0f );
        light( -3.6f, 2.6f, 2.2f, "teal", 5.0f, 5.0f );
        light( 3.6f, 2.6f, 2.2f, "violet", 5.0f, 5.0f );
        light( 0.0f, 4.6f, 4.6f, "white", 5.0f, 9.0f );
        for ( float x : { -4.5f, 4.5f } ) light( x, 4.5f, 6.5f, "white", 5.0f, 10.0f );
        for ( float x = -1.3f; x <= 1.4f; x += 1.3f ) block( x, 2.4f, 0.65f );
        grow( from, 1.1f );
    }

    // ---- what stands about ----
    else if ( name == "sk_shards" )
    {
        for ( int i = 0; i < 5; ++i )
            shard( -0.6f + i * 0.3f, 0.35f + 0.35f * rnd( i + 4 ), 0.14f + 0.08f * rnd( i ),
                   0.45f + 0.75f * rnd( i + 2 ), 0.6f, i * 5 + 1 );
        block( 0.0f, 0.5f, 0.7f );
    }
    else if ( name == "sk_marker" )
    {
        // A way pole with its light, snow at its foot.
        ball( enamel, Frost, 0.0f, 0.04f, 0.45f, { 0.45f, 0.18f, 0.35f }, 0.3f, 7 );
        for ( int i = 0; i < 6; ++i ) cyl( metal, i % 2 ? Cream : Brick, 0.0f, i * 0.26f, 0.45f, 0.055f, 0.26f, 8 );
        glow( 0.0f, 1.66f, 0.45f, { 0.09f, 0.1f, 0.09f }, rnd( 2 ) > 0.5f ? Aurora : Warm );
        light( 0.0f, 1.8f, 0.9f, "soft", 1.8f, 2.6f );
        block( 0.0f, 0.45f, 0.35f );
    }
    else if ( name == "sk_cable" )
    {
        drum( metal, Night, -0.25f, 0.45f, 0.5f, 0.45f, 0.5f );
        for ( float z : { 0.22f, 0.78f } ) drum( enamel, Gold, -0.25f, 0.45f, z, 0.5f, 0.07f );
        pipe( metal, Night, { { -0.05f, 0.1f, 0.6f }, { 0.55f, 0.05f, 0.4f }, { 0.85f, 0.05f, 0.8f } }, 0.045f );
        soft( enamel, Olive, place( 0.6f, 0.22f, 0.75f, 0.4f ), 0.26f, 0.22f, 0.22f, 0.05f );
        block( 0.0f, 0.5f, 0.75f );
    }
    else if ( name == "sk_reels" )
    {
        for ( int i = 0; i < 9; ++i )
            soft( enamel, i % 3 == 0 ? Brick : ( i % 3 == 1 ? Cream : Teak ),
                  place( -0.45f + ( i / 4 ) * 0.45f, 0.08f + ( i % 4 ) * 0.15f, 0.45f, 0.08f * ( i % 3 - 1 ) ), 0.21f,
                  0.07f, 0.21f, 0.02f );
        reel( 0.62f, 0.3f, 0.65f, 0.3f, 0.4f );
        block( 0.0f, 0.45f, 0.65f );
    }
    else if ( name == "sk_files" )
    {
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.42f + ( i % 2 ) * 0.82f, y = 0.24f + ( i / 2 ) * 0.48f;
            if ( i == 3 ) continue;
            soft( enamel, i % 2 ? Cream : Teak, place( x, y, 0.45f, 0.12f * ( i - 1 ) ), 0.38f, 0.23f, 0.34f, 0.03f );
            box( enamel, Paper, place( x, y + 0.05f, 0.8f, 0.12f * ( i - 1 ) ), 0.16f, 0.07f, 0.008f );
        }
        for ( int i = 0; i < 5; ++i )
            box( enamel, Paper, place( -0.3f + i * 0.16f, 0.012f + 0.002f * i, 1.0f, i * 1.3f ), 0.14f, 0.006f, 0.1f );
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "sk_stool" )
    {
        cyl( metal, Night, -0.2f, 0.0f, 0.5f, 0.3f, 0.05f, 14 );
        cyl( metal, Silver, -0.2f, 0.05f, 0.5f, 0.05f, 0.42f, 8 );
        cyl( enamel, Brick, -0.2f, 0.47f, 0.5f, 0.3f, 0.1f, 14 );
        headset( -0.2f, 0.58f, 0.5f );
        pipe( metal, Gold, { { 0.6f, 0.0f, 0.3f }, { 0.6f, 1.45f, 0.3f } }, 0.03f );
        glow( 0.6f, 1.52f, 0.3f, { 0.1f, 0.09f, 0.1f }, Warm );
        light( 0.6f, 1.6f, 0.8f, "amber", 1.6f, 2.4f );
        block( 0.0f, 0.45f, 0.6f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

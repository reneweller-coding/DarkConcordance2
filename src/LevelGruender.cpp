/**
 * @file LevelGruender.cpp
 * @brief   What the rooms of the founders' fleet are known by (sets/gruender.txt): the bridge head with the visitors'
 *          bell, the wreath stand, the moss garden round a hatch, the glasshouse on a docking ring, the beehives, the
 *          water tank with its hand pump, the founders' sleeper berths, the old galley, the wheel of the first ship,
 *          the model of the fleet under glass, the log readers, the charter in its case, the fuel cart of the burning
 *          detachment, the articles' wall and the oldest ship's bow in the last hall.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::gruender( const std::string &name, unsigned v )
{
    using namespace sund;
    if ( name.rfind( "gf_", 0 ) != 0 ) return false;
    const Vector4 Honey = { 4.6f, 3.0f, 1.0f, 0.0f }, Leafy = { 1.2f, 3.4f, 1.6f, 0.0f },
                  Day = { 3.2f, 3.2f, 2.6f, 0.0f }, Ice = { 0.8f, 2.4f, 3.4f, 0.0f }, Fire = { 5.0f, 1.6f, 0.2f, 0.0f };
    const Color   Moss = { 76, 118, 66, 255 }, MossLight = { 124, 158, 76, 255 }, Leaf = { 58, 134, 82, 255 },
                  Verd = { 84, 142, 122, 255 }, Bronze = { 150, 116, 72, 255 }, Iron6 = { 92, 96, 92, 255 },
                  Bloom = { 214, 112, 150, 255 }, Sun = { 236, 196, 70, 255 }, Pale = { 214, 214, 196, 255 },
                  Petal = { 224, 224, 232, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A tuft: a few leaves' balls, here and there a flower.
    auto tuft = [&]( float x, float y, float z, float r, unsigned salt, bool flowers = false )
    {
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * 1.05f + rnd( salt + i ) * 2.0f, d = r * 0.6f * rnd( salt + i + 20 );
            ball( cloth,
                  i % 3 == 0   ? MossLight
                  : i % 3 == 1 ? Leaf
                               : Moss,
                  x + d * cosf( a ), y + r * 0.35f * rnd( salt + i + 40 ), z + d * sinf( a ),
                  { r * 0.62f, r * 0.48f, r * 0.62f }, 0.45f, 6 );
        }
        if ( flowers )
            for ( int i = 0; i < 7; ++i )
            {
                const float a = i * 0.9f + salt, d = r * ( 0.3f + 0.6f * rnd( salt + i + 70 ) );
                ball( enamel,
                      i % 3 == 0   ? Bloom
                      : i % 3 == 1 ? Sun
                                   : Petal,
                      x + d * cosf( a ), y + r * 0.62f, z + d * sinf( a ), { 0.06f, 0.05f, 0.06f }, 0.0f, 4 );
            }
    };
    // A bed of old plate, rivetted, full of soil and green.
    auto bed = [&]( float x, float z, float hw, float hd, unsigned salt, bool flowers = false )
    {
        soft( enamel, Verd, place( x, 0.22f, z ), hw, 0.22f, hd, 0.06f );
        box( metal, Bronze, place( x, 0.45f, z - hd ), hw, 0.03f, 0.04f );
        box( metal, Bronze, place( x, 0.45f, z + hd ), hw, 0.03f, 0.04f );
        for ( int i = 0; i <= (int)( hw * 3 ); ++i )
            drum( metal, Bronze, x - hw + 0.1f + i * 0.66f * hw / std::max( 1.0f, hw ), 0.22f, z + hd + 0.005f, 0.04f,
                  0.025f, 0.0f, 8 );
        box( metal, { 54, 40, 30, 255 }, place( x, 0.445f, z ), hw - 0.07f, 0.008f, hd - 0.07f );
        const int n = std::max( 2, (int)( hw * 3.0f ) );
        for ( int i = 0; i < n; ++i )
            tuft( x - hw + 0.3f + i * ( 2.0f * hw - 0.6f ) / std::max( 1, n - 1 ), 0.52f,
                  z + ( rnd( salt + i ) - 0.5f ) * hd, std::min( 0.34f, hd * 0.8f ), salt * 13u + i * 7u,
                  flowers && i % 2 == 0 );
    };
    // A garden lamp: a brass stem, a glass globe.
    auto lantern = [&]( float x, float z, float h, float power = 2.6f, const char *colour = "soft" )
    {
        cyl( metal, Bronze, x, 0.0f, z, 0.055f, h, 10 );
        cyl( metal, Verd, x, 0.0f, z, 0.16f, 0.08f, 14 );
        cyl( metal, Verd, x, h + 0.26f, z, 0.2f, 0.06f, 14 );
        glow( x, h + 0.14f, z, { 0.11f, 0.12f, 0.11f }, Honey );
        light( x, h, z + 0.2f, colour, power, 4.6f );
    };

    m_painted = true;
    const Mark from = mark();
    if ( name == "gf_bell" )
    {
        // The head of the rope bridge: two posts of hull frame with the great bell between them, its pull, the rails of
        // rope running off, the visitors' book on its stand, two name boards.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Verd, place( s * 1.75f, 1.75f, -0.4f ), 0.28f, 1.75f, 0.3f, 0.08f );
            box( metal, Bronze, place( s * 1.75f, 3.55f, -0.4f ), 0.36f, 0.07f, 0.38f );
            for ( int i = 0; i < 8; ++i )
                drum( metal, Bronze, s * 1.75f, 0.35f + i * 0.4f, -0.08f, 0.055f, 0.04f, 0.0f, 8 );
            tuft( s * 1.95f, 0.1f, 0.0f, 0.5f, (unsigned)( s + 3 ), true );
            for ( int i = 0; i < 9; ++i )
                tuft( s * ( 1.75f - 0.1f * ( i % 2 ) ), 0.8f + i * 0.33f, -0.1f, 0.13f, i * 3u + (unsigned)( s + 2 ) );
            // The bridge's ropes and posts, running off along the wall.
            for ( int i = 1; i < 4; ++i )
            {
                const float x = s * ( 1.75f + i * 1.05f );
                box( metal, Iron6, place( x, 0.55f, -0.2f ), 0.07f, 0.55f, 0.07f );
                ball( metal, Bronze, x, 1.16f, -0.2f, { 0.1f, 0.1f, 0.1f } );
                block( x, -0.2f, 0.3f );
            }
            for ( float y : { 1.05f, 0.6f } )
                pipe( cloth, Rope,
                      { { s * 1.9f, y + 0.15f, -0.2f },
                        { s * 2.3f, y - 0.1f, -0.2f },
                        { s * 2.8f, y + 0.02f, -0.2f },
                        { s * 3.35f, y - 0.12f, -0.2f },
                        { s * 3.85f, y + 0.02f, -0.2f },
                        { s * 4.4f, y - 0.1f, -0.2f },
                        { s * 4.9f, y + 0.02f, -0.2f } },
                      0.045f );
            lantern( s * 3.85f, 0.75f, 1.7f, 2.4f );
        }
        girder( enamel, Verd, 0.0f, 3.35f, -0.4f, 1.8f, 0.17f, 0.22f );
        lathe( metal, Bronze, 0.0f, 1.65f, -0.4f,
               { { 0.0f, 0.02f },
                 { 0.92f, 0.0f },
                 { 0.78f, 0.18f },
                 { 0.55f, 0.62f },
                 { 0.48f, 1.1f },
                 { 0.3f, 1.38f },
                 { 0.0f, 1.44f } },
               32 );
        arc( metal, { 206, 170, 90, 255 }, 0.0f, 1.82f, -0.4f, 0.8f, 0.0f, 2.0f * PI, 0.045f );
        arc( metal, { 206, 170, 90, 255 }, 0.0f, 2.6f, -0.4f, 0.53f, 0.0f, 2.0f * PI, 0.03f );
        cyl( metal, Iron, 0.0f, 3.05f, -0.4f, 0.1f, 0.2f, 10 );
        ball( metal, Iron, 0.0f, 1.62f, -0.4f, { 0.14f, 0.16f, 0.14f } );
        pipe( cloth, { 176, 60, 52, 255 }, { { 0.0f, 1.6f, -0.4f }, { 0.25f, 1.15f, 0.2f }, { 0.15f, 0.65f, 0.35f } },
              0.04f );
        ball( cloth, Wine, 0.15f, 0.6f, 0.35f, { 0.1f, 0.13f, 0.1f } );
        cyl( metal, Verd, -1.15f, 0.0f, 0.65f, 0.09f, 0.95f, 10 );
        soft( enamel, Bronze, place( -1.15f, 1.0f, 0.65f, 0.0f, 0.3f ), 0.42f, 0.05f, 0.3f, 0.02f );
        box( cloth, Pale, place( -1.15f, 1.07f, 0.66f, 0.0f, 0.3f ), 0.34f, 0.015f, 0.23f );
        light( 0.0f, 2.2f, 1.0f, "key", 3.6f, 5.0f );
        for ( float x : { -1.75f, 1.75f, 0.0f } ) block( x, -0.4f, 0.5f );
        block( -1.15f, 0.65f, 0.3f );
    }
    else if ( name == "gf_wreath" )
    {
        // The wreath stand: a wall of enamel with forty small name plates, wreaths on their easels before it, petals.
        box( enamel, Verd, place( 0.0f, 1.55f, 0.08f ), 3.8f, 1.55f, 0.08f );
        box( metal, Bronze, place( 0.0f, 3.13f, 0.14f ), 3.95f, 0.07f, 0.16f );
        for ( int r = 0; r < 4; ++r )
            for ( int c = 0; c < 10; ++c )
                box( metal, rnd( r * 10 + c ) > 0.8f ? Sun : Bronze,
                     place( -3.3f + c * 0.73f, 2.75f - r * 0.3f, 0.18f ), 0.27f, 0.09f, 0.015f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.85f + i * 1.9f, z = 0.75f + ( i % 2 ) * 0.25f, r = 0.62f;
            for ( float s : { -0.45f, 0.45f } )
                pipe( metal, Iron6, { { x + s, 0.0f, z + 0.3f }, { x + s * 0.3f, 1.55f, z - 0.15f } }, 0.035f );
            hoop( cloth, Moss, x, 1.1f, z + 0.05f, r, 0.0f, 2.0f * PI, 0.15f );
            for ( int k = 0; k < 18; ++k )
            {
                const float a = k * PI / 9.0f;
                ball( cloth, k % 2 ? Leaf : MossLight, x + r * cosf( a ), 1.1f + r * sinf( a ), z + 0.12f,
                      { 0.14f, 0.14f, 0.1f }, 0.45f, 5 );
                if ( k % 3 == 0 )
                    ball( enamel,
                          i == 0   ? Bloom
                          : i == 1 ? Sun
                          : i == 2 ? Petal
                                   : Crimson,
                          x + r * cosf( a ), 1.1f + r * sinf( a ), z + 0.23f, { 0.1f, 0.1f, 0.07f }, 0.2f, 5 );
            }
            for ( float s : { -0.18f, 0.18f } )
                box( cloth, i % 2 ? Wine : Cream, by( place( x + s, 0.45f, z + 0.18f ), 0.0f, 0.0f, 0.0f, s ), 0.09f,
                     0.3f, 0.01f );
            block( x, z, 0.6f );
        }
        for ( int i = 0; i < 40; ++i )
            box( enamel,
                 i % 3 == 0   ? Bloom
                 : i % 3 == 1 ? Petal
                              : Sun,
                 place( -3.5f + rnd( i ) * 7.0f, 0.012f + 0.0003f * i, 1.3f + rnd( i + 50 ) * 0.9f,
                        rnd( i + 9 ) * 3.0f ),
                 0.05f, 0.006f, 0.035f );
        for ( float s : { -1.0f, 1.0f } )
        {
            lantern( s * 3.7f, 1.6f, 1.2f, 2.0f );
            cyl( enamel, Bronze, s * 0.95f, 0.0f, 1.55f, 0.24f, 0.5f, 16 );
            glow( s * 0.95f, 0.62f, 1.55f, { 0.05f, 0.11f, 0.05f }, Fire );
            block( s * 0.95f, 1.55f, 0.3f );
        }
        light( -1.8f, 2.8f, 1.5f, "key", 3.0f, 4.6f );
        light( 1.8f, 2.8f, 1.5f, "key", 3.0f, 4.6f );
        for ( float x : { -3.2f, -1.6f, 0.0f, 1.6f, 3.2f } ) block( x, 0.2f, 0.5f );
    }
    else if ( name == "gf_hatch" )
    {
        // The moss garden round a hatch: the old round hatch with its wheel, ringed by beds in six parts, moss in cushions,
        // small stepping plates, four lamps.
        cyl( enamel, Iron6, 0.0f, 0.0f, 0.0f, 1.3f, 0.22f, 36 );
        cyl( enamel, Verd, 0.0f, 0.22f, 0.0f, 1.05f, 0.14f, 36 );
        for ( int i = 0; i < 16; ++i )
        {
            const float a = i * PI / 8.0f;
            cyl( metal, Bronze, 1.17f * cosf( a ), 0.22f, 1.17f * sinf( a ), 0.07f, 0.06f, 8 );
        }
        arc( metal, Bronze, 0.0f, 0.55f, 0.0f, 0.55f, 0.0f, 2.0f * PI, 0.06f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = i * PI / 4.0f;
            pipe(
                metal, Bronze,
                { { -0.55f * cosf( a ), 0.55f, -0.55f * sinf( a ) }, { 0.55f * cosf( a ), 0.55f, 0.55f * sinf( a ) } },
                0.04f );
        }
        cyl( metal, Iron, 0.0f, 0.36f, 0.0f, 0.14f, 0.24f, 12 );
        for ( int i = 0; i < 40; ++i )
        {
            const float a = i * PI / 20.0f + 0.05f, r = 2.05f + 0.55f * rnd( i );
            if ( i % 10 >= 8 ) continue;   // the four ways in
            tuft( r * cosf( a ) * 1.45f, 0.06f, r * sinf( a ) * 0.95f, 0.36f + 0.2f * rnd( i + 5 ), i * 11u,
                  i % 3 == 0 );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float a = ( i * 10 + 8.8f ) * PI / 20.0f;
            for ( float r : { 1.75f, 2.4f, 3.05f } )
                cyl( metal, Bronze, r * cosf( a ) * 1.45f, 0.0f, r * sinf( a ) * 0.95f, 0.26f, 0.03f, 14 );
        }
        arc( enamel, Verd, 0.0f, 0.1f, 0.0f, 1.55f, 0.0f, 2.0f * PI, 0.09f );
        for ( float x : { -3.7f, 3.7f } )
            for ( float z : { -1.7f, 1.7f } ) lantern( x, z, z < 0.0f ? 2.2f : 0.9f, 2.0f );
        light( 0.0f, 2.6f, 0.4f, "key", 3.4f, 5.5f );
        block( 0.0f, 0.0f, 1.35f );
        for ( float a : { 0.6f, 1.6f, 2.5f, 3.8f, 4.7f, 5.7f } ) block( 3.3f * cosf( a ), 2.1f * sinf( a ), 0.55f );
    }
    else if ( name == "gf_glasshouse" )
    {
        // The glasshouse on a docking ring: the ring's collar under it, a barrel roof of bronze ribs, its beds in the
        // warm, the door open.
        const float hw = 3.6f, hd = 1.3f, z0 = -0.3f;
        soft( enamel, Iron6, place( 0.0f, 0.13f, z0 ), hw + 0.3f, 0.13f, hd + 0.3f, 0.05f );
        for ( int i = 0; i < 16; ++i )
            drum( metal, Bronze, -hw + 0.1f + i * 0.48f, 0.13f, z0 + hd + 0.31f, 0.07f, 0.05f, 0.0f, 10 );
        for ( int i = 0; i <= 6; ++i )
        {
            const float          x = -hw + i * 2.0f * hw / 6.0f;
            std::vector<Vector3> rib;
            for ( int k = 0; k <= 12; ++k )
            {
                const float a = PI * k / 12.0f;
                rib.push_back( { x, 1.2f + 1.45f * sinf( a ), z0 - hd * cosf( a ) } );
            }
            pipe( metal, Bronze, rib, 0.055f );
            for ( float s : { -hd, hd } ) box( metal, Bronze, place( x, 0.72f, z0 + s ), 0.055f, 0.5f, 0.055f );
        }
        for ( float a : { 0.0f, PI / 4.0f, PI / 2.0f, PI * 0.75f, PI } )
            pipe( metal, Bronze,
                  { { -hw, 1.2f + 1.45f * sinf( a ), z0 - hd * cosf( a ) },
                    { hw, 1.2f + 1.45f * sinf( a ), z0 - hd * cosf( a ) } },
                  0.035f );
        for ( float s : { -hw, hw } )
            for ( float x : { -0.7f, 0.0f, 0.7f } )
                pipe( metal, Bronze, { { s, 0.25f, z0 + x }, { s, 2.4f - 0.6f * fabsf( x ), z0 + x } }, 0.035f );
        bed( -1.95f, z0 - 0.65f, 1.45f, 0.38f, 3u, true );
        bed( 1.95f, z0 - 0.65f, 1.45f, 0.38f, 9u, true );
        bed( -2.1f, z0 + 0.6f, 1.25f, 0.34f, 5u );
        bed( 2.1f, z0 + 0.6f, 1.25f, 0.34f, 7u );
        for ( int i = 0; i < 5; ++i )   // the tall ones, staked
        {
            const float x = -3.0f + i * 1.45f;
            cyl( metal, Iron6, x, 0.4f, z0 - 0.7f, 0.025f, 1.5f, 6 );
            for ( int k = 0; k < 4; ++k ) tuft( x, 0.75f + k * 0.3f, z0 - 0.7f, 0.22f, i * 17u + k, k == 3 );
        }
        for ( float x : { -1.8f, 1.8f } )
        {
            box( metal, Iron6, place( x, 2.45f, z0 ), 0.55f, 0.04f, 0.08f );
            glow( x, 2.38f, z0, { 0.5f, 0.02f, 0.05f }, Day );
            light( x, 2.1f, z0 + 0.4f, "key", 3.4f, 4.2f );
        }
        light( 0.0f, 0.9f, 0.6f, "green", 2.2f, 3.6f );
        lantern( -4.4f, 1.4f, 1.6f );
        lantern( 4.4f, 1.4f, 1.6f );
        for ( float x = -3.4f; x <= 3.5f; x += 0.85f ) block( x, z0 - 0.45f, 0.7f ), block( x, z0 + 0.75f, 0.45f );
    }
    else if ( name == "gf_hives" )
    {
        // The beehives: seven of them in two rows on their stands, each painted its ship's colour, bees' light about them,
        // flowers between, the smoker and the frames.
        const Color paint[] = { Sun, Verd, Pale, Wine, Blue, Sun, Jade };
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -3.3f + i * 1.1f, z = i % 2 ? -0.2f : -1.15f;
            for ( float s : { -0.3f, 0.3f } ) box( metal, Iron6, place( x + s, 0.17f, z ), 0.05f, 0.17f, 0.35f );
            const int floors = 2 + i % 2;
            for ( int f = 0; f < floors; ++f )
            {
                soft( enamel, paint[( i + f ) % 7], place( x, 0.52f + f * 0.36f, z ), 0.43f, 0.165f, 0.4f, 0.03f );
                box( metal, Black, place( x, 0.52f + f * 0.36f + 0.1f, z + 0.405f ), 0.13f, 0.018f, 0.008f );
            }
            const float top = 0.34f + floors * 0.36f;
            box( enamel, Bronze, place( x, top + 0.09f, z, 0.0f, 0.18f ), 0.52f, 0.05f, 0.5f );
            box( metal, Black, place( x, 0.4f, z + 0.42f ), 0.2f, 0.025f, 0.008f );
            for ( int b = 0; b < 5; ++b )
                glow( x + ( rnd( i * 7 + b ) - 0.5f ) * 1.0f, 0.7f + rnd( i * 7 + b + 30 ) * 1.3f,
                      z + 0.45f + rnd( b + i ) * 0.5f, { 0.022f, 0.022f, 0.022f }, Honey );
            block( x, z, 0.55f );
        }
        bed( -2.0f, 1.2f, 1.6f, 0.32f, 21u, true );
        bed( 2.0f, 1.2f, 1.6f, 0.32f, 29u, true );
        cyl( metal, Steel, 0.0f, 0.0f, 1.2f, 0.18f, 0.38f, 14 );
        lathe( metal, Steel, 0.0f, 0.38f, 1.2f, { { 0.18f, 0.0f }, { 0.07f, 0.2f }, { 0.05f, 0.34f } }, 14 );
        for ( int i = 0; i < 3; ++i )
            ball( cloth, Pale, 0.1f * i, 0.85f + i * 0.2f, 1.2f - i * 0.05f, { 0.1f + 0.04f * i, 0.08f, 0.1f }, 0.5f,
                  5 );
        lantern( -4.3f, -0.6f, 2.2f, 2.8f );
        lantern( 4.3f, -0.6f, 2.2f, 2.8f );
        light( 0.0f, 2.2f, 0.6f, "amber", 2.8f, 4.8f );
        block( 0.0f, 1.2f, 0.25f );
    }
    else if ( name == "gf_tank" )
    {
        // The water: a great riveted tank on its saddle with its sight glass, the hand pump and its long lever over a
        // trough, cans, wet plates, moss where it drips.
        for ( float x : { -2.3f, 0.2f } )
        {
            soft( enamel, Iron6, place( x, 0.4f, -0.4f ), 0.2f, 0.4f, 0.85f, 0.04f );
            block( x, -0.4f, 0.9f );
        }
        rod( enamel, Verd, -1.05f, 1.55f, -0.4f, 1.0f, 3.4f, 32 );
        for ( float s : { -1.7f, 1.7f } )
            ball( enamel, Verd, -1.05f + s, 1.55f, -0.4f, { 0.45f, 1.0f, 1.0f }, 0.0f, 12 );
        for ( float x : { -2.35f, -1.05f, 0.25f } ) rod( metal, Bronze, x, 1.55f, -0.4f, 1.04f, 0.1f, 32 );
        box( metal, Bronze, place( -1.7f, 1.45f, 0.62f ), 0.09f, 0.7f, 0.02f );
        glow( -1.7f, 1.25f, 0.65f, { 0.04f, 0.45f, 0.008f }, Ice );
        cyl( metal, Bronze, -1.05f, 2.5f, -0.4f, 0.35f, 0.18f, 16 );
        // The pump.
        cyl( metal, Bronze, 1.75f, 0.0f, 0.0f, 0.2f, 1.2f, 16 );
        ball( metal, Bronze, 1.75f, 1.25f, 0.0f, { 0.24f, 0.2f, 0.24f } );
        pipe( metal, Bronze, { { 1.75f, 0.95f, 0.1f }, { 1.75f, 1.0f, 0.55f }, { 1.75f, 0.8f, 0.65f } }, 0.07f );
        pipe( metal, Iron, { { 1.75f, 1.3f, 0.0f }, { 2.5f, 1.85f, 0.1f }, { 2.95f, 1.75f, 0.15f } }, 0.045f );
        rod( cloth, Wine, 2.95f, 1.75f, 0.15f, 0.07f, 0.34f, 10 );
        pipe( metal, Verd, { { 0.25f, 0.8f, -0.4f }, { 1.0f, 0.3f, -0.3f }, { 1.75f, 0.2f, 0.0f } }, 0.1f );
        soft( enamel, Iron6, place( 1.75f, 0.24f, 0.95f ), 0.85f, 0.24f, 0.42f, 0.06f );
        box( metal, { 60, 110, 130, 255 }, place( 1.75f, 0.47f, 0.95f ), 0.76f, 0.008f, 0.34f );
        glow( 1.75f, 0.482f, 0.95f, { 0.45f, 0.004f, 0.16f }, { 0.1f, 0.35f, 0.5f, 0.0f } );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = 3.1f + ( i % 2 ) * 0.4f, z = 0.6f + i * 0.35f;
            cyl( metal, Steel, x, 0.0f, z, 0.18f, 0.38f, 14 );
            hoop( metal, Iron, x, 0.38f, z, 0.17f, 0.0f, PI, 0.012f );
        }
        cyl( metal, { 30, 46, 50, 255 }, 1.4f, 0.0f, 1.6f, 0.75f, 0.008f, 24 );
        for ( int i = 0; i < 12; ++i ) tuft( -3.0f + i * 0.38f, 0.02f, 0.75f + 0.25f * rnd( i ), 0.2f, i * 5u );
        lantern( 3.6f, -0.8f, 2.2f, 3.0f );
        light( -1.0f, 3.0f, 1.0f, "cold", 2.6f, 4.4f );
        block( 1.75f, 0.0f, 0.3f );
        block( 1.75f, 0.95f, 0.7f );
    }
    else if ( name == "gf_berths" )
    {
        // The founders' sleeper berths: ten lids in two storeys along the wall, a little lit window over each sleeper's
        // place, their names, one berth open with a folded blanket.
        box( enamel, Iron6, place( 0.0f, 1.45f, 0.15f ), 4.1f, 1.45f, 0.15f );
        for ( int f = 0; f < 2; ++f )
            for ( int i = 0; i < 5; ++i )
            {
                const float x = -3.2f + i * 1.6f, y = 0.6f + f * 1.25f;
                soft( enamel, Verd, place( x, y, 0.5f ), 0.72f, 0.52f, 0.34f, 0.2f );
                for ( float s : { -0.55f, 0.55f } ) box( metal, Bronze, place( x + s, y, 0.85f ), 0.05f, 0.5f, 0.02f );
                const bool open = f == 0 && i == 3;
                if ( open )
                {
                    box( metal, Black, place( x, y, 0.84f ), 0.45f, 0.3f, 0.01f );
                    soft( cloth, Wine, place( x, y - 0.2f, 0.98f ), 0.42f, 0.1f, 0.18f, 0.06f );
                    soft( cloth, Pale, place( x - 0.2f, y - 0.06f, 0.98f ), 0.18f, 0.07f, 0.14f, 0.05f );
                    soft( enamel, Verd, place( x + 0.7f, y, 1.25f, -1.1f ), 0.55f, 0.48f, 0.04f, 0.02f );
                }
                else
                {
                    box( metal, Black, place( x, y + 0.14f, 0.85f ), 0.3f, 0.17f, 0.01f );
                    glow( x, y + 0.14f, 0.865f, { 0.26f, 0.13f, 0.006f },
                          ( i + f ) % 3 == 0 ? Ice : Vector4{ 1.8f, 1.3f, 0.6f, 0.0f } );
                }
                box( metal, Bronze, place( x, y - 0.3f, 0.86f ), 0.26f, 0.06f, 0.01f );
            }
        for ( float x : { -4.0f, -2.4f, -0.8f, 0.8f, 2.4f, 4.0f } )
        {
            box( metal, Bronze, place( x, 1.55f, 0.55f ), 0.07f, 1.55f, 0.42f );
            block( x, 0.45f, 0.55f );
        }
        box( metal, Bronze, place( 0.0f, 2.62f, 0.55f ), 4.15f, 0.06f, 0.46f );
        for ( float x : { -2.4f, 2.4f } )
        {
            ball( enamel, Cream, x, 2.85f, 0.75f, { 0.2f, 0.16f, 0.2f } );
            light( x, 2.6f, 1.7f, "soft", 2.8f, 4.2f );
        }
        light( 0.0f, 0.5f, 1.6f, "teal", 1.8f, 3.4f );
        soft( enamel, Bronze, place( 0.0f, 0.3f, 1.8f ), 1.5f, 0.07f, 0.26f, 0.03f );
        for ( float x : { -1.2f, 1.2f } ) box( metal, Iron6, place( x, 0.12f, 1.8f ), 0.06f, 0.12f, 0.2f );
        for ( float x : { -1.0f, 0.0f, 1.0f } ) block( x, 1.8f, 0.3f );
        for ( float x : { -3.2f, -1.6f, 0.0f, 1.6f, 3.2f } ) block( x, 0.5f, 0.6f );
    }
    else if ( name == "gf_galley" )
    {
        // The old galley: the range with its rails and great pots, the hood and its pipe, the ladles, the long board with
        // bowls and herbs from the hull.
        soft( enamel, Verd, place( -0.9f, 0.55f, 0.55f ), 2.5f, 0.55f, 0.55f, 0.08f );
        box( enamel, Iron6, place( -0.9f, 1.13f, 0.55f ), 2.55f, 0.04f, 0.6f );
        rod( metal, Bronze, -0.9f, 0.95f, 1.18f, 0.035f, 5.0f, 10 );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.75f + i * 1.25f;
            box( metal, Black, place( x, 0.45f, 1.11f ), 0.36f, 0.26f, 0.012f );
            glow( x, 0.43f, 1.13f, { 0.24f, 0.11f, 0.006f }, i % 2 ? Fire : Vector4{ 0.9f, 0.35f, 0.05f, 0.0f } );
            for ( int k = 0; k < 4; ++k )
                box( metal, Iron, place( x - 0.18f + k * 0.12f, 0.45f, 1.13f ), 0.014f, 0.24f, 0.006f );
            cyl( metal, i % 2 ? Copper : Steel, x, 1.17f, 0.55f, 0.34f - 0.04f * ( i % 2 ), 0.42f + 0.1f * ( i % 2 ),
                 20 );
            cyl( metal, Bronze, x, 1.59f + 0.1f * ( i % 2 ), 0.55f, 0.35f - 0.04f * ( i % 2 ), 0.03f, 20 );
        }
        ball( cloth, Pale, -2.75f, 2.0f, 0.55f, { 0.24f, 0.2f, 0.2f }, 0.5f, 6 );
        soft( metal, Copper, place( -0.9f, 2.5f, 0.45f ), 2.55f, 0.22f, 0.5f, 0.12f );
        cyl( metal, Copper, -0.9f, 2.7f, 0.25f, 0.3f, 0.8f, 16 );
        rod( metal, Bronze, -0.9f, 2.22f, 0.98f, 0.025f, 4.6f, 8 );
        for ( int i = 0; i < 11; ++i )
        {
            const float x = -3.0f + i * 0.42f;
            box( metal, Steel, place( x, 2.0f, 0.99f ), 0.018f, 0.2f, 0.01f );
            ball( metal, i % 3 ? Steel : Copper, x, 1.76f, 0.99f, { 0.08f, 0.07f, 0.04f } );
        }
        soft( enamel, Bronze, place( 2.85f, 0.85f, 0.6f ), 1.05f, 0.06f, 0.55f, 0.02f );
        for ( float x : { 2.0f, 3.7f } ) box( metal, Iron6, place( x, 0.4f, 0.6f ), 0.07f, 0.4f, 0.45f );
        for ( int i = 0; i < 5; ++i )
            lathe( enamel, i % 2 ? Cream : Verd, 2.15f + i * 0.35f, 0.91f, 0.82f - 0.3f * ( i % 2 ),
                   { { 0.07f, 0.0f }, { 0.16f, 0.1f }, { 0.14f, 0.1f }, { 0.0f, 0.04f } }, 14 );
        for ( int i = 0; i < 4; ++i ) tuft( 2.3f + i * 0.4f, 0.93f, 0.28f, 0.16f, i * 31u );
        for ( int i = 0; i < 3; ++i )
            cyl( metal, Copper, -4.0f + i * 0.02f, i * 0.34f, 0.5f, 0.28f - 0.03f * i, 0.3f, 16 );
        light( -0.9f, 1.9f, 1.3f, "soft", 3.0f, 4.0f );
        light( -0.9f, 0.5f, 1.6f, "fire", 2.4f, 3.2f, 0.3f );
        light( 2.9f, 2.2f, 1.2f, "amber", 2.4f, 3.6f );
        for ( float x : { -3.0f, -1.9f, -0.8f, 0.3f, 1.2f, 2.3f, 3.4f } ) block( x, 0.55f, 0.65f );
    }
    else if ( name == "gf_helm" )
    {
        // The wheel of the first ship: a great spoked wheel on its pedestal before a tall round port of stars, the
        // compass globe and the engine telegraph beside it, a round rail about.
        drum( metal, Bronze, 0.0f, 2.05f, -1.0f, 1.65f, 0.14f, 0.0f, 40 );
        drum( metal, { 10, 16, 34, 255 }, 0.0f, 2.05f, -0.9f, 1.45f, 0.05f, 0.0f, 40 );
        for ( int i = 0; i < 26; ++i )
        {
            const float a = i * 2.4f, r = 1.3f * sqrtf( rnd( i + 3 ) );
            glow( r * cosf( a ), 2.05f + r * sinf( a ), -0.86f, { 0.016f, 0.016f, 0.004f }, i % 4 ? Day : Ice );
        }
        cyl( enamel, Iron6, 0.0f, 0.0f, 0.0f, 1.9f, 0.14f, 40 );
        cyl( enamel, Verd, 0.0f, 0.14f, 0.0f, 0.45f, 0.95f, 24 );
        cyl( metal, Bronze, 0.0f, 1.09f, 0.0f, 0.55f, 0.1f, 24 );
        hoop( enamel, Bronze, 0.0f, 1.65f, 0.3f, 0.95f, 0.0f, 2.0f * PI, 0.1f );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI / 4.0f;
            pipe( metal, Bronze, { { 0.0f, 1.65f, 0.3f }, { 1.25f * cosf( a ), 1.65f + 1.25f * sinf( a ), 0.3f } },
                  0.045f );
            ball( metal, Sun, 1.28f * cosf( a ), 1.65f + 1.28f * sinf( a ), 0.3f, { 0.09f, 0.09f, 0.09f } );
        }
        drum( metal, Sun, 0.0f, 1.65f, 0.3f, 0.22f, 0.14f );
        for ( float s : { -1.0f, 1.0f } )
        {
            cyl( metal, Bronze, s * 2.75f, 0.0f, -0.3f, 0.14f, 1.1f, 14 );
            if ( s < 0.0f )
            {
                ball( metal, { 40, 70, 90, 255 }, s * 2.75f, 1.45f, -0.3f, { 0.42f, 0.42f, 0.42f }, 0.0f, 14 );
                arc( metal, Sun, s * 2.75f, 1.45f, -0.3f, 0.45f, 0.0f, 2.0f * PI, 0.03f );
                hoop( metal, Sun, s * 2.75f, 1.45f, -0.3f, 0.47f, 0.0f, 2.0f * PI, 0.025f );
            }
            else
            {
                drum( metal, Sun, s * 2.75f, 1.55f, -0.3f, 0.48f, 0.2f );
                gauge( s * 2.75f, 1.55f, -0.08f, 0.4f, -0.3f );
                pipe( metal, Iron, { { s * 2.75f, 1.55f, -0.05f }, { s * 2.75f + 0.45f, 2.15f, -0.05f } }, 0.035f );
                ball( enamel, Crimson, s * 2.75f + 0.45f, 2.15f, -0.05f, { 0.09f, 0.09f, 0.09f } );
            }
            lantern( s * 3.8f, -0.9f, 1.9f, 2.6f );
            block( s * 2.75f, -0.3f, 0.45f );
        }
        for ( int i = 0; i <= 10; ++i )
        {
            const float a = PI * ( 0.08f + 0.84f * i / 10.0f ), x = 3.4f * cosf( a ), z = 1.5f * sinf( a ) - 0.2f;
            if ( i >= 4 && i <= 6 ) continue;
            cyl( metal, Bronze, x, 0.0f, z, 0.04f, 0.9f, 8 );
            ball( metal, Sun, x, 0.95f, z, { 0.07f, 0.07f, 0.07f } );
            block( x, z, 0.2f );
        }
        light( 0.0f, 2.8f, 1.4f, "key", 4.0f, 5.0f );
        light( 0.0f, 2.0f, -0.4f, "cold", 2.2f, 3.6f );
        block( 0.0f, 0.1f, 1.0f );
        block( 0.0f, -0.9f, 1.0f );
    }
    else if ( name == "gf_model" )
    {
        // The model of the fleet under glass: forty little hulls on their pins in a long case, roped together, the sun's
        // lamp at one end, the museum's brass rail.
        soft( enamel, Jade, place( 0.0f, 0.42f, 0.0f ), 3.6f, 0.42f, 1.25f, 0.08f );
        box( metal, Bronze, place( 0.0f, 0.87f, 0.0f ), 3.66f, 0.04f, 1.31f );
        box( metal, { 14, 22, 40, 255 }, place( 0.0f, 0.92f, 0.0f ), 3.45f, 0.008f, 1.12f );
        for ( int i = 0; i < 40; ++i )
        {
            const float x = -3.1f + ( i % 8 ) * 0.88f + ( rnd( i ) - 0.5f ) * 0.3f,
                        z = -0.85f + ( i / 8 ) * 0.42f + ( rnd( i + 40 ) - 0.5f ) * 0.14f,
                        y = 1.12f + rnd( i + 80 ) * 0.22f, l = 0.16f + 0.14f * rnd( i + 120 );
            cyl( metal, Bronze, x, 0.92f, z, 0.008f, y - 0.92f, 6 );
            rod( enamel,
                 i == 17      ? Sun
                 : i % 3 == 0 ? Verd
                 : i % 3 == 1 ? Pale
                              : Copper,
                 x, y, z, 0.065f, l * 2.0f, 10 );
            ball( enamel, i == 17 ? Sun : Iron6, x + l, y, z, { 0.09f, 0.085f, 0.085f }, 0.0f, 6 );
            ball( cloth, Leaf, x - 0.03f, y + 0.07f, z, { l * 0.6f, 0.035f, 0.05f }, 0.4f, 5 );
            if ( i == 17 ) glow( x, y + 0.2f, z, { 0.04f, 0.04f, 0.04f }, Honey );
            if ( i % 8 != 7 )
                pipe( cloth, Rope, { { x + l, y, z }, { x + 0.55f, y - 0.1f, z }, { x + 0.88f - l, y, z } }, 0.006f );
        }
        for ( float x : { -3.55f, -1.2f, 1.2f, 3.55f } )
            for ( float z : { -1.2f, 1.2f } ) box( metal, Bronze, place( x, 1.25f, z ), 0.028f, 0.36f, 0.028f );
        for ( float z : { -1.2f, 1.2f } ) box( metal, Bronze, place( 0.0f, 1.61f, z ), 3.58f, 0.028f, 0.028f );
        for ( float x : { -3.55f, -1.2f, 1.2f, 3.55f } )
            box( metal, Bronze, place( x, 1.61f, 0.0f ), 0.028f, 0.028f, 1.2f );
        for ( float x : { -2.4f, 0.0f, 2.4f } )
        {
            box( metal, Iron6, place( x, 3.05f, 0.0f ), 0.6f, 0.07f, 0.14f );
            glow( x, 2.96f, 0.0f, { 0.52f, 0.02f, 0.09f }, Day );
            light( x, 2.2f, 0.4f, "key", 2.8f, 3.6f );
        }
        for ( float x : { -3.2f, -1.6f, 0.0f, 1.6f, 3.2f } )
        {
            cyl( metal, Bronze, x, 0.0f, 1.8f, 0.04f, 0.8f, 8 );
            block( x, 1.8f, 0.15f );
        }
        pipe( cloth, Wine,
              { { -3.2f, 0.78f, 1.8f },
                { -1.6f, 0.62f, 1.8f },
                { 0.0f, 0.76f, 1.8f },
                { 1.6f, 0.62f, 1.8f },
                { 3.2f, 0.78f, 1.8f } },
              0.035f );
        for ( float x = -3.0f; x <= 3.1f; x += 1.2f ) block( x, 0.0f, 1.3f );
    }
    else if ( name == "gf_readers" )
    {
        // The log readers: three desks with their great lenses on arms over the logbooks' rolls, the shelf of rolls behind.
        box( enamel, Jade, place( 0.0f, 1.4f, 0.14f ), 3.6f, 1.4f, 0.14f );
        for ( int r = 0; r < 4; ++r )
        {
            box( metal, Bronze, place( 0.0f, 0.55f + r * 0.65f, 0.4f ), 3.55f, 0.025f, 0.2f );
            for ( int i = 0; i < 24; ++i )
                if ( rnd( r * 24 + i ) > 0.18f )
                    rod( enamel,
                         i % 3 == 0   ? Cream
                         : i % 3 == 1 ? Wine
                                      : Bronze,
                         -3.35f + i * 0.29f, 0.68f + r * 0.65f, 0.4f, 0.09f, 0.22f, 10 );
        }
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.4f + i * 2.4f;
            soft( enamel, Verd, place( x, 0.8f, 1.35f, 0.0f, 0.16f ), 0.78f, 0.06f, 0.45f, 0.02f );
            cyl( metal, Bronze, x, 0.0f, 1.35f, 0.12f, 0.75f, 12 );
            box( cloth, Pale, place( x, 0.9f, 1.36f, 0.0f, 0.16f ), 0.5f, 0.012f, 0.3f );
            for ( float s : { -0.56f, 0.56f } ) rod( metal, Bronze, x + s, 0.92f, 1.35f, 0.08f, 0.1f, 10 );
            pipe( metal, Bronze, { { x + 0.6f, 0.85f, 1.05f }, { x + 0.62f, 1.65f, 1.0f }, { x + 0.15f, 1.6f, 1.35f } },
                  0.025f );
            arc( metal, Sun, x, 1.52f, 1.38f, 0.26f, 0.0f, 2.0f * PI, 0.035f );
            glow( x, 1.52f, 1.38f, { 0.15f, 0.004f, 0.15f }, { 0.5f, 0.8f, 0.9f, 0.0f } );
            light( x, 1.9f, 1.9f, "soft", 2.2f, 2.8f );
            cyl( enamel, Wine, x, 0.0f, 2.15f, 0.26f, 0.46f, 16 );
            block( x, 1.35f, 0.7f );
        }
        for ( float x : { -3.0f, -1.5f, 0.0f, 1.5f, 3.0f } ) block( x, 0.3f, 0.5f );
        light( 0.0f, 3.0f, 1.2f, "key", 2.8f, 4.6f );
    }
    else if ( name == "gf_charter" )
    {
        // The charter in its case: a stepped round of stone-grey plate, the tall case with the written sheet lit inside,
        // the founders' three marks, banners at its sides, the machines' small lamps.
        for ( int i = 0; i < 3; ++i )
            cyl( enamel, i == 1 ? Verd : Iron6, 0.0f, i * 0.1f, 0.0f, 2.2f - i * 0.4f, 0.1f, 40 );
        for ( int i = 0; i < 3; ++i )
            arc( metal, Bronze, 0.0f, 0.1f + i * 0.1f, 0.0f, 2.2f - i * 0.4f, 0.0f, 2.0f * PI, 0.025f );
        soft( enamel, Jade, place( 0.0f, 0.75f, 0.0f ), 1.15f, 0.45f, 0.5f, 0.07f );
        for ( int i = 0; i < 3; ++i ) drum( metal, Sun, -0.55f + i * 0.55f, 0.75f, 0.52f, 0.17f, 0.04f );
        box( metal, Bronze, place( 0.0f, 1.23f, 0.0f ), 1.22f, 0.04f, 0.56f );
        box( cloth, { 236, 222, 182, 255 }, place( 0.0f, 1.9f, -0.12f, 0.0f, -0.1f ), 0.78f, 0.6f, 0.015f );
        for ( int i = 0; i < 9; ++i )
            box( metal, i == 5 ? Crimson : Black,
                 place( -0.06f * ( i % 2 ), 2.36f - i * 0.11f, -0.085f + 0.011f * i * 0.0f, 0.0f, -0.1f ),
                 0.6f - 0.09f * ( i % 3 ), 0.012f, 0.004f );
        for ( float x : { -1.1f, 1.1f } )
            for ( float z : { -0.45f, 0.45f } ) box( metal, Sun, place( x, 1.98f, z ), 0.028f, 0.75f, 0.028f );
        for ( float z : { -0.45f, 0.45f } ) box( metal, Sun, place( 0.0f, 2.72f, z ), 1.13f, 0.03f, 0.03f );
        for ( float x : { -1.1f, 1.1f } ) box( metal, Sun, place( x, 2.72f, 0.0f ), 0.03f, 0.03f, 0.45f );
        box( metal, Bronze, place( 0.0f, 3.05f, 0.0f ), 0.85f, 0.07f, 0.34f );
        glow( 0.0f, 2.95f, 0.0f, { 0.72f, 0.02f, 0.25f }, Day );
        for ( float s : { -1.0f, 1.0f } )
        {
            const float x = s * 3.0f;
            cyl( metal, Bronze, x, 0.0f, -0.6f, 0.05f, 3.4f, 10 );
            box( cloth, s < 0.0f ? Wine : Jade, place( x - s * 0.5f, 2.4f, -0.6f ), 0.45f, 0.9f, 0.015f );
            hoop( cloth, Sun, x - s * 0.5f, 2.55f, -0.56f, 0.24f, 0.0f, 2.0f * PI, 0.035f );
            lantern( s * 3.5f, 0.9f, 1.1f, 2.2f );
            for ( int i = 0; i < 3; ++i )
            {
                const float z = -0.2f + i * 0.6f;
                cyl( metal, Verd, s * 2.45f, 0.0f, z, 0.09f, 0.9f - 0.1f * i, 10 );
                glow( s * 2.45f, 0.98f - 0.1f * i, z, { 0.06f, 0.06f, 0.06f }, i == 0 ? Ice : i == 1 ? Leafy : Honey );
                block( s * 2.45f, z, 0.2f );
            }
            block( x, -0.6f, 0.25f );
        }
        light( 0.0f, 2.6f, 1.2f, "key", 5.0f, 5.0f );
        light( 0.0f, 1.2f, 1.6f, "amber", 2.0f, 3.2f );
        block( 0.0f, 0.0f, 1.35f );
    }
    else if ( name == "gf_cart" )
    {
        // The burning detachment's fuel cart: a red tank on fat wheels, its hoses and lances laid out, cans, a pool of
        // spilt fuel already alight at one end.
        for ( float x : { -1.9f, 0.6f } )
            for ( float z : { -0.95f, 0.55f } )
            {
                drum( metal, Black, x, 0.45f, z, 0.45f, 0.22f, 0.0f, 20 );
                drum( metal, Steel, x, 0.45f, z + ( z > 0 ? 0.13f : -0.13f ), 0.18f, 0.03f );
            }
        box( metal, Iron, place( -0.65f, 0.62f, -0.2f ), 1.95f, 0.1f, 0.65f );
        rod( enamel, Crimson, -0.65f, 1.35f, -0.2f, 0.65f, 3.0f, 28 );
        for ( float s : { -1.5f, 1.5f } )
            ball( enamel, Crimson, -0.65f + s, 1.35f, -0.2f, { 0.3f, 0.65f, 0.65f }, 0.0f, 12 );
        for ( float x : { -1.55f, 0.25f } ) rod( enamel, Signal, x, 1.35f, -0.2f, 0.675f, 0.16f, 28 );
        cyl( metal, Steel, -0.65f, 1.95f, -0.2f, 0.22f, 0.2f, 14 );
        for ( int i = 0; i < 2; ++i ) gauge( -1.0f + i * 0.5f, 1.45f, 0.48f, 0.13f, 0.7f, true );
        pipe( metal, Black,
              { { 0.9f, 1.2f, -0.2f },
                { 1.8f, 0.2f, 0.3f },
                { 1.4f, 0.1f, 1.3f },
                { 2.6f, 0.1f, 1.5f },
                { 3.3f, 0.35f, 0.9f } },
              0.075f );
        pipe( metal, Black,
              { { -2.2f, 1.2f, -0.2f }, { -3.0f, 0.2f, 0.4f }, { -2.2f, 0.1f, 1.4f }, { -1.0f, 0.1f, 1.2f } }, 0.075f );
        for ( int i = 0; i < 2; ++i )
        {
            const float x = i ? 3.3f : -1.0f, z = i ? 0.9f : 1.2f;
            pipe( metal, Steel, { { x, 0.3f, z }, { x + 0.7f, 0.55f, z - 0.3f } }, 0.045f );
            glow( x + 0.78f, 0.58f, z - 0.33f, { 0.07f, 0.05f, 0.05f }, Fire );
        }
        for ( int i = 0; i < 5; ++i )
        {
            const float x = 1.7f + ( i % 3 ) * 0.5f + ( i / 3 ) * 0.25f, z = -0.9f + ( i / 3 ) * 0.5f;
            soft( enamel, i % 2 ? Crimson : Color{ 60, 70, 56, 255 }, place( x, 0.35f, z, 0.2f * i ), 0.2f, 0.35f,
                  0.13f, 0.04f );
            box( metal, Steel, place( x, 0.74f, z ), 0.08f, 0.03f, 0.02f );
        }
        cyl( metal, { 36, 24, 18, 255 }, 3.4f, 0.0f, -0.4f, 1.0f, 0.01f, 24 );
        for ( int i = 0; i < 14; ++i )
        {
            const float a = i * 0.9f, r = 0.7f * rnd( i + 4 ), h = 0.12f + 0.4f * rnd( i + 30 ) * ( 1.0f - r );
            glow( 3.4f + r * cosf( a ), h * 0.5f, -0.4f + r * sinf( a ), { 0.07f, h * 0.5f, 0.07f },
                  i % 3 ? Fire : Vector4{ 5.0f, 3.0f, 0.5f, 0.0f } );
        }
        light( 3.4f, 0.8f, -0.1f, "fire", 4.5f, 5.0f, 0.8f );
        light( -0.6f, 2.6f, 1.2f, "soft", 2.6f, 4.0f );
        for ( float x : { -2.0f, -0.9f, 0.3f } ) block( x, -0.2f, 0.95f );
        block( 2.2f, -0.8f, 0.6f );
        block( 3.4f, -0.4f, 0.8f );
    }
    else if ( name == "gf_guard" )
    {
        // The wall of the articles: the founders' watch stands in brass, three tall sentinels in niches, the articles cut
        // above them, their eyes lit.
        box( enamel, Jade, place( 0.0f, 1.9f, 0.1f ), 5.2f, 1.9f, 0.1f );
        box( metal, Bronze, place( 0.0f, 3.85f, 0.25f ), 5.35f, 0.1f, 0.3f );
        for ( int r = 0; r < 3; ++r )
            for ( int i = 0; i < 16; ++i )
                box( metal, Sun, place( -4.7f + i * 0.63f, 3.55f - r * 0.18f, 0.22f ), 0.1f + 0.15f * rnd( r * 16 + i ),
                     0.035f, 0.01f );
        for ( int i = -1; i <= 1; ++i )
        {
            const float x = i * 3.1f;
            hoop( enamel, Bronze, x, 1.8f, 0.3f, 1.0f, 0.0f, PI, 0.14f );
            for ( float s : { -1.0f, 1.0f } ) box( enamel, Bronze, place( x + s, 0.9f, 0.3f ), 0.14f, 0.9f, 0.14f );
            for ( float s : { -0.22f, 0.22f } )
                soft( metal, Bronze, place( x + s, 0.45f, 0.5f ), 0.16f, 0.45f, 0.2f, 0.06f );
            soft( metal, Bronze, place( x, 1.35f, 0.5f ), 0.55f, 0.48f, 0.3f, 0.14f );
            for ( float s : { -0.72f, 0.72f } )
                soft( metal, Verd, place( x + s, 1.35f, 0.5f ), 0.14f, 0.52f, 0.18f, 0.07f );
            ball( metal, Bronze, x, 2.15f, 0.55f, { 0.3f, 0.32f, 0.3f } );
            glow( x, 2.18f, 0.85f, { 0.17f, 0.035f, 0.008f }, i ? Ice : Honey );
            drum( metal, Sun, x, 1.45f, 0.83f, 0.17f, 0.05f );
            light( x, 2.6f, 1.6f, i ? "cold" : "key", 3.0f, 4.0f );
            block( x, 0.5f, 0.75f );
        }
        for ( float x : { -4.6f, -1.55f, 1.55f, 4.6f } )
        {
            box( metal, Bronze, place( x, 1.9f, 0.3f ), 0.16f, 1.9f, 0.12f );
            tuft( x, 0.15f, 0.6f, 0.4f, (unsigned)( x * 7 + 40 ), true );
            block( x, 0.4f, 0.4f );
        }
    }
    else if ( name == "gf_bow" )
    {
        // The bow of the oldest ship, cut off behind its first frame and set on a cradle, broadside to who comes in:
        // weathered plate with brass bands, a row of lit ports, the ribs bare at the cut, its name plate under lamps.
        for ( float x : { -3.4f, -0.6f, 2.2f } )
        {
            box( metal, Iron6, place( x, 0.25f, 0.0f ), 0.45f, 0.25f, 1.05f );
            box( metal, Bronze, place( x, 0.55f, 0.0f ), 0.55f, 0.06f, 0.8f );
        }
        soft( enamel, Pale, place( -2.4f, 2.0f, 0.0f ), 2.2f, 1.4f, 1.05f, 0.35f );
        soft( enamel, Pale, place( 0.6f, 1.9f, 0.0f ), 1.4f, 1.25f, 0.95f, 0.5f );
        ball( enamel, Pale, 1.5f, 1.85f, 0.0f, { 3.1f, 1.15f, 0.9f }, 0.0f, 20 );
        // (Six hundred years of patches on her plate.)
        for ( int i = 0; i < 16; ++i )
            box( enamel,
                 i % 3 == 0   ? Iron6
                 : i % 3 == 1 ? Verd
                              : Bronze,
                 place( -4.2f + rnd( i ) * 4.6f, i % 2 ? 2.85f + rnd( i + 7 ) * 0.4f : 1.15f + rnd( i + 7 ) * 0.25f,
                        1.06f ),
                 0.14f + 0.24f * rnd( i + 11 ), 0.08f + 0.12f * rnd( i + 23 ), 0.012f );
        for ( float x : { -3.9f, -0.5f, 1.9f } ) box( metal, Bronze, place( x, 1.95f, 0.0f ), 0.09f, 1.3f, 1.08f );
        box( enamel, Verd, place( -1.6f, 0.85f, 0.0f ), 2.9f, 0.22f, 1.09f );
        for ( int i = 0; i < 7; ++i ) glow( -3.6f + i * 0.68f, 2.9f, 1.08f, { 0.11f, 0.09f, 0.01f }, Honey );
        // (The frame it was cut at, and the ribs behind it.)
        for ( float x : { -4.65f, -5.0f } )
        {
            std::vector<Vector3> rib;
            for ( int i = 0; i <= 12; ++i )
            {
                const float a = i * PI / 12.0f;
                rib.push_back( { x, 0.6f + 2.7f * sinf( a ), 1.05f * cosf( a ) } );
            }
            pipe( metal, Iron6, rib, 0.11f );
        }
        for ( float y : { 1.1f, 2.0f, 2.9f } ) rod( metal, Copper, -4.8f, y, 0.0f, 0.09f, 0.9f, 10 );
        hoop( metal, Bronze, 4.55f, 1.85f, 0.0f, 0.3f, 0.0f, 2.0f * PI, 0.09f );
        // The name plate, and the letters struck into it.
        box( metal, Bronze, place( -1.5f, 2.05f, 1.14f ), 2.2f, 0.55f, 0.05f );
        box( enamel, Sun, place( -1.5f, 2.05f, 1.2f ), 2.05f, 0.42f, 0.02f );
        for ( int i = 0; i < 11; ++i )
            if ( i != 5 )
            {
                const float x = -3.3f + i * 0.36f;
                box( metal, Black, place( x, 2.05f, 1.23f ), 0.045f, 0.24f, 0.01f );
                box( metal, Black, place( x + 0.1f, 2.05f + 0.2f * ( (int)( rnd( i ) * 3.0f ) - 1 ), 1.23f ), 0.08f,
                     0.04f, 0.01f );
            }
        for ( float x : { -2.8f, -0.2f } )
        {
            pipe( metal, Bronze, { { x, 2.6f, 1.1f }, { x, 3.0f, 1.3f }, { x, 2.85f, 1.6f } }, 0.035f );
            glow( x, 2.82f, 1.6f, { 0.2f, 0.03f, 0.06f }, Honey );
            light( x, 2.7f, 1.9f, "soft", 2.6f, 4.0f );
        }
        for ( int i = 0; i < 9; ++i ) block( -4.4f + i * 1.1f, 0.0f, 1.0f );
    }
    else if ( name == "gf_picture" )
    {
        // A framed sheet of the founders' on the wall, a brass picture lamp over it.
        box( metal, Bronze, place( 0.0f, 1.55f, 0.05f ), 0.72f, 0.56f, 0.04f );
        box( enamel, Pale, place( 0.0f, 1.55f, 0.1f ), 0.62f, 0.46f, 0.01f );
        for ( int i = 0; i < 5; ++i )
            box( enamel, i % 2 ? Verd : Iron6, place( ( rnd( v + i ) - 0.5f ) * 0.3f, 1.25f + i * 0.14f, 0.12f ),
                 0.18f + 0.22f * rnd( v + i + 9 ), 0.016f, 0.005f );
        pipe( metal, Bronze, { { 0.0f, 2.1f, 0.05f }, { 0.0f, 2.32f, 0.18f }, { 0.0f, 2.27f, 0.36f } }, 0.025f );
        rod( metal, Bronze, 0.0f, 2.27f, 0.36f, 0.06f, 0.6f, 10 );
        glow( 0.0f, 2.2f, 0.36f, { 0.26f, 0.012f, 0.03f }, Day );
        light( 0.0f, 2.05f, 0.7f, "soft", 1.1f, 2.6f );
    }
    else if ( name == "gf_beds" )
    {
        bed( 0.0f, 0.55f, 1.35f, 0.4f, v * 7u + 1u, v % 2 == 0 );
        for ( float x : { -0.8f, 0.0f, 0.8f } ) block( x, 0.55f, 0.5f );
    }
    else if ( name == "gf_lamp" )
    {
        lantern( 0.0f, 0.35f, 1.7f, 2.2f );
        tuft( -0.35f, 0.08f, 0.4f, 0.3f, v * 3u + 2u, true );
        tuft( 0.35f, 0.08f, 0.35f, 0.26f, v * 5u + 4u );
        block( 0.0f, 0.35f, 0.3f );
    }
    else if ( name == "gf_vitrine" )
    {
        // A small museum case with something of the founders' in it.
        soft( enamel, Jade, place( 0.0f, 0.45f, 0.45f ), 0.7f, 0.45f, 0.35f, 0.05f );
        box( metal, Bronze, place( 0.0f, 0.93f, 0.45f ), 0.74f, 0.025f, 0.39f );
        if ( v % 2 )
        {
            ball( metal, Sun, -0.25f, 1.12f, 0.45f, { 0.17f, 0.17f, 0.17f } );
            box( cloth, Pale, place( 0.28f, 0.98f, 0.45f, 0.3f ), 0.22f, 0.02f, 0.18f );
        }
        else
        {
            rod( metal, Copper, -0.1f, 1.06f, 0.45f, 0.1f, 0.7f, 12 );
            ball( enamel, Verd, 0.42f, 1.08f, 0.45f, { 0.11f, 0.14f, 0.11f } );
        }
        for ( float x : { -0.68f, 0.68f } )
            for ( float z : { 0.12f, 0.78f } ) box( metal, Bronze, place( x, 1.18f, z ), 0.018f, 0.24f, 0.018f );
        box( metal, Bronze, place( 0.0f, 1.43f, 0.45f ), 0.72f, 0.02f, 0.36f );
        glow( 0.0f, 1.39f, 0.45f, { 0.5f, 0.008f, 0.2f }, { 1.4f, 1.3f, 1.0f, 0.0f } );
        block( 0.0f, 0.45f, 0.65f );
    }
    else
        return false;
    // Each landmark as large as its room asks (the camera sees 14 m of floor): lamps, blocks and pictures with it.
    static const struct
    {
        const char *m_name;
        float       m_factor;
    } Larger[] = { { "gf_bell", 1.15f },  { "gf_wreath", 1.20f }, { "gf_hatch", 1.30f },   { "gf_glasshouse", 1.20f },
                   { "gf_hives", 1.25f }, { "gf_tank", 1.25f },   { "gf_berths", 1.15f },  { "gf_galley", 1.20f },
                   { "gf_helm", 1.35f },  { "gf_model", 1.20f },  { "gf_readers", 1.30f }, { "gf_charter", 1.45f },
                   { "gf_cart", 1.30f },  { "gf_guard", 1.25f },  { "gf_bow", 1.15f } };
    for ( const auto &large : Larger )
        if ( name == large.m_name ) grow( from, large.m_factor );
    return true;
}

}   // namespace spaceopera

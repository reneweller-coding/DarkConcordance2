/**
 * @file LevelSund2.cpp
 * @brief   What the rooms of Sund under the state of emergency are known by (sets/sund2.txt): the bench where one cranks
 *          one's own light, the battery counter and its queue, the barricade of market stalls, the street that took the
 *          Concordance's power and the one that did not, the soup on a borrowed cable, the bar as a field hospital, the
 *          medical station's window with its numbers, the lot drum, the voting booths, the transformers, the great
 *          breaker and the checkpoint with its probe arch.
 * @details Built with a piece's frame (LevelPieces.h), of station stuff only: enamelled plate, brass, rubber, canvas and
 *          rope (LevelSundKit.h). Where power is, it is cold and white; where one makes one's own, small and amber.
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::sundTwo( const std::string &name, unsigned v )
{
    if ( name.rfind( "s2_", 0 ) != 0 ) return false;
    using namespace sund;
    const Color   Skin = { 206, 166, 124, 255 }, Cross = { 70, 150, 100, 255 }, Pale = { 214, 222, 230, 255 };
    const Vector4 Lamp = { 4.8f, 2.8f, 0.9f, 0.0f }, Cable = { 3.2f, 4.2f, 5.6f, 0.0f },
                  Alarm = { 5.6f, 0.3f, 0.2f, 0.0f }, Go = { 0.5f, 4.4f, 1.4f, 0.0f },
                  Spark = { 3.0f, 5.0f, 6.5f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;
    (void)v;

    // A hand-crank lamp: a squat case with its handle, a glass with the glow in it.
    auto crank = [&]( float x, float y, float z )
    {
        soft( enamel, Jade, place( x, y + 0.1f, z ), 0.14f, 0.1f, 0.12f, 0.04f );
        cyl( metal, Brass, x, y + 0.2f, z, 0.075f, 0.03f, 10 );
        ball( enamel, Signal, x, y + 0.3f, z, { 0.075f, 0.09f, 0.075f }, 0.0f, 8 );
        glow( x, y + 0.3f, z, { 0.06f, 0.075f, 0.06f }, Lamp );
        pipe( metal, Brass, { { x + 0.15f, y + 0.1f, z }, { x + 0.24f, y + 0.1f, z }, { x + 0.24f, y + 0.2f, z } },
              0.014f );
    };
    // A supply crate of plate with a stencilled band.
    auto crate = [&]( float x, float y, float z, Color k, float spin )
    {
        soft( enamel, k, place( x, y, z, spin ), 0.34f, 0.26f, 0.3f, 0.05f );
        box( enamel, Cream, place( x, y, z, spin ), 0.345f, 0.04f, 0.305f );
    };
    // A rubber-covered stretcher on two legs of pipe, somebody under a blanket.
    auto stretcher = [&]( float x, float z, bool taken, Color blanket )
    {
        soft( cloth, Canvas, place( x, 0.55f, z ), 0.42f, 0.06f, 0.98f, 0.04f );
        for ( float s : { -0.44f, 0.44f } )
            pipe( metal, Cream, { { x + s, 0.58f, z - 1.15f }, { x + s, 0.58f, z + 1.15f } }, 0.035f );
        for ( float s : { -0.75f, 0.75f } ) box( metal, Night, place( x, 0.26f, z + s ), 0.38f, 0.25f, 0.035f );
        if ( !taken ) return;
        soft( cloth, blanket, place( x, 0.72f, z + 0.2f ), 0.34f, 0.14f, 0.7f, 0.13f );
        ball( enamel, Skin, x, 0.76f, z - 0.68f, { 0.19f, 0.16f, 0.19f } );
    };
    // A drip bag on its pole.
    auto drip = [&]( float x, float z )
    {
        pipe( metal, Cream, { { x, 0.0f, z }, { x, 1.85f, z } }, 0.028f );
        soft( enamel, { 190, 224, 214, 255 }, place( x + 0.13f, 1.68f, z ), 0.09f, 0.17f, 0.05f, 0.04f );
        rod( metal, Cream, x + 0.06f, 1.86f, z, 0.018f, 0.22f, 6 );
    };
    // An awning of striped canvas sloping down to the front from (y, z).
    auto awning = [&]( float x, float y, float z, float hw, Color a, Color b )
    {
        const int   n = std::max( 2, (int)( hw * 2.0f / 0.4f ) );
        const float w = hw / n;
        for ( int i = 0; i < n; ++i )
            soft( cloth, i % 2 ? a : b,
                  MatrixMultiply( MatrixRotateX( 0.45f ), place( x - hw + w + i * 2.0f * w, y, z ) ), w, 0.03f, 0.6f,
                  0.02f );
    };
    // A person standing in a queue, a thing in the arms.
    auto waiting = [&]( float x, float z, int k, float spin )
    {
        const Color Coats[4] = { Slate, Wine, JadeDark, Blue };
        someone( cloth, Coats[k % 4], Skin, x, 0.0f, z, spin );
    };

    m_painted = true;
    if ( name == "s2_crank" )
    {
        // The crank station: a long bench of dynamos, people turning them, and behind it the rack where the charged
        // lamps stand, the only light of the house.
        soft( enamel, Night, place( 0.0f, 1.7f, 0.3f ), 4.2f, 1.7f, 0.16f, 0.06f );
        for ( int s = 0; s < 3; ++s )
        {
            const float y = 1.05f + s * 0.8f;
            box( metal, Brass, place( 0.0f, y, 0.6f ), 4.1f, 0.04f, 0.18f );
            for ( int i = 0; i < 15; ++i )
                if ( ( i * 7 + s * 3 ) % 5 != 0 )
                    crank( -3.8f + i * 0.54f, y + 0.04f, 0.62f );
                else
                    soft( enamel, Slate, place( -3.8f + i * 0.54f, y + 0.14f, 0.62f ), 0.13f, 0.09f, 0.11f, 0.03f );
        }
        soft( enamel, Wine, place( 0.0f, 0.82f, 2.25f ), 3.9f, 0.07f, 0.5f, 0.03f );
        for ( float x : { -3.6f, -1.2f, 1.2f, 3.6f } ) box( metal, Night, place( x, 0.4f, 2.25f ), 0.09f, 0.4f, 0.4f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -2.85f + i * 1.9f;
            soft( enamel, Jade, place( x, 1.12f, 2.2f ), 0.3f, 0.23f, 0.3f, 0.08f );
            drum( metal, Brass, x, 1.14f, 2.55f, 0.28f, 0.06f );
            pipe( metal, Cream, { { x, 1.14f, 2.6f }, { x + 0.2f, 1.3f, 2.64f }, { x + 0.2f, 1.3f, 2.8f } }, 0.03f );
            crank( x + 0.65f, 0.89f, 2.3f );
            waiting( x, 3.15f, i, PI );
            block( x, 3.15f, 0.4f );
        }
        light( 0.0f, 2.2f, 2.6f, "amber", 5.0f, 5.0f, 0.12f );
        light( -3.0f, 2.8f, 1.6f, "amber", 3.4f, 4.0f, 0.1f );
        light( 3.0f, 2.8f, 1.6f, "amber", 3.4f, 4.0f, 0.15f );
        for ( float x = -3.6f; x <= 3.7f; x += 1.2f )
        {
            block( x, 0.5f, 0.65f );
            block( x, 2.25f, 0.6f );
        }
    }
    else if ( name == "s2_batteries" )
    {
        // The battery issue: a counter window in a plated booth, racks of cells behind, the board of numbers, and the
        // queue along its rope.
        soft( enamel, Jade, place( -1.2f, 1.6f, 0.3f ), 2.9f, 1.6f, 0.2f, 0.08f );
        soft( enamel, Night, place( -1.6f, 1.75f, 0.52f ), 1.6f, 0.75f, 0.05f, 0.03f );
        for ( int s = 0; s < 3; ++s )
        {
            box( metal, Brass, place( -1.6f, 1.2f + s * 0.48f, 0.66f ), 1.55f, 0.025f, 0.12f );
            for ( int i = 0; i < 10; ++i )
            {
                cyl( metal, ( i + s ) % 4 ? Copper : Slate, -2.95f + i * 0.3f, 1.23f + s * 0.48f, 0.66f, 0.1f, 0.3f,
                     10 );
                glow( -2.95f + i * 0.3f, 1.36f + s * 0.48f, 0.78f, { 0.035f, 0.035f, 0.01f },
                      ( i + s ) % 4 ? Go : Alarm );
            }
        }
        soft( enamel, Cream, place( -1.6f, 0.9f, 0.85f ), 1.8f, 0.07f, 0.34f, 0.03f );
        waiting( -0.3f, 0.66f, 2, 0.0f );
        soft( enamel, Night, place( 1.1f, 2.45f, 0.55f ), 0.55f, 0.4f, 0.08f, 0.04f );
        show( "s2_number", place( 1.1f, 2.45f, 0.55f ), 0.0f, 0.48f, 0.33f, 0.09f, false );
        awning( -1.2f, 3.3f, 1.0f, 3.0f, Wine, Cream );
        // The rope line, bending, and who stands in it.
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -2.6f + i * 1.3f, z = 2.9f + ( i > 3 ? ( i - 3 ) * 0.3f : 0.0f );
            pipe( metal, Brass, { { x, 0.0f, z }, { x, 0.95f, z } }, 0.05f );
            ball( metal, Brass, x, 1.0f, z, { 0.09f, 0.09f, 0.09f }, 0.0f, 10 );
            if ( i < 5 )
                pipe( cloth, Rope,
                      { { x, 0.9f, z },
                        { x + 0.65f, 0.7f, z },
                        { x + 1.3f, 0.9f, 2.9f + ( i + 1 > 3 ? ( i - 2 ) * 0.3f : 0.0f ) } },
                      0.035f );
            block( x, z, 0.15f );
        }
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -1.6f + i * 0.78f;
            waiting( x, 2.15f + 0.1f * ( i % 2 ), i, -PI * 0.5f );
            if ( i % 2 ) box( enamel, Copper, place( x - 0.28f, 0.95f, 2.2f ), 0.1f, 0.15f, 0.08f );
        }
        for ( int i = 0; i < 8; ++i )
            crate( 2.7f + ( i % 3 ) * 0.7f, 0.27f + ( i / 3 ) * 0.53f, 0.8f, i % 2 ? Slate : JadeDark, 0.05f * i );
        light( -1.6f, 2.5f, 2.0f, "amber", 5.0f, 4.6f, 0.1f );
        light( 1.4f, 2.6f, 3.2f, "amber", 3.6f, 4.4f );
        light( 3.4f, 2.4f, 2.0f, "cold", 2.0f, 3.2f );
        for ( float x = -3.6f; x <= 1.4f; x += 1.25f ) block( x, 0.5f, 0.7f );
        for ( float x : { 2.9f, 4.0f } ) block( x, 0.8f, 0.65f );
    }
    else if ( name == "s2_barricade" )
    {
        // The barricade: market stalls pushed over and roped together, their awnings hanging, crates and pipe stuffed
        // between, a banner and crank lamps on top.
        const Color Tops[4] = { Wine, Jade, Signal, Blue };
        for ( int k = 0; k < 4; ++k )
        {
            const float x = -3.6f + k * 2.4f, lean = ( k % 2 ? 0.28f : -0.18f );
            soft( enamel, k % 2 ? JadeDark : Slate, by( place( x, 0.85f, 1.9f ), 0, 0, 0, lean ), 1.15f, 0.85f, 0.12f,
                  0.05f );
            for ( float s : { -0.9f, 0.9f } )
                pipe( metal, Brass,
                      { { x + s, 0.0f, 2.2f }, { x + s * 1.2f, 2.3f + 0.4f * rnd( k + (int)s + 3 ), 1.5f } }, 0.055f );
            for ( int i = 0; i < 6; ++i )
                soft( cloth, i % 2 ? Tops[k] : Cream,
                      by( place( x - 0.95f + i * 0.38f, 1.55f - 0.04f * ( i % 3 ), 2.1f ), 0, 0, 0, lean ), 0.19f,
                      0.34f + 0.12f * rnd( k * 6 + i ), 0.035f, 0.02f );
            crate( x + 0.5f, 0.27f, 2.55f, k % 2 ? Wine : Jade, 0.4f * ( k - 1 ) );
            crate( x - 0.45f, 0.27f, 2.75f, Slate, -0.3f * k );
            crate( x - 0.1f, 1.95f, 1.75f, Tops[( k + 1 ) % 4], 0.3f );
        }
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -4.0f + i * 1.6f;
            pipe( metal, Slate,
                  { { x - 0.9f, 0.5f + 0.9f * rnd( i ), 2.3f }, { x + 0.9f, 1.0f + 0.9f * rnd( i + 7 ), 2.2f } },
                  0.07f );
        }
        for ( float y : { 0.7f, 1.35f } )
            pipe( cloth, Rope,
                  { { -4.5f, y, 2.35f }, { -1.5f, y - 0.2f, 2.4f }, { 1.5f, y + 0.1f, 2.4f }, { 4.5f, y, 2.35f } },
                  0.04f );
        for ( float x : { -1.6f, 1.6f } ) pipe( metal, Cream, { { x, 1.7f, 1.6f }, { x, 3.5f, 1.55f } }, 0.045f );
        soft( cloth, Cream, place( 0.0f, 3.1f, 1.58f ), 1.55f, 0.36f, 0.03f, 0.02f );
        show( "s2_banner", place( 0.0f, 3.1f, 1.58f ), 0.0f, 1.45f, 0.32f, 0.04f, false );
        for ( float x : { -3.7f, -1.5f, 1.7f, 3.8f } ) crank( x, 1.75f, 2.0f );
        light( -3.0f, 2.3f, 3.2f, "amber", 4.6f, 4.6f, 0.2f );
        light( 3.0f, 2.3f, 3.2f, "amber", 4.6f, 4.6f, 0.15f );
        light( 0.0f, 3.8f, 2.6f, "red", 3.0f, 5.0f, 0.3f );
        for ( float x = -4.2f; x <= 4.3f; x += 1.2f ) block( x, 2.2f, 0.8f );
    }
    else if ( name == "s2_powered" )
    {
        // The street that said yes: the Concordance's white cable comes down on white masts, the shop windows blaze,
        // a coupling box hums; people stand in the light.
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.3f + k * 3.3f;
            soft( enamel, k % 2 ? Cream : Jade, place( x, 1.6f, 0.3f ), 1.45f, 1.6f, 0.2f, 0.08f );
            soft( metal, Brass, place( x, 1.3f, 0.52f ), 1.05f, 0.75f, 0.04f, 0.02f );
            glow( x, 1.3f, 0.57f, { 0.96f, 0.66f, 0.006f }, { 2.8f, 3.3f, 3.8f, 0.0f } );
            for ( float s : { -0.32f, 0.32f } ) box( metal, Night, place( x + s, 1.3f, 0.59f ), 0.02f, 0.68f, 0.004f );
            for ( int i = 0; i < 5; ++i )
                soft( enamel, i % 2 ? Wine : Slate, place( x - 0.7f + i * 0.35f, 0.82f, 0.62f ), 0.1f,
                      0.13f + 0.05f * ( i % 3 ), 0.04f, 0.02f );
            awning( x, 2.45f, 0.95f, 1.35f, k % 2 ? Jade : Wine, Cream );
        }
        // The masts and the cable.
        std::vector<Vector3> line;
        for ( int i = 0; i <= 8; ++i )
            line.push_back( { -4.4f + i * 1.1f, 3.9f - 0.55f * ( i % 4 == 2 ? 1.0f : ( i % 2 ) * 0.7f ), 2.3f } );
        pipe( enamel, White, line, 0.11f );
        for ( int i = 0; i <= 8; i += 4 )
        {
            const float x = -4.4f + i * 1.1f;
            lathe( enamel, White, x, 0.0f, 2.3f,
                   { { 0.32f, 0.0f }, { 0.12f, 0.35f }, { 0.09f, 3.9f }, { 0.22f, 4.05f } }, 16 );
            glow( x, 3.6f, 2.45f, { 0.1f, 0.2f, 0.06f }, Cable );
            block( x, 2.3f, 0.35f );
        }
        for ( int i = 0; i < 8; ++i )
            glow( line[i].x + 0.55f, line[i].y - 0.14f, 2.3f, { 0.09f, 0.025f, 0.09f }, Cable );
        soft( enamel, White, place( 1.7f, 0.6f, 2.3f ), 0.45f, 0.6f, 0.35f, 0.14f );
        glow( 1.7f, 0.9f, 2.67f, { 0.3f, 0.04f, 0.008f }, Cable );
        pipe( enamel, White, { { 1.7f, 1.2f, 2.3f }, { 1.9f, 2.3f, 2.3f }, { 2.2f, 3.4f, 2.3f } }, 0.07f );
        waiting( -2.0f, 1.7f, 1, 0.3f );
        waiting( -1.45f, 1.9f, 3, -0.6f );
        for ( float x : { -3.0f, 0.0f, 3.0f } ) light( x, 3.2f, 2.6f, "white", 5.0f, 4.8f );
        for ( float x = -4.0f; x <= 4.1f; x += 1.3f ) block( x, 0.45f, 0.7f );
        block( 1.7f, 2.3f, 0.55f );
    }
    else if ( name == "s2_dark" )
    {
        // The street that said no: shutters down, the masts cut, one family round one lamp they crank in turns.
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.3f + k * 3.3f;
            soft( enamel, k % 2 ? Wine : JadeDark, place( x, 1.6f, 0.3f ), 1.45f, 1.6f, 0.2f, 0.08f );
            for ( int i = 0; i < 9; ++i )
                box( metal, i % 2 ? Slate : Night, place( x, 0.45f + i * 0.2f, 0.53f + 0.01f * ( i % 2 ) ), 1.05f,
                     0.09f, 0.02f );
            box( metal, Brass, place( x, 0.25f, 0.56f ), 0.14f, 0.07f, 0.02f );
            awning( x, 2.5f, 0.85f, 1.2f, Slate, Night );
        }
        soft( cloth, Wine, place( 0.0f, 0.03f, 2.6f ), 1.7f, 0.025f, 1.1f, 0.02f );
        crate( 0.0f, 0.27f, 2.6f, Slate, 0.3f );
        crank( 0.0f, 0.55f, 2.6f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = 0.55f + i * 1.75f, x = 1.0f * cosf( a ), z = 2.6f + 0.85f * sinf( a );
            someone( cloth, i % 2 ? Blue : Canvas, Skin, x, 0.3f, z, atan2f( -x, 2.6f - z ), true );
            cyl( metal, Night, x, 0.0f, z, 0.22f, 0.3f, 10 );
            block( x, z, 0.35f );
        }
        // The cut cable lying.
        pipe( enamel, White,
              { { -4.4f, 2.4f, 2.0f }, { -3.6f, 0.08f, 2.6f }, { -2.6f, 0.08f, 3.6f }, { -1.9f, 0.08f, 3.4f } }, 0.1f );
        glow( -1.82f, 0.1f, 3.4f, { 0.07f, 0.07f, 0.07f }, Spark );
        light( 0.0f, 1.4f, 2.8f, "amber", 5.0f, 4.2f, 0.2f );
        light( -3.4f, 3.0f, 2.0f, "cold", 1.8f, 4.4f );
        light( 3.4f, 3.0f, 2.0f, "cold", 1.8f, 4.4f );
        for ( float x = -4.0f; x <= 4.1f; x += 1.3f ) block( x, 0.45f, 0.7f );
        block( 0.0f, 2.6f, 0.45f );
    }
    else if ( name == "s2_soup" )
    {
        // Ottla's soup: the great kettle on its cart, boiling off the Concordance's cable that hangs in over the top,
        // bowls in stacks and who has come for one.
        soft( enamel, Jade, place( 0.0f, 0.65f, 1.5f ), 2.1f, 0.3f, 0.8f, 0.1f );
        for ( float x : { -1.6f, 1.6f } )
        {
            drum( metal, Night, x, 0.45f, 2.35f, 0.45f, 0.14f );
            drum( metal, Brass, x, 0.45f, 2.45f, 0.14f, 0.1f );
        }
        for ( float x : { -0.9f, 0.6f } )
        {
            lathe( metal, Cream, x, 0.95f, 1.45f,
                   { { 0.45f, 0.0f }, { 0.66f, 0.2f }, { 0.66f, 0.85f }, { 0.7f, 0.92f } }, 28 );
            cyl( enamel, Copper, x, 1.76f, 1.45f, 0.62f, 0.05f, 24 );
            glow( x, 0.98f, 2.06f, { 0.2f, 0.05f, 0.04f }, Lamp );
            for ( int i = 0; i < 5; ++i )
                ball( enamel, Pale, x + 0.15f * ( rnd( i + (int)( x * 7 ) + 9 ) - 0.5f ), 2.05f + i * 0.24f, 1.45f,
                      { 0.14f + i * 0.06f, 0.11f, 0.14f + i * 0.06f }, 0.6f, 6 );
        }
        for ( int s = 0; s < 3; ++s )
            for ( int i = 0; i < 4 - s; ++i )
                cyl( enamel, Cream, 1.55f + i * 0.17f, 0.96f + s * 0.11f, 1.2f + 0.3f * ( i % 2 ), 0.14f, 0.1f, 10 );
        lathe( enamel, White, -3.4f, 0.0f, 0.7f, { { 0.3f, 0.0f }, { 0.1f, 0.3f }, { 0.08f, 3.6f }, { 0.2f, 3.75f } },
               14 );
        pipe( enamel, White,
              { { -3.4f, 3.7f, 0.7f }, { -2.2f, 2.9f, 1.0f }, { -1.7f, 1.1f, 1.2f }, { -1.5f, 0.9f, 1.4f } }, 0.09f );
        glow( -3.4f, 3.55f, 0.85f, { 0.09f, 0.14f, 0.05f }, Cable );
        awning( 0.0f, 3.25f, 1.1f, 2.4f, Signal, Cream );
        for ( float x : { -2.3f, 2.3f } ) pipe( metal, Brass, { { x, 0.9f, 1.0f }, { x, 3.4f, 0.75f } }, 0.05f );
        someone( cloth, Wine, Skin, 0.0f, 0.0f, 0.45f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = 1.2f + i * 0.62f, z = 2.95f + 0.12f * ( i % 2 );
            waiting( x, z, i + 1, -PI * 0.5f );
            if ( i < 3 ) cyl( enamel, Cream, x - 0.26f, 0.95f, z, 0.1f, 0.08f, 8 );
            block( x, z, 0.3f );
        }
        light( 0.0f, 2.5f, 2.8f, "soft", 5.4f, 5.0f );
        light( -3.2f, 3.0f, 1.8f, "white", 3.6f, 4.0f );
        for ( float x = -1.8f; x <= 1.9f; x += 0.9f ) block( x, 1.5f, 0.85f );
        block( -3.4f, 0.7f, 0.35f );
    }
    else if ( name == "s2_fieldward" )
    {
        // The bar as a field hospital: the pewter counter cleared for the surgeon, the bottles behind it, the green
        // cross hung over, stretchers in a row before it with their drips.
        soft( enamel, Wine, place( 0.0f, 1.55f, 0.25f ), 4.4f, 1.55f, 0.18f, 0.06f );
        for ( float y : { 1.45f, 2.05f } )
        {
            box( metal, Brass, place( 0.0f, y, 0.55f ), 4.0f, 0.03f, 0.13f );
            for ( int i = 0; i < 24; ++i )
                if ( ( i + (int)( y * 3 ) ) % 4 != 0 )
                    cyl( enamel, i % 3 == 0 ? Jade : ( i % 3 == 1 ? Copper : Cream ), -3.8f + i * 0.33f, y + 0.03f,
                         0.55f, 0.07f, 0.3f + 0.08f * ( i % 2 ), 8 );
        }
        soft( enamel, JadeDark, place( 0.0f, 0.55f, 1.3f ), 3.7f, 0.55f, 0.4f, 0.08f );
        soft( metal, Cream, place( 0.0f, 1.13f, 1.32f ), 3.85f, 0.05f, 0.48f, 0.02f );
        for ( float x = -3.5f; x <= 3.6f; x += 0.7f )
            box( metal, Brass, place( x, 0.55f, 1.72f ), 0.03f, 0.5f, 0.012f );
        soft( cloth, Blue, place( -1.0f, 1.32f, 1.32f ), 0.85f, 0.13f, 0.3f, 0.12f );
        ball( enamel, Skin, -2.0f, 1.35f, 1.32f, { 0.19f, 0.16f, 0.19f } );
        someone( cloth, White, Skin, -0.8f, 0.0f, 0.85f );
        drip( -2.3f, 1.35f );
        // The cross.
        soft( enamel, White, place( 2.0f, 2.95f, 0.6f ), 0.62f, 0.55f, 0.07f, 0.05f );
        box( enamel, Cross, place( 2.0f, 2.95f, 0.68f ), 0.38f, 0.12f, 0.012f );
        box( enamel, Cross, place( 2.0f, 2.95f, 0.682f ), 0.12f, 0.38f, 0.012f );
        glow( 2.0f, 2.95f, 0.72f, { 0.32f, 0.07f, 0.005f }, Go );
        glow( 2.0f, 2.95f, 0.72f, { 0.07f, 0.32f, 0.005f }, Go );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -3.0f + i * 2.0f;
            stretcher( x, 3.45f, i != 2, i % 2 ? Wine : Jade );
            drip( x + 0.72f, 2.65f );
            block( x, 2.9f, 0.55f );
            block( x, 4.0f, 0.55f );
        }
        someone( cloth, White, Skin, 1.95f, 0.0f, 3.3f, -PI * 0.5f );
        for ( float x : { -3.4f, 0.0f, 3.4f } )
        {
            pipe( metal, Brass, { { x, 3.6f, 0.6f }, { x, 3.5f, 2.2f } }, 0.035f );
            crank( x, 3.3f, 2.2f );
        }
        light( -2.4f, 3.0f, 3.0f, "soft", 5.4f, 5.0f );
        light( 2.4f, 3.0f, 3.0f, "soft", 5.4f, 5.0f );
        light( 2.0f, 2.6f, 1.4f, "green", 2.6f, 3.4f );
        for ( float x = -3.4f; x <= 3.5f; x += 1.15f ) block( x, 0.95f, 0.8f );
    }
    else if ( name == "s2_medqueue" )
    {
        // The medical station's window: white and lit from outside power, its number board, and the benches of those
        // who will all be treated.
        soft( enamel, White, place( 0.0f, 1.7f, 0.3f ), 3.0f, 1.7f, 0.22f, 0.25f );
        soft( metal, Night, place( -1.0f, 1.45f, 0.54f ), 1.0f, 0.55f, 0.03f, 0.02f );
        glow( -1.0f, 1.45f, 0.58f, { 0.92f, 0.47f, 0.006f }, { 2.4f, 3.0f, 3.6f, 0.0f } );
        soft( enamel, Pale, place( -1.0f, 0.86f, 0.7f ), 1.2f, 0.05f, 0.24f, 0.02f );
        soft( enamel, Night, place( 1.6f, 2.0f, 0.56f ), 1.05f, 0.7f, 0.07f, 0.04f );
        show( "s2_number", place( 1.6f, 2.0f, 0.56f ), 0.0f, 0.95f, 0.62f, 0.08f, false );
        glow( 0.0f, 3.25f, 0.55f, { 2.7f, 0.05f, 0.02f }, Cable );
        for ( int r = 0; r < 2; ++r )
            for ( float x : { -2.2f, 2.2f } )
            {
                const float z = 2.0f + r * 1.45f;
                soft( enamel, Jade, place( x, 0.45f, z ), 1.5f, 0.06f, 0.26f, 0.04f );
                soft( enamel, Jade, place( x, 0.82f, z + 0.3f ), 1.5f, 0.18f, 0.05f, 0.03f );
                for ( float s : { -1.25f, 1.25f } ) box( metal, Brass, place( x + s, 0.21f, z ), 0.05f, 0.21f, 0.18f );
                for ( int i = 0; i < 4; ++i )
                    if ( ( i + r + (int)( x > 0 ) ) % 4 != 3 )
                        someone( cloth, i % 2 ? Slate : ( r ? Blue : Wine ), Skin, x - 1.1f + i * 0.73f, 0.5f, z, PI,
                                 true );
                block( x - 0.75f, z, 0.6f );
                block( x + 0.75f, z, 0.6f );
            }
        for ( float x : { -3.8f, 3.8f } )
        {
            drip( x, 1.4f );
            crate( x, 0.27f, 0.8f, White, 0.2f );
            block( x, 1.0f, 0.55f );
        }
        light( -1.0f, 2.4f, 1.8f, "white", 5.0f, 4.4f );
        light( 2.4f, 3.0f, 2.8f, "white", 3.4f, 4.4f );
        light( -2.6f, 2.0f, 3.6f, "amber", 3.0f, 4.0f );
        for ( float x = -2.6f; x <= 2.7f; x += 1.3f ) block( x, 0.45f, 0.65f );
    }
    else if ( name == "s2_lotdrum" )
    {
        // The lot drum in the dark: the eight-sided cage of names on its trestle, turned by a crank that lights its own
        // lamps, the board of the hundred and one behind.
        soft( enamel, Night, place( 0.0f, 2.2f, 0.22f ), 3.6f, 1.55f, 0.1f, 0.05f );
        show( "s2_lots", place( 0.0f, 2.3f, 0.22f ), 0.0f, 3.3f, 1.25f, 0.12f, false );
        for ( float x : { -2.1f, 2.1f } )
        {
            for ( float z : { 1.6f, 3.2f } ) pipe( metal, Brass, { { x, 0.0f, z }, { x, 1.75f, 2.4f } }, 0.1f );
            block( x, 2.4f, 0.6f );
            drum( metal, Night, x, 1.75f, 2.4f, 0.22f, 0.3f, PI * 0.5f );
        }
        rod( metal, Cream, 0.0f, 1.75f, 2.4f, 0.07f, 4.6f, 10 );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI * 0.25f, y = 1.75f + 1.05f * sinf( a ), z = 2.4f + 1.05f * cosf( a );
            rod( metal, Brass, 0.0f, y, z, 0.045f, 3.4f, 8 );
            for ( float x : { -1.7f, 1.7f } )
            {
                const float b = a + PI * 0.25f;
                pipe( metal, Brass, { { x, y, z }, { x, 1.75f + 1.05f * sinf( b ), 2.4f + 1.05f * cosf( b ) } },
                      0.045f );
                pipe( metal, Brass, { { x, 1.75f, 2.4f }, { x, y, z } }, 0.025f );
            }
        }
        for ( int i = 0; i < 46; ++i )
            ball( enamel, i % 6 == 0 ? Signal : ( i % 2 ? Cream : Copper ), -1.5f + 3.0f * rnd( i ),
                  0.95f + 0.45f * rnd( i + 50 ), 2.4f + 1.2f * ( rnd( i + 90 ) - 0.5f ), { 0.13f, 0.13f, 0.13f }, 0.0f,
                  8 );
        wheel( Crimson, 2.55f, 1.75f, 2.4f, 0.45f );
        someone( cloth, Slate, Skin, 3.0f, 0.0f, 2.6f, -PI * 0.5f );
        soft( enamel, Jade, place( -3.3f, 0.55f, 2.8f ), 0.45f, 0.55f, 0.4f, 0.08f );
        crank( -3.3f, 1.1f, 2.8f );
        light( 0.0f, 3.4f, 3.6f, "amber", 5.6f, 5.6f );
        light( -3.2f, 2.2f, 2.4f, "amber", 3.0f, 3.6f, 0.15f );
        light( 3.2f, 3.0f, 1.4f, "cold", 2.6f, 4.0f );
        for ( float x = -1.3f; x <= 1.4f; x += 0.9f ) block( x, 2.4f, 1.05f );
        block( -3.3f, 2.8f, 0.55f );
    }
    else if ( name == "s2_booths" )
    {
        // Four voting booths of canvas on pipe, their lamps cranked, the sealed box on its table between them.
        for ( int k = 0; k < 4; ++k )
        {
            const float x = -3.75f + k * 2.5f;
            for ( float s : { -0.85f, 0.85f } )
                for ( float z : { 0.35f, 1.75f } )
                    pipe( metal, Brass, { { x + s, 0.0f, z }, { x + s, 2.35f, z } }, 0.045f );
            for ( float s : { -0.85f, 0.85f } )
                soft( cloth, k % 2 ? Jade : Wine, place( x + s, 1.35f, 1.05f ), 0.035f, 0.95f, 0.7f, 0.025f );
            soft( cloth, k % 2 ? Jade : Wine, place( x, 1.35f, 0.35f ), 0.85f, 0.95f, 0.035f, 0.025f );
            // The curtain half drawn.
            for ( int i = 0; i < ( k == 2 ? 6 : 3 ); ++i )
                soft( cloth, i % 2 ? Canvas : Cream, place( x - 0.72f + i * 0.28f, 1.35f, 1.78f + 0.04f * ( i % 2 ) ),
                      0.14f, 0.82f, 0.035f, 0.025f );
            soft( enamel, Slate, place( x + 0.15f, 1.0f, 0.65f ), 0.55f, 0.04f, 0.24f, 0.02f );
            box( enamel, Cream, place( x, 1.06f, 0.7f ), 0.18f, 0.01f, 0.13f );
            crank( x + 0.45f, 1.04f, 0.6f );
            if ( k == 2 ) someone( cloth, Blue, Skin, x, 0.0f, 1.15f, PI );
            soft( enamel, Night, place( x, 2.55f, 1.75f ), 0.3f, 0.18f, 0.05f, 0.03f );
            glow( x, 2.55f, 1.82f, { 0.1f, 0.1f, 0.006f }, k == 2 ? Alarm : Go );
            for ( float s : { -0.6f, 0.2f } ) block( x + s, 1.0f, 0.75f );
        }
        soft( enamel, Jade, place( 0.0f, 0.75f, 3.3f ), 1.3f, 0.06f, 0.5f, 0.03f );
        for ( float x : { -1.1f, 1.1f } ) box( metal, Night, place( x, 0.36f, 3.3f ), 0.07f, 0.36f, 0.4f );
        soft( enamel, Crimson, place( 0.0f, 1.12f, 3.3f ), 0.42f, 0.31f, 0.3f, 0.06f );
        box( metal, Night, place( 0.0f, 1.44f, 3.3f ), 0.22f, 0.012f, 0.03f );
        box( metal, Brass, place( 0.0f, 1.12f, 3.61f ), 0.09f, 0.11f, 0.012f );
        show( "s2_lots", place( 0.85f, 0.83f, 3.35f ), 0.0f, 0.36f, 0.22f, 0.0f, true );
        for ( float x : { -2.5f, 0.0f, 2.5f } ) light( x, 2.7f, 2.6f, "soft", 3.8f, 4.0f );
        block( -0.7f, 3.3f, 0.65f );
        block( 0.7f, 3.3f, 0.65f );
    }
    else if ( name == "s2_transformer" )
    {
        // The transformers: three great ribbed tanks with their porcelain horns and the bus bars over them, one dead,
        // one humming, one wrapped in the Concordance's coupling.
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.1f + k * 3.1f;
            soft( enamel, k == 1 ? Jade : Slate, place( x, 1.15f, 1.2f ), 1.05f, 1.15f, 0.8f, 0.14f );
            for ( int i = 0; i < 7; ++i )
                box( metal, Night, place( x - 0.84f + i * 0.28f, 1.1f, 2.04f ), 0.06f, 0.95f, 0.09f );
            for ( float s : { -0.55f, 0.0f, 0.55f } )
            {
                for ( int i = 0; i < 6; ++i )
                    cyl( enamel, i % 2 ? Cream : Copper, x + s, 2.3f + i * 0.13f, 1.2f, i % 2 ? 0.19f : 0.13f, 0.13f,
                         14 );
                ball( metal, Brass, x + s, 3.14f, 1.2f, { 0.1f, 0.1f, 0.1f }, 0.0f, 10 );
            }
            glow( x + 0.7f, 2.0f, 2.02f, { 0.08f, 0.08f, 0.01f }, k == 0 ? Alarm : Go );
            gauge( x - 0.55f, 1.95f, 2.08f, 0.2f, k == 0 ? -0.8f : 0.5f, k == 2 );
            block( x, 1.2f, 1.15f );
        }
        for ( float s : { -0.55f, 0.0f, 0.55f } )
            pipe( metal, Copper,
                  { { -3.1f + s, 3.14f, 1.2f }, { s, 3.55f + s * 0.2f, 1.0f }, { 3.1f + s, 3.14f, 1.2f } }, 0.045f );
        pipe( enamel, White, { { 4.6f, 3.9f, 0.3f }, { 4.2f, 2.6f, 1.9f }, { 3.6f, 1.6f, 2.2f }, { 3.1f, 1.4f, 2.1f } },
              0.12f );
        soft( enamel, White, place( 3.1f, 1.4f, 2.12f ), 0.34f, 0.3f, 0.16f, 0.1f );
        glow( 3.1f, 1.4f, 2.3f, { 0.2f, 0.05f, 0.008f }, Cable );
        glow( -0.28f, 3.4f, 1.1f, { 0.05f, 0.14f, 0.05f }, Spark );
        // The fence before them.
        for ( float x = -4.6f; x <= 4.7f; x += 1.15f )
            pipe( metal, Brass, { { x, 0.0f, 3.0f }, { x, 0.95f, 3.0f } }, 0.045f );
        for ( float y : { 0.5f, 0.95f } ) rod( metal, Signal, 0.0f, y, 3.0f, 0.035f, 9.3f, 8 );
        soft( enamel, Signal, place( -1.55f, 0.75f, 3.06f ), 0.36f, 0.26f, 0.02f, 0.01f );
        box( enamel, Night, place( -1.55f, 0.75f, 3.09f ), 0.04f, 0.18f, 0.006f );
        light( -3.1f, 3.4f, 2.8f, "red", 3.6f, 4.4f, 0.25f );
        light( 0.0f, 3.6f, 3.0f, "white", 6.0f, 6.5f );
        light( 3.2f, 2.6f, 3.2f, "cold", 6.0f, 5.5f );
        light( 0.0f, 4.5f, 5.5f, "white", 5.0f, 10.0f );
        for ( float x = -4.6f; x <= 4.7f; x += 1.15f ) block( x, 3.0f, 0.2f );
    }
    else if ( name == "s2_breaker" )
    {
        // The great breaker: a knife switch as tall as two, its blade standing open between the jaws, the lever and its
        // counterweights, the arc that wants to jump, the lamps of the habitats it feeds.
        soft( enamel, Night, place( 0.0f, 2.2f, 0.3f ), 4.0f, 2.2f, 0.22f, 0.08f );
        for ( float x : { -1.9f, 0.0f, 1.9f } )
        {
            for ( float y : { 0.95f, 3.55f } )
            {
                soft( enamel, Cream, place( x, y, 0.66f ), 0.42f, 0.28f, 0.18f, 0.06f );
                for ( float s : { -0.16f, 0.16f } ) box( metal, Copper, place( x + s, y, 0.96f ), 0.05f, 0.2f, 0.16f );
            }
            const float open = 0.62f;
            pipe( metal, Copper,
                  { { x, 0.95f, 0.98f }, { x, 0.95f + 2.5f * cosf( open ), 0.98f + 2.5f * sinf( open ) } }, 0.12f );
            glow( x, 3.45f, 1.14f, { 0.09f, 0.05f, 0.05f }, Spark );
            for ( int i = 0; i < 4; ++i )
                glow( x + 0.09f * sinf( i * 2.3f ), 3.35f - i * 0.12f, 1.2f + i * 0.27f, { 0.018f, 0.018f, 0.08f },
                      Spark );
        }
        rod( enamel, Crimson, 0.0f, 2.98f, 2.4f, 0.13f, 4.6f, 12 );
        for ( float x : { -2.45f, 2.45f } )
        {
            pipe( metal, Iron, { { x, 0.0f, 1.9f }, { x, 1.5f, 1.3f }, { x, 2.98f, 2.4f } }, 0.1f );
            drum( metal, Night, x, 1.5f, 1.3f, 0.5f, 0.26f, PI * 0.5f );
            soft( enamel, Signal, place( x, 0.45f, 2.2f ), 0.36f, 0.45f, 0.45f, 0.08f );
            block( x, 1.9f, 0.6f );
        }
        for ( float x : { -3.45f, 3.45f } )
        {
            for ( int i = 0; i < 12; ++i )
                glow( x + ( i % 2 ) * 0.34f - 0.17f, 1.0f + ( i / 2 ) * 0.42f, 0.55f, { 0.11f, 0.13f, 0.01f },
                      ( i + (int)( x > 0 ) ) % 3 == 0 ? Cable : Vector4{ 0.25f, 0.1f, 0.08f, 0.0f } );
        }
        for ( int i = -6; i <= 6; ++i )
            box( enamel, i % 2 ? Night : Signal, place( i * 0.44f, 0.012f, 3.1f ), 0.22f, 0.012f, 0.22f );
        light( 0.0f, 3.4f, 2.6f, "cold", 8.0f, 7.0f, 0.35f );
        light( -3.2f, 2.2f, 2.6f, "amber", 3.4f, 4.2f );
        light( 3.2f, 2.2f, 2.6f, "amber", 3.4f, 4.2f );
        light( 0.0f, 4.0f, 4.6f, "white", 5.0f, 8.0f );
        for ( float x = -3.6f; x <= 3.7f; x += 1.2f ) block( x, 0.7f, 0.75f );
    }
    else if ( name == "s2_checkpoint" )
    {
        // The checkpoint before the testing office: a probe arch high enough for a freight walker, its red combs of
        // light across the way, the militia's barriers and searchlights, the racks of what was taken off.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Slate, place( s * 3.0f, 2.0f, 1.7f ), 0.55f, 2.0f, 0.75f, 0.22f );
            soft( enamel, Signal, place( s * 3.0f, 0.45f, 1.7f ), 0.62f, 0.45f, 0.82f, 0.1f );
            for ( int i = 0; i < 7; ++i ) glow( s * 2.4f, 1.0f + i * 0.42f, 2.1f, { 0.03f, 0.05f, 0.3f }, Alarm );
            block( s * 3.0f, 1.7f, 0.85f );
        }
        hoop( enamel, Slate, 0.0f, 3.9f, 1.7f, 3.0f, 0.0f, PI, 0.5f );
        hoop( metal, Night, 0.0f, 3.9f, 2.22f, 3.0f, 0.0f, PI, 0.16f );
        for ( int i = 1; i < 16; ++i )
        {
            const float a = PI * i / 16.0f;
            glow( 2.52f * cosf( a ), 3.9f + 2.52f * sinf( a ), 2.15f, { 0.09f, 0.09f, 0.09f }, i % 2 ? Alarm : Cable );
        }
        for ( float y : { 1.2f, 2.3f, 3.4f } ) glow( 0.0f, y, 1.7f, { 2.4f, 0.012f, 0.012f }, Alarm );
        for ( float s : { -1.0f, 1.0f } )
        {
            for ( int k = 0; k < 2; ++k )
            {
                const float x = s * ( 4.3f + k * 0.2f ), z = 3.0f + k * 0.8f;
                soft( metal, Slate, place( x, 0.5f, z, s * 0.25f ), 0.75f, 0.45f, 0.12f, 0.05f );
                box( enamel, Signal, place( x, 0.99f, z, s * 0.25f ), 0.78f, 0.04f, 0.14f );
                block( x, z, 0.7f );
            }
            pipe( metal, Cream, { { s * 4.6f, 0.0f, 0.9f }, { s * 4.6f, 3.4f, 0.9f } }, 0.08f );
            soft( enamel, Night, place( s * 4.5f, 3.55f, 0.95f, -s * 0.3f ), 0.34f, 0.26f, 0.2f, 0.07f );
            glow( s * 4.48f, 3.55f, 1.18f, { 0.25f, 0.18f, 0.01f }, { 6.0f, 6.4f, 7.0f, 0.0f } );
            block( s * 4.6f, 0.9f, 0.3f );
        }
        // What was taken off: a rack of switched-off helpers.
        soft( metal, Night, place( -4.4f, 1.0f, 0.35f ), 0.9f, 1.0f, 0.2f, 0.05f );
        for ( int i = 0; i < 9; ++i )
            ball( enamel, i % 3 ? Cream : Jade, -5.0f + ( i % 3 ) * 0.6f, 0.45f + ( i / 3 ) * 0.6f, 0.66f,
                  { 0.2f, 0.17f, 0.18f }, 0.0f, 10 );
        light( 0.0f, 3.0f, 3.4f, "red", 5.0f, 6.0f, 0.2f );
        light( -4.2f, 3.4f, 2.2f, "white", 5.0f, 5.6f );
        light( 4.2f, 3.4f, 2.2f, "white", 5.0f, 5.6f );
        light( 0.0f, 5.0f, 5.0f, "white", 4.0f, 9.0f );
    }

    // ---- what stands by the walls ----
    else if ( name == "s2_supplies" )
    {
        for ( int i = 0; i < 4; ++i )
            if ( i != 3 )
                crate( -0.4f + ( i % 2 ) * 0.78f, 0.27f + ( i / 2 ) * 0.53f, 0.45f,
                       i == 1 ? Wine : ( i ? JadeDark : Slate ), 0.1f * i );
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "s2_lampcrate" )
    {
        crate( 0.0f, 0.27f, 0.45f, JadeDark, 0.2f );
        crank( 0.0f, 0.54f, 0.45f );
        for ( int i = 0; i < 3; ++i ) cyl( metal, Copper, 0.55f, 0.0f, 0.3f + i * 0.22f, 0.09f, 0.32f, 10 );
        light( 0.0f, 1.2f, 0.9f, "amber", 1.8f, 2.6f, 0.2f );
        block( 0.0f, 0.45f, 0.65f );
    }
    else if ( name == "s2_stretcher" )
    {
        stretcher( -0.1f, 1.2f, rnd( 1 ) > 0.4f, Blue );
        drip( 0.65f, 0.45f );
        block( 0.0f, 0.8f, 0.55f );
        block( 0.0f, 1.8f, 0.55f );
    }
    else if ( name == "s2_notice" )
    {
        // A notice pillar with its papers and the loudspeaker of the curfew.
        cyl( enamel, Jade, 0.0f, 0.0f, 0.45f, 0.36f, 1.75f, 20 );
        cyl( metal, Brass, 0.0f, 1.75f, 0.45f, 0.42f, 0.09f, 20 );
        for ( int i = 0; i < 4; ++i )
            box( enamel, i % 2 ? Cream : White,
                 place( -0.2f + i * 0.13f, 0.9f + 0.28f * ( i % 2 ), 0.8f - 0.02f * ( i % 2 ) ), 0.11f, 0.16f, 0.008f );
        lathe( metal, Cream, 0.0f, 1.84f, 0.45f, { { 0.07f, 0.0f }, { 0.3f, 0.34f } }, 14 );
        block( 0.0f, 0.45f, 0.45f );
    }
    else if ( name == "s2_coil" )
    {
        // A drum of the white cable.
        drum( metal, Night, 0.0f, 0.5f, 0.45f, 0.4f, 0.55f );
        drum( enamel, White, 0.0f, 0.5f, 0.45f, 0.44f, 0.36f );
        for ( float z : { 0.16f, 0.74f } ) drum( metal, Brass, 0.0f, 0.5f, z, 0.56f, 0.06f );
        pipe( enamel, White, { { 0.3f, 0.2f, 0.6f }, { 0.75f, 0.07f, 0.8f }, { 0.8f, 0.07f, 0.3f } }, 0.06f );
        glow( 0.8f, 0.1f, 0.3f, { 0.06f, 0.05f, 0.05f }, Cable );
        block( 0.1f, 0.45f, 0.7f );
    }
    else if ( name == "s2_barrier" )
    {
        for ( float x : { -0.7f, 0.7f } )
        {
            box( metal, Night, place( x, 0.04f, 0.45f ), 0.08f, 0.04f, 0.34f );
            pipe( metal, Brass, { { x, 0.0f, 0.45f }, { x, 0.95f, 0.45f } }, 0.045f );
        }
        for ( int i = 0; i < 7; ++i )
            box( enamel, i % 2 ? Night : Signal, place( -0.66f + i * 0.22f, 0.8f, 0.45f ), 0.11f, 0.12f, 0.04f );
        rod( metal, Cream, 0.0f, 0.4f, 0.45f, 0.035f, 1.4f, 8 );
        glow( 0.72f, 1.04f, 0.45f, { 0.07f, 0.07f, 0.07f }, Alarm );
        block( 0.0f, 0.45f, 0.65f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

/**
 * @file LevelInspect.cpp
 * @brief   What the rooms of the testing office are known by (sets/inspect.txt): the port windows that throw their
 *          colours on the floor, the machines that wait on benches with their numbers, the glass chamber with one chair
 *          and one terminal, the observation desk, the archive of questions on its rollers, the switch-off lever, the
 *          server's cooling, the calibration bench, Malin's own chamber and the wall of notebooks; in the last hall the
 *          great chamber.
 * @details Built with a piece's frame (LevelPieces.h). The glass is its frames and a few bright edges: one sees through
 *          it from the camera above.
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::inspect( const std::string &name, unsigned v )
{
    using namespace sund;
    const Vector4 Lamp = { 3.6f, 3.9f, 4.2f, 0.0f }, Ice = { 0.6f, 2.2f, 3.8f, 0.0f }, Go = { 0.4f, 3.4f, 1.1f, 0.0f },
                  Stop = { 4.8f, 0.45f, 0.2f, 0.0f }, Amb = { 4.2f, 2.6f, 0.7f, 0.0f },
                  Edge = { 0.55f, 0.9f, 1.15f, 0.0f };
    const Color   Pale = { 196, 202, 206, 255 }, Grey = { 116, 126, 136, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A pane of glass between two points: thin steel posts and rails, a bright line along its top and foot.
    auto pane = [&]( float x0, float z0, float x1, float z1, float high )
    {
        const float len = hypotf( x1 - x0, z1 - z0 ), spin = atan2f( -( z1 - z0 ), x1 - x0 );
        const int   n = std::max( 1, (int)( len / 1.1f + 0.5f ) );
        for ( int i = 0; i <= n; ++i )
        {
            const float t = (float)i / n;
            box( metal, Steel, place( x0 + ( x1 - x0 ) * t, high * 0.5f, z0 + ( z1 - z0 ) * t, spin ), 0.028f,
                 high * 0.5f, 0.028f );
        }
        const Matrix mid = place( ( x0 + x1 ) * 0.5f, 0.0f, ( z0 + z1 ) * 0.5f, spin );
        box( metal, Steel, by( mid, 0.0f, high, 0.0f ), len * 0.5f, 0.028f, 0.035f );
        box( metal, Steel, by( mid, 0.0f, 0.06f, 0.0f ), len * 0.5f, 0.06f, 0.045f );
        const Vector3 half = { fabsf( cosf( spin ) ) * len * 0.5f + 0.006f, 0.006f,
                               fabsf( sinf( spin ) ) * len * 0.5f + 0.006f };
        glow( ( x0 + x1 ) * 0.5f, high + 0.035f, ( z0 + z1 ) * 0.5f, half, Edge );
        glow( ( x0 + x1 ) * 0.5f, 0.13f, ( z0 + z1 ) * 0.5f, half, Vector4Scale( Edge, 0.5f ) );
        // Two slanted glints on it.
        for ( float t : { 0.22f, 0.3f } )
            pipe( enamel, White,
                  { { x0 + ( x1 - x0 ) * t, high * 0.45f, z0 + ( z1 - z0 ) * t },
                    { x0 + ( x1 - x0 ) * ( t + 0.12f ), high * 0.85f, z0 + ( z1 - z0 ) * ( t + 0.12f ) } },
                  0.006f );
    };
    // The office's one chair: a plain shell on a steel foot, looking towards -z when spin is 0.
    auto chair = [&]( float x, float z, float spin, Color k )
    {
        const Matrix m = place( x, 0.0f, z, spin );
        cyl( metal, Steel, x, 0.0f, z, 0.26f, 0.03f, 18 );
        cyl( metal, Steel, x, 0.0f, z, 0.05f, 0.45f, 10 );
        soft( enamel, k, by( m, 0.0f, 0.49f, 0.0f ), 0.27f, 0.045f, 0.26f, 0.03f );
        soft( enamel, k, by( m, 0.0f, 0.86f, 0.26f ), 0.27f, 0.33f, 0.04f, 0.035f );
    };
    // A machine waiting to be tested, with its tag: a ball drone, a box walker, an arm, a little hauler.
    auto device = [&]( int what, float x, float y, float z )
    {
        switch ( what % 4 )
        {
        case 0:
            ball( enamel, Pale, x, y + 0.2f, z, { 0.2f, 0.19f, 0.2f }, 0.0f, 12 );
            arc( metal, Dark, x, y + 0.2f, z, 0.24f, 0.0f, 2.0f * PI, 0.028f );
            glow( x, y + 0.23f, z + 0.2f, { 0.035f, 0.02f, 0.01f }, Ice );
            break;
        case 1:
            soft( enamel, Signal, place( x, y + 0.2f, z ), 0.18f, 0.14f, 0.15f, 0.05f );
            for ( float s : { -0.2f, 0.2f } ) box( metal, Dark, place( x + s, y + 0.09f, z ), 0.03f, 0.09f, 0.14f );
            cyl( metal, Steel, x, y + 0.34f, z, 0.015f, 0.14f, 6 );
            ball( metal, Black, x, y + 0.5f, z, { 0.04f, 0.04f, 0.04f } );
            break;
        case 2:
            cyl( metal, Iron, x, y, z, 0.11f, 0.08f, 14 );
            pipe( enamel, Jade, { { x, y + 0.06f, z }, { x - 0.08f, y + 0.42f, z }, { x + 0.2f, y + 0.5f, z + 0.05f } },
                  0.045f );
            for ( float s : { -0.05f, 0.05f } )
                pipe( metal, Steel, { { x + 0.2f, y + 0.5f, z + 0.05f }, { x + 0.3f, y + 0.46f + s, z + 0.08f } },
                      0.014f );
            break;
        default:
            soft( enamel, Blue, place( x, y + 0.14f, z ), 0.24f, 0.09f, 0.17f, 0.04f );
            for ( float s : { -0.16f, 0.16f } )
                for ( float d : { -0.17f, 0.17f } )
                    drum( metal, Black, x + s, y + 0.07f, z + d, 0.07f, 0.04f, 0.0f, 12 );
            glow( x + 0.16f, y + 0.16f, z + 0.175f, { 0.02f, 0.02f, 0.006f }, Go );
        }
        pipe( cloth, Cream, { { x + 0.12f, y + 0.2f, z + 0.14f }, { x + 0.2f, y + 0.04f, z + 0.26f } }, 0.006f );
        box( enamel, Cream, place( x + 0.21f, y - 0.02f, z + 0.27f, 0.0f ), 0.07f, 0.055f, 0.005f );
    };

    // The guide line on the deck: from where one comes in to where one is served.
    auto guide = [&]( float x, float z0, float z1, Color k )
    {
        box( enamel, k, place( x, 0.006f, ( z0 + z1 ) * 0.5f ), 0.09f, 0.005f, ( z1 - z0 ) * 0.5f );
        for ( float z = z0 + 0.6f; z < z1; z += 1.1f )
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, k, place( x + s * 0.17f, 0.007f, z, s * 0.8f ), 0.04f, 0.005f, 0.2f );
    };

    m_painted = true;
    const Mark from = mark();
    if ( name == "ps_windows" )
    {
        // The port windows: seven tall lancets of coloured glass in a stone-grey frame, their light lying on the floor.
        static const Vector4 hue[] = { { 3.2f, 0.4f, 0.35f, 0.0f }, { 3.0f, 2.0f, 0.3f, 0.0f },
                                       { 0.4f, 2.6f, 0.9f, 0.0f },  { 0.35f, 1.2f, 3.6f, 0.0f },
                                       { 2.0f, 0.5f, 3.0f, 0.0f },  { 0.3f, 2.4f, 2.6f, 0.0f },
                                       { 3.2f, 1.1f, 0.3f, 0.0f } };
        soft( enamel, Grey, place( 0.0f, 0.3f, 0.25f ), 5.3f, 0.3f, 0.25f, 0.05f );
        for ( int i = 0; i <= 7; ++i )
            soft( enamel, Pale, place( -5.11f + i * 1.46f, 1.95f, 0.14f ), 0.13f, 1.4f, 0.14f, 0.05f );
        for ( int i = 0; i < 7; ++i )
        {
            const float   x = -4.38f + i * 1.46f;
            const Vector4 k = hue[( i + (int)v ) % 7];
            box( metal, Black, place( x, 1.95f, 0.04f ), 0.6f, 1.36f, 0.04f );
            // The panes: a field of small ones about the port's figure.
            for ( int r = 0; r < 6; ++r )
                for ( int c = 0; c < 3; ++c )
                {
                    if ( r >= 1 && r <= 4 && c == 1 ) continue;
                    const unsigned q = i * 20 + r * 3 + c;
                    glow( x - 0.36f + c * 0.36f, 0.83f + r * 0.44f, 0.09f, { 0.16f, 0.2f, 0.008f },
                          Vector4Scale( hue[( i + ( rnd( q ) > 0.7f ? 3 : 0 ) + (int)v ) % 7],
                                        0.25f + 0.35f * rnd( q + 40 ) ) );
                }
            portFlag( i * 2, x, 2.34f, 0.09f, 0.18f, 0.3f );
            portFlag( i * 2 + 1, x, 1.58f, 0.09f, 0.18f, 0.3f );
            hoop( enamel, Pale, x, 3.0f, 0.12f, 0.6f, 0.0f, PI, 0.09f );
            // What falls through it onto the floor.
            for ( int s = 0; s < 3; ++s )
                glow( x + 0.14f * s, 0.008f + 0.001f * i, 1.0f + 0.5f * s, { 0.42f - 0.05f * s, 0.003f, 0.2f },
                      Vector4Scale( k, 0.3f - 0.07f * s ) );
        }
        const char *colour[] = { "red", "amber", "green", "cold", "violet", "teal", "fire" };
        for ( int i = 0; i < 7; ++i ) light( -4.38f + i * 1.46f, 1.6f, 1.5f, colour[( i + v ) % 7], 2.0f, 3.2f );
        guide( 0.0f, 0.7f, 7.0f, Color{ 40, 130, 220, 255 } );
        show( "ps_motto", place( 0.0f, 0.32f, 0.505f ), 0.0f, 2.4f, 0.2f, 0.004f, false );
        for ( int i = 0; i < 12; ++i ) block( -4.8f + i * 0.87f, 0.25f, 0.45f );
    }
    else if ( name == "ps_waiting" )
    {
        // The queue for machines: shelves of them on the benches, each tagged, the number board over the bay.
        for ( int row = 0; row < 2; ++row )
        {
            const float z = -0.8f + row * 1.7f;
            for ( float x : { -3.6f, -1.2f, 1.2f, 3.6f } )
                box( metal, Steel, place( x, 0.24f, z ), 0.06f, 0.24f, 0.3f );
            soft( enamel, Pale, place( 0.0f, 0.52f, z ), 3.85f, 0.045f, 0.38f, 0.02f );
            box( enamel, row ? Jade : Blue, place( 0.0f, 0.52f, z + 0.385f ), 3.85f, 0.045f, 0.004f );
            for ( int i = 0; i < 10; ++i )
                if ( rnd( row * 20 + i + v ) < 0.84f )
                    device( i + row * 2 + (int)( rnd( i * 7 + row ) * 3.0f ), -3.35f + i * 0.74f, 0.57f, z - 0.05f );
            for ( int i = 0; i < 9; ++i ) block( -3.4f + i * 0.85f, z, 0.45f );
        }
        guide( 0.0f, 1.3f, 5.5f, Signal );
        for ( float x : { -3.95f, 3.95f } ) cyl( metal, Steel, x, 0.0f, -0.8f, 0.05f, 2.6f, 10 );
        rod( metal, Steel, 0.0f, 2.6f, -0.8f, 0.04f, 7.9f, 10 );
        soft( enamel, Night, place( 0.0f, 2.3f, -0.8f ), 1.3f, 0.42f, 0.09f, 0.03f );
        show( "ps_number", place( 0.0f, 2.3f, -0.8f ), 0.0f, 1.2f, 0.34f, 0.095f, false );
        light( -2.0f, 2.4f, 0.6f, "white", 3.4f, 4.4f );
        light( 2.0f, 2.4f, 0.6f, "white", 3.4f, 4.4f );
    }
    else if ( name == "ps_intake" )
    {
        // The intake: the long counter behind its glass, stamp and number roll, the trolley with a machine on it.
        soft( enamel, Pale, place( -0.5f, 0.55f, 1.1f ), 2.9f, 0.55f, 0.4f, 0.05f );
        box( enamel, Blue, place( -0.5f, 0.85f, 1.505f ), 2.9f, 0.05f, 0.004f );
        soft( metal, Steel, place( -0.5f, 1.13f, 1.1f ), 2.96f, 0.03f, 0.46f, 0.015f );
        pane( -3.3f, 1.0f, -1.1f, 1.0f, 2.2f );
        pane( 0.1f, 1.0f, 2.3f, 1.0f, 2.2f );
        const Matrix s = place( 0.9f, 1.4f, 0.85f, 0.0f, -0.15f );
        soft( enamel, Night, s, 0.34f, 0.24f, 0.04f, 0.02f );
        show( "b1", s, 0.0f, 0.3f, 0.2f, 0.046f, false );
        cyl( metal, Brass, -0.45f, 1.16f, 1.25f, 0.07f, 0.05f, 12 );
        cyl( metal, Black, -0.45f, 1.21f, 1.25f, 0.035f, 0.12f, 8 );
        drum( enamel, Signal, -0.05f, 1.28f, 1.3f, 0.13f, 0.1f, 0.0f, 20 );
        box( enamel, Cream, place( -0.05f, 1.17f, 1.55f, 0.0f, 0.5f ), 0.07f, 0.004f, 0.18f );
        box( enamel, Night, place( -0.5f, 2.5f, 1.0f ), 0.6f, 0.2f, 0.05f );
        glow( -0.72f, 2.5f, 1.06f, { 0.08f, 0.08f, 0.008f }, Go );
        glow( -0.28f, 2.5f, 1.06f, { 0.08f, 0.08f, 0.008f }, Stop );
        guide( -0.5f, 1.6f, 6.5f, Color{ 40, 130, 220, 255 } );
        // The trolley.
        soft( metal, Steel, place( 3.3f, 0.45f, 1.8f ), 0.5f, 0.03f, 0.4f, 0.015f );
        for ( float x : { 2.9f, 3.7f } )
            for ( float z : { 1.5f, 2.1f } )
            {
                box( metal, Steel, place( x, 0.25f, z ), 0.02f, 0.2f, 0.02f );
                drum( metal, Black, x, 0.08f, z, 0.08f, 0.05f, 0.0f, 12 );
            }
        device( 1 + (int)( v % 3 ), 3.3f, 0.48f, 1.75f );
        for ( int i = 0; i < 4; ++i ) device( i, -2.6f + i * 0.5f, 0.0f, 0.3f );
        light( -0.5f, 2.6f, 1.9f, "white", 3.8f, 4.4f );
        for ( int i = 0; i < 7; ++i ) block( -3.0f + i * 0.85f, 1.1f, 0.5f );
        block( 3.3f, 1.8f, 0.5f );
    }
    else if ( name == "ps_chamber" || name == "ps_malin" )
    {
        // A chamber of glass: one chair for the examiner, one terminal for the machine, one lamp. Malin's own has her
        // green lamp, a blanket on the chair, her notes, and the count on the floor.
        const bool mine = name == "ps_malin";
        box( enamel, mine ? JadeDark : Grey, place( 0.0f, 0.02f, 0.0f ), 2.3f, 0.02f, 1.9f );
        box( enamel, White, place( 0.0f, 0.045f, 0.0f ), 2.0f, 0.006f, 1.6f );
        pane( -2.25f, -1.85f, 2.25f, -1.85f, 2.3f );
        pane( -2.25f, -1.85f, -2.25f, 1.85f, 2.3f );
        pane( 2.25f, -1.85f, 2.25f, 1.85f, 2.3f );
        pane( -2.25f, 1.85f, -0.75f, 1.85f, 2.3f );
        pane( 0.75f, 1.85f, 2.25f, 1.85f, 2.3f );
        // The terminal on its column, facing the chair.
        cyl( metal, Steel, -0.9f, 0.05f, -0.1f, 0.24f, 0.05f, 18 );
        cyl( metal, Steel, -0.9f, 0.05f, -0.1f, 0.07f, 0.95f, 12 );
        const Matrix term = place( -0.9f, 1.28f, -0.1f, 0.9f, -0.18f );
        soft( enamel, Night, term, 0.42f, 0.32f, 0.07f, 0.04f );
        show( mine ? "ps_dark" : "ps_question", term, 0.0f, 0.36f, 0.26f, 0.076f, false );
        chair( 0.8f, 0.05f, PI * 0.5f, mine ? Wine : Pale );
        column( 0.0f, 3.1f, 0.0f, 0.22f, 0.03f, Lamp );
        hoop( metal, Steel, 0.0f, 3.05f, 0.0f, 0.34f, 0.0f, PI, 0.02f );
        light( 0.0f, 2.5f, 0.0f, "white", mine ? 3.0f : 5.0f, 4.4f );
        if ( mine )
        {
            soft( cloth, Canvas, place( 0.95f, 0.62f, 0.05f, 0.3f ), 0.2f, 0.08f, 0.3f, 0.07f );
            cyl( metal, Brass, 0.3f, 0.05f, -1.2f, 0.16f, 0.04f, 14 );
            pipe( metal, Brass, { { 0.3f, 0.06f, -1.2f }, { 0.3f, 0.9f, -1.2f }, { 0.0f, 1.05f, -0.9f } }, 0.02f );
            ball( enamel, Jade, -0.02f, 1.03f, -0.88f, { 0.17f, 0.1f, 0.17f } );
            light( 0.0f, 0.9f, -0.8f, "green", 2.6f, 3.0f );
            for ( int i = 0; i < 31; ++i )
                box( enamel, Night,
                     place( -1.8f + ( i % 16 ) * 0.11f + ( i % 16 / 5 ) * 0.06f, 0.056f, 0.95f + ( i / 16 ) * 0.3f ),
                     0.012f, 0.002f, 0.1f );
            for ( int i = 0; i < 6; ++i )
                box( enamel, i % 2 ? Wine : JadeDark, place( 1.5f, 0.08f + i * 0.055f, -1.2f, 0.3f * rnd( i ) ), 0.2f,
                     0.025f, 0.27f );
        }
        else
        {
            cyl( enamel, White, 1.55f, 0.05f, 0.9f, 0.06f, 0.12f, 12 );
            glow( 0.0f, 0.056f, 0.9f, { 0.6f, 0.003f, 0.03f }, v % 2 ? Go : Amb );
        }
        for ( float x = -2.0f; x <= 2.0f; x += 0.8f )
            block( x, -1.85f, 0.35f ), block( x * 0.5f + ( x < 0 ? -1.2f : 1.2f ), 1.85f, 0.3f );
        for ( float z = -1.2f; z <= 1.2f; z += 0.8f ) block( -2.25f, z, 0.35f ), block( 2.25f, z, 0.35f );
        block( -0.9f, -0.1f, 0.3f );
        block( 0.8f, 0.05f, 0.35f );
    }
    else if ( name == "ps_observer" )
    {
        // The observation desk: a curved bank of screens on a step, the recorder's spools turning, two chairs.
        box( enamel, Grey, place( 0.0f, 0.07f, 1.0f ), 3.0f, 0.07f, 1.0f );
        for ( int i = -2; i <= 2; ++i )
        {
            const float x = i * 1.08f, z = 0.5f + 0.09f * i * i, spin = -i * 0.17f;
            soft( enamel, Pale, place( x, 0.55f, z, spin ), 0.52f, 0.42f, 0.28f, 0.04f );
            soft( metal, Steel, place( x, 1.0f, z, spin ), 0.55f, 0.025f, 0.34f, 0.012f );
            const Matrix m = place( x, 1.45f, z - 0.2f, spin, -0.12f );
            soft( enamel, Night, m, 0.48f, 0.34f, 0.045f, 0.02f );
            if ( i == 0 )
                show( "ps_question", m, 0.0f, 0.43f, 0.29f, 0.05f, false );
            else
                show( board( (unsigned)( i + 2 ) + v ), m, 0.0f, 0.43f, 0.27f, 0.05f, false );
            for ( int k = 0; k < 4; ++k )
                glow( x - 0.2f + k * 0.13f, 1.03f, z + 0.18f, { 0.03f, 0.008f, 0.03f },
                      rnd( i * 4 + k + 30 ) > 0.6f ? Amb : Go );
            block( x, z, 0.5f );
        }
        for ( float x : { -3.15f, 3.15f } )
        {
            soft( enamel, Night, place( x, 1.0f, 0.8f ), 0.36f, 1.0f, 0.3f, 0.04f );
            for ( float y : { 1.6f, 1.05f } )
            {
                drum( metal, Steel, x, y, 1.12f, 0.24f, 0.05f, 0.0f, 24 );
                drum( metal, Black, x, y, 1.15f, 0.17f, 0.02f, 0.0f, 24 );
                for ( int k = 0; k < 3; ++k )
                    box( metal, Steel, by( place( x, y, 1.175f ), 0.0f, 0.0f, 0.0f, k * PI / 3.0f ), 0.17f, 0.016f,
                         0.004f );
            }
            block( x, 0.8f, 0.4f );
        }
        chair( -0.9f, 1.6f, 0.0f, Blue );
        chair( 1.0f, 1.7f, 0.2f, Blue );
        light( 0.0f, 2.2f, 1.6f, "cold", 3.4f, 4.4f );
    }
    else if ( name == "ps_archive" )
    {
        // Two hundred years of questions: card racks on rails, one pulled out, a wheel on each end.
        for ( float z : { 0.25f, 1.9f } ) rod( metal, Iron, 0.0f, 0.03f, z, 0.03f, 8.0f, 8 );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -3.2f + i * 1.6f, z = i == (int)( v % 5 ) ? 1.55f : 0.75f;
            soft( enamel, i % 2 ? Pale : Grey, place( x, 1.2f, z ), 0.68f, 1.15f, 0.45f, 0.05f );
            box( metal, Steel, place( x, 0.1f, z ), 0.7f, 0.07f, 0.48f );
            for ( int k = 0; k < 6; ++k )
                for ( int n = 0; n < 4; ++n )
                {
                    const float cx = x - 0.45f + n * 0.3f, cy = 0.4f + k * 0.31f;
                    box( enamel, White, place( cx, cy, z + 0.456f ), 0.13f, 0.12f, 0.006f );
                    box( metal, Dark, place( cx, cy - 0.05f, z + 0.47f ), 0.05f, 0.014f, 0.008f );
                    if ( rnd( i * 30 + k * 4 + n ) > 0.8f )
                        box( enamel, Signal, place( cx, cy + 0.05f, z + 0.466f ), 0.06f, 0.025f, 0.003f );
                }
            // The drawers' tops: cards seen from above.
            for ( int n = 0; n < 12; ++n )
                box( enamel, n % 5 == 0 ? Signal : Cream, place( x - 0.55f + n * 0.1f, 2.4f + 0.02f * rnd( i + n ), z ),
                     0.012f, 0.06f, 0.36f );
            wheel( Blue, x, 1.25f, z + 0.62f, 0.2f );
            block( x, z, 0.72f );
        }
        light( -2.0f, 2.8f, 2.2f, "white", 2.8f, 4.2f );
        light( 2.0f, 2.8f, 2.2f, "white", 2.8f, 4.2f );
    }
    else if ( name == "ps_lever" )
    {
        // Switching off: the great lever in its quadrant on a striped dais, the busbars, one breaker per chamber.
        cyl( enamel, Grey, 0.0f, 0.0f, 1.7f, 1.5f, 0.14f, 40 );
        for ( int i = 0; i < 24; ++i )
        {
            const float a = i * PI / 12.0f;
            box( enamel, i % 2 ? Signal : Black, place( 1.38f * cosf( a ), 0.148f, 1.7f + 1.38f * sinf( a ), -a ), 0.1f,
                 0.006f, 0.17f );
        }
        soft( enamel, Night, place( 0.0f, 0.42f, 1.7f ), 0.6f, 0.28f, 0.4f, 0.08f );
        for ( float s : { -0.22f, 0.22f } )
        {
            hoop( metal, Steel, s, 0.7f, 1.7f, 0.62f, 0.15f, PI - 0.15f, 0.04f );
            pipe( metal, Iron, { { s, 0.7f, 1.7f }, { s * 1.6f, 1.85f, 2.1f } }, 0.07f );
        }
        rod( enamel, Crimson, 0.0f, 1.88f, 2.11f, 0.1f, 0.95f, 14 );
        const Color board_k = Pale;
        soft( enamel, board_k, place( 0.0f, 1.5f, 0.14f ), 3.4f, 1.5f, 0.12f, 0.04f );
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -2.87f + i * 0.82f;
            const bool  off = rnd( i + v ) > 0.3f;
            soft( enamel, Night, place( x, 1.6f, 0.3f ), 0.28f, 0.5f, 0.06f, 0.02f );
            pipe( metal, Black, { { x, 1.6f, 0.36f }, { x, 1.6f + ( off ? -0.3f : 0.3f ), 0.62f } }, 0.035f );
            ball( enamel, Crimson, x, 1.6f + ( off ? -0.32f : 0.32f ), 0.65f, { 0.07f, 0.07f, 0.07f } );
            glow( x, 2.3f, 0.29f, { 0.07f, 0.05f, 0.008f }, off ? Stop : Go );
            box( enamel, Cream, place( x, 0.9f, 0.27f ), 0.17f, 0.07f, 0.006f );
        }
        for ( float y : { 2.55f, 2.72f, 2.89f } )
            pipe( metal, Copper, { { -3.3f, y, 0.32f }, { 3.3f, y, 0.32f } }, 0.045f );
        light( 0.0f, 2.8f, 2.0f, "white", 3.8f, 4.2f );
        light( 0.0f, 0.7f, 2.8f, "red", 2.2f, 3.0f );
        for ( int i = 0; i < 8; ++i ) block( -3.0f + i * 0.86f, 0.25f, 0.45f );
        block( 0.0f, 1.7f, 0.75f );
    }
    else if ( name == "ps_cooling" )
    {
        // The server's cooling: a bank of cabinets behind frosted coils, great pipes, mist on the deck.
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -3.25f + i * 1.3f;
            soft( enamel, Night, place( x, 1.2f, 0.45f ), 0.55f, 1.2f, 0.4f, 0.04f );
            for ( int k = 0; k < 9; ++k )
            {
                box( metal, Iron, place( x, 0.3f + k * 0.23f, 0.86f ), 0.46f, 0.07f, 0.012f );
                if ( rnd( i * 9 + k ) > 0.45f )
                    glow( x - 0.3f + 0.5f * rnd( i + k * 7 ), 0.3f + k * 0.23f, 0.88f, { 0.05f, 0.018f, 0.006f },
                          rnd( k + i * 3 ) > 0.85f ? Amb : Ice );
            }
            cyl( metal, Black, x, 2.4f, 0.45f, 0.36f, 0.05f, 20 );
            for ( int k = 0; k < 4; ++k )
                box( metal, Steel, place( x, 2.47f, 0.45f, k * PI / 4.0f ), 0.34f, 0.012f, 0.05f );
            block( x, 0.45f, 0.65f );
        }
        for ( float y : { 0.35f, 0.75f } )
            pipe( metal, y < 0.5f ? Blue : White,
                  { { -4.2f, y, 1.25f }, { 3.7f, y, 1.25f }, { 4.0f, y, 0.9f }, { 4.0f, 2.7f, 0.5f } }, 0.13f );
        for ( float x : { -2.6f, 0.0f, 2.6f } )
        {
            wheel( Blue, x, 0.75f, 1.5f, 0.2f );
            gauge( x + 0.6f, 1.05f, 1.3f, 0.13f, rnd( (unsigned)( x + 5.0f ) ) - 0.5f );
        }
        for ( int i = 0; i < 14; ++i )
            ball( enamel, White, -3.6f + i * 0.55f, 0.02f, 1.6f + 0.35f * rnd( i ),
                  { 0.3f + 0.2f * rnd( i + 9 ), 0.015f, 0.2f }, 0.4f, 6 );
        light( -2.0f, 1.6f, 1.8f, "cold", 3.6f, 4.2f );
        light( 2.0f, 1.6f, 1.8f, "teal", 3.0f, 4.2f );
    }
    else if ( name == "ps_calibration" )
    {
        // The calibration bench: a granite slab, the reference weights, a machine in its cradle under the measuring arm.
        soft( enamel, Grey, place( 0.0f, 0.82f, 0.75f ), 2.4f, 0.09f, 0.6f, 0.02f );
        for ( float x : { -2.1f, 0.0f, 2.1f } )
            soft( enamel, Pale, place( x, 0.37f, 0.75f ), 0.16f, 0.37f, 0.45f, 0.03f );
        for ( int i = 0; i < 6; ++i )
        {
            const float r = 0.06f + 0.022f * i, x = -2.15f + i * 0.22f + i * i * 0.012f;
            cyl( metal, Brass, x, 0.91f, 0.55f, r, r * 2.2f, 14 );
            ball( metal, Brass, x, 0.91f + r * 2.45f, 0.55f, { r * 0.35f, r * 0.35f, r * 0.35f } );
        }
        ball( enamel, Pale, 0.45f, 1.22f, 0.75f, { 0.3f, 0.27f, 0.3f }, 0.0f, 14 );
        for ( float s : { -0.34f, 0.34f } ) box( metal, Steel, place( 0.45f + s, 1.05f, 0.75f ), 0.035f, 0.15f, 0.2f );
        glow( 0.45f, 1.25f, 1.05f, { 0.06f, 0.03f, 0.01f }, Amb );
        pipe( metal, Steel,
              { { 1.8f, 0.9f, 0.35f }, { 1.8f, 1.9f, 0.35f }, { 0.8f, 1.95f, 0.7f }, { 0.48f, 1.62f, 0.75f } },
              0.045f );
        for ( float x : { -0.6f, 1.45f } ) gauge( x, 1.15f, 1.3f, 0.16f, x * 0.4f );
        soft( enamel, Night, place( 2.0f, 1.2f, 0.75f, -0.3f ), 0.3f, 0.24f, 0.05f, 0.02f );
        show( "b3", place( 2.0f, 1.2f, 0.75f, -0.3f ), 0.0f, 0.26f, 0.2f, 0.056f, false );
        box( enamel, White, place( 0.0f, 1.95f, 0.04f ), 2.2f, 0.45f, 0.03f );
        for ( int i = 0; i < 40; ++i )
            box( metal, Black, place( -2.0f + i * 0.1f, 1.72f + ( i % 5 ? 0.0f : 0.05f ), 0.08f ), 0.006f,
                 i % 5 ? 0.06f : 0.11f, 0.004f );
        light( 0.0f, 2.3f, 1.5f, "white", 4.0f, 4.0f );
        for ( float x : { -1.7f, -0.6f, 0.6f, 1.7f } ) block( x, 0.75f, 0.65f );
    }
    else if ( name == "ps_notebooks" )
    {
        // Malin's wall: notebooks by the dozen on steel shelves, pages pinned above with threads between them, the desk.
        box( enamel, Grey, place( 0.0f, 1.6f, 0.04f ), 3.7f, 1.6f, 0.04f );
        for ( int k = 0; k < 3; ++k )
        {
            const float y = 0.2f + k * 0.45f;
            box( metal, Steel, place( 0.0f, y, 0.3f ), 3.65f, 0.018f, 0.24f );
            float x = -3.55f;
            for ( int i = 0; x < 3.5f; ++i )
            {
                const unsigned q = k * 80 + i;
                const float    w = 0.022f + 0.022f * rnd( q );
                const float    s = rnd( q + 5 );
                if ( rnd( q + 9 ) < 0.9f )
                    soft( enamel,
                          s < 0.4f    ? JadeDark
                          : s < 0.65f ? Wine
                          : s < 0.85f ? Night
                                      : Canvas,
                          place( x, y + 0.18f, 0.32f ), w, 0.16f - 0.02f * rnd( q + 3 ), 0.17f, 0.008f );
                x += 2.0f * w + 0.008f;
            }
        }
        std::vector<Vector3> thread;
        for ( int i = 0; i < 16; ++i )
        {
            const float x = -3.3f + ( i % 8 ) * 0.93f + 0.25f * rnd( i ),
                        y = 1.8f + ( i / 8 ) * 0.7f + 0.2f * rnd( i + 20 );
            box( enamel, i % 7 == 3 ? Signal : White,
                 by( place( x, y, 0.1f ), 0.0f, 0.0f, 0.0f, 0.3f * ( rnd( i + 40 ) - 0.5f ) ), 0.24f, 0.3f, 0.006f );
            for ( int l = 0; l < 4; ++l )
                box( enamel, Night, place( x, y + 0.14f - l * 0.09f, 0.118f ), 0.17f, 0.008f, 0.002f );
            ball( metal, Crimson, x, y + 0.26f, 0.13f, { 0.03f, 0.03f, 0.02f } );
            if ( i % 3 == 0 ) thread.push_back( { x, y + 0.26f, 0.14f } );
        }
        pipe( cloth, Crimson, thread, 0.007f );
        soft( enamel, Pale, place( -1.4f, 0.74f, 1.3f ), 0.9f, 0.035f, 0.42f, 0.02f );
        for ( float x : { -2.2f, -0.6f } ) box( metal, Steel, place( x, 0.36f, 1.3f ), 0.035f, 0.36f, 0.35f );
        show( "ps_page", place( -1.5f, 0.78f, 1.3f, 0.1f ), 0.0f, 0.34f, 0.24f, 0.006f, true );
        cyl( enamel, Wine, -0.8f, 0.78f, 1.15f, 0.055f, 0.11f, 10 );
        chair( -1.3f, 1.9f, 0.15f, Wine );
        light( -1.4f, 1.7f, 1.6f, "soft", 3.2f, 3.6f );
        light( 1.8f, 2.6f, 1.4f, "white", 2.6f, 3.8f );
        for ( int i = 0; i < 8; ++i ) block( -3.2f + i * 0.9f, 0.3f, 0.45f );
        block( -1.4f, 1.3f, 0.6f );
    }
    else if ( name == "ps_great" )
    {
        // The great chamber: a glass hall within the hall, the examiners' high bench in it, the terminal for whatever
        // is tested, the windows of the ports behind.
        box( enamel, Grey, place( 0.0f, 0.03f, 1.6f ), 5.8f, 0.03f, 1.6f );
        pane( -5.8f, 0.15f, -5.8f, 3.1f, 2.6f );
        pane( 5.8f, 0.15f, 5.8f, 3.1f, 2.6f );
        pane( -5.8f, 3.1f, -1.6f, 3.1f, 1.4f );
        pane( 1.6f, 3.1f, 5.8f, 3.1f, 1.4f );
        soft( enamel, Pale, place( 0.0f, 0.65f, 1.0f ), 3.3f, 0.65f, 0.35f, 0.05f );
        soft( metal, Steel, place( 0.0f, 1.34f, 1.0f ), 3.38f, 0.035f, 0.42f, 0.02f );
        for ( int i = -1; i <= 1; ++i )
        {
            chair( i * 1.9f, 0.45f, PI, i ? Blue : Wine );
            box( enamel, Cream, place( i * 1.9f, 1.38f, 1.0f ), 0.2f, 0.005f, 0.26f );
        }
        cyl( metal, Steel, 0.0f, 0.06f, 2.6f, 0.12f, 1.0f, 14 );
        const Matrix term = place( 0.0f, 1.35f, 2.6f, PI, -0.3f );
        soft( enamel, Night, term, 0.5f, 0.36f, 0.08f, 0.04f );
        show( "ps_question", place( 0.0f, 1.62f, 2.6f, 0.0f, -0.3f ), 0.0f, 0.4f, 0.26f, 0.09f, false );
        for ( int i = 0; i < 7; ++i ) portFlag( i * 2 + 1, -4.8f + i * 1.6f, 2.4f, 0.1f, 0.45f, 0.62f );
        for ( int i = 0; i < 7; ++i )
            glow( -4.8f + i * 1.6f, 0.07f, 2.4f, { 0.5f, 0.003f, 0.4f },
                  Vector4Scale( i % 3 == 0   ? Stop
                                : i % 3 == 1 ? Ice
                                             : Go,
                                0.12f ) );
        for ( float x : { -3.6f, 0.0f, 3.6f } ) light( x, 2.9f, 2.2f, "white", 3.8f, 5.0f );
        for ( int i = 0; i < 9; ++i ) block( -3.2f + i * 0.8f, 1.0f, 0.5f );
        for ( float z : { 0.6f, 1.6f, 2.6f } ) block( -5.8f, z, 0.45f ), block( 5.8f, z, 0.45f );
        block( 0.0f, 2.6f, 0.3f );
    }
    else if ( name == "ps_tagshelf" )
    {
        // Sealed cases of things taken in, a tag on each.
        for ( float x : { -0.9f, 0.9f } ) box( metal, Steel, place( x, 0.85f, 0.35f ), 0.025f, 0.85f, 0.28f );
        for ( int k = 0; k < 3; ++k )
        {
            box( metal, Steel, place( 0.0f, 0.2f + k * 0.6f, 0.35f ), 0.92f, 0.016f, 0.29f );
            for ( int i = 0; i < 4; ++i )
            {
                if ( rnd( k * 4 + i + v ) > 0.8f ) continue;
                const float x = -0.66f + i * 0.44f;
                soft( enamel, i % 2 ? Pale : Blue, place( x, 0.42f + k * 0.6f, 0.35f ), 0.18f, 0.2f, 0.22f, 0.03f );
                box( enamel, Crimson, place( x, 0.5f + k * 0.6f, 0.575f ), 0.18f, 0.02f, 0.003f );
                box( enamel, Cream, place( x, 0.36f + k * 0.6f, 0.578f ), 0.07f, 0.05f, 0.003f );
            }
        }
        block( 0.0f, 0.35f, 0.6f );
    }
    else if ( name == "ps_bollards" )
    {
        // Posts with a tape between them: wait here until called.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.85f + i * 0.85f;
            cyl( metal, Steel, x, 0.0f, 0.45f, 0.17f, 0.04f, 16 );
            cyl( metal, Steel, x, 0.0f, 0.45f, 0.035f, 0.95f, 10 );
            cyl( enamel, Blue, x, 0.95f, 0.45f, 0.06f, 0.07f, 12 );
            block( x, 0.45f, 0.15f );
        }
        box( enamel, Blue, place( 0.0f, 0.93f, 0.45f ), 0.85f, 0.03f, 0.008f );
    }
    else if ( name == "ps_coolant" )
    {
        // Coolant bottles strapped in their rack.
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -0.72f + i * 0.36f;
            cyl( metal, i % 2 ? Blue : White, x, 0.0f, 0.35f, 0.15f, 1.15f, 16 );
            ball( metal, i % 2 ? Blue : White, x, 1.15f, 0.35f, { 0.15f, 0.1f, 0.15f } );
            cyl( metal, Brass, x, 1.22f, 0.35f, 0.04f, 0.14f, 8 );
        }
        box( metal, Iron, place( 0.0f, 0.75f, 0.52f ), 0.95f, 0.04f, 0.015f );
        block( -0.45f, 0.35f, 0.45f );
        block( 0.45f, 0.35f, 0.45f );
    }
    else
        return false;
    if ( name == "ps_chamber" ) grow( from, 1.35f );
    if ( name == "ps_malin" ) grow( from, 1.35f );
    return true;
}

}   // namespace spaceopera

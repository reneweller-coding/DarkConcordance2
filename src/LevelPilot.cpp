/**
 * @file LevelPilot.cpp
 * @brief   What the rooms of Sund's traffic tower are known by (sets/pilot.txt): the lift that stuck between two floors,
 *          the cable cellar, the rack towers and the empty rack of LOTSE with one seat before it, the spider's nest of
 *          lines in the shaft, the heat exchanger, the strip board, the great harbour picture, a table of light with its
 *          jammed lanes in the ring of the controllers' desks; at the end the gallery of windows under the radar.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::pilot( const std::string &name, unsigned v )
{
    using namespace sund;
    const Vector4 Amb = { 4.4f, 2.6f, 0.7f, 0.0f }, Lamp = { 3.2f, 3.4f, 3.6f, 0.0f }, Ice = { 0.6f, 2.4f, 3.4f, 0.0f },
                  Go = { 0.4f, 3.4f, 1.1f, 0.0f }, Stop = { 4.8f, 0.45f, 0.2f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &grate = m_kit.m_grate;

    // Yellow and black on the floor: keep your feet off.
    auto stripes = [&]( float x, float z, float half, float wide )
    {
        const int n = std::max( 2, (int)( half * 4.0f ) );
        for ( int i = 0; i < n; ++i )
            box( enamel, i % 2 ? Signal : Rubber, place( x - half + ( i + 0.5f ) * 2.0f * half / n, 0.006f, z ),
                 half / n, 0.006f, wide );
    };
    // A rivet's row along x.
    auto rivets = [&]( float x, float y, float z, float half, int n )
    {
        for ( int i = 0; i < n; ++i )
            drum( metal, Brass, x - half + i * 2.0f * half / std::max( 1, n - 1 ), y, z, 0.028f, 0.02f, 0.0f, 8 );
    };

    m_painted = true;
    const Mark from = mark();
    if ( name == "lt_lift" )
    {
        // The shaft with its cabin stuck half a floor up, tilted on its ropes; beside it the second shaft, its doors shut.
        box( metal, Black, place( 0.0f, 0.006f, 0.55f ), 1.55f, 0.006f, 0.55f );
        box( enamel, Night, place( 0.0f, 1.75f, 0.06f ), 1.62f, 1.75f, 0.06f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Jade, place( s * 1.72f, 1.8f, 0.6f ), 0.14f, 1.8f, 0.55f, 0.04f );
            for ( int i = 0; i < 7; ++i )
                drum( metal, Brass, s * 1.72f, 0.3f + i * 0.5f, 1.17f, 0.04f, 0.03f, 0.0f, 8 );
            box( metal, Iron, place( s * 1.5f, 1.8f, 0.4f ), 0.04f, 1.8f, 0.06f );   // the guide rails
        }
        soft( enamel, Jade, place( 0.0f, 3.55f, 0.6f ), 1.86f, 0.16f, 0.6f, 0.04f );
        stripes( 0.0f, 1.24f, 1.55f, 0.09f );
        glow( 0.0f, 0.16f, 0.16f, { 1.3f, 0.04f, 0.02f }, Stop );   // the pit below the cabin
        // The cabin: floor, ribbed walls, cream inside, brass bars in front, half a floor up and leaning.
        const Matrix cab = by( place( 0.06f, 1.62f, 0.62f ), 0.0f, 0.0f, 0.0f, 0.055f );
        soft( enamel, Wine, by( cab, 0.0f, -0.82f, 0.0f ), 1.36f, 0.09f, 0.54f, 0.03f );
        box( enamel, Cream, by( cab, 0.0f, 0.06f, -0.46f ), 1.3f, 0.82f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Wine, by( cab, s * 1.3f, 0.06f, 0.0f ), 0.07f, 0.86f, 0.52f, 0.03f );
            box( enamel, Brass, by( cab, s * 1.3f, 0.06f, 0.53f ), 0.035f, 0.86f, 0.015f );
        }
        soft( enamel, Wine, by( cab, 0.0f, 0.96f, 0.0f ), 1.38f, 0.09f, 0.56f, 0.04f );
        for ( int i = 0; i <= 10; ++i )
        {
            if ( i == 6 || i == 7 ) continue;   // two bars bent out: someone climbed
            box( metal, Brass, by( cab, -1.2f + i * 0.24f, 0.05f, 0.52f ), 0.018f, 0.82f, 0.018f );
        }
        box( metal, Brass, by( cab, 0.0f, 0.12f, 0.53f ), 1.26f, 0.022f, 0.022f );
        for ( float x : { 0.24f, 0.48f } )
            pipe( metal, Brass, { { x, 0.8f, 1.15f }, { x + 0.18f, 1.5f, 1.3f }, { x + 0.06f, 2.3f, 1.13f } }, 0.018f );
        glow( -0.2f, 2.44f, 0.75f, { 0.55f, 0.02f, 0.14f }, Lamp );
        box( enamel, Canvas, by( cab, -0.6f, -0.62f, 0.1f, 0.3f ), 0.22f, 0.12f, 0.14f );   // a bag left in it
        // The ropes and their wheel, the counterweight in its lane.
        for ( float x : { -0.5f, 0.5f } )
        {
            pipe( metal, Black, { { x, 2.6f, 0.55f }, { x * 0.8f, 3.45f, 0.55f } }, 0.022f );
            hoop( metal, Steel, x * 0.8f, 3.45f, 0.8f, 0.3f, 0.0f, 2.0f * PI, 0.05f );
            hoop( metal, Dark, x * 0.8f, 3.45f, 0.82f, 0.08f, 0.0f, 2.0f * PI, 0.04f );
        }
        for ( int i = 0; i < 6; ++i )
            soft( enamel, i % 2 ? Slate : Night, place( 2.25f, 0.55f + i * 0.2f, 0.35f ), 0.28f, 0.09f, 0.18f, 0.02f );
        for ( float s : { -1.0f, 1.0f } )
            box( metal, Iron, place( 2.25f + s * 0.34f, 1.7f, 0.3f ), 0.03f, 1.7f, 0.05f );
        pipe( metal, Black, { { 2.25f, 1.75f, 0.35f }, { 2.25f, 3.4f, 0.35f }, { 0.9f, 3.55f, 0.6f } }, 0.018f );
        // The second shaft: two steel leaves with a wine stripe, the floor dial over them, dark.
        soft( enamel, JadeDark, place( -2.85f, 1.45f, 0.14f ), 1.0f, 1.45f, 0.14f, 0.04f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Slate, place( -2.85f + s * 0.38f, 1.2f, 0.3f ), 0.36f, 1.15f, 0.035f, 0.02f );
            box( enamel, Wine, place( -2.85f + s * 0.38f, 1.0f, 0.345f ), 0.36f, 0.09f, 0.006f );
            box( metal, Brass, place( -2.85f + s * 0.08f, 1.2f, 0.36f ), 0.02f, 0.18f, 0.012f );
        }
        hoop( metal, Brass, -2.85f, 2.55f, 0.3f, 0.3f, 0.0f, PI, 0.03f );
        for ( int i = 0; i < 5; ++i )
            glow( -2.85f + 0.3f * cosf( 0.3f + i * 0.63f ), 2.55f + 0.3f * sinf( 0.3f + i * 0.63f ), 0.32f,
                  { 0.03f, 0.03f, 0.008f }, i == 3 ? Stop : Vector4{ 0.3f, 0.22f, 0.1f, 0.0f } );
        // The call post: a board with the stuck floor, a red knob, a telephone off its hook.
        cyl( metal, Iron, 2.95f, 0.0f, 1.0f, 0.06f, 1.0f, 10 );
        soft( enamel, Cream, place( 2.95f, 1.3f, 1.0f ), 0.3f, 0.34f, 0.08f, 0.04f );
        show( "lt_floors", place( 2.95f, 1.4f, 1.0f ), 0.0f, 0.22f, 0.17f, 0.085f, false );
        ball( enamel, Crimson, 2.83f, 1.08f, 1.1f, { 0.06f, 0.06f, 0.04f } );
        pipe( metal, Black, { { 3.12f, 1.2f, 1.08f }, { 3.22f, 0.6f, 1.25f }, { 3.05f, 0.08f, 1.45f } }, 0.014f );
        soft( enamel, Black, place( 3.05f, 0.07f, 1.5f, 0.7f ), 0.14f, 0.04f, 0.05f, 0.025f );
        light( 0.0f, 2.3f, 1.5f, "white", 4.6f, 4.8f, 0.55f );
        light( 0.0f, 0.5f, 1.3f, "red", 2.6f, 3.2f );
        light( 2.9f, 2.2f, 1.6f, "soft", 2.4f, 3.6f );
        for ( float x : { -2.85f, -1.0f, 0.0f, 1.0f, 2.25f } ) block( x, 0.5f, 0.62f );
        block( 2.95f, 1.0f, 0.25f );
    }
    else if ( name == "lt_winch" )
    {
        // The lift's winch: a great drum of rope between two cheeks, its toothed wheel, the brake lever thrown.
        box( metal, Dark, place( 0.0f, 0.08f, 0.8f ), 2.2f, 0.08f, 0.7f );
        rod( metal, Iron, -0.3f, 0.9f, 0.8f, 0.55f, 1.9f, 24 );
        for ( int i = 0; i < 14; ++i ) rod( metal, Black, -1.1f + i * 0.12f, 0.9f, 0.8f, 0.6f, 0.07f, 24 );
        for ( float x : { -1.35f, 0.75f } )
        {
            rod( enamel, Wine, x, 0.9f, 0.8f, 0.76f, 0.1f, 28 );
            soft( enamel, Jade, place( x + ( x < 0.0f ? -0.14f : 0.14f ), 0.55f, 0.8f ), 0.07f, 0.55f, 0.55f, 0.04f );
        }
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f;
            box( metal, Brass, place( 1.08f, 0.9f + 0.74f * sinf( a ), 0.8f + 0.74f * cosf( a ), 0.0f, -a ), 0.06f,
                 0.06f, 0.09f );
        }
        rod( metal, Brass, 1.08f, 0.9f, 0.8f, 0.68f, 0.08f, 28 );
        soft( enamel, Jade, place( 1.75f, 0.65f, 0.7f ), 0.4f, 0.55f, 0.45f, 0.08f );   // the motor, ribbed
        for ( int i = 0; i < 6; ++i ) box( metal, Dark, place( 1.75f, 0.24f + i * 0.17f, 0.7f ), 0.43f, 0.025f, 0.48f );
        pipe( metal, Steel, { { -1.7f, 0.1f, 1.2f }, { -1.95f, 1.35f, 1.45f } }, 0.035f );
        ball( enamel, Crimson, -1.95f, 1.38f, 1.46f, { 0.09f, 0.09f, 0.09f } );
        pipe( metal, Black, { { -0.3f, 1.5f, 0.8f }, { -0.4f, 2.6f, 0.2f }, { -0.4f, 3.3f, 0.05f } }, 0.03f );
        for ( int i = 0; i < 3; ++i ) gauge( 1.45f + i * 0.34f, 1.75f, 0.12f, 0.14f, i * 0.5f - 0.6f, i == 2 );
        glow( 1.75f, 1.24f, 1.17f, { 0.05f, 0.03f, 0.008f }, Stop );
        stripes( 0.0f, 1.65f, 2.2f, 0.1f );
        light( -0.4f, 2.4f, 1.6f, "soft", 3.2f, 4.2f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.8f, 0.75f );
    }
    else if ( name == "lt_cables" )
    {
        // The cable cellar: three trays of lines along the wall, two great reels, the splice cabinet standing open.
        const Color line[] = { Rubber, Wine, Jade, Signal, Blue, Rubber };
        for ( int t = 0; t < 3; ++t )
        {
            const float y = 1.05f + t * 0.65f;
            box( grate, Steel, place( -0.7f, y, 0.3f ), 3.3f, 0.02f, 0.28f );
            box( metal, Brass, place( -0.7f, y + 0.04f, 0.58f ), 3.3f, 0.05f, 0.015f );
            for ( int i = 0; i < 4; ++i )
            {
                const float z = 0.1f + i * 0.13f, sag = i == 3 && t == 1 ? -0.5f : 0.0f;
                pipe( enamel, line[( t * 2 + i ) % 6],
                      { { -4.0f, y + 0.08f, z },
                        { -1.6f, y + 0.1f + 0.03f * i, z },
                        { -0.4f, y + 0.08f + sag, z + 0.2f },
                        { 1.2f, y + 0.09f, z },
                        { 2.6f, y + 0.08f, z } },
                      0.055f - 0.006f * i );
            }
        }
        for ( int i = 0; i < 5; ++i ) box( metal, Iron, place( -3.9f + i * 1.6f, 1.35f, 0.05f ), 0.06f, 1.35f, 0.05f );
        for ( int k = 0; k < 2; ++k )
        {
            const float x = -2.7f + k * 2.6f, z = 1.5f + k * 0.25f, r = k ? 0.6f : 0.75f;
            for ( float s : { -0.34f, 0.34f } )
            {
                rod( enamel, k ? Wine : Jade, x + s, r, z, r, 0.09f, 24 );
                rod( metal, Brass, x + s * 1.18f, r, z, 0.14f, 0.05f, 12 );
            }
            rod( enamel, k ? Signal : Rubber, x, r, z, r * 0.72f, 0.56f, 20 );
            pipe(
                enamel, k ? Signal : Rubber,
                { { x + 0.1f, r * 0.3f, z + r * 0.66f }, { x + 0.5f, 0.05f, z + 1.0f }, { x + 1.4f, 0.05f, z + 0.6f } },
                0.05f );
            block( x, z, 0.65f );
        }
        // The cabinet: its door open, rows of patch points, a few pulled.
        soft( enamel, Cream, place( 3.35f, 1.15f, 0.3f ), 0.62f, 1.15f, 0.28f, 0.05f );
        box( metal, Night, place( 3.35f, 1.2f, 0.585f ), 0.52f, 0.95f, 0.01f );
        for ( int r = 0; r < 8; ++r )
            for ( int c = 0; c < 6; ++c )
                glow( 2.98f + c * 0.15f, 0.45f + r * 0.21f, 0.6f, { 0.022f, 0.022f, 0.006f },
                      rnd( r * 6 + c ) > 0.82f ? Stop : ( rnd( r * 6 + c + 80 ) > 0.5f ? Go : Amb ) );
        soft( enamel, Cream, place( 4.25f, 1.15f, 0.8f, -1.15f ), 0.6f, 1.1f, 0.03f, 0.02f );
        for ( int i = 0; i < 4; ++i )
            pipe( enamel, line[i + 1],
                  { { 3.1f + i * 0.16f, 1.6f - i * 0.2f, 0.62f },
                    { 3.0f + i * 0.25f, 0.7f, 1.0f },
                    { 3.3f + i * 0.1f, 0.04f, 0.9f + i * 0.2f } },
                  0.022f );
        stripes( -0.6f, 2.55f, 3.6f, 0.08f );
        light( -2.0f, 2.8f, 1.6f, "cold", 3.0f, 4.6f );
        light( 3.2f, 1.6f, 1.5f, "green", 2.4f, 3.4f );
        for ( float x : { -3.4f, -2.0f, -0.6f, 0.8f, 2.2f, 3.35f } ) block( x, 0.3f, 0.5f );
    }
    else if ( name == "lt_racktowers" )
    {
        // The data rooms: three round towers of racks, drum on drum, their slits lit; a grating walk about the middle one.
        for ( int t = 0; t < 3; ++t )
        {
            const float x = -2.8f + t * 2.8f, z = t == 1 ? -0.45f : 0.35f, r = t == 1 ? 0.98f : 0.82f;
            const int   floors = t == 1 ? 6 : 5;
            cyl( metal, Dark, x, 0.0f, z, r + 0.16f, 0.14f, 32 );
            arc( metal, Brass, x, 0.15f, z, r + 0.16f, 0.0f, 2.0f * PI, 0.025f );
            for ( int f = 0; f < floors; ++f )
            {
                const float y = 0.14f + f * 0.46f;
                cyl( enamel, f % 2 ? Jade : JadeDark, x, y, z, r, 0.36f, 32 );
                cyl( metal, Black, x, y + 0.36f, z, r * 0.9f, 0.1f, 32 );
                for ( int i = 0; i < 18; ++i )
                {
                    const float a = i * PI / 9.0f + f * 0.11f;
                    if ( rnd( t * 200 + f * 20 + i ) < 0.35f ) continue;
                    glow( x + ( r + 0.006f ) * cosf( a ), y + 0.2f, z + ( r + 0.006f ) * sinf( a ),
                          { 0.035f, 0.1f, 0.035f },
                          rnd( t * 200 + f * 20 + i + 7 ) > 0.93f ? Amb : Vector4{ 0.35f, 1.5f, 2.2f, 0.0f } );
                }
            }
            const float top = 0.14f + floors * 0.46f;
            lathe( enamel, Brass, x, top, z,
                   { { r + 0.04f, 0.0f }, { r * 0.8f, 0.14f }, { 0.22f, 0.22f }, { 0.0f, 0.24f } }, 32 );
            column( x, top + 0.3f, z, 0.1f, 0.06f, Ice );
            for ( float a : { 0.5f, 2.64f, 4.2f } )
                pipe( metal, Black,
                      { { x + r * cosf( a ), top - 0.1f, z + r * sinf( a ) }, { x + r * cosf( a ), 3.4f, z - 0.8f } },
                      0.05f );
            light( x, 1.6f, z + r + 0.7f, "cold", 2.6f, 3.6f );
            block( x, z, r + 0.12f );
        }
        // The ladder on the middle one.
        for ( float s : { -0.24f, 0.24f } ) pipe( metal, Signal, { { s, 0.0f, 1.0f }, { s, 2.9f, 0.6f } }, 0.028f );
        for ( int i = 1; i < 9; ++i ) rod( metal, Signal, 0.0f, i * 0.32f, 1.0f - i * 0.044f, 0.018f, 0.48f, 8 );
        for ( float x : { -1.4f, 1.4f } )
            for ( int i = 0; i < 2; ++i )
                pipe( enamel, i ? Wine : Rubber,
                      { { x - 0.6f, 0.06f, 0.4f + i * 0.2f },
                        { x, 0.05f, 0.9f + i * 0.25f },
                        { x + 0.6f, 0.06f, 0.3f + i * 0.2f } },
                      0.05f );
    }
    else if ( name == "lt_emptyrack" )
    {
        // LOTSE's place: nine tall frames in a horseshoe, every slot empty, the lines hanging loose; one seat before it.
        cyl( enamel, Rubber, 0.0f, 0.0f, 1.25f, 1.75f, 0.012f, 48 );
        arc( metal, Brass, 0.0f, 0.02f, 1.25f, 1.75f, 0.0f, 2.0f * PI, 0.03f );
        std::vector<Vector3> crown;
        for ( int i = 0; i < 9; ++i )
        {
            const float  a = PI * ( 0.04f + 0.92f * i / 8.0f ), x = 3.3f * cosf( a ), z = 2.1f - 1.8f * sinf( a );
            const float  spin = atan2f( -x, 2.1f - z + 0.9f );
            const Matrix m = place( x, 0.0f, z, spin );
            soft( enamel, JadeDark, by( m, 0.0f, 0.08f, 0.0f ), 0.46f, 0.08f, 0.3f, 0.03f );
            for ( float s : { -1.0f, 1.0f } )
                soft( enamel, Jade, by( m, s * 0.4f, 1.3f, 0.0f ), 0.05f, 1.2f, 0.24f, 0.02f );
            box( metal, Black, by( m, 0.0f, 1.3f, -0.2f ), 0.36f, 1.2f, 0.03f );
            for ( int k = 0; k < 7; ++k )
            {
                const float y = 0.34f + k * 0.34f;
                box( metal, Iron, by( m, 0.0f, y - 0.13f, 0.02f ), 0.35f, 0.018f, 0.2f );
                box( metal, Steel, by( m, -0.3f, y, 0.2f ), 0.02f, 0.11f, 0.012f );
                box( metal, Steel, by( m, 0.3f, y, 0.2f ), 0.02f, 0.11f, 0.012f );
                box( enamel, Cream, by( m, 0.0f, y - 0.13f, 0.23f ), 0.09f, 0.028f, 0.006f );   // its number
            }
            soft( enamel, Brass, by( m, 0.0f, 2.56f, 0.0f ), 0.46f, 0.07f, 0.28f, 0.03f );
            glow( x + 0.26f * sinf( spin ), 2.56f, z + 0.26f * cosf( spin ), { 0.05f, 0.025f, 0.05f },
                  i == 4 ? Amb : Stop );
            // A cut line: out of the crown, down to the floor, its plug dead or still sparking.
            const float fx = x * 0.72f + 0.3f * ( rnd( i ) - 0.5f ), fz = z + 0.5f + 0.4f * rnd( i + 9 );
            pipe( enamel, i % 3 == 0 ? Wine : Rubber,
                  { { x, 2.6f, z }, { x * 0.9f, 1.2f, z + 0.34f }, { fx, 0.05f, fz } }, 0.04f );
            box( metal, Brass, place( fx, 0.06f, fz, rnd( i + 20 ) * 3.0f ), 0.09f, 0.05f, 0.05f );
            if ( i == 2 || i == 7 ) glow( fx, 0.12f, fz, { 0.035f, 0.035f, 0.035f }, Ice );
            crown.push_back( { x, 2.72f, z } );
            block( x, z, 0.42f );
        }
        pipe( metal, Brass, crown, 0.07f );
        // The one seat: a pillar, wine cushions, a small desk with its terminal before it, a single white light on it.
        const float sz = 1.75f;
        cyl( metal, Dark, 0.0f, 0.0f, sz, 0.42f, 0.07f, 24 );
        cyl( metal, Brass, 0.0f, 0.07f, sz, 0.09f, 0.4f, 12 );
        soft( cloth, Wine, place( 0.0f, 0.55f, sz ), 0.36f, 0.09f, 0.34f, 0.07f );
        soft( cloth, Wine, place( 0.0f, 1.04f, sz + 0.34f, 0.0f, 0.14f ), 0.34f, 0.44f, 0.08f, 0.07f );
        soft( enamel, Cream, place( 0.0f, 1.58f, sz + 0.41f ), 0.2f, 0.1f, 0.07f, 0.05f );
        for ( float s : { -1.0f, 1.0f } )
            soft( enamel, Jade, place( s * 0.44f, 0.74f, sz + 0.02f ), 0.06f, 0.04f, 0.3f, 0.025f );
        cyl( metal, Iron, 0.0f, 0.0f, sz - 0.85f, 0.07f, 0.78f, 10 );
        const Matrix desk = place( 0.0f, 0.86f, sz - 0.85f, 0.0f, 0.45f );
        soft( enamel, Cream, desk, 0.55f, 0.04f, 0.3f, 0.025f );
        show( "lt_lotse", desk, 0.0f, 0.38f, 0.2f, 0.046f, true );
        cyl( enamel, White, 0.68f, 0.0f, sz - 0.3f, 0.07f, 0.1f, 12 );   // a cup on the floor, cold
        column( 0.0f, 3.25f, sz, 0.18f, 0.03f, Lamp );
        light( 0.0f, 2.7f, sz, "white", 7.0f, 4.2f );
        light( 0.0f, 1.4f, 0.4f, "cold", 2.6f, 4.0f );
        for ( float s : { -1.0f, 1.0f } ) light( s * 3.0f, 2.2f, 2.0f, "red", 1.2f, 3.0f );
        block( 0.0f, sz, 0.45f );
        block( 0.0f, sz - 0.85f, 0.4f );
    }
    else if ( name == "lt_nest" || name == "lt_nest_one" )   // (_one: not enlarged, for a tight room)
    {
        // Over the open cable shaft: lines drawn from the rim and from four posts into one knot, a maintenance spider in it.
        cyl( metal, Black, 0.0f, 0.0f, 0.0f, 1.7f, 0.008f, 48 );
        for ( int i = -5; i <= 5; ++i )
        {
            const float x = i * 0.3f, half = sqrtf( std::max( 0.0f, 2.8f - x * x ) );
            box( grate, Iron, place( x, 0.04f, 0.0f ), 0.025f, 0.015f, half );
        }
        arc( enamel, Signal, 0.0f, 0.12f, 0.0f, 1.78f, 0.0f, 2.0f * PI, 0.09f );
        for ( int i = 0; i < 6; ++i )
            glow( 0.8f * cosf( i * 1.047f ), 0.022f, 0.8f * sinf( i * 1.047f ), { 0.16f, 0.006f, 0.16f }, Ice );
        const Vector3 knot = { 0.0f, 1.65f, 0.0f };
        const Color   line[] = { Rubber, Jade, Wine, Rubber, Signal, Blue };
        for ( int i = 0; i < 22; ++i )
        {
            const float a = i * 2.0f * PI / 22.0f, r = 1.7f + ( i % 3 ) * 0.45f;
            const float x = r * cosf( a ), z = r * sinf( a ) * 0.82f;
            pipe( enamel, line[i % 6],
                  { { x, 0.08f, z },
                    { x * 0.55f, 0.45f + 0.5f * rnd( i ), z * 0.55f },
                    { knot.x + 0.25f * cosf( a + 1.0f ), knot.y + 0.3f * ( rnd( i + 30 ) - 0.5f ),
                      knot.z + 0.25f * sinf( a + 1.0f ) } },
                  0.026f + 0.014f * ( i % 2 ) );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const float x = i % 2 ? 2.6f : -2.6f, z = i / 2 ? 1.6f : -1.6f;
            cyl( metal, Iron, x, 0.0f, z, 0.09f, 3.0f, 10 );
            cyl( enamel, Cream, x, 2.7f, z, 0.14f, 0.16f, 12 );
            for ( float h : { 2.75f, 2.2f } )
                pipe( enamel, line[( i + (int)h ) % 6], { { x, h, z }, { x * 0.5f, h - 0.75f, z * 0.5f }, knot },
                      0.022f );
            block( x, z, 0.14f );
        }
        for ( int i = 0; i < 40; ++i )   // the knot itself
        {
            const float a = i * 2.4f, h = -0.3f + 0.6f * rnd( 100 + i ), r = 0.38f * ( 0.4f + rnd( 140 + i ) );
            box( enamel, line[i % 6], by( place( r * cosf( a ), knot.y + h, r * sinf( a ), a ), 0, 0, 0, i * 0.7f ),
                 0.2f, 0.035f, 0.035f );
        }
        // The spider on top: a dome, eight jointed legs, one lamp eye.
        ball( enamel, Cream, 0.1f, 2.18f, 0.1f, { 0.34f, 0.2f, 0.4f }, 0.0f, 12 );
        ball( enamel, Signal, 0.1f, 2.2f, 0.45f, { 0.19f, 0.14f, 0.17f }, 0.0f, 10 );
        glow( 0.1f, 2.2f, 0.63f, { 0.055f, 0.04f, 0.02f }, Stop );
        for ( int i = 0; i < 8; ++i )
        {
            const float s = i < 4 ? -1.0f : 1.0f, z = -0.45f + ( i % 4 ) * 0.33f;
            pipe( metal, Dark,
                  { { 0.1f + s * 0.25f, 2.14f, z * 0.6f },
                    { 0.1f + s * 0.8f, 2.45f, z * 1.4f },
                    { 0.1f + s * 1.05f, 1.55f, z * 1.9f } },
                  0.035f );
        }
        light( 0.0f, 0.5f, 0.0f, "cold", 3.4f, 3.8f );
        light( 0.0f, 2.9f, 1.2f, "soft", 2.4f, 4.0f );
        block( 0.0f, 0.0f, 1.75f );
    }
    else if ( name == "lt_splice" )
    {
        // Where lines are joined: a long bench, a fan of fibres in their clamps, the splicing box, coils on pegs above.
        soft( enamel, Jade, place( 0.0f, 0.84f, 0.55f ), 1.9f, 0.05f, 0.5f, 0.03f );
        for ( float x : { -1.75f, 1.75f } ) box( metal, Iron, place( x, 0.4f, 0.55f ), 0.06f, 0.4f, 0.4f );
        box( enamel, Cream, place( 0.0f, 1.8f, 0.04f ), 1.9f, 0.75f, 0.04f );
        const Color fibre[] = { Crimson, Signal, Jade, Blue, White, Wine };
        for ( int i = 0; i < 12; ++i )
        {
            pipe(
                enamel, fibre[i % 6],
                { { -1.75f, 0.93f, 0.55f }, { -1.1f, 0.91f, 0.22f + i * 0.06f }, { -0.25f, 0.92f, 0.22f + i * 0.06f } },
                0.012f );
            box( metal, Brass, place( -0.22f, 0.93f, 0.22f + i * 0.06f ), 0.05f, 0.022f, 0.022f );
        }
        soft( enamel, Cream, place( 0.55f, 1.06f, 0.5f ), 0.36f, 0.16f, 0.26f, 0.06f );
        show( "b3", place( 0.55f, 1.09f, 0.5f ), 0.0f, 0.2f, 0.1f, 0.265f, false );
        pipe( metal, Steel, { { 1.5f, 0.88f, 0.3f }, { 1.5f, 1.55f, 0.3f }, { 1.0f, 1.5f, 0.65f } }, 0.025f );
        hoop( metal, Brass, 1.0f, 1.45f, 0.72f, 0.17f, 0.0f, 2.0f * PI, 0.03f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.45f + i * 0.95f;
            box( metal, Iron, place( x, 2.3f, 0.12f ), 0.03f, 0.03f, 0.09f );
            for ( int k = 0; k < 3; ++k )
                hoop( enamel, fibre[( i + 1 ) % 6], x, 2.0f, 0.11f + k * 0.035f, 0.3f - k * 0.025f, 0.0f, 2.0f * PI,
                      0.022f );
        }
        light( 0.3f, 1.9f, 1.2f, "white", 3.0f, 3.4f );
        for ( float x : { -1.2f, 0.0f, 1.2f } ) block( x, 0.55f, 0.65f );
    }
    else if ( name == "lt_exchanger" || name == "lt_exchanger_one" )
    {
        // The heat exchanger: two blocks of fins, the red and the blue main over them, two fans in their rings on top.
        // (Where a room is narrow: one block of the two, its mains drawn in.)
        const bool  one = name != "lt_exchanger";
        const float s2 = one ? 0.45f : 1.0f;
        for ( int k = 0; k < ( one ? 1 : 2 ); ++k )
        {
            const float x = one ? 0.0f : k ? 2.0f : -2.0f;
            box( metal, Dark, place( x, 0.14f, 0.0f ), 1.55f, 0.14f, 1.05f );
            for ( int i = 0; i < 17; ++i )
                box( metal, i % 2 ? Steel : Iron, place( x - 1.36f + i * 0.17f, 0.98f, 0.0f ), 0.025f, 0.7f, 0.9f );
            for ( float s : { -1.0f, 1.0f } )
            {
                soft( enamel, k ? Blue : Wine, place( x, 0.98f + s * 0.76f, 0.0f ), 1.5f, 0.09f, 1.0f, 0.04f );
                rivets( x, 0.98f + s * 0.76f, 1.01f, 1.35f, 9 );
            }
            cyl( metal, Black, x, 1.84f, 0.0f, 0.8f, 0.06f, 28 );
            arc( enamel, Cream, x, 2.02f, 0.0f, 0.82f, 0.0f, 2.0f * PI, 0.06f );
            for ( int i = 0; i < 5; ++i )
                box( metal, Brass, by( place( x, 1.95f, 0.0f, i * 1.2566f + k * 0.4f ), 0.4f, 0.0f, 0.0f, 0.25f ),
                     0.34f, 0.012f, 0.13f );
            cyl( metal, Dark, x, 1.88f, 0.0f, 0.13f, 0.18f, 12 );
            for ( float z : { -0.6f, 0.0f, 0.6f } ) block( x + 0.7f, z, 0.62f ), block( x - 0.7f, z, 0.62f );
        }
        pipe( enamel, Crimson,
              { { -3.8f * s2, 0.5f, -0.9f },
                { -3.8f * s2, 2.5f, -0.9f },
                { -2.0f * s2, 2.6f, -0.8f },
                { 0.0f * s2, 2.6f, -0.8f },
                { 0.0f * s2, 1.0f, -0.4f },
                { -0.45f * s2, 1.0f, -0.3f } },
              0.16f );
        pipe( enamel, Blue,
              { { 3.8f * s2, 0.5f, -0.9f },
                { 3.8f * s2, 2.2f, -0.9f },
                { 2.0f * s2, 2.3f, -1.0f },
                { 0.4f * s2, 2.2f, -1.0f },
                { 0.3f * s2, 0.6f, 0.3f },
                { 0.45f * s2, 0.6f, 0.4f } },
              0.16f );
        for ( int i = 0; i < 3; ++i ) gauge( -0.3f + i * 0.3f, 1.6f, -0.2f, 0.13f, -0.5f + i * 0.6f, i == 0 );
        wheel( Crimson, 0.0f, 1.0f, 0.35f, 0.28f );
        box( metal, Black, place( 0.0f, 0.02f, 1.3f ), 3.6f * s2, 0.02f, 0.18f );
        glow( 0.0f, 0.045f, 1.3f, { 3.5f * s2, 0.006f, 0.1f }, { 0.12f, 0.9f, 0.8f, 0.0f } );
        for ( int i = 0; i < 12; ++i )
            box( grate, Steel, place( ( -3.3f + i * 0.6f ) * s2, 0.07f, 1.3f ), 0.1f, 0.012f, 0.2f );
        light( -2.0f, 2.6f, 1.6f, "fire", 2.2f, 4.2f );
        light( 2.0f, 2.6f, 1.6f, "cold", 2.8f, 4.2f );
        light( 0.0f, 0.4f, 1.8f, "teal", 1.8f, 3.0f );
    }
    else if ( name == "lt_antenna" )
    {
        // The drive of the tower's antenna: a toothed ring lying on rollers, the mast stub, a dish on its yoke.
        cyl( metal, Dark, -0.6f, 0.0f, 1.3f, 1.25f, 0.18f, 36 );
        cyl( enamel, Jade, -0.6f, 0.18f, 1.3f, 1.05f, 0.24f, 36 );
        for ( int i = 0; i < 36; ++i )
        {
            const float a = i * PI / 18.0f;
            box( metal, Brass, place( -0.6f + 1.12f * cosf( a ), 0.32f, 1.3f + 1.12f * sinf( a ), -a ), 0.08f, 0.08f,
                 0.05f );
        }
        cyl( enamel, Cream, -0.6f, 0.42f, 1.3f, 0.3f, 1.5f, 16 );
        for ( float s : { -1.0f, 1.0f } )
            pipe( enamel, Wine,
                  { { -0.6f, 1.8f, 1.3f }, { -0.6f + s * 0.75f, 2.0f, 1.3f }, { -0.6f + s * 0.75f, 2.45f, 1.45f } },
                  0.07f );
        const Matrix dish = place( -0.6f, 2.35f, 1.45f, 0.0f, 0.7f );
        metal.m_color = tone( metal, White );
        metal.lathe( MatrixMultiply( MatrixRotateX( PI * 0.5f ), dish ),
                     { { 0.0f, -0.1f }, { 0.3f, -0.07f }, { 0.55f, 0.02f }, { 0.72f, 0.14f } }, 28 );
        hoop( metal, Brass, -0.6f, 2.45f, 1.55f, 0.72f, 0.0f, 2.0f * PI, 0.035f );
        ball( metal, Black, -0.6f, 2.45f, 1.9f, { 0.09f, 0.09f, 0.09f } );
        soft( enamel, Jade, place( 1.3f, 0.45f, 0.9f ), 0.45f, 0.45f, 0.4f, 0.08f );
        rod( metal, Iron, 0.65f, 0.34f, 1.15f, 0.17f, 0.8f, 14 );
        for ( int i = 0; i < 4; ++i ) box( metal, Dark, place( 1.3f, 0.2f + i * 0.18f, 0.9f ), 0.48f, 0.022f, 0.43f );
        soft( enamel, Cream, place( 2.15f, 0.9f, 0.3f ), 0.36f, 0.9f, 0.24f, 0.04f );
        for ( int i = 0; i < 3; ++i ) gauge( 2.15f, 0.7f + i * 0.36f, 0.56f, 0.13f, -0.6f + i * 0.5f );
        glow( -0.6f, 2.95f, 1.45f, { 0.07f, 0.07f, 0.07f }, Stop );
        stripes( 0.0f, 2.75f, 2.3f, 0.09f );
        light( -0.6f, 2.8f, 2.4f, "red", 2.4f, 4.0f, 0.4f );
        light( 1.4f, 1.9f, 1.8f, "cold", 2.4f, 3.6f );
        block( -0.6f, 1.3f, 1.3f );
        block( 1.4f, 0.8f, 0.6f );
    }
    else if ( name == "lt_coolbath" )
    {
        // Core racks in their cold bath behind glass, a hoist on its rail lifting one out, dripping.
        soft( enamel, Cream, place( 0.0f, 0.4f, 0.7f ), 2.3f, 0.4f, 0.65f, 0.06f );
        glow( 0.0f, 0.805f, 0.7f, { 2.15f, 0.004f, 0.52f }, { 0.12f, 0.8f, 1.3f, 0.0f } );
        for ( int i = 0; i < 7; ++i )
            if ( i != 4 )
            {
                soft( enamel, JadeDark, place( -1.8f + i * 0.6f, 0.92f, 0.7f ), 0.19f, 0.12f, 0.42f, 0.03f );
                box( metal, Brass, place( -1.8f + i * 0.6f, 1.06f, 0.7f ), 0.12f, 0.025f, 0.03f );
            }
        for ( float x : { -2.3f, 2.3f } )
        {
            box( metal, Iron, place( x, 1.6f, 0.1f ), 0.07f, 1.6f, 0.07f );
            box( metal, Brass, place( x, 0.82f, 0.7f ), 0.04f, 0.03f, 0.68f );
        }
        box( enamel, Signal, place( 0.0f, 3.1f, 0.5f ), 2.4f, 0.09f, 0.1f );
        pipe( metal, Black, { { 0.6f, 3.0f, 0.55f }, { 0.6f, 2.35f, 0.7f } }, 0.03f );
        soft( enamel, JadeDark, place( 0.6f, 1.85f, 0.7f ), 0.19f, 0.48f, 0.42f, 0.03f );
        for ( int k = 0; k < 6; ++k )
            glow( 0.6f, 1.5f + k * 0.14f, 1.125f, { 0.12f, 0.02f, 0.006f }, k % 3 ? Ice : Amb );
        for ( float x : { -1.0f, 1.4f } )
            pipe( metal, Steel, { { x, 0.3f, 1.36f }, { x, 0.2f, 1.6f }, { x + 0.8f, 0.1f, 1.6f } }, 0.07f );
        light( 0.0f, 1.5f, 1.5f, "teal", 3.4f, 4.0f );
        light( -1.6f, 2.6f, 1.4f, "cold", 2.0f, 3.4f );
        for ( float x : { -1.6f, -0.5f, 0.6f, 1.7f } ) block( x, 0.7f, 0.7f );
    }
    else if ( name == "lt_stacks" )
    {
        // What LOTSE moved: core blocks set down on their pallets row by row, numbered, one row not yet taken.
        for ( int p = 0; p < 3; ++p )
        {
            const float x = -1.9f + p * 1.9f;
            for ( float z : { 0.3f, 0.85f, 1.4f } ) box( metal, Signal, place( x, 0.05f, z ), 0.82f, 0.05f, 0.09f );
            box( grate, Steel, place( x, 0.12f, 0.85f ), 0.86f, 0.02f, 0.66f );
            const int high = p == 0 ? 3 : p == 1 ? 2 : 1;
            for ( int y = 0; y < high; ++y )
                for ( int i = 0; i < 4; ++i )
                    for ( int k = 0; k < 3; ++k )
                    {
                        if ( p == 2 && k == 2 && i > 1 ) continue;
                        const float cx = x - 0.6f + i * 0.4f, cz = 0.42f + k * 0.42f, cy = 0.32f + y * 0.36f;
                        soft( enamel, Jade, place( cx, cy, cz ), 0.17f, 0.16f, 0.18f, 0.03f );
                        box( enamel, Cream, place( cx, cy - 0.02f, cz + 0.183f ), 0.1f, 0.045f, 0.004f );
                        glow( cx, cy + 0.165f, cz, { 0.05f, 0.006f, 0.05f }, Go );
                    }
            block( x, 0.6f, 0.75f );
            block( x, 1.2f, 0.6f );
        }
        box( enamel, Cream, place( 0.0f, 2.0f, 0.04f ), 1.5f, 0.55f, 0.04f );
        show( "lt_moves", place( 0.0f, 2.0f, 0.04f ), 0.0f, 1.4f, 0.48f, 0.046f, false );
        // The hand cart it used, one block still on it.
        for ( float x : { 2.5f, 3.1f } )
            for ( float z : { 1.5f, 2.1f } ) rod( metal, Black, x, 0.12f, z, 0.12f, 0.07f, 12 );
        soft( enamel, Wine, place( 2.8f, 0.28f, 1.8f ), 0.38f, 0.05f, 0.45f, 0.02f );
        soft( enamel, Jade, place( 2.8f, 0.5f, 1.75f, 0.2f ), 0.17f, 0.16f, 0.18f, 0.03f );
        pipe( metal, Steel,
              { { 2.5f, 0.3f, 2.25f }, { 2.5f, 1.0f, 2.45f }, { 3.1f, 1.0f, 2.45f }, { 3.1f, 0.3f, 2.25f } }, 0.025f );
        block( 2.8f, 1.8f, 0.45f );
        light( -1.0f, 2.3f, 1.8f, "soft", 2.8f, 4.2f );
        light( 1.6f, 1.6f, 1.6f, "green", 1.8f, 3.2f );
    }
    else if ( name == "lt_strips" )
    {
        // The strip board: every ship a coloured strip in its bay; the bays have run full and they lie on the floor.
        const Color strip[] = { Cream, Signal, Blue, Crimson, Cream, Jade };
        soft( enamel, Jade, place( 0.0f, 0.45f, 0.45f ), 3.4f, 0.45f, 0.4f, 0.05f );
        const Matrix board = place( 0.0f, 1.55f, 0.35f, 0.0f, -0.38f );
        soft( enamel, Night, board, 3.4f, 0.72f, 0.06f, 0.03f );
        for ( int bay = 0; bay < 5; ++bay )
        {
            const float x = -2.72f + bay * 1.36f;
            box( metal, Brass, by( board, x - 0.66f, 0.0f, 0.075f ), 0.022f, 0.7f, 0.016f );
            box( enamel, Cream, by( board, x, 0.62f, 0.072f ), 0.5f, 0.07f, 0.008f );
            const int n = bay == 1 || bay == 2 ? 11 : 4 + (int)( rnd( bay ) * 4 );
            for ( int i = 0; i < n; ++i )
            {
                const float ask = rnd( bay * 20 + i );
                box( enamel, strip[(int)( ask * 5.9f )],
                     by( board, x + ( ask - 0.5f ) * 0.06f, 0.46f - i * 0.11f, 0.085f ), 0.54f, 0.04f, 0.014f );
                box( enamel, Black, by( board, x - 0.22f, 0.46f - i * 0.11f, 0.1f ), 0.2f, 0.01f, 0.004f );
            }
            glow( x, 2.4f, 0.14f, { 0.22f, 0.04f, 0.02f }, bay == 1 || bay == 2 ? Stop : Go );
        }
        box( metal, Brass, place( 0.0f, 0.92f, 0.8f ), 3.4f, 0.03f, 0.1f );
        for ( int i = 0; i < 26; ++i )
            box( enamel, strip[i % 6],
                 place( -3.0f + 6.0f * rnd( 200 + i ), 0.012f + 0.001f * i, 1.1f + rnd( 240 + i ) * 1.0f,
                        rnd( 280 + i ) * 3.0f ),
                 0.27f, 0.006f, 0.04f );
        soft( enamel, Cream, place( 3.0f, 1.04f, 0.65f ), 0.3f, 0.13f, 0.22f, 0.05f );   // the strip printer
        for ( int i = 0; i < 5; ++i )
            box( enamel, White, place( 3.0f, 1.02f - i * 0.16f, 0.9f + i * 0.05f, 0.0f, 0.3f ), 0.1f, 0.09f, 0.006f );
        drum( enamel, Cream, 0.0f, 2.85f, 0.1f, 0.34f, 0.08f );
        hoop( metal, Brass, 0.0f, 2.85f, 0.16f, 0.34f, 0.0f, 2.0f * PI, 0.035f );
        box( metal, Black, by( place( 0.0f, 2.85f, 0.17f ), 0.0f, 0.11f, 0.0f ), 0.014f, 0.13f, 0.006f );
        box( metal, Black, by( place( 0.0f, 2.85f, 0.17f ), 0.09f, 0.0f, 0.0f ), 0.1f, 0.014f, 0.006f );
        light( -1.8f, 2.6f, 1.5f, "soft", 3.0f, 4.0f );
        light( 1.8f, 2.6f, 1.5f, "soft", 3.0f, 4.0f );
        for ( int i = 0; i < 8; ++i ) block( -3.0f + i * 0.86f, 0.45f, 0.5f );
    }
    else if ( name == "lt_nightdesk" )
    {
        // The night watch's corner: a desk with the log, the kettle, a folding cot not slept in, the accident report up.
        soft( enamel, Jade, place( -0.8f, 0.74f, 0.55f ), 0.85f, 0.04f, 0.42f, 0.025f );
        for ( float x : { -1.55f, -0.05f } ) box( metal, Iron, place( x, 0.36f, 0.55f ), 0.05f, 0.36f, 0.36f );
        show( "lt_report", place( -0.9f, 0.785f, 0.55f, 0.12f ), 0.0f, 0.28f, 0.2f, 0.006f, true );
        const Matrix screen = place( -1.25f, 1.12f, 0.3f, 0.2f );
        soft( enamel, Cream, screen, 0.3f, 0.23f, 0.06f, 0.03f );
        show( "b1", screen, 0.0f, 0.25f, 0.18f, 0.065f, false );
        cyl( enamel, Wine, -0.25f, 0.78f, 0.45f, 0.13f, 0.26f, 14 );
        cyl( metal, Brass, -0.25f, 1.04f, 0.45f, 0.08f, 0.06f, 12 );
        for ( float x : { -0.55f, -0.4f } ) cyl( enamel, White, x, 0.78f, 0.82f, 0.05f, 0.11f, 10 );
        box( enamel, Cream, place( -0.8f, 1.75f, 0.04f ), 0.75f, 0.48f, 0.03f );
        for ( int i = 0; i < 5; ++i )
            box( enamel, i == 2 ? Crimson : White,
                 place( -1.3f + i * 0.26f, 1.72f + 0.14f * ( rnd( i ) - 0.5f ), 0.08f ), 0.1f, 0.14f, 0.004f );
        for ( float z : { 0.2f, 1.9f } )
            for ( float x : { 0.65f, 1.45f } ) box( metal, Iron, place( x, 0.18f, z ), 0.03f, 0.18f, 0.03f );
        soft( cloth, Canvas, place( 1.05f, 0.4f, 1.05f ), 0.46f, 0.05f, 0.95f, 0.04f );
        soft( cloth, Wine, place( 1.05f, 0.5f, 1.45f, 0.08f ), 0.42f, 0.07f, 0.5f, 0.05f );
        soft( cloth, Cream, place( 1.05f, 0.52f, 0.36f ), 0.28f, 0.08f, 0.18f, 0.06f );
        light( -0.9f, 1.6f, 0.9f, "soft", 3.0f, 3.4f );
        block( -0.8f, 0.55f, 0.75f );
        block( 1.05f, 0.6f, 0.55f );
        block( 1.05f, 1.5f, 0.55f );
    }
    else if ( name == "lt_globe" )
    {
        // The great harbour picture: a table of light six metres across with the roads of Sund standing over it, the
        // ships as points, the lanes as lines, jammed knots of them red; the controllers' desks in a ring about it.
        const Vector4 Lane = { 0.35f, 1.9f, 2.6f, 0.0f }, Ship = { 3.2f, 3.6f, 3.8f, 0.0f },
                      Jam = { 5.5f, 0.35f, 0.15f, 0.0f };
        cyl( enamel, Jade, 0.0f, 0.0f, 0.0f, 2.35f, 0.55f, 48 );
        cyl( metal, Brass, 0.0f, 0.55f, 0.0f, 2.95f, 0.2f, 64 );
        cyl( enamel, Night, 0.0f, 0.75f, 0.0f, 2.8f, 0.03f, 64 );
        arc( metal, Brass, 0.0f, 0.79f, 0.0f, 2.86f, 0.0f, 2.0f * PI, 0.06f );
        for ( int i = 0; i < 24; ++i )
            glow( 2.96f * cosf( i * PI / 12.0f ), 0.65f, 2.96f * sinf( i * PI / 12.0f ), { 0.05f, 0.04f, 0.05f },
                  i % 3 ? Amb : Lane );
        // The station in the middle, the rings of the roads about it.
        ball( enamel, Cream, 0.0f, 1.25f, 0.0f, { 0.3f, 0.3f, 0.3f }, 0.0f, 16 );
        arc( metal, Brass, 0.0f, 1.25f, 0.0f, 0.45f, 0.0f, 2.0f * PI, 0.025f );
        for ( int k = 0; k < 3; ++k )
        {
            const float r = 0.9f + 0.75f * k;
            for ( int i = 0; i < 72; ++i )
                if ( i % 6 != 5 )
                    glow( r * cosf( i * PI / 36.0f ), 0.82f, r * sinf( i * PI / 36.0f ), { 0.022f, 0.006f, 0.022f },
                          Vector4Scale( Lane, 0.6f ) );
        }
        // Six lanes in from outside, each a chain of dots rising and falling, with its ships.
        for ( int l = 0; l < 6; ++l )
        {
            const float a = l * PI / 3.0f + 0.35f;
            const bool  jammed = l % 3 == 0;
            for ( int i = 0; i < 26; ++i )
            {
                const float t = i / 25.0f, r = 0.45f + 2.2f * t, at = a + 0.55f * t * t;
                const float y = 1.25f - 0.35f * t + 0.35f * sinf( t * PI ) * ( l % 2 ? 1.0f : -0.4f );
                glow( r * cosf( at ), y, r * sinf( at ), { 0.028f, 0.014f, 0.028f },
                      jammed && i > 9 && i < 19 ? Jam : Lane );
            }
            for ( int i = 0; i < ( jammed ? 14 : 4 ); ++i )
            {
                const float t = jammed ? 0.38f + 0.34f * rnd( l * 30 + i ) : 0.15f + 0.8f * rnd( l * 30 + i );
                const float r = 0.45f + 2.2f * t + ( rnd( l * 30 + i + 5 ) - 0.5f ) * 0.3f,
                            at = a + 0.55f * t * t + ( rnd( l * 30 + i + 9 ) - 0.5f ) * 0.3f;
                const float y = 1.3f - 0.35f * t + 0.35f * sinf( t * PI ) * ( l % 2 ? 1.0f : -0.4f ) +
                                0.2f * ( rnd( l * 30 + i + 17 ) - 0.5f );
                glow( r * cosf( at ), y, r * sinf( at ), { 0.055f, 0.05f, 0.055f }, jammed ? Jam : Ship );
                if ( !jammed )
                    pipe( metal, Steel,
                          { { r * cosf( at ), 0.78f, r * sinf( at ) }, { r * cosf( at ), y, r * sinf( at ) } },
                          0.006f );
            }
            if ( jammed ) light( 1.6f * cosf( a + 0.15f ), 1.8f, 1.6f * sinf( a + 0.15f ), "red", 3.0f, 3.4f, 0.7f );
        }
        light( 0.0f, 3.0f, 0.0f, "teal", 4.6f, 6.0f );
        // The controllers' desks in their ring, open at the four quarters.
        for ( int i = 0; i < 12; ++i )
        {
            if ( i % 3 == 1 ) continue;
            const float  a = i * PI / 6.0f, x = 4.3f * cosf( a ), z = 4.3f * sinf( a );
            const float  spin = atan2f( x, z );
            const Matrix m = place( x, 0.0f, z, spin );
            soft( enamel, Jade, by( m, 0.0f, 0.4f, 0.0f ), 0.82f, 0.4f, 0.3f, 0.05f );
            soft( enamel, i % 2 ? Signal : Cream, by( m, 0.0f, 0.84f, 0.0f ), 0.9f, 0.04f, 0.42f, 0.02f );
            const Matrix top = MatrixMultiply( MatrixRotateX( -0.35f ), by( m, 0.0f, 1.08f, -0.16f ) );
            soft( enamel, Night, top, 0.66f, 0.24f, 0.035f, 0.02f );
            show( i % 4 == 0 ? "lt_hafen" : board( v + i ), top, 0.0f, 0.6f, 0.2f, 0.042f, false );
            if ( i != 8 )
                seat( 5.05f * cosf( a ), 0.0f, 5.05f * sinf( a ), spin, 0.9f );
            else
                cyl( metal, Iron, 5.4f * cosf( a ), 0.02f, 5.4f * sinf( a ), 0.26f, 0.06f, 14 );
            light( 3.9f * cosf( a ), 1.7f, 3.9f * sinf( a ), "soft", 1.8f, 2.6f );
            block( x, z, 0.75f );
        }
        for ( int i = 0; i < 10; ++i ) block( 2.2f * cosf( i * PI / 5.0f ), 2.2f * sinf( i * PI / 5.0f ), 0.9f );
        block( 0.0f, 0.0f, 1.4f );
    }
    else if ( name == "lt_gallery" )
    {
        // The tower's eye: a long row of leaning panes on the roads, the radar's table of light before them.
        soft( enamel, Jade, place( 0.0f, 0.4f, 0.45f ), 6.5f, 0.4f, 0.42f, 0.05f );
        for ( int i = 0; i < 6; ++i )
        {
            const float  x = -5.25f + i * 2.1f;
            const Matrix m = place( x, 2.05f, 0.3f, 0.0f, 0.12f );
            box( metal, Black, m, 0.98f, 1.2f, 0.05f );
            show( "lt_fenster", m, 0.0f, 0.9f, 1.12f, 0.056f, false );
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, Cream, by( m, s * 0.99f, 0.0f, 0.08f ), 0.06f, 1.24f, 0.05f );
            box( metal, Brass, by( m, 0.0f, 1.24f, 0.08f ), 1.05f, 0.05f, 0.06f );
            if ( i % 2 == 0 ) light( x, 1.9f, 1.4f, "cold", 2.8f, 4.2f );
        }
        rivets( 0.0f, 0.62f, 0.88f, 6.2f, 30 );
        for ( float x : { -4.0f, 4.0f } )
        {
            const Matrix m = place( x, 0.98f, 0.75f, 0.0f, 0.5f );
            soft( enamel, Cream, m, 0.75f, 0.05f, 0.3f, 0.02f );
            show( "b1", m, 0.0f, 0.6f, 0.22f, 0.056f, true );
        }
        cyl( enamel, Wine, 0.0f, 0.0f, 1.9f, 0.55f, 0.7f, 24 );
        cyl( metal, Brass, 0.0f, 0.7f, 1.9f, 1.1f, 0.1f, 40 );
        cyl( metal, Night, 0.0f, 0.8f, 1.9f, 1.0f, 0.02f, 40 );
        for ( float r : { 0.35f, 0.65f, 0.95f } ) arc( enamel, Jade, 0.0f, 0.83f, 1.9f, r, 0.0f, 2.0f * PI, 0.008f );
        for ( int i = 0; i < 16; ++i )
        {
            const float a = i * 2.4f, r = 0.15f + 0.8f * rnd( i );
            glow( r * cosf( a ), 0.84f, 1.9f + r * sinf( a ), { 0.03f, 0.006f, 0.03f }, i % 3 ? Go : Stop );
        }
        light( 0.0f, 2.0f, 2.2f, "green", 2.6f, 4.0f );
        for ( int i = 0; i < 15; ++i ) block( -6.2f + i * 0.88f, 0.45f, 0.5f );
        block( 0.0f, 1.9f, 1.1f );
    }
    else if ( name == "lt_reels" )
    {
        // Cable drums put down where they were last needed.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.7f + i * 0.7f, r = 0.3f + 0.06f * ( ( v + i ) % 3 );
            const float z = 0.45f + 0.12f * ( i % 2 );
            for ( float s : { -0.18f, 0.18f } ) drum( enamel, i == 1 ? Signal : Jade, x, r, z + s, r, 0.05f, 0.0f, 18 );
            drum( metal, Black, x, r, z, r * 0.6f, 0.32f, 0.0f, 16 );
        }
        block( -0.45f, 0.5f, 0.45f );
        block( 0.45f, 0.5f, 0.45f );
    }
    else if ( name == "lt_modules" )
    {
        // Modules pulled out of the racks, in their trays, each with a cream tag on a string.
        for ( int t = 0; t < 2; ++t )
        {
            const float y = 0.45f + t * 0.5f;
            box( enamel, Slate, place( 0.0f, y, 0.4f ), 0.95f, 0.025f, 0.32f );
            for ( int i = 0; i < 6; ++i )
            {
                if ( rnd( t * 8 + i ) > 0.82f ) continue;
                const float x = -0.75f + i * 0.3f;
                soft( enamel, i % 2 ? JadeDark : Night, place( x, y + 0.13f, 0.4f ), 0.11f, 0.11f, 0.26f, 0.02f );
                box( metal, Brass, place( x, y + 0.15f, 0.665f ), 0.06f, 0.014f, 0.008f );
                box( enamel, Cream, place( x + 0.03f, y - 0.07f, 0.735f, 0.0f ), 0.045f, 0.065f, 0.004f );
            }
        }
        for ( float x : { -0.95f, 0.95f } ) box( metal, Iron, place( x, 0.5f, 0.4f ), 0.025f, 0.5f, 0.32f );
        block( -0.45f, 0.4f, 0.45f );
        block( 0.45f, 0.4f, 0.45f );
    }
    else if ( name == "lt_valves" )
    {
        // Two mains rising from the deck with their hand wheels and a gauge each.
        for ( int i = 0; i < 2; ++i )
        {
            const float x = -0.45f + i * 0.9f;
            const Color k = ( i + v ) % 2 ? Blue : Wine;
            pipe( enamel, k, { { x, 0.0f, 0.3f }, { x, 1.5f, 0.3f }, { x, 1.9f, 0.05f } }, 0.13f );
            for ( float y : { 0.15f, 1.3f } ) cyl( metal, Brass, x, y, 0.3f, 0.17f, 0.06f, 16 );
            wheel( i ? Signal : Crimson, x, 0.85f, 0.62f, 0.22f );
            gauge( x + 0.28f, 1.3f, 0.34f, 0.11f, rnd( i ) - 0.5f );
        }
        block( -0.45f, 0.35f, 0.35f );
        block( 0.45f, 0.35f, 0.35f );
    }
    else
        return false;
    // Large enough to be what their rooms are known by.
    if ( name == "lt_lift" ) grow( from, 1.30f );
    if ( name == "lt_winch" ) grow( from, 1.35f );
    if ( name == "lt_nest" ) grow( from, 1.15f );
    if ( name == "lt_antenna" ) grow( from, 1.20f );
    if ( name == "lt_splice" ) grow( from, 1.30f );
    if ( name == "lt_nightdesk" ) grow( from, 1.20f );
    return true;
}

}   // namespace spaceopera

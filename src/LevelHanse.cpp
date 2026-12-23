/**
 * @file LevelHanse.cpp
 * @brief   What the rooms of the Schuetting, the house of the Hanse's parliament, are known by (sets/hanse.txt): the
 *          scanning arch and the delegates' cloakroom, the ledger wall, the brass drum the lots are drawn from, the
 *          translators' cells, the fourteen port shields and the model of a founders' ship, the council's bar with its
 *          pewter wall and the kitchen, the masters' round table, the Konkordanz delegation's seamless white lounge; in
 *          the last hall the chairs of the lot council.
 * @details Built with a piece's frame (LevelPieces.h). The chairs are of wood, the dearest thing in the room (the
 *          place's note on the seating).
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

namespace spaceopera
{

bool Level::PieceFrame::hanse( const std::string &name, unsigned v )
{
    using namespace sund;
    const Vector4 Amb = { 4.4f, 2.8f, 0.9f, 0.0f }, Lamp = { 3.8f, 3.2f, 2.2f, 0.0f }, Go = { 0.4f, 3.4f, 1.1f, 0.0f },
                  Stop = { 4.8f, 0.45f, 0.2f, 0.0f }, Pure = { 3.4f, 3.8f, 4.3f, 0.0f };
    const Color   Pewter = { 156, 160, 160, 255 }, Teak = { 134, 84, 42, 255 }, Leather = { 92, 36, 40, 255 },
                  Port = { 84, 30, 44, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A globe lamp on a brass stem.
    auto globe = [&]( float x, float y, float z )
    {
        cyl( metal, Brass, x, y - 0.3f, z, 0.03f, 0.22f, 8 );
        cyl( metal, Brass, x, y - 0.11f, z, 0.1f, 0.04f, 14 );
        column( x, y + 0.03f, z, 0.12f, 0.1f, Lamp );
        cyl( metal, Brass, x, y + 0.14f, z, 0.07f, 0.04f, 12 );
    };
    // A barrier rope between two brass posts.
    auto barrier = [&]( float x0, float z0, float x1, float z1 )
    {
        for ( const Vector2 p : { Vector2{ x0, z0 }, Vector2{ x1, z1 } } )
        {
            cyl( metal, Brass, p.x, 0.0f, p.y, 0.035f, 0.95f, 8 );
            cyl( metal, Brass, p.x, 0.0f, p.y, 0.15f, 0.04f, 14 );
            ball( metal, Brass, p.x, 0.99f, p.y, { 0.06f, 0.06f, 0.06f } );
        }
        pipe( cloth, Port, { { x0, 0.92f, z0 }, { ( x0 + x1 ) * 0.5f, 0.74f, ( z0 + z1 ) * 0.5f }, { x1, 0.92f, z1 } },
              0.035f );
    };

    m_painted = true;
    const Mark from = mark();
    if ( name == "sg_portal" )
    {
        // The portal: the scanning arch between two pillars of green enamel and brass, the guard's lectern, the ropes.
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, JadeDark, place( s * 2.4f, 1.6f, 0.45f ), 0.34f, 1.6f, 0.34f, 0.1f );
            for ( float y : { 0.2f, 1.1f, 2.6f } )
                soft( metal, Brass, place( s * 2.4f, y, 0.45f ), 0.39f, 0.05f, 0.39f, 0.03f );
            globe( s * 2.4f, 3.45f, 0.45f );
            // The arch itself: cream legs with a lit inner edge.
            soft( enamel, Cream, place( s * 1.15f, 1.2f, 0.9f ), 0.16f, 1.2f, 0.36f, 0.07f );
            glow( s * 0.985f, 1.2f, 0.9f, { 0.008f, 1.0f, 0.05f }, Go );
            for ( float y = 0.4f; y < 2.2f; y += 0.4f )
                drum( metal, Brass, s * 1.15f, y, 1.27f, 0.035f, 0.02f, 0.0f, 8 );
            block( s * 1.15f, 0.9f, 0.3f );
            block( s * 2.4f, 0.45f, 0.45f );
        }
        hoop( enamel, Cream, 0.0f, 2.35f, 0.9f, 1.15f, 0.0f, PI, 0.17f );
        hoop( metal, Brass, 0.0f, 2.35f, 1.1f, 0.98f, 0.0f, PI, 0.03f );
        glow( 0.0f, 3.52f, 0.9f, { 0.18f, 0.06f, 0.18f }, Go );
        // The fourteen ports' flags over it.
        for ( int i = 0; i < 6; ++i ) portFlag( i * 2 + 1, -5.0f + i * 2.0f, 2.55f, 0.1f, 0.42f, 0.55f );
        box( enamel, Rubber, place( 0.0f, 0.006f, 1.8f ), 0.95f, 0.006f, 1.5f );
        for ( float s : { -0.98f, 0.98f } ) box( metal, Brass, place( s, 0.012f, 1.8f ), 0.04f, 0.012f, 1.5f );
        soft( enamel, Wine, place( 3.75f, 0.55f, 1.3f ), 0.45f, 0.55f, 0.35f, 0.06f );
        const Matrix top = place( 3.75f, 1.18f, 1.3f, 0.0f, 0.4f );
        soft( enamel, Cream, top, 0.52f, 0.035f, 0.38f, 0.02f );
        show( "sg_list", top, 0.0f, 0.42f, 0.3f, 0.04f, true );
        barrier( -3.4f, 1.2f, -3.4f, 2.8f );
        barrier( -1.7f, 1.8f, -1.7f, 3.0f );
        barrier( 1.7f, 1.8f, 1.7f, 3.0f );
        light( 0.0f, 2.9f, 2.0f, "soft", 4.0f, 4.8f );
        for ( float x : { -2.6f, 2.6f } ) light( x, 3.2f, 1.2f, "soft", 2.6f, 4.0f );
        block( 3.75f, 1.3f, 0.55f );
    }
    else if ( name == "sg_cloaks" )
    {
        // The delegates' cloakroom: cloaks on brass pegs under numbered plates, hats on the shelf, boots below.
        box( enamel, Night, place( 0.0f, 1.5f, 0.05f ), 4.0f, 1.5f, 0.05f );
        box( metal, Brass, place( 0.0f, 2.45f, 0.35f ), 3.9f, 0.025f, 0.28f );
        rod( metal, Brass, 0.0f, 2.1f, 0.35f, 0.035f, 7.8f, 10 );
        const Color coat[] = { Wine, Jade, Night, Blue, Canvas, Slate, Port, JadeDark };
        for ( int i = 0; i < 14; ++i )
        {
            const float x = -3.65f + i * 0.56f;
            box( enamel, Cream, place( x, 2.28f, 0.14f ), 0.1f, 0.07f, 0.01f );
            if ( rnd( i + v ) > 0.88f ) continue;
            const Color k = coat[( i * 5 + (int)v ) % 8];
            soft( cloth, k, place( x, 1.78f, 0.35f ), 0.23f, 0.26f, 0.13f, 0.11f );
            soft( cloth, k, place( x, 1.16f, 0.35f ), 0.2f + 0.04f * rnd( i ), 0.5f, 0.12f, 0.08f );
            ball( cloth, k, x, 2.06f, 0.35f, { 0.09f, 0.07f, 0.09f } );
            if ( i % 3 == 0 ) box( metal, Brass, place( x + 0.08f, 1.82f, 0.49f ), 0.03f, 0.04f, 0.008f );
            if ( rnd( i + 40 ) > 0.45f )
            {
                cyl( cloth, i % 2 ? Night : Leather, x, 2.48f, 0.35f, 0.2f, 0.03f, 16 );
                cyl( cloth, i % 2 ? Night : Leather, x, 2.5f, 0.35f, 0.11f, 0.17f, 16 );
            }
            for ( float s : { -0.08f, 0.08f } )
                soft( cloth, Rubber, place( x + s, 0.14f, 0.42f ), 0.06f, 0.14f, 0.16f, 0.04f );
        }
        // The attendant's counter with the brass tokens.
        soft( enamel, JadeDark, place( 1.3f, 0.5f, 1.55f ), 1.6f, 0.5f, 0.28f, 0.05f );
        soft( metal, Brass, place( 1.3f, 1.03f, 1.55f ), 1.68f, 0.035f, 0.34f, 0.02f );
        for ( int i = 0; i < 14; ++i )
            drum( metal, Brass, -0.05f + ( i % 7 ) * 0.2f, 0.72f - ( i / 7 ) * 0.28f, 1.84f, 0.06f, 0.015f, 0.0f, 12 );
        globe( 2.6f, 1.4f, 1.55f );
        for ( float x : { -2.4f, 0.0f, 2.4f } ) light( x, 2.9f, 1.3f, "soft", 2.6f, 3.8f );
        for ( int i = 0; i < 9; ++i ) block( -3.4f + i * 0.85f, 0.35f, 0.4f );
        for ( float x : { 0.2f, 1.3f, 2.4f } ) block( x, 1.55f, 0.45f );
    }
    else if ( name == "sg_ledgers" )
    {
        // Six hundred years of accounts: ledgers in green and wine to the ceiling, a ladder on its brass rail.
        box( enamel, JadeDark, place( 0.0f, 1.65f, 0.06f ), 4.3f, 1.65f, 0.06f );
        for ( float x : { -4.3f, -2.15f, 0.0f, 2.15f, 4.3f } )
        {
            soft( enamel, Cream, place( x, 1.65f, 0.3f ), 0.07f, 1.65f, 0.26f, 0.02f );
        }
        for ( int k = 0; k < 6; ++k )
        {
            const float y = 0.18f + k * 0.52f;
            box( metal, Brass, place( 0.0f, y, 0.3f ), 4.3f, 0.018f, 0.26f );
            if ( k == 5 ) break;
            float x = -4.18f;
            for ( int i = 0; x < 4.1f; ++i )
            {
                const unsigned q = k * 64 + i;
                const float    w = 0.045f + 0.045f * rnd( q ), h = 0.17f + 0.04f * rnd( q + 7 );
                const float    s = rnd( q + 13 );
                if ( rnd( q + 21 ) < 0.93f && fabsf( fmodf( x + 4.3f, 2.15f ) - 1.07f ) < 0.98f )
                {
                    const Color c = s < 0.35f ? Jade : s < 0.6f ? Port : s < 0.8f ? Canvas : s < 0.9f ? Blue : Slate;
                    soft( enamel, c, place( x, y + h + 0.02f, 0.34f ), w * 0.9f, h, 0.18f, 0.015f );
                    box( metal, Brass, place( x, y + h + 0.08f, 0.524f ), w * 0.8f, 0.012f, 0.003f );
                }
                x += 2.0f * w + 0.015f;
            }
        }
        rod( metal, Brass, 0.0f, 2.9f, 0.62f, 0.03f, 8.6f, 10 );
        for ( float s : { -0.24f, 0.24f } )
            pipe( metal, Brass, { { 1.3f + s, 0.05f, 1.25f }, { 1.3f + s, 2.92f, 0.64f } }, 0.025f );
        for ( int i = 1; i < 10; ++i ) rod( metal, Brass, 1.3f, i * 0.29f, 1.25f - i * 0.061f, 0.018f, 0.48f, 8 );
        // The reading lectern with an open ledger.
        cyl( metal, Brass, -1.6f, 0.0f, 1.7f, 0.06f, 0.95f, 10 );
        const Matrix desk = place( -1.6f, 1.05f, 1.7f, 0.0f, 0.4f );
        soft( enamel, Wine, desk, 0.55f, 0.03f, 0.36f, 0.02f );
        show( "sg_page", desk, 0.0f, 0.46f, 0.28f, 0.036f, true );
        for ( float x : { -3.2f, 0.0f, 3.2f } ) light( x, 2.7f, 1.6f, "soft", 2.4f, 4.0f );
        light( -1.6f, 2.0f, 2.0f, "green", 1.4f, 2.6f );
        for ( int i = 0; i < 10; ++i ) block( -3.9f + i * 0.87f, 0.35f, 0.5f );
        block( -1.6f, 1.7f, 0.35f );
        block( 1.3f, 1.0f, 0.3f );
    }
    else if ( name == "sg_drum" )
    {
        // The lot drum: a great cage of brass on its yoke with the crank, the lots in it; the tray the drawn one rolls
        // into, the tally of the hundred and one.
        cyl( enamel, Wine, 0.0f, 0.0f, 1.4f, 2.1f, 0.12f, 48 );
        arc( metal, Brass, 0.0f, 0.13f, 1.4f, 2.1f, 0.0f, 2.0f * PI, 0.035f );
        const float cy = 1.7f;
        for ( float x : { -1.55f, 1.55f } )
        {
            for ( float s : { -0.6f, 0.6f } ) pipe( metal, Brass, { { x, 0.12f, 1.4f + s }, { x, cy, 1.4f } }, 0.1f );
            drum( metal, Iron, x, cy, 1.4f, 0.14f, 0.3f, PI * 0.5f, 14 );
        }
        for ( float x : { -1.15f, -0.4f, 0.4f, 1.15f } )
        {
            const float          r = fabsf( x ) > 1.0f ? 0.82f : 1.1f;
            std::vector<Vector3> ring;
            for ( int i = 0; i <= 28; ++i )
                ring.push_back( { x, cy + r * sinf( i * PI / 14.0f ), 1.4f + r * cosf( i * PI / 14.0f ) } );
            pipe( metal, Brass, ring, 0.045f );
        }
        for ( int i = 0; i < 14; ++i )
        {
            const float a = i * PI / 7.0f;
            pipe( metal, Brass,
                  { { -1.45f, cy + 0.2f * sinf( a ), 1.4f + 0.2f * cosf( a ) },
                    { -1.15f, cy + 0.82f * sinf( a ), 1.4f + 0.82f * cosf( a ) },
                    { -0.4f, cy + 1.1f * sinf( a ), 1.4f + 1.1f * cosf( a ) },
                    { 0.4f, cy + 1.1f * sinf( a ), 1.4f + 1.1f * cosf( a ) },
                    { 1.15f, cy + 0.82f * sinf( a ), 1.4f + 0.82f * cosf( a ) },
                    { 1.45f, cy + 0.2f * sinf( a ), 1.4f + 0.2f * cosf( a ) } },
                  0.016f );
        }
        for ( int i = 0; i < 44; ++i )
        {
            const float x = -0.95f + 1.9f * rnd( i ), a = -PI * 0.5f + ( rnd( i + 50 ) - 0.5f ) * 1.6f,
                        r = 0.55f + 0.42f * rnd( i + 100 );
            ball( enamel,
                  i % 9 == 0 ? Signal
                  : i % 3    ? Cream
                             : White,
                  x, cy + r * sinf( a ), 1.4f + r * cosf( a ), { 0.095f, 0.095f, 0.095f }, 0.0f, 6 );
        }
        pipe( metal, Iron,
              { { 1.7f, cy, 1.4f }, { 1.95f, cy, 1.4f }, { 1.95f, cy - 0.55f, 1.55f }, { 2.25f, cy - 0.55f, 1.55f } },
              0.05f );
        soft( cloth, Leather, place( 2.3f, cy - 0.55f, 1.55f ), 0.14f, 0.07f, 0.07f, 0.05f );
        // The chute and its tray with one lot lying in it.
        pipe( metal, Brass, { { 0.0f, cy - 1.1f, 1.7f }, { 0.0f, 0.55f, 2.5f }, { 0.0f, 0.55f, 2.9f } }, 0.11f );
        cyl( metal, Brass, 0.0f, 0.0f, 3.0f, 0.06f, 0.48f, 10 );
        cyl( metal, Pewter, 0.0f, 0.46f, 3.0f, 0.34f, 0.07f, 24 );
        ball( enamel, Signal, 0.0f, 0.62f, 3.0f, { 0.095f, 0.095f, 0.095f } );
        show( "sg_lots", place( 0.0f, 2.3f, 0.06f ), 0.0f, 2.2f, 0.7f, 0.006f, false );
        box( metal, Brass, place( 0.0f, 2.3f, 0.03f ), 2.3f, 0.78f, 0.03f );
        for ( float x : { -2.6f, 2.6f } ) globe( x, 1.4f, 0.4f ), cyl( metal, Brass, x, 0.0f, 0.4f, 0.04f, 1.15f, 8 );
        light( 0.0f, 3.2f, 2.4f, "soft", 4.6f, 4.8f );
        for ( float x : { -2.6f, 2.6f } ) light( x, 1.8f, 1.2f, "soft", 2.0f, 3.4f );
        for ( float x : { -1.4f, -0.5f, 0.5f, 1.4f } ) block( x, 1.4f, 0.8f );
        block( 0.0f, 2.9f, 0.4f );
    }
    else if ( name == "sg_cells" )
    {
        // The translators' cells: three round brass-ribbed cabins with speaking tubes, curtains half drawn.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.2f + i * 2.2f;
            cyl( enamel, JadeDark, x, 0.0f, 0.9f, 0.9f, 0.16f, 32 );
            for ( int k = 0; k <= 8; ++k )
            {
                const float a = PI + k * PI / 8.0f;
                const float px = x + 0.82f * cosf( a ), pz = 0.9f + 0.82f * sinf( a );
                soft( enamel, i == 1 ? Wine : Jade, place( px, 1.2f, pz, -a - PI * 0.5f ), 0.17f, 1.05f, 0.04f, 0.02f );
                pipe( metal, Brass, { { px * 1.0f, 0.16f, pz }, { px, 2.3f, pz } }, 0.03f );
            }
            cyl( enamel, Cream, x, 2.28f, 0.9f, 0.92f, 0.1f, 32 );
            arc( metal, Brass, x, 2.34f, 0.9f, 0.94f, 0.0f, 2.0f * PI, 0.03f );
            // The curtain at one side, the seat, the little shelf with the tube.
            for ( int k = 0; k < 4; ++k )
                cyl( cloth, Port, x - 0.75f + k * 0.11f, 0.2f, 1.45f + 0.04f * ( k % 2 ), 0.065f, 2.0f, 10 );
            cyl( metal, Brass, x + 0.05f, 0.16f, 0.75f, 0.06f, 0.35f, 10 );
            cyl( cloth, Leather, x + 0.05f, 0.5f, 0.75f, 0.25f, 0.1f, 20 );
            box( enamel, Cream, place( x + 0.3f, 0.95f, 1.2f ), 0.36f, 0.025f, 0.18f );
            pipe( metal, Brass, { { x + 0.55f, 0.97f, 1.2f }, { x + 0.6f, 1.45f, 1.15f }, { x + 0.3f, 1.55f, 1.3f } },
                  0.035f );
            ball( metal, Brass, x + 0.27f, 1.55f, 1.32f, { 0.08f, 0.08f, 0.08f } );
            glow( x, 2.24f, 1.2f, { 0.18f, 0.03f, 0.18f }, i == (int)( v % 3 ) ? Stop : Lamp );
            light( x, 2.0f, 1.3f, "soft", 2.0f, 2.8f );
            block( x, 0.8f, 0.95f );
        }
    }
    else if ( name == "sg_shields" )
    {
        // The fourteen ports in enamel on their brass shields, two rows of seven, a lamp over each pair.
        box( enamel, JadeDark, place( 0.0f, 1.45f, 0.0f ), 5.2f, 1.45f, 0.06f );
        for ( float y : { 0.04f, 2.9f } ) box( metal, Brass, place( 0.0f, y, 0.08f ), 5.2f, 0.045f, 0.03f );
        for ( int i = 0; i < 14; ++i )
        {
            const float x = -4.26f + ( i % 7 ) * 1.42f, y = i < 7 ? 2.18f : 0.84f;
            drum( metal, Brass, x, y, 0.09f, 0.64f, 0.07f, 0.0f, 32 );
            portFlag( i, x, y, 0.16f, 0.4f, 0.4f );
            hoop( metal, Brass, x, y, 0.18f, 0.575f, 0.0f, 2.0f * PI, 0.035f );
        }
        for ( float x : { -3.6f, -1.2f, 1.2f, 3.6f } )
        {
            pipe( metal, Brass, { { x, 2.95f, 0.05f }, { x, 3.1f, 0.6f } }, 0.025f );
            glow( x, 3.05f, 0.6f, { 0.22f, 0.04f, 0.05f }, Lamp );
            light( x, 2.4f, 1.4f, "soft", 2.6f, 3.6f );
        }
        for ( int i = 0; i < 4; ++i ) barrier( -5.0f + i * 2.5f + 0.2f, 1.0f, -5.0f + ( i + 1 ) * 2.5f - 0.2f, 1.0f );
        for ( int i = 0; i < 13; ++i ) block( -5.1f + i * 0.85f, 0.3f, 0.45f );
    }
    else if ( name == "sg_ship" )
    {
        // The model of a founders' ship, four metres of it, under a long glass cover on its plinth.
        soft( enamel, Wine, place( 0.0f, 0.35f, 0.0f ), 2.8f, 0.35f, 0.75f, 0.08f );
        soft( metal, Brass, place( 0.0f, 0.73f, 0.0f ), 2.88f, 0.035f, 0.82f, 0.02f );
        for ( float x : { -1.4f, 1.3f } ) pipe( metal, Brass, { { x, 0.76f, 0.0f }, { x, 1.15f, 0.0f } }, 0.05f );
        rod( metal, Pewter, 0.0f, 1.3f, 0.0f, 0.2f, 3.6f, 16 );   // the keel tube
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -1.45f + i * 0.33f;
            rod( enamel, i % 3 == 1 ? Wine : i % 3 ? Cream : Jade, x, 1.3f, 0.0f, 0.38f, 0.2f, 20 );
            rod( metal, Brass, x + 0.13f, 1.3f, 0.0f, 0.4f, 0.03f, 20 );
        }
        std::vector<Vector3> ring;
        for ( int i = 0; i <= 32; ++i )
            ring.push_back( { 1.55f, 1.3f + 0.62f * sinf( i * PI / 16.0f ), 0.62f * cosf( i * PI / 16.0f ) } );
        pipe( enamel, Cream, ring, 0.085f );
        for ( int i = 0; i < 4; ++i )
            pipe(
                metal, Brass,
                { { 1.55f, 1.3f, 0.0f }, { 1.55f, 1.3f + 0.6f * sinf( i * PI * 0.5f ), 0.6f * cosf( i * PI * 0.5f ) } },
                0.022f );
        ball( enamel, Jade, 2.05f, 1.3f, 0.0f, { 0.3f, 0.28f, 0.28f }, 0.0f, 12 );
        for ( float s : { -0.3f, 0.3f } )
        {
            rod( metal, Iron, -1.95f, 1.3f + s * 0.6f, s, 0.14f, 0.45f, 14 );
            glow( -2.2f, 1.3f + s * 0.6f, s, { 0.02f, 0.08f, 0.08f }, Amb );
        }
        // The glass: its frame of thin brass, the plate at the front.
        for ( float x : { -2.65f, 2.65f } )
            for ( float z : { -0.72f, 0.72f } ) box( metal, Brass, place( x, 1.45f, z ), 0.02f, 0.7f, 0.02f );
        for ( float z : { -0.72f, 0.72f } ) rod( metal, Brass, 0.0f, 2.15f, z, 0.02f, 5.3f, 8 );
        for ( float x : { -2.65f, 2.65f } ) box( metal, Brass, place( x, 2.15f, 0.0f ), 0.02f, 0.02f, 0.72f );
        show( "sg_plate", place( 0.0f, 0.36f, 0.755f ), 0.0f, 0.7f, 0.19f, 0.006f, false );
        for ( float x : { -1.6f, 1.6f } ) light( x, 2.4f, 0.8f, "white", 3.6f, 3.6f );
        for ( int i = 0; i < 7; ++i ) block( -2.4f + i * 0.8f, 0.0f, 0.75f );
    }
    else if ( name == "sg_bar" )
    {
        // The council's bar: the pewter wall with its jugs, the long counter with a brass foot rail, stools, the pumps.
        box( metal, Pewter, place( 0.0f, 1.75f, 0.05f ), 4.5f, 1.45f, 0.05f );
        for ( float y : { 1.2f, 1.85f, 2.5f } )
        {
            box( metal, Brass, place( 0.0f, y, 0.3f ), 4.4f, 0.02f, 0.2f );
            for ( int i = 0; i < 17; ++i )
            {
                const float    x = -4.1f + i * 0.51f;
                const unsigned q = (unsigned)( i + y * 40.0f );
                if ( rnd( q ) > 0.85f ) continue;
                const float h = 0.2f + 0.14f * rnd( q + 9 ), r = 0.09f + 0.035f * rnd( q + 17 );
                lathe( metal, Pewter, x, y + 0.02f, 0.3f,
                       { { r * 0.8f, 0.0f },
                         { r, h * 0.35f },
                         { r * 0.6f, h * 0.75f },
                         { r * 0.72f, h },
                         { 0.0f, h * 0.96f } },
                       16 );
                hoop( metal, Pewter, x + r, y + h * 0.5f, 0.3f, h * 0.24f, -PI * 0.5f, PI * 0.5f, 0.014f );
            }
        }
        for ( float x : { -2.9f, 0.0f, 2.9f } )
        {
            box( enamel, Wine, place( x, 0.72f, 0.14f ), 1.2f, 0.34f, 0.04f );
            portFlag( (int)( x + 8.0f ), x, 3.05f, 0.14f, 0.3f, 0.26f );
        }
        soft( enamel, JadeDark, place( 0.0f, 0.55f, 1.55f ), 4.1f, 0.55f, 0.32f, 0.05f );
        for ( int i = 0; i < 9; ++i )
            soft( enamel, Cream, place( -3.6f + i * 0.9f, 0.55f, 1.875f ), 0.3f, 0.36f, 0.012f, 0.008f );
        soft( metal, Pewter, place( 0.0f, 1.13f, 1.57f ), 4.2f, 0.04f, 0.4f, 0.02f );
        rod( metal, Brass, 0.0f, 0.22f, 2.05f, 0.03f, 8.2f, 10 );
        for ( float x : { -0.7f, -0.35f, 0.0f } )
        {
            cyl( metal, Brass, x, 1.17f, 1.45f, 0.04f, 0.26f, 10 );
            pipe( metal, Black, { { x, 1.42f, 1.45f }, { x, 1.66f, 1.58f } }, 0.025f );
        }
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -3.3f + i * 0.9f + 0.15f * rnd( i + 30 );
            cyl( metal, Brass, x, 0.0f, 2.5f, 0.05f, 0.68f, 8 );
            cyl( metal, Brass, x, 0.0f, 2.5f, 0.2f, 0.03f, 16 );
            cyl( cloth, Leather, x, 0.68f, 2.5f, 0.23f, 0.1f, 18 );
            if ( i % 3 == 0 ) cyl( metal, Pewter, x + 0.1f, 1.17f, 1.8f, 0.07f, 0.17f, 12 );
            block( x, 2.5f, 0.24f );
        }
        for ( float x : { -2.6f, 0.0f, 2.6f } )
        {
            pipe( metal, Brass, { { x, 3.3f, 1.55f }, { x, 2.75f, 1.55f } }, 0.018f );
            globe( x, 2.65f, 1.55f );
            light( x, 2.4f, 1.7f, "soft", 3.2f, 3.8f );
        }
        light( 0.0f, 2.0f, 0.8f, "soft", 2.0f, 3.0f );
        for ( int i = 0; i < 10; ++i ) block( -3.9f + i * 0.87f, 1.55f, 0.45f );
    }
    else if ( name == "sg_range" )
    {
        // The house's kitchen: the great range with its brass rail and hood, copper pans over it, the pass with trays.
        soft( enamel, Night, place( -0.5f, 0.5f, 0.55f ), 2.0f, 0.5f, 0.5f, 0.06f );
        rod( metal, Brass, -0.5f, 0.85f, 1.12f, 0.025f, 3.9f, 8 );
        for ( float x : { -1.85f, -0.5f, 0.85f } )
        {
            box( metal, Iron, place( x, 0.45f, 1.06f ), 0.48f, 0.3f, 0.015f );
            glow( x, 0.45f, 1.08f, { 0.22f, 0.05f, 0.006f }, Vector4{ 3.6f, 1.2f, 0.3f, 0.0f } );
            cyl( metal, Black, x, 1.0f, 0.55f, 0.36f, 0.04f, 20 );
            lathe( metal, Copper, x, 1.04f, 0.55f,
                   { { 0.26f, 0.0f }, { 0.31f, 0.1f }, { 0.3f, 0.38f }, { 0.33f, 0.4f }, { 0.0f, 0.36f } }, 20 );
        }
        soft( metal, Brass, place( -0.5f, 2.55f, 0.45f, 0.0f, 0.22f ), 2.1f, 0.22f, 0.4f, 0.05f );
        rod( metal, Brass, -0.5f, 2.2f, 0.75f, 0.02f, 3.8f, 8 );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -2.2f + i * 0.43f, r = 0.11f + 0.07f * rnd( i );
            pipe( metal, Copper, { { x, 2.18f, 0.75f }, { x, 1.98f, 0.77f } }, 0.015f );
            drum( metal, Copper, x, 1.96f - r, 0.77f, r, 0.07f, 0.0f, 18 );
        }
        soft( enamel, Cream, place( 2.3f, 0.45f, 1.0f ), 0.55f, 0.45f, 0.9f, 0.05f );
        for ( int i = 0; i < 4; ++i )
        {
            cyl( metal, Pewter, 2.3f, 0.92f, 0.45f + i * 0.4f, 0.22f, 0.025f, 20 );
            ball( cloth, Color{ 178, 122, 68, 255 }, 2.3f, 1.02f, 0.45f + i * 0.4f, { 0.12f, 0.08f, 0.12f }, 0.3f );
        }
        light( -0.5f, 1.8f, 1.4f, "soft", 3.6f, 4.0f );
        light( -0.5f, 0.5f, 1.5f, "fire", 1.8f, 2.6f, 0.3f );
        for ( float x : { -2.0f, -0.9f, 0.2f, 1.1f } ) block( x, 0.55f, 0.6f );
        block( 2.3f, 0.5f, 0.6f );
        block( 2.3f, 1.5f, 0.6f );
    }
    else if ( name == "sg_table" )
    {
        // The masters' table: a great ring of green enamel with the Hanse's star let into its middle, their chairs about.
        cyl( cloth, Port, 0.0f, 0.0f, 0.0f, 3.2f, 0.012f, 56 );
        arc( metal, Brass, 0.0f, 0.02f, 0.0f, 3.2f, 0.0f, 2.0f * PI, 0.025f );
        cyl( enamel, JadeDark, 0.0f, 0.0f, 0.0f, 0.75f, 0.72f, 32 );
        cyl( enamel, Jade, 0.0f, 0.72f, 0.0f, 1.9f, 0.1f, 56 );
        arc( metal, Brass, 0.0f, 0.84f, 0.0f, 1.86f, 0.0f, 2.0f * PI, 0.045f );
        cyl( metal, Brass, 0.0f, 0.82f, 0.0f, 0.3f, 0.012f, 32 );
        for ( int i = 0; i < 8; ++i )
            box( metal, Brass, place( 0.0f, 0.832f, 0.0f, i * PI / 8.0f ), i % 2 ? 0.55f : 0.95f, 0.004f, 0.035f );
        for ( int i = 0; i < 10; ++i )
        {
            const float  a = i * PI / 5.0f + 0.15f, x = 2.45f * cosf( a ), z = 2.45f * sinf( a );
            const float  spin = atan2f( x, z );
            const Matrix m = place( x, 0.0f, z, spin );
            cyl( metal, Brass, x, 0.0f, z, 0.07f, 0.45f, 10 );
            cyl( metal, Brass, x, 0.0f, z, 0.26f, 0.03f, 18 );
            soft( cloth, Leather, by( m, 0.0f, 0.5f, 0.0f ), 0.27f, 0.07f, 0.26f, 0.06f );
            soft( cloth, Leather, by( m, 0.0f, 0.95f, 0.26f ), 0.27f, i == 0 ? 0.55f : 0.4f, 0.07f, 0.06f );
            ball( metal, Brass, x + 0.26f * sinf( spin ), i == 0 ? 1.55f : 1.4f, z + 0.26f * cosf( spin ),
                  { 0.07f, 0.07f, 0.07f } );
            const float px = 1.5f * cosf( a ), pz = 1.5f * sinf( a );
            box( enamel, Cream, place( px, 0.828f, pz, spin + 0.2f * ( rnd( i ) - 0.5f ) ), 0.15f, 0.004f, 0.2f );
            cyl( metal, Pewter, 1.35f * cosf( a + 0.3f ), 0.82f, 1.35f * sinf( a + 0.3f ), 0.055f, 0.14f, 10 );
            block( x, z, 0.3f );
        }
        pipe( metal, Brass, { { 0.0f, 3.4f, 0.0f }, { 0.0f, 2.85f, 0.0f } }, 0.025f );
        arc( metal, Brass, 0.0f, 2.8f, 0.0f, 0.75f, 0.0f, 2.0f * PI, 0.04f );
        for ( int i = 0; i < 8; ++i )
            glow( 0.75f * cosf( i * PI / 4.0f ), 2.88f, 0.75f * sinf( i * PI / 4.0f ), { 0.05f, 0.08f, 0.05f }, Lamp );
        light( 0.0f, 2.5f, 0.0f, "soft", 5.0f, 5.0f );
        block( 0.0f, 0.0f, 1.9f );
    }
    else if ( name == "sg_lounge" )
    {
        // The Konkordanz's delegation brought its own room: a round of seamless white, couches grown from it, a cold
        // light, a field over the middle. Nothing in it to hold on to.
        cyl( enamel, White, 0.0f, 0.0f, 0.0f, 3.1f, 0.09f, 64 );
        glow( 0.0f, 0.03f, 0.0f, { 2.2f, 0.012f, 2.2f }, Vector4{ 0.45f, 0.52f, 0.65f, 0.0f } );
        for ( int k = 0; k < 3; ++k )
        {
            const float          a0 = k * 2.0944f + 1.9f;
            std::vector<Vector3> seat, back;
            for ( int i = 0; i <= 10; ++i )
            {
                const float a = a0 + i * 0.14f;
                seat.push_back( { 2.1f * cosf( a ), 0.35f, 2.1f * sinf( a ) } );
                back.push_back( { 2.55f * cosf( a ), 0.55f + 0.35f * sinf( i * PI / 10.0f ), 2.55f * sinf( a ) } );
                block( 2.3f * cosf( a ), 2.3f * sinf( a ), 0.32f );
            }
            pipe( enamel, White, seat, 0.33f );
            pipe( enamel, White, back, 0.24f );
            for ( int i : { 0, 10 } )
            {
                ball( enamel, White, seat[i].x, seat[i].y, seat[i].z, { 0.33f, 0.33f, 0.33f }, 0.0f, 12 );
                ball( enamel, White, back[i].x, back[i].y, back[i].z, { 0.24f, 0.24f, 0.24f }, 0.0f, 12 );
            }
        }
        lathe( enamel, White, 0.0f, 0.08f, 0.0f,
               { { 0.55f, 0.0f }, { 0.2f, 0.2f }, { 0.16f, 0.5f }, { 0.85f, 0.66f }, { 0.82f, 0.71f }, { 0.0f, 0.7f } },
               40 );
        for ( float r : { 0.35f, 0.55f } ) arc( enamel, Cream, 0.0f, 0.8f, 0.0f, r, 0.0f, 2.0f * PI, 0.006f );
        column( 0.0f, 1.35f, 0.0f, 0.14f, 0.14f, Pure );
        arc( enamel, White, 0.0f, 3.0f, 0.0f, 1.5f, 0.0f, 2.0f * PI, 0.09f );
        for ( int i = 0; i < 16; ++i )
            glow( 1.5f * cosf( i * PI / 8.0f ), 2.92f, 1.5f * sinf( i * PI / 8.0f ), { 0.1f, 0.015f, 0.1f }, Pure );
        light( 0.0f, 2.4f, 0.0f, "white", 4.2f, 5.0f );
        for ( float x : { -2.2f, 2.2f } ) light( x, 1.8f, 1.6f, "cold", 2.0f, 3.2f );
        block( 0.0f, 0.0f, 0.8f );
    }
    else if ( name == "sg_chairs" )
    {
        // The lot council's chairs: rows of real wood on their dais, the hundred and first at the end of the first row
        // with a lamp of its own; behind them the double doors of the hall, the flags beside.
        for ( int row = 0; row < 3; ++row )
        {
            const float z = 2.6f - row * 0.85f, y = row * 0.2f;
            if ( row ) soft( enamel, Wine, place( 0.0f, y * 0.5f, z ), 5.6f, y * 0.5f, 0.42f, 0.02f );
            box( metal, Brass, place( 0.0f, y + 0.008f, z + 0.4f ), 5.6f, 0.008f, 0.02f );
            for ( int i = 0; i < 14; ++i )
            {
                const float x = -5.2f + i * 0.8f;
                if ( fabsf( x ) < 0.7f ) continue;   // the aisle to the doors
                const Matrix m = place( x, y, z );
                for ( float sx : { -0.2f, 0.2f } )
                    for ( float sz : { -0.18f, 0.18f } )
                        box( enamel, Teak, by( m, sx, 0.22f, sz ), 0.028f, 0.22f, 0.028f );
                soft( enamel, Teak, by( m, 0.0f, 0.46f, 0.0f ), 0.25f, 0.035f, 0.23f, 0.015f );
                soft( cloth, Port, by( m, 0.0f, 0.51f, 0.02f ), 0.19f, 0.02f, 0.17f, 0.015f );
                for ( float sx : { -0.2f, 0.2f } ) box( enamel, Teak, by( m, sx, 0.78f, 0.21f ), 0.028f, 0.3f, 0.025f );
                soft( enamel, Teak, by( m, 0.0f, 1.0f, 0.21f ), 0.24f, 0.085f, 0.025f, 0.015f );
                box( metal, Brass, by( m, 0.0f, 1.0f, 0.24f ), 0.06f, 0.035f, 0.004f );
                block( x, z, 0.3f );
            }
        }
        // The 101st, apart, on its brass ring.
        cyl( metal, Brass, 0.0f, 0.0f, 3.5f, 0.55f, 0.04f, 28 );
        for ( float sx : { -0.22f, 0.22f } )
            for ( float sz : { -0.19f, 0.19f } )
                box( enamel, Teak, place( sx, 0.25f, 3.5f + sz ), 0.03f, 0.22f, 0.03f );
        soft( enamel, Teak, place( 0.0f, 0.49f, 3.5f ), 0.28f, 0.035f, 0.25f, 0.015f );
        soft( enamel, Teak, place( 0.0f, 0.98f, 3.72f ), 0.28f, 0.34f, 0.03f, 0.02f );
        show( "sg_101", place( 0.0f, 1.08f, 3.76f ), 0.0f, 0.18f, 0.14f, 0.004f, false );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, JadeDark, place( s * 0.72f, 1.75f, 0.14f ), 0.68f, 1.35f, 0.09f, 0.03f );
            for ( float y : { 0.75f, 1.75f, 2.75f } )
                box( metal, Brass, place( s * 0.72f, y, 0.245f ), 0.66f, 0.035f, 0.008f );
            hoop( metal, Brass, s * 0.2f, 1.5f, 0.27f, 0.11f, 0.0f, 2.0f * PI, 0.025f );
            soft( enamel, Cream, place( s * 1.62f, 1.7f, 0.2f ), 0.16f, 1.7f, 0.18f, 0.05f );
            globe( s * 1.62f, 3.55f, 0.3f );
        }
        for ( int i = 0; i < 6; ++i )
            portFlag( i, i < 3 ? -5.0f + i * 1.15f : 2.7f + ( i - 3 ) * 1.15f, 2.3f, 0.12f, 0.44f, 0.7f );
        light( 0.0f, 3.0f, 4.0f, "soft", 4.6f, 5.4f );
        for ( float x : { -4.0f, 4.0f } ) light( x, 2.8f, 2.6f, "soft", 3.4f, 5.4f );
        block( 0.0f, 3.5f, 0.45f );
    }
    else if ( name == "sg_umbrellas" )
    {
        // Canvas bags and map tubes of those who came from far.
        soft( enamel, Slate, place( 0.0f, 0.08f, 0.45f ), 0.9f, 0.08f, 0.36f, 0.03f );
        for ( int i = 0; i < 4; ++i )
            soft( cloth, i % 2 ? Canvas : Port, place( -0.65f + i * 0.44f, 0.38f, 0.45f, rnd( i + v ) - 0.5f ), 0.17f,
                  0.22f, 0.2f, 0.12f );
        for ( int i = 0; i < 3; ++i )
            cyl( enamel, i % 2 ? Wine : Jade, 0.55f + i * 0.1f, 0.16f, 0.2f, 0.045f, 0.8f + 0.12f * i, 10 );
        block( 0.0f, 0.45f, 0.6f );
    }
    else if ( name == "sg_bench" )
    {
        // A waiting bench of the house: green leather on a brass frame.
        for ( float x : { -0.9f, 0.9f } )
        {
            pipe(
                metal, Brass,
                { { x, 0.0f, 0.62f }, { x, 0.62f, 0.62f }, { x, 0.62f, 0.18f }, { x, 1.05f, 0.1f }, { x, 0.0f, 0.1f } },
                0.03f );
        }
        soft( cloth, Jade, place( 0.0f, 0.46f, 0.4f ), 0.88f, 0.07f, 0.25f, 0.06f );
        soft( cloth, Jade, place( 0.0f, 0.86f, 0.16f ), 0.88f, 0.2f, 0.06f, 0.05f );
        for ( int i = 0; i < 6; ++i ) drum( metal, Brass, -0.7f + i * 0.28f, 0.86f, 0.23f, 0.022f, 0.012f, 0.0f, 8 );
        block( -0.45f, 0.4f, 0.4f );
        block( 0.45f, 0.4f, 0.4f );
    }
    else if ( name == "sg_casks" )
    {
        // The cellar's pewter casks on their cradle, taps to the front.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.68f + i * 0.68f;
            drum( metal, Pewter, x, 0.55f, 0.45f, 0.3f, 0.66f, 0.0f, 20 );
            for ( float z : { 0.22f, 0.68f } ) drum( metal, Brass, x, 0.55f, z, 0.315f, 0.035f, 0.0f, 20 );
            pipe( metal, Brass, { { x, 0.42f, 0.8f }, { x, 0.42f, 0.9f }, { x, 0.34f, 0.92f } }, 0.02f );
            box( metal, Iron, place( x, 0.14f, 0.45f ), 0.24f, 0.14f, 0.34f );
        }
        block( -0.5f, 0.45f, 0.5f );
        block( 0.5f, 0.45f, 0.5f );
    }
    else if ( name == "sg_panels" )
    {
        // Panelling of the house: cream above, wine red below, brass strips between the fields.
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -1.35f + i * 0.9f;
            soft( enamel, Port, place( x, 0.62f, 0.07f ), 0.43f, 0.6f, 0.035f, 0.012f );
            soft( enamel, Cream, place( x, 1.92f, 0.07f ), 0.43f, 0.66f, 0.035f, 0.012f );
            soft( enamel, Port, place( x, 1.92f, 0.11f ), 0.27f, 0.46f, 0.008f, 0.006f );
        }
        for ( float y : { 0.04f, 1.24f, 2.62f } ) box( metal, Brass, place( 0.0f, y, 0.13f ), 1.82f, 0.035f, 0.012f );
        for ( int i = 0; i <= 4; ++i )
            box( metal, Brass, place( -1.8f + i * 0.9f, 1.32f, 0.12f ), 0.022f, 1.3f, 0.012f );
        block( 0.0f, 0.08f, 0.1f );
    }
    else if ( name == "sg_post" )
    {
        // The pigeonholes of the house post, papers sticking out of them.
        soft( enamel, Wine, place( 0.0f, 1.1f, 0.2f ), 0.95f, 0.75f, 0.18f, 0.03f );
        for ( int r = 0; r < 4; ++r )
            for ( int c = 0; c < 6; ++c )
            {
                const float x = -0.75f + c * 0.3f, y = 0.6f + r * 0.34f;
                box( metal, Black, place( x, y, 0.385f ), 0.12f, 0.13f, 0.004f );
                if ( rnd( r * 6 + c + v ) > 0.4f )
                    box( enamel, Cream, place( x, y - 0.07f, 0.41f, 0.0f ), 0.09f, 0.025f + 0.03f * rnd( r + c * 7 ),
                         0.03f );
            }
        for ( float x : { -0.8f, 0.8f } ) box( metal, Brass, place( x, 0.18f, 0.2f ), 0.035f, 0.18f, 0.14f );
        block( 0.0f, 0.2f, 0.6f );
    }
    else
        return false;
    if ( name == "sg_drum" ) grow( from, 1.25f );
    if ( name == "sg_ship" ) grow( from, 1.20f );
    return true;
}

}   // namespace spaceopera

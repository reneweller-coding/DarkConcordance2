/**
 * @file LevelArchive.cpp
 * @brief   What the rooms of the archive of the switched-off are known by (sets/archive.txt, sets/archive2.txt): the
 *          sledge lock, the keeper's warm room, the cooling bath, the engraving bench, the shelf canyon with its small
 *          warm plaque lights, the rolling ladder, the shelf left empty, the oldest cases, plaque 1877 pulled out, the
 *          compressors under ice, the helium tanks, the defence desk and the memorial wall. In the return the same
 *          pieces stand wired (variant 1), and five more: the broken lock, the waking station, the fuse board, the
 *          keeper's barricade and the thawed puddle.
 * @details Built with a piece's frame (LevelPieces.h). Variant 1 of a shelf piece: charges and their wire on it.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::archive( const std::string &name, unsigned v )
{
    const Color   Navy = { 34, 48, 72, 255 }, Deep = { 16, 22, 36, 255 }, Frost = { 214, 228, 240, 255 };
    const Color   Silver = { 168, 182, 196, 255 }, Brass = { 176, 152, 102, 255 }, Ice = { 170, 208, 232, 255 };
    const Color   Blue = { 64, 108, 150, 255 }, Wool = { 140, 70, 48, 255 }, Cream = { 214, 204, 176, 255 };
    const Color   Rust = { 172, 92, 50, 255 }, Night = { 22, 26, 34, 255 }, Hazard = { 222, 168, 40, 255 };
    const Vector4 Plaque = { 3.2f, 1.9f, 0.62f, 0.0f }, Lamp = { 3.4f, 3.6f, 4.0f, 0.0f },
                  Heat = { 5.0f, 1.8f, 0.35f, 0.0f }, Stop = { 5.2f, 0.3f, 0.12f, 0.0f },
                  Go = { 0.4f, 3.4f, 1.1f, 0.0f };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    const bool wired = v == 1u;

    // Frost lying on a top edge.
    auto frost = [&]( float x, float y, float z, float hx, float hz )
    { soft( enamel, Frost, place( x, y, z ), hx, 0.028f, hz, 0.025f ); };
    // An icicle hanging from y, so long.
    auto icicle = [&]( float x, float y, float z, float len )
    { lathe( enamel, Ice, x, y - len, z, { { 0.0f, 0.0f }, { 0.025f, len * 0.45f }, { 0.075f, len } }, 8 ); };
    // A charge: an orange block taped to a face, its lamp red.
    auto charge = [&]( float x, float y, float z )
    {
        soft( enamel, Rust, place( x, y, z ), 0.14f, 0.1f, 0.06f, 0.02f );
        box( enamel, Night, place( x, y, z + 0.065f ), 0.15f, 0.018f, 0.004f );
        glow( x + 0.07f, y + 0.06f, z + 0.08f, { 0.034f, 0.034f, 0.018f }, Stop );
    };
    // A wire from charge to charge, sagging.
    auto wire = [&]( Vector3 a, Vector3 b, float sag )
    {
        const Vector3 m = { ( a.x + b.x ) * 0.5f, ( a.y + b.y ) * 0.5f - sag, ( a.z + b.z ) * 0.5f + 0.08f };
        pipe( enamel, { 190, 46, 34, 255 }, { a, m, b }, 0.016f );
    };
    // A wall of the stored minds: uprights, boards, in every slot a core block with its plaque and its little light.
    // `dark`: no lights and half the slots empty. `gap`: that column and row left out.
    auto shelves =
        [&]( float cx, float z, float half, int rows, float rowHigh, bool dark, int seed, float gapX, float gapY )
    {
        const int   cols = std::max( 2, (int)( half * 2.0f / 0.46f ) );
        const float wide = half * 2.0f / cols, top = 0.22f + rows * rowHigh;
        box( enamel, Deep, place( cx, top * 0.5f, z - 0.26f ), half, top * 0.5f, 0.05f );
        for ( int i = 0; i <= cols; i += 4 )
        {
            const float x = cx - half + std::min( i, cols ) * wide;
            soft( enamel, Navy, place( x, top * 0.5f + 0.08f, z + 0.02f ), 0.065f, top * 0.5f + 0.08f, 0.3f, 0.025f );
            frost( x, top + 0.18f, z + 0.02f, 0.09f, 0.32f );
        }
        soft( enamel, Navy, place( cx, 0.11f, z ), half + 0.1f, 0.11f, 0.34f, 0.03f );
        for ( int r = 0; r <= rows; ++r )
        {
            const float y = 0.22f + r * rowHigh;
            box( metal, Silver, place( cx, y, z + 0.04f ), half, 0.022f, 0.27f );
            if ( r == rows ) frost( cx, y + 0.045f, z + 0.05f, half, 0.26f );
        }
        for ( int r = 0; r < rows; ++r )
            for ( int c = 0; c < cols; ++c )
            {
                const float    x = cx - half + ( c + 0.5f ) * wide, y = 0.22f + r * rowHigh;
                const unsigned k = (unsigned)( seed * 977 + r * 61 + c );
                if ( fabsf( x - gapX ) < wide * 1.6f && fabsf( y - gapY ) < rowHigh * 1.2f ) continue;
                if ( dark && rnd( k ) < 0.55f )
                {
                    box( metal, Silver, place( x, y + 0.06f, z + 0.1f ), 0.04f, 0.03f, 0.05f );   // a bare socket
                    continue;
                }
                soft( enamel, rnd( k + 1 ) < 0.18f ? Blue : Navy, place( x, y + rowHigh * 0.46f, z - 0.02f ),
                      wide * 0.4f, rowHigh * 0.37f, 0.2f, 0.035f );
                box( metal, Brass, place( x, y + rowHigh * 0.27f, z + 0.19f ), wide * 0.3f, rowHigh * 0.13f, 0.006f );
                if ( !dark && rnd( k + 2 ) < 0.82f )
                    glow( x, y + rowHigh * 0.58f, z + 0.195f, { wide * 0.17f, 0.028f, 0.006f }, Plaque );
                if ( rnd( k + 3 ) > 0.93f ) icicle( x, y + rowHigh - 0.02f, z + 0.28f, 0.16f );
                if ( wired && rnd( k + 4 ) > 0.93f )
                {
                    charge( x, y + rowHigh * 0.45f, z + 0.26f );
                    wire( { x, y + rowHigh * 0.45f, z + 0.3f }, { x + wide * 3.0f, y + rowHigh * 0.2f, z + 0.3f },
                          0.28f );
                }
            }
    };
    // A round gas tank standing, domed at both ends, a band and a valve, frost down one side.
    auto tank = [&]( float x, float z, float r, float high, Color coat )
    {
        cyl( metal, Night, x, 0.0f, z, r * 0.7f, 0.18f, 16 );
        lathe( enamel, coat, x, 0.16f, z,
               { { 0.0f, 0.0f },
                 { r * 0.75f, 0.06f },
                 { r, 0.3f },
                 { r, high - 0.3f },
                 { r * 0.75f, high - 0.06f },
                 { 0.0f, high } },
               24 );
        for ( float h : { 0.5f, high - 0.45f } ) cyl( metal, Silver, x, h + 0.16f, z, r + 0.02f, 0.08f, 24 );
        cyl( metal, Brass, x, high + 0.14f, z, 0.07f, 0.22f, 10 );
        hoop( metal, Hazard, x, high + 0.4f, z, 0.13f, 0.0f, 2.0f * PI, 0.022f );
        ball( enamel, Frost, x - r * 0.55f, high * 0.45f, z + r * 0.68f, { r * 0.28f, high * 0.2f, r * 0.2f }, 0.3f );
    };
    // A small brass plate with its little light, on a face.
    auto plate = [&]( float x, float y, float z, bool lit )
    {
        box( metal, Brass, place( x, y, z ), 0.14f, 0.075f, 0.008f );
        if ( lit ) glow( x, y + 0.1f, z + 0.004f, { 0.07f, 0.018f, 0.006f }, Plaque );
    };

    m_painted = true;
    if ( name == "ar_sledlock" )
    {
        // The lock the sledges come through: a great round-shouldered gate, one leaf drawn aside, cold light behind;
        // two rails run out of it, a sledge on them with its sealed cores under straps.
        soft( enamel, Navy, place( 0.0f, 2.0f, 0.14f ), 3.3f, 2.0f, 0.16f, 0.12f );
        box( enamel, Night, place( 0.0f, 1.6f, 0.3f ), 2.2f, 1.6f, 0.02f );
        glow( 0.9f, 1.6f, 0.33f, { 1.15f, 1.4f, 0.01f }, { 0.55f, 1.0f, 1.5f, 0.0f } );
        for ( int i = 0; i < 6; ++i )   // the leaf, ribbed, half open
            soft( enamel, i % 2 ? Silver : Blue, place( -1.85f + i * 0.34f, 1.6f, 0.42f ), 0.16f, 1.55f, 0.09f, 0.04f );
        wheel( Hazard, -0.9f, 1.5f, 0.56f, 0.4f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Silver, place( s * 2.45f, 1.75f, 0.42f ), 0.26f, 1.75f, 0.28f, 0.08f );
            for ( int i = 0; i < 6; ++i )
                box( enamel, i % 2 ? Night : Hazard, place( s * 2.45f, 0.14f + i * 0.14f, 0.72f ), 0.27f, 0.065f,
                     0.01f );
            glow( s * 2.45f, 3.62f, 0.45f, { 0.14f, 0.08f, 0.14f }, s < 0.0f ? Stop : Go );
            box( metal, Silver, place( s * 0.55f, 0.045f, 2.1f ), 0.06f, 0.045f, 1.9f );   // the rails
        }
        soft( enamel, Silver, place( 0.0f, 3.5f, 0.45f ), 2.7f, 0.2f, 0.32f, 0.07f );
        frost( 0.0f, 3.74f, 0.45f, 2.7f, 0.34f );
        for ( int i = 0; i < 11; ++i ) icicle( -2.2f + i * 0.44f, 3.3f, 0.74f, 0.18f + 0.32f * rnd( i ) );
        for ( int i = 0; i < 8; ++i ) box( metal, Night, place( 0.0f, 0.02f, 0.6f + i * 0.45f ), 0.85f, 0.015f, 0.08f );
        // The sledge: runners curled up at the front, a ribbed bed, three cores strapped down, a lantern on its pole.
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Silver,
                  { { s * 0.62f, 0.14f, 1.6f },
                    { s * 0.62f, 0.14f, 3.55f },
                    { s * 0.62f, 0.34f, 3.95f },
                    { s * 0.62f, 0.72f, 4.0f } },
                  0.055f );
            for ( float z : { 1.8f, 2.6f, 3.4f } )
                box( metal, Iron, place( s * 0.62f, 0.3f, z ), 0.035f, 0.16f, 0.035f );
        }
        soft( enamel, Navy, place( 0.0f, 0.52f, 2.65f ), 0.82f, 0.08f, 1.15f, 0.04f );
        for ( int i = 0; i < 3; ++i )
        {
            const float z = 1.95f + i * 0.7f;
            rod( enamel, Silver, 0.0f, 0.92f, z, 0.3f, 1.2f, 20 );
            for ( float x : { -0.42f, 0.42f } ) rod( metal, Brass, x, 0.92f, z, 0.315f, 0.08f, 20 );
            glow( 0.0f, 0.92f, z + 0.31f, { 0.22f, 0.05f, 0.008f }, Plaque );
            hoop( cloth, Night, 0.2f, 0.6f, z + 0.32f, 0.3f, 0.3f, 2.8f, 0.025f );
        }
        pipe( metal, Iron, { { 0.75f, 0.6f, 1.6f }, { 0.75f, 2.1f, 1.6f } }, 0.035f );
        ball( enamel, Cream, 0.75f, 2.18f, 1.6f, { 0.13f, 0.16f, 0.13f } );
        glow( 0.75f, 2.18f, 1.74f, { 0.07f, 0.08f, 0.01f }, Heat );
        light( 0.8f, 2.3f, 2.2f, "soft", 4.0f, 4.4f );
        light( 0.9f, 2.0f, 1.0f, "cold", 4.5f, 4.6f );
        light( -2.4f, 2.6f, 1.4f, "white", 2.6f, 3.6f );
        for ( float x : { -2.4f, -1.0f, 0.4f, 2.4f } ) block( x, 0.4f, 0.55f );
        for ( float z : { 1.9f, 2.7f, 3.5f } ) block( 0.0f, z, 0.7f );
    }
    else if ( name == "ar_keeper" )
    {
        // The keeper's one warm room: a padded wall with a port, a bunk under a red blanket, a table with its lamp and
        // the kettle on its ring, a heater glowing, a shelf of tins and photographs, a chair with the coat over it.
        box( cloth, { 104, 84, 62, 255 }, place( 0.0f, 0.01f, 1.55f ), 3.4f, 0.01f, 1.5f );
        for ( int i = 0; i < 9; ++i )
            soft( cloth, i % 2 ? Color{ 176, 138, 96, 255 } : Color{ 160, 122, 84, 255 },
                  place( -3.0f + i * 0.75f, 1.35f, 0.08f ), 0.35f, 1.3f, 0.1f, 0.08f );
        rod( metal, Brass, 0.0f, 2.74f, 0.12f, 0.07f, 6.8f, 10 );
        // The bunk.
        soft( enamel, Navy, place( -2.25f, 0.34f, 0.72f ), 1.15f, 0.14f, 0.55f, 0.05f );
        soft( cloth, Cream, place( -2.25f, 0.56f, 0.72f ), 1.08f, 0.09f, 0.5f, 0.07f );
        soft( cloth, Wool, place( -1.9f, 0.68f, 0.76f ), 0.76f, 0.07f, 0.54f, 0.06f );
        soft( cloth, Frost, place( -3.05f, 0.72f, 0.66f ), 0.24f, 0.1f, 0.34f, 0.08f );
        for ( float x : { -3.3f, -1.2f } ) box( metal, Iron, place( x, 0.55f, 0.72f ), 0.035f, 0.55f, 0.52f );
        // The table with the lamp and the kettle.
        soft( enamel, Cream, place( 0.35f, 0.8f, 1.0f ), 0.85f, 0.045f, 0.55f, 0.03f );
        for ( float x : { -0.35f, 1.05f } ) box( metal, Iron, place( x, 0.4f, 1.0f ), 0.045f, 0.4f, 0.45f );
        cyl( metal, Brass, -0.15f, 0.845f, 0.75f, 0.1f, 0.05f, 12 );
        pipe( metal, Brass, { { -0.15f, 0.85f, 0.75f }, { -0.15f, 1.45f, 0.75f }, { 0.08f, 1.6f, 0.9f } }, 0.02f );
        lathe( enamel, { 214, 130, 56, 255 }, 0.1f, 1.42f, 0.92f,
               { { 0.24f, 0.0f }, { 0.1f, 0.2f }, { 0.0f, 0.21f } } );
        glow( 0.1f, 1.43f, 0.92f, { 0.13f, 0.012f, 0.13f }, Heat );
        cyl( metal, Night, 0.85f, 0.845f, 0.9f, 0.19f, 0.07f, 16 );
        glow( 0.85f, 0.93f, 1.1f, { 0.1f, 0.012f, 0.008f }, Heat );
        ball( metal, Silver, 0.85f, 1.08f, 0.9f, { 0.19f, 0.16f, 0.19f }, 0.0f, 12 );
        pipe( metal, Silver, { { 0.98f, 1.08f, 0.96f }, { 1.2f, 1.22f, 1.06f } }, 0.028f );
        for ( int i = 0; i < 4; ++i )
            ball( enamel, Frost, 1.22f + i * 0.04f, 1.36f + i * 0.17f, 1.08f,
                  { 0.05f + i * 0.02f, 0.06f, 0.05f + i * 0.02f }, 0.4f );
        cyl( enamel, Wool, 0.5f, 0.845f, 1.3f, 0.07f, 0.12f, 10 );
        cyl( enamel, Blue, 0.05f, 0.845f, 1.25f, 0.07f, 0.12f, 10 );
        // The chair, pushed back, the long coat over it.
        soft( enamel, Navy, place( 0.3f, 0.5f, 2.05f, 0.2f ), 0.3f, 0.05f, 0.3f, 0.04f );
        soft( cloth, { 56, 84, 72, 255 }, place( 0.34f, 0.92f, 2.34f, 0.2f, -0.1f ), 0.34f, 0.46f, 0.07f, 0.07f );
        box( metal, Iron, place( 0.3f, 0.25f, 2.05f ), 0.04f, 0.25f, 0.04f );
        // The heater: ribbed, glowing through its slats.
        soft( enamel, Night, place( 2.3f, 0.55f, 0.55f ), 0.62f, 0.55f, 0.3f, 0.06f );
        for ( int i = 0; i < 6; ++i ) glow( 2.3f, 0.22f + i * 0.13f, 0.86f, { 0.48f, 0.026f, 0.006f }, Heat );
        pipe( metal, Iron, { { 2.3f, 1.1f, 0.4f }, { 2.3f, 2.2f, 0.3f }, { 3.2f, 2.5f, 0.2f } }, 0.09f );
        // The shelf: tins, books of the keeper, photographs pinned above.
        box( enamel, Cream, place( 2.1f, 1.75f, 0.32f ), 1.1f, 0.03f, 0.18f );
        for ( int i = 0; i < 7; ++i )
            cyl( enamel, i % 3 == 0 ? Wool : ( i % 3 == 1 ? Blue : Cream ), 1.2f + i * 0.29f, 1.78f, 0.32f, 0.11f,
                 0.18f + 0.1f * rnd( i ), 10 );
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -0.7f + ( i % 4 ) * 0.44f, y = 1.7f + ( i / 4 ) * 0.42f;
            box( enamel, Frost, place( x, y, 0.2f + 0.002f * i ), 0.16f, 0.14f, 0.004f );
            box( enamel, i % 2 ? Color{ 130, 110, 90, 255 } : Color{ 80, 100, 124, 255 },
                 place( x, y + 0.02f, 0.21f + 0.002f * i ), 0.12f, 0.09f, 0.003f );
        }
        light( 0.1f, 1.9f, 1.5f, "soft", 6.5f, 5.0f );
        light( 2.3f, 0.8f, 1.4f, "fire", 3.6f, 3.6f, 0.2f );
        light( -2.2f, 2.3f, 1.4f, "soft", 2.8f, 3.6f );
        for ( float x : { -2.8f, -1.7f } ) block( x, 0.7f, 0.65f );
        block( 0.35f, 1.0f, 0.8f );
        block( 2.3f, 0.6f, 0.65f );
    }
    else if ( name == "ar_bath" )
    {
        // The cooling bath a mind is frozen in: a long trough of lit coolant, the lid raised on its arms, over it the
        // hoist with a core in its cradle going down, coolant mains from the side.
        soft( enamel, Silver, place( 0.0f, 0.2f, 0.0f ), 2.9f, 0.2f, 1.05f, 0.07f );
        for ( float z : { -0.95f, 0.95f } ) soft( enamel, Navy, place( 0.0f, 0.7f, z ), 2.9f, 0.34f, 0.13f, 0.06f );
        for ( float x : { -2.78f, 2.78f } ) soft( enamel, Navy, place( x, 0.7f, 0.0f ), 0.14f, 0.34f, 0.85f, 0.06f );
        glow( 0.0f, 0.82f, 0.0f, { 2.62f, 0.02f, 0.8f }, { 0.12f, 1.05f, 1.45f, 0.0f } );
        for ( int i = 0; i < 16; ++i )   // skin of ice on the coolant
            ball( enamel, Frost, -2.4f + 4.8f * rnd( i ), 0.85f, -0.65f + 1.3f * rnd( i + 40 ),
                  { 0.12f + 0.16f * rnd( i + 80 ), 0.025f, 0.1f + 0.1f * rnd( i + 90 ) }, 0.5f );
        frost( 0.0f, 1.07f, 0.95f, 2.9f, 0.15f );
        frost( 0.0f, 1.07f, -0.95f, 2.9f, 0.15f );
        for ( int i = 0; i < 9; ++i ) icicle( -2.4f + i * 0.6f, 0.66f, 1.12f, 0.18f + 0.3f * rnd( i + 7 ) );
        // The hoist: two uprights, the beam, the chain, the cradle with its core.
        for ( float x : { -2.4f, 2.4f } )
        {
            soft( enamel, Hazard, place( x, 1.75f, -1.35f ), 0.13f, 1.75f, 0.13f, 0.03f );
            box( metal, Night, place( x, 0.06f, -1.35f ), 0.3f, 0.06f, 0.3f );
        }
        girder( metal, Silver, 0.0f, 3.55f, -1.35f, 2.55f, 0.15f, 0.2f );
        soft( enamel, Hazard, place( 0.3f, 3.35f, -1.0f ), 0.3f, 0.14f, 0.5f, 0.05f );
        for ( float x : { 0.05f, 0.55f } ) pipe( metal, Night, { { x, 3.3f, -0.1f }, { x, 1.95f, -0.1f } }, 0.02f );
        soft( metal, Brass, place( 0.3f, 1.9f, -0.1f ), 0.55f, 0.05f, 0.35f, 0.02f );
        rod( enamel, Navy, 0.3f, 1.55f, -0.1f, 0.3f, 0.9f, 20 );
        for ( float x : { -0.18f, 0.78f } ) rod( metal, Silver, x, 1.55f, -0.1f, 0.33f, 0.08f, 20 );
        glow( 0.3f, 1.55f, 0.21f, { 0.3f, 0.07f, 0.008f }, Plaque );
        for ( float x : { -0.2f, 0.8f } ) box( metal, Brass, place( x, 1.75f, -0.1f ), 0.02f, 0.2f, 0.02f );
        // The mains and their valve.
        for ( float y : { 0.45f, 0.85f } )
            pipe( metal, y > 0.6f ? Blue : Silver,
                  { { 2.9f, y, -0.4f }, { 3.6f, y, -0.4f }, { 3.6f, y, -1.6f }, { 2.0f, y, -1.6f } }, 0.13f );
        wheel( Hazard, 3.6f, 0.85f, 0.0f, 0.24f );
        // The desk at the end with the freezing curve.
        soft( enamel, Cream, place( -3.55f, 0.62f, 0.3f ), 0.42f, 0.62f, 0.4f, 0.06f );
        show( "ar_curve", place( -3.55f, 1.32f, 0.3f, 0.0f, -0.6f ), 0.0f, 0.36f, 0.24f, 0.01f, false );
        light( 0.0f, 1.5f, 0.4f, "teal", 4.4f, 4.4f );
        light( 1.8f, 2.6f, 1.6f, "white", 3.0f, 4.0f );
        light( -3.2f, 2.2f, 1.0f, "cold", 2.0f, 3.0f );
        for ( float x : { -2.2f, -0.75f, 0.75f, 2.2f } ) block( x, 0.0f, 1.05f );
        block( -3.55f, 0.3f, 0.5f );
    }
    else if ( name == "ar_engraver" )
    {
        // Where the plaques are cut: a long bench, the engraving head on its rail over a brass plate, sparks, plates in
        // racks behind, the finished ones laid out in a row.
        box( enamel, Navy, place( 0.0f, 1.6f, 0.06f ), 3.2f, 1.6f, 0.06f );
        for ( int r = 0; r < 4; ++r )
            for ( int c = 0; c < 12; ++c )
                if ( rnd( r * 13 + c ) > 0.22f )
                {
                    box( metal, r % 2 ? Brass : Silver, place( -2.75f + c * 0.5f, 1.55f + r * 0.38f, 0.16f ), 0.2f,
                         0.14f, 0.012f );
                    box( enamel, Night, place( -2.75f + c * 0.5f, 1.4f + r * 0.38f, 0.2f ), 0.22f, 0.014f, 0.06f );
                }
        soft( enamel, Silver, place( 0.0f, 0.86f, 0.95f ), 3.0f, 0.07f, 0.6f, 0.03f );
        for ( float x : { -2.8f, -0.9f, 0.9f, 2.8f } ) box( metal, Night, place( x, 0.4f, 0.95f ), 0.07f, 0.4f, 0.5f );
        // The rail and the head.
        for ( float x : { -1.7f, 1.3f } ) box( metal, Iron, place( x, 1.25f, 0.6f ), 0.06f, 0.34f, 0.06f );
        rod( metal, Silver, -0.2f, 1.6f, 0.6f, 0.06f, 3.2f, 10 );
        soft( enamel, Hazard, place( 0.0f, 1.58f, 0.8f ), 0.24f, 0.16f, 0.3f, 0.05f );
        pipe( metal, Night, { { 0.0f, 1.48f, 1.0f }, { 0.0f, 1.1f, 1.02f } }, 0.05f );
        box( metal, Brass, place( 0.0f, 0.95f, 1.02f ), 0.55f, 0.02f, 0.34f );
        glow( 0.0f, 1.02f, 1.02f, { 0.05f, 0.05f, 0.05f }, { 6.0f, 5.0f, 2.2f, 0.0f } );
        for ( int i = 0; i < 9; ++i )
            glow( 0.3f * ( rnd( i + 3 ) - 0.5f ), 0.98f + 0.3f * rnd( i + 13 ), 1.02f + 0.3f * ( rnd( i + 23 ) - 0.5f ),
                  { 0.012f, 0.012f, 0.012f }, Heat );
        show( "ar_plaque", place( 0.0f, 0.975f, 1.02f ), 0.0f, 0.5f, 0.3f, 0.005f, true );
        // Finished ones in a row, blanks stacked, the magnifier on its arm, a stool.
        for ( int i = 0; i < 4; ++i )
            show( "ar_plaque", place( -2.55f + i * 0.45f, 0.94f, 1.15f, 0.1f * ( rnd( i ) - 0.5f ) ), 0.0f, 0.2f, 0.13f,
                  0.004f, true );
        for ( int i = 0; i < 9; ++i )
            box( metal, i % 2 ? Brass : Silver, place( 2.3f, 0.95f + i * 0.03f, 0.9f, 0.05f * ( rnd( i ) - 0.5f ) ),
                 0.34f, 0.012f, 0.24f );
        pipe( metal, Silver, { { 1.7f, 0.93f, 0.55f }, { 1.7f, 1.75f, 0.55f }, { 1.05f, 1.55f, 0.95f } }, 0.028f );
        hoop( metal, Brass, 0.95f, 1.45f, 1.02f, 0.2f, 0.0f, 2.0f * PI, 0.035f );
        cyl( metal, Iron, 0.5f, 0.0f, 2.0f, 0.06f, 0.5f, 10 );
        soft( cloth, Wool, place( 0.5f, 0.55f, 2.0f ), 0.28f, 0.07f, 0.28f, 0.07f );
        light( 0.1f, 2.1f, 1.6f, "white", 4.2f, 3.8f );
        light( 0.0f, 1.2f, 1.3f, "amber", 2.2f, 2.6f, 0.6f );
        light( -2.4f, 2.3f, 1.6f, "soft", 2.2f, 3.4f );
        for ( float x : { -2.2f, -0.7f, 0.8f, 2.3f } ) block( x, 0.9f, 0.75f );
    }
    else if ( name == "ar_register" )
    {
        // The register: a long cabinet of small drawers, one pulled with its cards, over it the plan of the rows.
        soft( enamel, Navy, place( 0.0f, 1.05f, 0.45f ), 3.1f, 1.05f, 0.4f, 0.04f );
        for ( int r = 0; r < 6; ++r )
            for ( int c = 0; c < 15; ++c )
            {
                const float x = -2.8f + c * 0.4f, y = 0.24f + r * 0.32f;
                soft( enamel, ( r + c ) % 7 == 0 ? Silver : Blue, place( x, y, 0.86f ), 0.18f, 0.14f, 0.02f, 0.02f );
                box( metal, Brass, place( x, y + 0.02f, 0.885f ), 0.08f, 0.035f, 0.004f );
            }
        frost( 0.0f, 2.14f, 0.45f, 3.1f, 0.42f );
        soft( enamel, Blue, place( 0.8f, 1.2f, 1.25f ), 0.18f, 0.12f, 0.42f, 0.02f );
        for ( int i = 0; i < 12; ++i )
            box( enamel, Cream, place( 0.8f, 1.36f, 0.96f + i * 0.055f, 0.0f, 0.12f ), 0.14f, 0.09f, 0.006f );
        show( "ar_rows", place( 0.0f, 2.85f, 0.1f ), 0.0f, 2.2f, 0.62f, 0.03f, false );
        box( enamel, Night, place( 0.0f, 2.85f, 0.05f ), 2.3f, 0.7f, 0.04f );
        light( 0.0f, 2.6f, 1.7f, "soft", 3.6f, 4.2f );
        light( 2.6f, 1.6f, 1.6f, "teal", 1.8f, 3.0f );
        for ( float x : { -2.3f, -0.8f, 0.8f, 2.3f } ) block( x, 0.5f, 0.7f );
    }
    else if ( name == "ar_canyon" )
    {
        // The canyon: a shelf wall up into the dark, a second, lower one before it with a way through its middle, on
        // the floor between them the frost trodden into a path, cable trunks overhead.
        shelves( 0.0f, 0.42f, 4.6f, 9, 0.46f, false, 1, 99.0f, 99.0f );
        shelves( -2.95f, 3.35f, 1.65f, 3, 0.44f, false, 2, 99.0f, 99.0f );
        shelves( 2.95f, 3.35f, 1.65f, 3, 0.44f, false, 3, 99.0f, 99.0f );
        for ( int i = 0; i < 14; ++i )
            soft( enamel, Frost, place( -4.0f + i * 0.62f, 0.008f, 1.9f + 0.25f * ( rnd( i ) - 0.5f ), rnd( i + 5 ) ),
                  0.26f + 0.16f * rnd( i + 9 ), 0.008f, 0.14f, 0.006f );
        for ( float x : { -4.7f, 4.7f } )
        {
            soft( enamel, Navy, place( x, 2.5f, 0.4f ), 0.16f, 2.5f, 0.42f, 0.04f );
            glow( x, 4.7f, 0.86f, { 0.05f, 0.14f, 0.02f }, Lamp );
        }
        for ( int i = 0; i < 3; ++i )
            pipe( metal, Night,
                  { { -4.7f, 4.75f + i * 0.14f, 0.5f },
                    { -1.5f, 4.5f + i * 0.14f, 0.7f },
                    { 1.6f, 4.62f + i * 0.14f, 0.7f },
                    { 4.7f, 4.8f + i * 0.14f, 0.5f } },
                  0.05f );
        light( -2.6f, 2.0f, 1.9f, "amber", 3.6f, 4.2f );
        light( 2.6f, 2.0f, 1.9f, "amber", 3.6f, 4.2f );
        light( 0.0f, 4.0f, 2.0f, "cold", 3.0f, 5.0f );
        light( 0.0f, 1.3f, 4.2f, "soft", 2.0f, 3.6f );
        for ( float x = -4.2f; x <= 4.3f; x += 1.4f ) block( x, 0.4f, 0.72f );
        for ( float x : { -4.0f, -2.9f, -1.8f, 1.8f, 2.9f, 4.0f } ) block( x, 3.35f, 0.58f );
    }
    else if ( name == "ar_ladder" )
    {
        // The rolling ladder: a shelf wall with a rail along its top, the ladder on its wheels with a small platform,
        // a core half drawn out up there, the cart for it below.
        shelves( 0.0f, 0.4f, 3.45f, 8, 0.46f, false, 4, 99.0f, 99.0f );
        rod( metal, Brass, 0.0f, 3.98f, 0.9f, 0.055f, 7.4f, 10 );
        for ( float x : { -3.6f, 0.0f, 3.6f } ) box( metal, Iron, place( x, 3.98f, 0.55f ), 0.04f, 0.04f, 0.38f );
        for ( float x : { 0.5f, 1.4f } )
        {
            pipe( metal, Hazard, { { x, 0.14f, 2.1f }, { x, 3.95f, 0.92f } }, 0.055f );
            drum( metal, Night, x, 3.98f, 0.98f, 0.13f, 0.08f, 0.0f, 16 );
            box( metal, Night, place( x, 0.11f, 2.12f ), 0.09f, 0.11f, 0.16f );
        }
        for ( int i = 1; i < 12; ++i )
            box( metal, Silver, place( 0.95f, 0.14f + i * 0.31f, 2.1f - i * 0.096f ), 0.45f, 0.022f, 0.1f );
        box( metal, Hazard, place( 0.95f, 2.45f, 1.6f ), 0.62f, 0.035f, 0.34f );
        for ( float x : { 0.36f, 1.54f } )
            pipe( metal, Silver, { { x, 2.45f, 1.9f }, { x, 3.35f, 1.9f }, { x, 3.35f, 1.2f } }, 0.028f );
        soft( enamel, Blue, place( -0.35f, 2.55f, 1.05f ), 0.22f, 0.16f, 0.38f, 0.04f );   // the core half drawn
        plate( -0.35f, 2.52f, 1.44f, true );
        // The cart.
        soft( enamel, Silver, place( -2.4f, 0.55f, 2.0f, 0.3f ), 0.75f, 0.05f, 0.45f, 0.03f );
        for ( float x : { -3.0f, -1.8f } )
            for ( float z : { 1.65f, 2.35f } )
            {
                pipe( metal, Iron, { { x, 0.14f, z }, { x, 0.55f, z } }, 0.03f );
                ball( metal, Night, x, 0.13f, z, { 0.12f, 0.12f, 0.1f } );
            }
        for ( int i = 0; i < 3; ++i )
        {
            soft( enamel, Navy, place( -2.85f + i * 0.45f, 0.79f, 2.0f, 0.3f ), 0.18f, 0.18f, 0.32f, 0.04f );
            glow( -2.85f + i * 0.45f, 0.87f, 2.36f, { 0.07f, 0.02f, 0.006f }, Plaque );
        }
        light( 0.95f, 3.2f, 2.2f, "white", 4.0f, 4.2f );
        light( -2.4f, 1.8f, 2.3f, "amber", 2.8f, 3.4f );
        for ( float x = -3.0f; x <= 3.1f; x += 1.5f ) block( x, 0.4f, 0.7f );
        block( 0.95f, 1.8f, 0.55f );
        block( -2.4f, 2.0f, 0.65f );
    }
    else if ( name == "ar_empty" )
    {
        // The shelf left empty: dark slots and bare sockets, no lights, the leads hanging; in the middle one blank
        // plate on a stand under one hard lamp, on the floor the outline the frost has not covered.
        shelves( 0.0f, 0.4f, 3.4f, 7, 0.48f, true, 5, 0.0f, 1.6f );
        box( enamel, Night, place( 0.0f, 1.75f, 0.2f ), 0.85f, 0.75f, 0.03f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -2.9f + i * 0.72f;
            pipe( enamel, i % 3 == 0 ? Wool : Night,
                  { { x, 3.5f, 0.62f },
                    { x + 0.1f, 2.4f, 0.8f },
                    { x + 0.3f * ( rnd( i ) - 0.5f ), 1.4f + rnd( i + 4 ), 0.76f } },
                  0.028f );
            box( metal, Brass, place( x + 0.3f * ( rnd( i ) - 0.5f ), 1.35f + rnd( i + 4 ), 0.76f ), 0.045f, 0.06f,
                 0.045f );
        }
        cyl( enamel, Frost, 0.0f, 0.0f, 2.0f, 1.45f, 0.012f, 40 );
        cyl( enamel, Night, 0.0f, 0.006f, 2.0f, 1.05f, 0.012f, 40 );
        arc( metal, Brass, 0.0f, 0.025f, 2.0f, 1.45f, 0.0f, 2.0f * PI, 0.025f );
        cyl( metal, Iron, 0.0f, 0.0f, 1.9f, 0.09f, 1.0f, 12 );
        const Matrix top = place( 0.0f, 1.1f, 1.9f, 0.0f, 0.55f );
        soft( metal, Brass, top, 0.62f, 0.04f, 0.42f, 0.02f );
        box( enamel, Silver, by( top, 0.0f, 0.045f, 0.0f ), 0.5f, 0.008f, 0.31f );
        column( 0.0f, 3.6f, 1.9f, 0.2f, 0.04f, Lamp );
        light( 0.0f, 2.7f, 2.1f, "white", 7.5f, 4.2f );
        light( -2.6f, 1.8f, 1.6f, "cold", 2.2f, 3.6f );
        light( 2.6f, 1.8f, 1.6f, "cold", 2.2f, 3.6f );
        for ( float x = -3.0f; x <= 3.1f; x += 1.5f ) block( x, 0.4f, 0.68f );
        block( 0.0f, 1.9f, 0.5f );
    }
    else if ( name == "ar_oldest" )
    {
        // The oldest ones in the cases they came in: seven tall glazed shells in a shallow bow, each of its own make,
        // brass caps, a dim core inside, a plate before it; a low rail round them.
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -3.6f + i * 1.2f, z = -0.85f + 0.085f * ( i - 3 ) * ( i - 3 ), r = 0.42f,
                        high = 2.1f + 0.5f * rnd( i );
            const Color cap = i % 3 == 0 ? Brass : ( i % 3 == 1 ? Color{ 142, 112, 88, 255 } : Silver );
            soft( enamel, Navy, place( x, 0.24f, z ), 0.52f, 0.24f, 0.52f, 0.08f );
            cyl( metal, cap, x, 0.48f, z, r + 0.04f, 0.2f, 24 );
            cyl( metal, cap, x, high, z, r + 0.04f, 0.16f, 24 );
            lathe( enamel, cap, x, high + 0.16f, z, { { r, 0.0f }, { r * 0.6f, 0.2f }, { 0.0f, 0.28f } }, 24 );
            for ( int k = 0; k < 4; ++k )   // the glazing bars
            {
                const float a = 0.55f + k * 1.15f;
                box( metal, cap, place( x + r * cosf( a ), ( high + 0.68f ) * 0.5f, z + r * sinf( a ), -a ), 0.025f,
                     ( high - 0.68f ) * 0.5f, 0.025f );
            }
            cyl( metal, Night, x, 0.68f, z, 0.16f, high - 0.68f, 12 );
            for ( int k = 0; k < 5; ++k )
                glow( x, 0.95f + k * ( high - 1.3f ) / 4.0f, z + 0.17f, { 0.09f, 0.035f, 0.02f },
                      i == 3 ? Lamp : Plaque );
            ball( enamel, Frost, x + 0.1f, high - 0.12f, z + r * 0.8f, { 0.25f, 0.12f, 0.1f }, 0.4f );
            plate( x, 0.3f, z + 0.53f, true );
            block( x, z, 0.55f );
        }
        for ( float x = -4.0f; x <= 4.1f; x += 1.6f )
        {
            const float z = 0.3f + 0.075f * ( x / 1.2f ) * ( x / 1.2f );
            cyl( metal, Brass, x, 0.0f, z, 0.04f, 0.75f, 8 );
            if ( x < 3.9f )
            {
                const float n = x + 1.6f, nz = 0.3f + 0.075f * ( n / 1.2f ) * ( n / 1.2f );
                pipe( cloth, Wool, { { x, 0.72f, z }, { x + 0.8f, 0.56f, ( z + nz ) * 0.5f }, { n, 0.72f, nz } },
                      0.035f );
            }
        }
        light( -2.6f, 2.8f, 1.2f, "soft", 3.6f, 4.4f );
        light( 2.6f, 2.8f, 1.2f, "soft", 3.6f, 4.4f );
        light( 0.0f, 3.2f, 0.2f, "white", 3.0f, 3.8f );
    }
    else if ( name == "ar_lotse" )
    {
        // Plaque 1877: its column of the shelf stands open, the plaque is out on a desk under one white beam, before it
        // the floor where someone sat down, their back to the shelves; a round of pale frost all round.
        shelves( 0.0f, 0.4f, 3.0f, 7, 0.46f, false, 6, -0.3f, 1.4f );
        box( enamel, Night, place( -0.3f, 1.4f, 0.18f ), 0.66f, 0.55f, 0.03f );
        soft( enamel, Blue, place( -0.3f, 0.98f, 0.72f, 0.25f ), 0.24f, 0.16f, 0.4f, 0.04f );
        cyl( enamel, Frost, 0.1f, 0.0f, 2.2f, 1.5f, 0.012f, 40 );
        arc( metal, Silver, 0.1f, 0.025f, 2.2f, 1.5f, 0.0f, 2.0f * PI, 0.025f );
        cyl( metal, Night, 0.1f, 0.0f, 1.85f, 0.24f, 0.1f, 16 );
        cyl( metal, Brass, 0.1f, 0.1f, 1.85f, 0.07f, 0.92f, 12 );
        const Matrix top = place( 0.1f, 1.12f, 1.85f, 0.0f, 0.55f );
        soft( enamel, Cream, top, 0.66f, 0.045f, 0.45f, 0.03f );
        show( "ar_plaque", top, 0.0f, 0.55f, 0.34f, 0.052f, true );
        soft( cloth, Wool, place( 1.0f, 0.1f, 2.7f, 0.5f ), 0.42f, 0.09f, 0.42f, 0.09f );
        cyl( enamel, Frost, 1.55f, 0.012f, 2.45f, 0.08f, 0.13f, 10 );
        column( 0.1f, 3.5f, 2.0f, 0.18f, 0.04f, Lamp );
        light( 0.1f, 2.7f, 2.3f, "white", 7.0f, 4.0f );
        light( -2.4f, 1.8f, 1.6f, "amber", 2.6f, 3.6f );
        light( 2.4f, 1.8f, 1.6f, "amber", 2.6f, 3.6f );
        for ( float x = -2.6f; x <= 2.7f; x += 1.3f ) block( x, 0.4f, 0.64f );
        block( 0.1f, 1.85f, 0.45f );
    }
    else if ( name == "ar_compressor" )
    {
        // The cold works: three compressors lying on their beds, finned heads, flywheels, one thick main over them,
        // all of it under ice.
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -2.9f + k * 2.9f;
            soft( enamel, Night, place( x, 0.22f, 0.95f ), 1.2f, 0.22f, 0.82f, 0.05f );
            drum( enamel, k == 1 ? Rust : Blue, x, 1.14f, 0.9f, 0.7f, 1.35f, 0.0f, 28 );
            for ( int i = 0; i < 6; ++i ) drum( metal, Silver, x, 1.14f, 0.34f + i * 0.2f, 0.78f, 0.05f, 0.0f, 28 );
            drum( metal, Night, x, 1.14f, 1.62f, 0.56f, 0.08f, 0.0f, 24 );
            hoop( metal, Hazard, x, 1.14f, 1.74f, 0.6f, 0.0f, 2.0f * PI, 0.07f );
            for ( int i = 0; i < 4; ++i )
                box( metal, Silver, by( place( x, 1.14f, 1.74f ), 0.0f, 0.0f, 0.0f, i * PI / 4.0f ), 0.56f, 0.035f,
                     0.02f );
            drum( metal, Brass, x, 1.14f, 1.8f, 0.14f, 0.12f, 0.0f, 12 );
            pipe( metal, Silver, { { x, 1.8f, 0.8f }, { x, 2.55f, 0.6f }, { x, 2.75f, 0.3f } }, 0.16f );
            gauge( x + 0.78f, 1.9f, 0.5f, 0.17f, rnd( k ) - 0.3f, k == 2 );
            glow( x - 0.78f, 1.85f, 0.6f, { 0.05f, 0.05f, 0.03f }, k == 2 ? Stop : Go );
            ball( enamel, Frost, x - 0.25f, 1.8f, 0.85f, { 0.62f, 0.22f, 0.55f }, 0.45f );
            ball( enamel, Ice, x + 0.45f, 0.5f, 1.55f, { 0.4f, 0.22f, 0.3f }, 0.5f );
            for ( int i = 0; i < 4; ++i ) icicle( x - 0.5f + i * 0.33f, 0.58f, 1.72f, 0.18f + 0.3f * rnd( k * 5 + i ) );
            block( x, 0.95f, 1.05f );
        }
        rod( enamel, Silver, 0.0f, 2.85f, 0.3f, 0.26f, 8.6f, 20 );
        for ( float x = -3.9f; x <= 4.0f; x += 1.3f ) rod( metal, Night, x, 2.85f, 0.3f, 0.3f, 0.1f, 20 );
        frost( 0.0f, 3.14f, 0.3f, 4.3f, 0.22f );
        for ( int i = 0; i < 19; ++i ) icicle( -4.1f + i * 0.45f, 2.6f, 0.4f, 0.15f + 0.45f * rnd( i + 50 ) );
        light( -2.9f, 2.6f, 2.0f, "cold", 4.0f, 4.2f );
        light( 2.9f, 2.6f, 2.0f, "cold", 4.0f, 4.2f );
        light( 0.0f, 0.8f, 2.4f, "fire", 2.4f, 3.4f, 0.2f );
    }
    else if ( name == "ar_helium" )
    {
        // The helium store: five tall tanks in their rack, a manifold of valves and dials before them, a hose coiled.
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -2.6f + i * 1.3f;
            tank( x, 0.6f, 0.52f, 2.7f + 0.2f * ( i % 2 ), i == 3 ? Cream : Silver );
            block( x, 0.6f, 0.58f );
            pipe( metal, Brass, { { x, 3.05f + 0.2f * ( i % 2 ), 0.6f }, { x, 3.3f, 0.9f }, { x, 1.35f, 1.35f } },
                  0.04f );
        }
        box( metal, Night, place( 0.0f, 2.05f, 1.14f ), 3.3f, 0.06f, 0.04f );
        for ( float x : { -3.3f, 3.3f } ) box( metal, Hazard, place( x, 1.05f, 1.14f ), 0.07f, 1.05f, 0.07f );
        rod( metal, Blue, 0.0f, 1.3f, 1.35f, 0.13f, 6.2f, 14 );
        for ( int i = 0; i < 5; ++i )
        {
            wheel( i == 3 ? Rust : Hazard, -2.6f + i * 1.3f, 1.3f, 1.52f, 0.2f );
            gauge( -2.0f + i * 1.3f, 1.66f, 1.38f, 0.13f, rnd( i + 2 ) - 0.5f, i == 3 );
        }
        for ( int i = 0; i < 4; ++i )
            hoop( cloth, Night, 3.3f, 0.65f, 1.3f + i * 0.04f, 0.42f - i * 0.04f, 0.0f, 2.0f * PI, 0.035f );
        for ( int i = 0; i < 10; ++i )
            ball( enamel, Frost, -3.0f + 6.0f * rnd( i ), 0.04f, 1.5f + 0.5f * rnd( i + 9 ),
                  { 0.25f + 0.2f * rnd( i + 3 ), 0.05f, 0.18f }, 0.5f );
        light( -1.9f, 2.4f, 2.0f, "white", 3.4f, 4.0f );
        light( 1.9f, 2.4f, 2.0f, "teal", 3.4f, 4.0f );
    }
    else if ( name == "ar_defence" )
    {
        // Fenja's defence desk: a bowed desk of screens showing the rows, the chair pushed back, a turret on its
        // pedestal half assembled beside it.
        for ( int i = -1; i <= 1; ++i )
        {
            const float x = i * 1.55f, z = 0.55f + 0.18f * i * i, spin = -i * 0.3f;
            soft( enamel, Navy, place( x, 0.45f, z, spin ), 0.74f, 0.45f, 0.36f, 0.05f );
            soft( enamel, Silver, place( x, 0.94f, z + 0.08f, spin ), 0.76f, 0.035f, 0.42f, 0.02f );
            soft( enamel, Night, place( x, 1.62f, z - 0.2f, spin ), 0.7f, 0.46f, 0.07f, 0.03f );
            show( i ? "cams" : "ar_rows", place( x, 1.62f, z - 0.2f, spin ), 0.0f, 0.64f, 0.4f, 0.075f, false );
            for ( int k = 0; k < 6; ++k )
                glow( x - 0.45f + k * 0.18f, 0.99f, z + 0.28f, { 0.03f, 0.012f, 0.025f }, k % 4 == 0 ? Stop : Go );
            block( x, z, 0.62f );
        }
        soft( cloth, Wool, place( 0.2f, 0.55f, 1.85f, 0.35f ), 0.32f, 0.08f, 0.32f, 0.07f );
        soft( cloth, Wool, place( 0.3f, 1.05f, 2.15f, 0.35f, -0.12f ), 0.32f, 0.44f, 0.08f, 0.07f );
        cyl( metal, Iron, 0.2f, 0.0f, 1.85f, 0.07f, 0.5f, 10 );
        cyl( metal, Night, 2.9f, 0.0f, 1.1f, 0.45f, 0.14f, 20 );
        cyl( metal, Silver, 2.9f, 0.14f, 1.1f, 0.18f, 0.7f, 14 );
        ball( enamel, Navy, 2.9f, 1.12f, 1.1f, { 0.45f, 0.32f, 0.45f }, 0.0f, 14 );
        for ( float x : { -0.14f, 0.14f } )
            pipe( metal, Night, { { 2.9f + x, 1.15f, 1.4f }, { 2.9f + x, 1.15f, 2.1f } }, 0.06f );
        glow( 2.9f, 1.3f, 1.52f, { 0.07f, 0.04f, 0.01f }, Stop );
        block( 2.9f, 1.1f, 0.5f );
        light( 0.0f, 2.3f, 1.8f, "cold", 3.6f, 4.0f );
        light( 2.9f, 1.8f, 1.8f, "red", 2.6f, 3.2f );
    }
    else if ( name == "ar_memorial" )
    {
        // The memorial wall: three shelf towers stepped up to a tall middle stele of the first plaques, long steps of
        // frost before it, a camera on each side looking down.
        shelves( -4.2f, 0.45f, 2.2f, 8, 0.46f, false, 8, 99.0f, 99.0f );
        shelves( 4.2f, 0.45f, 2.2f, 8, 0.46f, false, 9, 99.0f, 99.0f );
        soft( enamel, Silver, place( 0.0f, 2.45f, 0.3f ), 1.7f, 2.45f, 0.22f, 0.1f );
        box( enamel, Deep, place( 0.0f, 2.55f, 0.53f ), 1.45f, 2.1f, 0.01f );
        for ( int r = 0; r < 9; ++r )
            for ( int c = 0; c < 5; ++c ) plate( -1.1f + c * 0.55f, 0.75f + r * 0.44f, 0.56f, rnd( r * 5 + c ) < 0.9f );
        show( "ar_plaque", place( 0.0f, 4.65f, 0.56f ), 0.0f, 0.75f, 0.3f, 0.02f, false );
        frost( 0.0f, 4.94f, 0.3f, 1.75f, 0.26f );
        for ( int i = 0; i < 3; ++i )
        {
            soft( enamel, i % 2 ? Silver : Navy, place( 0.0f, 0.06f + ( 2 - i ) * 0.1f, 0.9f + i * 0.34f ),
                  2.3f + i * 0.25f, 0.06f + ( 2 - i ) * 0.1f, 0.2f, 0.03f );
            frost( 0.0f, 0.13f + ( 2 - i ) * 0.2f, 0.9f + i * 0.34f, 1.6f, 0.1f );
        }
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Iron, { { s * 2.1f, 0.0f, 1.3f }, { s * 2.1f, 3.4f, 1.3f } }, 0.06f );
            soft( enamel, Night, place( s * 2.0f, 3.5f, 1.45f, -s * 0.45f ), 0.2f, 0.17f, 0.34f, 0.05f );
            glow( s * 1.86f, 3.58f, 1.78f, { 0.035f, 0.035f, 0.02f }, Stop );
            block( s * 2.1f, 1.3f, 0.25f );
        }
        light( 0.0f, 3.6f, 2.4f, "white", 5.0f, 5.5f );
        light( -4.2f, 2.0f, 2.0f, "amber", 3.6f, 4.6f );
        light( 4.2f, 2.0f, 2.0f, "amber", 3.6f, 4.6f );
        for ( float x = -5.8f; x <= 5.9f; x += 1.45f ) block( x, 0.5f, 0.78f );
    }
    // The fillers: each section has its own.
    else if ( name == "ar_runners" )   // the lock: spare runners and straps on a rack
    {
        for ( float x : { -0.8f, 0.8f } ) box( metal, Night, place( x, 0.7f, 0.25f ), 0.05f, 0.7f, 0.2f );
        for ( float y : { 0.3f, 0.75f, 1.2f } )
        {
            rod( metal, Silver, 0.0f, y, 0.35f, 0.055f, 1.9f, 10 );
            pipe( metal, Silver, { { 0.95f, y, 0.35f }, { 1.12f, y + 0.2f, 0.35f } }, 0.055f );
        }
        for ( int i = 0; i < 3; ++i )
            hoop( cloth, i ? Night : Wool, -0.4f + i * 0.45f, 0.98f, 0.45f, 0.17f, 0.0f, 2.0f * PI, 0.035f );
        frost( 0.0f, 1.45f, 0.25f, 0.9f, 0.2f );
        block( 0.0f, 0.3f, 0.8f );
    }
    else if ( name == "ar_suit" )   // the lock: a cold suit on its stand, the helmet's lamp left on
    {
        cyl( metal, Night, 0.0f, 0.0f, 0.4f, 0.34f, 0.06f, 16 );
        cyl( metal, Iron, 0.0f, 0.06f, 0.4f, 0.04f, 1.0f, 8 );
        soft( cloth, { 196, 122, 60, 255 }, place( 0.0f, 1.08f, 0.45f ), 0.34f, 0.42f, 0.2f, 0.12f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( cloth, Silver, place( s * 0.44f, 0.98f, 0.45f ), 0.1f, 0.4f, 0.11f, 0.08f );
            soft( cloth, Night, place( s * 0.17f, 0.34f, 0.45f ), 0.12f, 0.34f, 0.13f, 0.08f );
        }
        ball( enamel, Cream, 0.0f, 1.74f, 0.45f, { 0.23f, 0.24f, 0.23f }, 0.0f, 12 );
        ball( metal, Night, 0.0f, 1.72f, 0.6f, { 0.15f, 0.13f, 0.1f } );
        glow( 0.16f, 1.93f, 0.6f, { 0.035f, 0.035f, 0.02f }, Lamp );
        block( 0.0f, 0.4f, 0.45f );
    }
    else if ( name == "ar_dewar" )   // the intake: flasks of coolant on a low trolley
    {
        soft( enamel, Navy, place( 0.0f, 0.2f, 0.45f ), 0.8f, 0.05f, 0.34f, 0.02f );
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.5f + i * 0.5f;
            lathe( enamel, i == 1 ? Cream : Silver, x, 0.25f, 0.45f,
                   { { 0.0f, 0.0f },
                     { 0.21f, 0.05f },
                     { 0.22f, 0.55f },
                     { 0.09f, 0.72f },
                     { 0.09f, 0.86f },
                     { 0.0f, 0.88f } } );
            cyl( metal, i == 2 ? Hazard : Brass, x, 0.6f, 0.45f, 0.232f, 0.07f, 20 );
        }
        for ( float x : { -0.65f, 0.65f } ) drum( metal, Night, x, 0.1f, 0.8f, 0.1f, 0.07f, 0.0f, 12 );
        ball( enamel, Frost, -0.5f, 1.14f, 0.45f, { 0.1f, 0.05f, 0.1f }, 0.5f );
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "ar_blanks" )   // the intake: crates of blank plates
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = i == 2 ? -0.25f : -0.45f + i * 0.9f, y = i == 2 ? 0.66f : 0.2f;
            soft( enamel, i == 1 ? Blue : Navy, place( x, y, 0.45f, 0.1f * ( rnd( i ) - 0.5f ) ), 0.4f, 0.2f, 0.34f,
                  0.03f );
            box( enamel, Frost, place( x, y + 0.02f, 0.8f ), 0.24f, 0.07f, 0.004f );
        }
        for ( int i = 0; i < 7; ++i )
            box( metal, Brass, place( -0.56f + i * 0.09f, 0.93f, 0.45f, 0.0f, 0.2f ), 0.014f, 0.09f, 0.22f );
        block( 0.0f, 0.45f, 0.8f );
    }
    else if ( name == "ar_cart" )   // the halls: a cart of cores on their way
    {
        soft( enamel, Silver, place( 0.0f, 0.45f, 0.5f, 0.2f ), 0.7f, 0.04f, 0.4f, 0.02f );
        soft( enamel, Silver, place( 0.0f, 0.95f, 0.5f, 0.2f ), 0.7f, 0.04f, 0.4f, 0.02f );
        for ( float x : { -0.64f, 0.64f } )
            for ( float z : { 0.2f, 0.8f } )
            {
                box( metal, Iron, place( x, 0.55f, z, 0.2f ), 0.025f, 0.45f, 0.025f );
                ball( metal, Night, x, 0.1f, z, { 0.1f, 0.1f, 0.09f } );
            }
        for ( int i = 0; i < 3; ++i )
        {
            soft( enamel, i == 1 ? Blue : Navy, place( -0.44f + i * 0.44f, 1.17f, 0.5f, 0.2f ), 0.18f, 0.17f, 0.3f,
                  0.04f );
            glow( -0.44f + i * 0.44f, 1.24f, 0.84f, { 0.07f, 0.018f, 0.006f }, Plaque );
        }
        block( 0.0f, 0.5f, 0.7f );
    }
    else if ( name == "ar_steps" )   // the halls: a kick-step and a box of index slips
    {
        for ( int i = 0; i < 3; ++i )
            box( metal, i % 2 ? Silver : Hazard, place( -0.3f, 0.14f + i * 0.26f, 0.8f - i * 0.22f ), 0.4f, 0.025f,
                 0.14f );
        for ( float x : { -0.72f, 0.12f } )
            pipe( metal, Iron, { { x, 0.0f, 0.95f }, { x, 0.66f, 0.36f }, { x, 1.25f, 0.3f } }, 0.028f );
        soft( enamel, Wool, place( 0.65f, 0.17f, 0.5f, 0.3f ), 0.28f, 0.17f, 0.22f, 0.02f );
        for ( int i = 0; i < 6; ++i )
            box( enamel, Cream, place( 0.65f, 0.38f, 0.36f + i * 0.055f, 0.3f ), 0.23f, 0.06f, 0.006f );
        block( 0.0f, 0.5f, 0.65f );
    }
    else if ( name == "ar_seat" )   // the quiet row: a folded blanket on a low seat, a tin of letters
    {
        soft( enamel, Navy, place( 0.0f, 0.3f, 0.5f ), 0.85f, 0.07f, 0.3f, 0.03f );
        for ( float x : { -0.72f, 0.72f } ) box( metal, Silver, place( x, 0.12f, 0.5f ), 0.04f, 0.12f, 0.26f );
        soft( cloth, Wool, place( -0.4f, 0.45f, 0.5f ), 0.34f, 0.08f, 0.27f, 0.05f );
        cyl( metal, Brass, 0.45f, 0.37f, 0.5f, 0.14f, 0.17f, 16 );
        for ( int i = 0; i < 3; ++i )
            box( enamel, Cream, place( 0.36f + i * 0.08f, 0.58f, 0.5f, 0.4f * i ), 0.07f, 0.08f, 0.004f );
        block( 0.0f, 0.5f, 0.85f );
    }
    else if ( name == "ar_post" )   // the quiet row: a slim post with a reading lamp and a plate
    {
        cyl( metal, Night, 0.0f, 0.0f, 0.4f, 0.24f, 0.07f, 16 );
        cyl( metal, Brass, 0.0f, 0.07f, 0.4f, 0.045f, 1.35f, 10 );
        lathe( enamel, Navy, 0.0f, 1.42f, 0.55f, { { 0.2f, 0.0f }, { 0.12f, 0.14f }, { 0.0f, 0.16f } } );
        glow( 0.0f, 1.43f, 0.55f, { 0.1f, 0.012f, 0.1f }, Plaque );
        soft( metal, Brass, place( 0.0f, 0.98f, 0.5f, 0.0f, 0.5f ), 0.26f, 0.02f, 0.18f, 0.01f );
        light( 0.0f, 1.4f, 0.9f, "amber", 1.6f, 2.4f );
        block( 0.0f, 0.4f, 0.3f );
    }
    else if ( name == "ar_ice" )   // the cold works: a broken main under a heap of ice
    {
        pipe( metal, Blue, { { -0.95f, 0.35f, 0.1f }, { -0.2f, 0.35f, 0.5f }, { 0.35f, 0.2f, 0.55f } }, 0.16f );
        drum( metal, Night, 0.4f, 0.2f, 0.58f, 0.2f, 0.08f, 0.6f, 16 );
        for ( int i = 0; i < 9; ++i )
            ball( enamel, i % 3 ? Ice : Frost, -0.7f + 1.6f * rnd( i ), 0.1f + 0.3f * rnd( i + 20 ) * ( i < 4 ),
                  0.35f + 0.55f * rnd( i + 40 ),
                  { 0.2f + 0.24f * rnd( i + 3 ), 0.14f + 0.2f * rnd( i + 9 ), 0.2f + 0.16f * rnd( i + 17 ) }, 0.55f,
                  6 );
        for ( int i = 0; i < 4; ++i ) icicle( -0.8f + i * 0.2f, 0.26f, 0.4f, 0.16f );
        block( 0.0f, 0.4f, 0.85f );
    }
    else if ( name == "ar_spares" )   // the cold works: spare wheels and fins hung on a board
    {
        box( enamel, Navy, place( 0.0f, 1.3f, 0.06f ), 1.0f, 0.8f, 0.05f );
        for ( int i = 0; i < 3; ++i ) wheel( i == 1 ? Rust : Hazard, -0.6f + i * 0.6f, 1.65f, 0.2f, 0.22f );
        for ( int i = 0; i < 7; ++i )
            box( metal, Silver, place( -0.66f + i * 0.22f, 0.95f, 0.16f ), 0.03f, 0.24f, 0.06f );
        soft( enamel, Night, place( 0.0f, 0.24f, 0.4f ), 0.75f, 0.24f, 0.28f, 0.03f );
        gauge( 0.0f, 0.3f, 0.7f, 0.14f, 0.3f );
        block( 0.0f, 0.3f, 0.8f );
    }
    // The return: what the two squads brought.
    else if ( name == "ax_lock" )
    {
        // The sledge lock forced: the leaf torn off its track and lying slanted, the frame scorched and bent, the
        // sledge thrown on its side, boarding lamps of the squad clamped to the posts.
        soft( enamel, Navy, place( 0.0f, 2.0f, 0.14f ), 3.3f, 2.0f, 0.16f, 0.12f );
        box( enamel, Night, place( 0.0f, 1.6f, 0.3f ), 2.2f, 1.6f, 0.02f );
        glow( 0.0f, 1.6f, 0.33f, { 1.9f, 1.45f, 0.01f }, { 1.5f, 1.7f, 2.1f, 0.0f } );
        for ( int i = 0; i < 9; ++i )   // the torn edge
            box( metal, Night,
                 by( place( -2.1f + i * 0.52f, 2.95f - 0.4f * rnd( i ), 0.4f ), 0.0f, 0.0f, 0.0f, rnd( i + 9 ) - 0.5f ),
                 0.2f, 0.45f * rnd( i + 3 ) + 0.12f, 0.06f );
        const Matrix leaf = MatrixMultiply( MatrixRotateX( -0.95f ), place( -1.0f, 0.85f, 1.85f, 0.35f ) );
        soft( enamel, Silver, leaf, 1.35f, 1.4f, 0.09f, 0.05f );
        for ( int i = -3; i <= 3; ++i ) box( metal, Blue, by( leaf, i * 0.34f, 0.0f, 0.11f ), 0.08f, 1.34f, 0.025f );
        hoop( metal, Hazard, -1.0f, 1.3f, 2.3f, 0.36f, 0.0f, 2.0f * PI, 0.055f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Silver, by( place( s * 2.5f, 1.75f, 0.42f ), 0, 0, 0, s * 0.07f ), 0.26f, 1.75f, 0.28f,
                  0.08f );
            for ( int i = 0; i < 6; ++i )
                box( enamel, i % 2 ? Night : Hazard, place( s * 2.5f, 0.14f + i * 0.14f, 0.73f ), 0.27f, 0.065f,
                     0.01f );
            soft( enamel, Night, place( s * 2.5f, 3.0f, 0.82f ), 0.3f, 0.2f, 0.12f, 0.04f );
            for ( int i = 0; i < 3; ++i )
                glow( s * 2.5f - 0.18f + i * 0.18f, 3.0f, 0.96f, { 0.07f, 0.11f, 0.012f }, Lamp );
            light( s * 2.3f, 3.0f, 1.8f, "white", 6.0f, 5.0f );
        }
        ball( enamel, Night, 0.4f, 0.02f, 1.2f, { 1.5f, 0.02f, 0.9f }, 0.6f, 10 );   // the scorch
        // The sledge on its side.
        const Matrix sl = place( 2.0f, 0.62f, 2.6f, -0.5f );
        soft( enamel, Navy, by( sl, 0, 0, 0 ), 0.09f, 0.62f, 1.05f, 0.04f );
        for ( float y : { -0.55f, 0.55f } ) box( metal, Silver, by( sl, -0.45f, y, 0.0f ), 0.4f, 0.045f, 0.045f );
        for ( float y : { -0.55f, 0.55f } ) box( metal, Silver, by( sl, -0.85f, y, 0.0f ), 0.045f, 0.045f, 1.15f );
        for ( int i = 0; i < 2; ++i )
        {
            rod( enamel, Silver, 0.6f + i * 0.25f, 0.3f, 3.45f - i * 0.9f, 0.29f, 1.0f, 20 );
            glow( 0.6f + i * 0.25f, 0.3f, 3.75f - i * 0.9f, { 0.2f, 0.04f, 0.008f },
                  i ? Vector4{ 0.3f, 0.2f, 0.1f, 0.0f } : Plaque );
        }
        light( 0.0f, 0.5f, 1.4f, "red", 2.2f, 3.2f, 0.5f );
        for ( float x : { -2.5f, 2.5f } ) block( x, 0.4f, 0.55f );
        block( -1.0f, 1.8f, 0.9f );
        block( 2.0f, 2.6f, 0.8f );
    }
    else if ( name == "ax_waking" )
    {
        // The waking station before the cameras: a rig of lamps on two masts, three cameras on tripods, the waking
        // chair's console with a fan of cables into the shelves, a countdown board.
        box( cloth, Night, place( 0.0f, 0.012f, 1.7f ), 3.6f, 0.012f, 1.6f );
        for ( float s : { -1.0f, 1.0f } )
        {
            pipe( metal, Silver, { { s * 3.4f, 0.0f, 0.4f }, { s * 3.4f, 3.7f, 0.4f } }, 0.07f );
            for ( float z : { 0.0f, 0.9f } )
                pipe( metal, Night, { { s * 3.4f, 0.7f, 0.4f }, { s * 3.4f + s * 0.4f, 0.03f, z } }, 0.04f );
            block( s * 3.4f, 0.4f, 0.35f );
        }
        truss( metal, Night, { -3.4f, 3.6f, 0.4f }, { 3.4f, 3.6f, 0.4f }, 0.16f, 0.035f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -2.6f + i * 1.3f;
            soft( enamel, Night, place( x, 3.3f, 0.55f, 0.0f, 0.55f ), 0.27f, 0.2f, 0.18f, 0.05f );
            glow( x, 3.22f, 0.78f, { 0.19f, 0.1f, 0.025f }, { 7.0f, 7.0f, 7.4f, 0.0f } );
        }
        // The console and its cables.
        soft( enamel, Cream, place( 0.0f, 0.6f, 0.7f ), 1.3f, 0.6f, 0.4f, 0.07f );
        soft( enamel, Night, place( 0.0f, 1.65f, 0.55f ), 1.1f, 0.45f, 0.08f, 0.04f );
        show( "ax_wake", place( 0.0f, 1.65f, 0.55f ), 0.0f, 1.0f, 0.38f, 0.09f, false );
        cyl( enamel, { 180, 40, 30, 255 }, 0.85f, 1.2f, 0.85f, 0.14f, 0.1f, 16 );
        glow( 0.85f, 1.34f, 0.85f, { 0.08f, 0.02f, 0.08f }, Stop );
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -1.2f + i * 0.22f, far = -3.8f + i * 0.69f;
            pipe( enamel, i % 3 == 0 ? Rust : ( i % 3 == 1 ? Blue : Night ),
                  { { x, 0.9f, 0.3f }, { x * 1.6f, 0.06f, 0.2f }, { far, 0.05f, 0.12f }, { far, 1.3f, 0.05f } },
                  0.035f );
        }
        // The cameras on their tripods.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.2f + i * 2.2f, z = i == 1 ? 3.1f : 2.6f;
            for ( float a : { 0.5f, 2.6f, 4.7f } )
                pipe( metal, Silver, { { x, 1.25f, z }, { x + 0.45f * cosf( a ), 0.02f, z + 0.45f * sinf( a ) } },
                      0.025f );
            soft( enamel, Night, place( x, 1.45f, z, ( i - 1 ) * 0.5f ), 0.2f, 0.19f, 0.34f, 0.05f );
            drum( metal, Silver, x, 1.45f, z - 0.42f, 0.13f, 0.22f, 0.0f, 16 );
            glow( x, 1.68f, z + 0.18f, { 0.04f, 0.03f, 0.04f }, Stop );
            block( x, z, 0.4f );
        }
        light( -1.6f, 3.0f, 1.7f, "white", 7.0f, 5.0f );
        light( 1.6f, 3.0f, 1.7f, "white", 7.0f, 5.0f );
        light( 0.0f, 1.0f, 2.0f, "red", 2.0f, 3.0f, 0.6f );
        block( -0.6f, 0.7f, 0.75f );
        block( 0.6f, 0.7f, 0.75f );
    }
    else if ( name == "ax_fuses" )
    {
        // The squad's fuse board: a great frame of numbered rows, a lamp for every row of shelves, most red; the wires
        // bundled down into one detonator box.
        for ( float x : { -3.0f, 3.0f } )
        {
            box( metal, Iron, place( x, 1.6f, 0.3f ), 0.09f, 1.6f, 0.09f );
            box( metal, Night, place( x, 0.05f, 0.5f ), 0.2f, 0.05f, 0.5f );
        }
        soft( enamel, Night, place( 0.0f, 2.1f, 0.3f ), 2.9f, 1.15f, 0.08f, 0.04f );
        for ( int r = 0; r < 4; ++r )
        {
            box( enamel, Cream, place( 0.0f, 2.95f - r * 0.5f - 0.2f, 0.4f ), 2.75f, 0.035f, 0.004f );
            for ( int c = 0; c < 12; ++c )
            {
                const float x = -2.53f + c * 0.46f, y = 2.95f - r * 0.5f;
                soft( enamel, Silver, place( x, y, 0.4f ), 0.16f, 0.13f, 0.02f, 0.02f );
                glow( x, y, 0.43f, { 0.055f, 0.055f, 0.012f }, rnd( r * 12 + c ) > 0.86f ? Go : Stop );
                wire( { x, y - 0.13f, 0.43f }, { x * 0.3f, 0.95f, 0.8f }, 0.1f );
            }
        }
        soft( enamel, Rust, place( 0.0f, 0.6f, 0.75f ), 0.75f, 0.45f, 0.36f, 0.06f );
        box( enamel, Night, place( 0.0f, 0.62f, 1.12f ), 0.6f, 0.28f, 0.01f );
        show( "ax_count", place( 0.0f, 0.66f, 1.12f ), 0.0f, 0.42f, 0.17f, 0.014f, false );
        pipe( metal, Silver, { { 0.4f, 1.05f, 0.75f }, { 0.4f, 1.45f, 0.95f } }, 0.035f );
        rod( enamel, { 190, 40, 30, 255 }, 0.4f, 1.47f, 0.96f, 0.05f, 0.34f, 10 );
        light( 0.0f, 2.6f, 1.8f, "red", 5.0f, 4.6f, 0.4f );
        light( 0.0f, 1.0f, 1.9f, "soft", 2.0f, 3.0f );
        for ( float x = -2.4f; x <= 2.5f; x += 1.2f ) block( x, 0.45f, 0.65f );
    }
    else if ( name == "ax_barricade" )
    {
        // The keeper's barricade: the bunk stood on its side, shelf boards, the heater, crates and the table wedged
        // together across the room, a lamp on top, the coat hung as a warning.
        const Color board = { 120, 132, 148, 255 };
        soft( enamel, Navy, place( -2.0f, 0.85f, 1.3f, 0.12f ), 1.2f, 0.82f, 0.1f, 0.05f );   // the bunk on edge
        soft( cloth, Wool, place( -1.9f, 1.0f, 1.48f, 0.12f ), 0.8f, 0.5f, 0.08f, 0.07f );
        soft( cloth, Cream, place( -2.75f, 0.75f, 1.6f, 0.12f ), 0.26f, 0.5f, 0.12f, 0.1f );
        soft( enamel, Cream, place( 0.0f, 0.8f, 1.45f, -0.1f ), 0.8f, 0.78f, 0.05f, 0.03f );   // the table tipped
        for ( float x : { -0.65f, 0.65f } )
            for ( float y : { 0.2f, 1.4f } ) pipe( metal, Iron, { { x, y, 1.45f }, { x, y, 0.65f } }, 0.045f );
        for ( int i = 0; i < 5; ++i )   // boards nailed across
            box( metal, board,
                 by( place( -0.2f, 0.35f + i * 0.33f, 1.72f ), 0.0f, 0.0f, 0.0f, 0.14f * ( rnd( i ) - 0.5f ) * 3.0f ),
                 3.2f - 0.4f * rnd( i + 4 ), 0.07f, 0.035f );
        soft( enamel, Night, place( 1.6f, 0.55f, 1.3f, 0.3f ), 0.62f, 0.55f, 0.3f, 0.06f );
        for ( int i = 0; i < 5; ++i ) glow( 1.66f, 0.3f + i * 0.14f, 1.63f, { 0.42f, 0.022f, 0.006f }, Heat );
        for ( int i = 0; i < 5; ++i )
            soft( enamel, i % 2 ? Blue : Silver,
                  place( 2.6f + 0.2f * ( i % 2 ), 0.22f + 0.42f * ( i / 2 ), 1.2f, rnd( i ) - 0.5f ), 0.42f, 0.2f,
                  0.32f, 0.04f );
        pipe( metal, Silver, { { -0.9f, 1.55f, 1.5f }, { -0.9f, 2.4f, 1.5f } }, 0.03f );
        soft( enamel, Night, place( -0.9f, 2.5f, 1.55f ), 0.18f, 0.14f, 0.12f, 0.04f );
        glow( -0.9f, 2.5f, 1.69f, { 0.12f, 0.09f, 0.01f }, Lamp );
        soft( cloth, { 56, 84, 72, 255 }, place( 0.9f, 1.65f, 1.82f ), 0.34f, 0.5f, 0.07f, 0.07f );
        box( metal, Iron, place( 0.9f, 2.18f, 1.8f ), 0.42f, 0.03f, 0.03f );
        box( metal, Iron, place( 0.9f, 1.2f, 1.72f ), 0.03f, 1.0f, 0.03f );
        light( -0.9f, 2.6f, 2.3f, "white", 4.4f, 4.4f );
        light( 1.6f, 0.9f, 2.0f, "fire", 3.4f, 3.6f, 0.3f );
        light( -2.4f, 1.8f, 0.5f, "soft", 2.4f, 3.0f );
        for ( float x = -2.7f; x <= 2.8f; x += 0.9f ) block( x, 1.45f, 0.5f );
    }
    else if ( name == "ax_puddle" )   // what has thawed: a sheet of water with a fallen core in it, icicles gone
    {
        ball( enamel, { 150, 190, 214, 255 }, 0.0f, 0.002f, 0.7f, { 0.8f, 0.008f, 0.5f }, 0.45f, 10 );
        ball( enamel, { 134, 176, 204, 255 }, 0.55f, 0.001f, 1.1f, { 0.36f, 0.008f, 0.28f }, 0.5f, 8 );
        for ( int i = 0; i < 4; ++i )
            glow( -0.55f + 1.2f * rnd( i ), 0.018f, 0.4f + 0.8f * rnd( i + 7 ), { 0.09f, 0.003f, 0.02f },
                  { 0.5f, 0.9f, 1.4f, 0.0f } );
        const Matrix m = by( place( -0.15f, 0.18f, 0.6f, 0.8f ), 0.0f, 0.0f, 0.0f, 0.35f );
        soft( enamel, Navy, m, 0.2f, 0.17f, 0.38f, 0.04f );
        box( metal, Brass, by( m, 0.0f, 0.0f, 0.39f ), 0.12f, 0.07f, 0.006f );
        for ( int i = 0; i < 5; ++i )
            box( metal, Silver, place( -0.5f + rnd( i + 30 ), 0.03f, 0.3f + rnd( i + 50 ), rnd( i ) * 6.0f ), 0.1f,
                 0.012f, 0.035f );
    }
    else
    {
        m_painted = false;
        return false;
    }
    m_painted = false;
    return true;
}

}   // namespace spaceopera

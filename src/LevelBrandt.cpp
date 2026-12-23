/**
 * @file LevelBrandt.cpp
 * @brief   What the rooms of Brandt are known by (sets/brandt.txt): the tree with leaves of copper and violet, the
 *          hanging garden of the Konkordanz on its chains, the town well, the tram that never leaves, the shop window
 *          with its people of wax, the plaque on the market square, the model of the town, the city mind in its case,
 *          the wall of petitions, the reading room, the rolling shelves, the one file on its table and the store of the
 *          city's memory in the last hall.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::brandt( const std::string &name, unsigned v )
{
    if ( name.rfind( "bt_", 0 ) != 0 ) return false;
    const Vector4 Gas = { 5.0f, 2.8f, 0.9f, 0.0f }, Cool = { 2.4f, 3.0f, 3.6f, 0.0f },
                  Mind = { 0.6f, 3.4f, 1.6f, 0.0f }, Cinder = { 4.8f, 0.8f, 0.3f, 0.0f },
                  Violet = { 2.2f, 0.9f, 3.8f, 0.0f }, Day = { 3.6f, 3.3f, 2.7f, 0.0f };
    const Color   Bark = { 92, 60, 72, 255 }, Copper = { 198, 108, 56, 255 }, Rust = { 160, 70, 42, 255 },
                  Plum = { 122, 68, 148, 255 }, Lilac = { 164, 110, 190, 255 }, Brick = { 158, 78, 56, 255 },
                  BrickDark = { 118, 56, 44, 255 }, Mortar = { 184, 170, 150, 255 }, Stone = { 186, 176, 156, 255 },
                  Iron6 = { 58, 66, 62, 255 }, Green6 = { 44, 98, 72, 255 }, Cream = { 232, 222, 194, 255 },
                  Brass = { 200, 156, 76, 255 }, Pearl = { 232, 232, 226, 255 }, Char = { 26, 26, 28, 255 },
                  Oak = { 132, 90, 52, 255 }, Velvet = { 150, 40, 40, 255 }, Paper = { 226, 214, 180, 255 },
                  Slate = { 82, 96, 100, 255 }, Teal = { 70, 112, 116, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;

    // A crown of leaves: balls of copper and violet about a point.
    auto crown = [&]( float x, float y, float z, float r, int n, unsigned salt )
    {
        for ( int i = 0; i < n; ++i )
        {
            const float a = i * 2.4f, d = r * sqrtf( ( i + 0.5f ) / n ), s = r * ( 0.26f + 0.14f * rnd( salt + i ) );
            const Color k = i % 5 == 0 ? Plum : i % 5 == 1 ? Lilac : i % 5 == 2 ? Rust : Copper;
            ball( enamel, k, x + d * cosf( a ), y + ( rnd( salt + i + 50 ) - 0.5f ) * r * 0.6f,
                  z + d * sinf( a ) * 0.7f, { s, s * 0.7f, s }, 0.55f, 7 );
        }
    };
    // Fallen leaves on the ground.
    auto litter = [&]( float x, float z, float rx, float rz, int n, unsigned salt )
    {
        for ( int i = 0; i < n; ++i )
            box( cloth,
                 i % 3 == 0   ? Plum
                 : i % 3 == 1 ? Copper
                              : Rust,
                 place( x + ( rnd( salt + i ) - 0.5f ) * 2.0f * rx, 0.012f + 0.0002f * i,
                        z + ( rnd( salt + i + 300 ) - 0.5f ) * 2.0f * rz, rnd( salt + i + 600 ) * 3.0f ),
                 0.1f, 0.004f, 0.06f );
    };
    // The old town's gas lamp.
    auto gaslamp = [&]( float x, float z, float h, float power = 3.2f )
    {
        cyl( metal, Iron6, x, 0.0f, z, 0.07f, h, 10 );
        cyl( metal, Iron6, x, 0.0f, z, 0.18f, 0.25f, 12 );
        box( metal, Iron6, place( x, h + 0.02f, z ), 0.2f, 0.03f, 0.2f );
        box( metal, Iron6, place( x, h + 0.44f, z ), 0.22f, 0.04f, 0.22f );
        glow( x, h + 0.22f, z, { 0.13f, 0.18f, 0.13f }, Gas );
        for ( float s : { -0.15f, 0.15f } )
            box( metal, Iron6, place( x + s, h + 0.22f, z + 0.15f ), 0.015f, 0.2f, 0.015f );
        light( x, h, z + 0.3f, "amber", power, 5.0f );
    };
    // Courses of brick on a wall face: the body and its mortar lines.
    auto brickwork = [&]( float x, float y, float z, float hw, float hh )
    {
        box( enamel, Brick, place( x, y, z ), hw, hh, 0.12f );
        const int rows = (int)( hh * 2.0f / 0.2f );
        for ( int r = 0; r < rows; ++r )
        {
            const float ry = y - hh + 0.2f * r;
            box( enamel, Mortar, place( x, ry, z + 0.122f ), hw, 0.008f, 0.004f );
            for ( float cx = x - hw + ( r % 2 ? 0.22f : 0.44f ); cx < x + hw - 0.05f; cx += 0.46f )
                box( enamel, Mortar, place( cx, ry + 0.1f, z + 0.122f ), 0.007f, 0.095f, 0.003f );
        }
    };

    m_painted = true;
    // The room's own mood: four broad lamps of its colour about its landmark, strong enough to tint floor and walls.
    static const struct
    {
        const char *m_piece, *m_colour;
        float       m_power;
    } Mood[] = {
        { "bt_model", "amber", 6.0f },    { "bt_mind", "green", 8.0f },   { "bt_reading", "fire", 3.5f },
        { "bt_petitions", "blue", 5.5f }, { "bt_store", "violet", 8.0f },
    };
    for ( const auto &mood : Mood )
        if ( name == mood.m_piece )
            for ( float x : { -3.8f, 3.8f } )
                for ( float z : { -0.6f, 3.0f } ) light( x, 2.4f, z, mood.m_colour, mood.m_power, 7.0f );
    if ( name == "bt_tree" )
    {
        // The old copper tree: a thick trunk that forks, three crowns, roots over the ground, a round seat about it.
        lathe( enamel, Bark, 0.0f, 0.0f, -0.4f,
               { { 0.95f, 0.0f }, { 0.55f, 0.5f }, { 0.44f, 1.6f }, { 0.36f, 2.4f }, { 0.0f, 2.5f } }, 14 );
        for ( int i = 0; i < 7; ++i )
        {
            const float a = i * 0.9f + 0.2f;
            pipe( enamel, Bark,
                  { { 0.4f * cosf( a ), 0.45f, -0.4f + 0.4f * sinf( a ) },
                    { 1.1f * cosf( a ), 0.12f, -0.4f + 1.1f * sinf( a ) },
                    { 1.9f * cosf( a ), 0.04f, -0.4f + 1.5f * sinf( a ) } },
                  0.13f );
        }
        pipe( enamel, Bark, { { 0.0f, 2.0f, -0.4f }, { -1.0f, 2.4f, -0.4f }, { -2.2f, 2.6f, -0.3f } }, 0.2f );
        pipe( enamel, Bark, { { 0.0f, 2.1f, -0.4f }, { 1.1f, 2.4f, -0.3f }, { 2.2f, 2.5f, -0.2f } }, 0.2f );
        pipe( enamel, Bark, { { 0.0f, 2.2f, -0.4f }, { 0.2f, 2.6f, -0.6f }, { 0.3f, 2.9f, -0.6f } }, 0.18f );
        crown( -2.4f, 2.7f, -0.3f, 1.5f, 36, 1 );
        crown( 2.4f, 2.6f, -0.1f, 1.4f, 34, 100 );
        crown( 0.3f, 3.0f, -0.6f, 1.6f, 40, 200 );
        for ( int i = 0; i < 26; ++i )
        {
            const float a = i * PI / 13.0f;
            soft( enamel, Oak, place( 1.55f * cosf( a ), 0.45f, -0.4f + 1.25f * sinf( a ), -a + PI * 0.5f ), 0.17f,
                  0.05f, 0.24f, 0.02f );
            if ( i % 3 == 0 ) cyl( metal, Iron6, 1.55f * cosf( a ), 0.0f, -0.4f + 1.25f * sinf( a ), 0.04f, 0.42f, 8 );
        }
        litter( 0.0f, 0.6f, 4.2f, 2.0f, 90, 5 );
        for ( float x : { -4.0f, 4.0f } ) gaslamp( x, 1.3f, 2.4f );
        light( 0.0f, 2.6f, 1.8f, "fire", 3.4f, 6.5f );
        light( -2.6f, 2.4f, 0.6f, "violet", 2.6f, 4.5f );
        block( 0.0f, -0.4f, 1.7f );
    }
    else if ( name == "bt_hanging" )
    {
        // The hanging garden of the Konkordanz: a seamless pale bowl that floats on four slim stems, vines and flowers
        // over its edge, its shadow and its light beneath.
        for ( float x : { -3.6f, 3.6f } )
        {
            lathe( enamel, Pearl, x, 0.0f, -1.0f,
                   { { 0.45f, 0.0f }, { 0.12f, 0.4f }, { 0.08f, 2.6f }, { 0.22f, 3.1f }, { 0.0f, 3.15f } }, 16 );
            block( x, -1.0f, 0.5f );
        }
        for ( int i = 0; i < 17; ++i )
        {
            const float x = -4.0f + i * 0.5f, t = x / 4.3f, w = sqrtf( fmaxf( 0.05f, 1.0f - t * t ) );
            soft( enamel, Pearl, place( x, 3.3f + 0.25f * t * t, -0.9f ), 0.3f, 0.2f * w + 0.08f, 1.0f * w, 0.1f );
            box( enamel, Color{ 180, 226, 220, 255 }, place( x, 3.52f + 0.25f * t * t, -0.9f ), 0.26f, 0.03f,
                 0.9f * w );
        }
        glow( 0.0f, 3.05f, -0.9f, { 3.4f, 0.015f, 0.05f }, Cool );
        crown( -2.3f, 3.85f, -1.1f, 1.1f, 20, 7 );
        crown( 0.4f, 4.05f, -1.3f, 1.3f, 24, 30 );
        crown( 2.6f, 3.8f, -0.8f, 1.0f, 18, 60 );
        // Vines that hang down, each a string of leaves.
        for ( int i = 0; i < 14; ++i )
        {
            const float x = -3.7f + i * 0.57f, len = 0.6f + 1.4f * rnd( i ), z = -0.05f + 0.15f * rnd( i + 9 );
            pipe( enamel, Green6,
                  { { x, 3.25f, z }, { x + 0.1f, 3.25f - len * 0.5f, z + 0.1f }, { x, 3.25f - len, z + 0.04f } },
                  0.022f );
            for ( int k = 0; k < 5; ++k )
                ball( enamel, k % 2 ? Lilac : Copper, x + ( rnd( i * 7 + k ) - 0.5f ) * 0.22f,
                      3.2f - len * ( k + 1 ) / 5.0f, z + 0.08f, { 0.1f, 0.07f, 0.08f }, 0.3f, 5 );
        }
        litter( 0.0f, 0.4f, 4.0f, 1.6f, 45, 11 );
        for ( float x : { -2.0f, 2.0f } )
        {
            soft( enamel, Pearl, place( x, 0.35f, 0.7f ), 1.0f, 0.08f, 0.32f, 0.07f );
            soft( enamel, Pearl, place( x, 0.16f, 0.7f ), 0.2f, 0.16f, 0.22f, 0.06f );
            block( x - 0.5f, 0.7f, 0.45f );
            block( x + 0.5f, 0.7f, 0.45f );
        }
        light( -1.8f, 2.8f, 0.2f, "teal", 3.0f, 5.0f );
        light( 1.8f, 2.8f, 0.2f, "violet", 3.6f, 5.0f );
        light( 0.0f, 2.6f, 2.0f, "key", 2.4f, 6.0f );
    }
    else if ( name == "bt_well" )
    {
        // The town well: a round wall of stone, the iron arch with its wheel and bucket, a paved ring, the water deep
        // below; troughs to both sides.
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f;
            for ( int k = 0; k < 3; ++k )
                soft( rock, k == 1 ? Color{ 160, 150, 134, 255 } : Stone,
                      place( 1.6f * cosf( a + k * 0.16f ), 0.18f + k * 0.3f, 0.3f + 1.4f * sinf( a + k * 0.16f ),
                             -a + PI * 0.5f ),
                      0.27f, 0.14f, 0.2f, 0.05f );
        }
        cyl( enamel, Color{ 30, 62, 66, 255 }, 0.0f, 0.0f, 0.3f, 1.4f, 0.55f, 28 );
        glow( 0.0f, 0.57f, 0.3f, { 0.55f, 0.004f, 0.45f }, { 0.12f, 0.5f, 0.6f, 0.0f } );
        for ( float s : { -1.75f, 1.75f } )
        {
            pipe( metal, Iron6,
                  { { s, 0.0f, 0.3f }, { s, 2.6f, 0.3f }, { s * 0.6f, 3.2f, 0.3f }, { 0.0f, 3.35f, 0.3f } }, 0.09f );
            block( s, 0.3f, 0.25f );
        }
        rod( metal, Oak, 0.0f, 2.4f, 0.3f, 0.14f, 3.5f, 16 );
        hoop( metal, Iron6, 1.95f, 2.4f, 0.36f, 0.36f, 0.0f, 2.0f * PI, 0.045f );
        box( metal, Iron6, place( 0.0f, 1.8f, 0.3f ), 0.012f, 0.6f, 0.012f );
        lathe( enamel, Oak, 0.0f, 0.9f, 0.3f, { { 0.0f, 0.0f }, { 0.22f, 0.01f }, { 0.28f, 0.34f }, { 0.0f, 0.34f } },
               16 );
        ball( metal, Brass, 0.0f, 3.5f, 0.3f, { 0.16f, 0.2f, 0.16f } );
        for ( float x : { -3.7f, 3.7f } )
        {
            soft( rock, Stone, place( x, 0.35f, -0.2f ), 0.95f, 0.35f, 0.45f, 0.08f );
            box( enamel, Color{ 42, 100, 112, 255 }, place( x, 0.71f, -0.2f ), 0.75f, 0.015f, 0.28f );
            pipe( metal, Brass, { { x, 0.7f, -0.9f }, { x, 1.45f, -0.9f }, { x, 1.45f, -0.55f }, { x, 1.25f, -0.5f } },
                  0.045f );
            block( x - 0.45f, -0.3f, 0.55f );
            block( x + 0.45f, -0.3f, 0.55f );
            gaslamp( x * 1.25f, 1.5f, 2.3f );
        }
        light( 0.0f, 2.8f, 1.6f, "soft", 4.0f, 6.0f );
        block( 0.0f, 0.3f, 1.6f );
    }
    else if ( name == "bt_tram" )
    {
        // The tram that never leaves: a long car in green and cream on its rails, every window lit, nobody in it but the
        // wax driver; the wire above, the board that shows the same minute.
        for ( float z : { -0.75f, 0.75f } )
            box( metal, Color{ 130, 126, 120, 255 }, place( 0.0f, 0.04f, z ), 4.9f, 0.04f, 0.05f );
        for ( int i = 0; i < 16; ++i )
            box( enamel, Oak, place( -4.6f + i * 0.61f, 0.012f, 0.0f ), 0.12f, 0.012f, 1.05f );
        for ( float x : { -2.7f, 2.7f } )
            for ( float z : { -0.82f, 0.82f } )
                for ( float s : { -0.55f, 0.55f } ) drum( metal, Char, x + s, 0.34f, z, 0.3f, 0.12f, 0.0f, 20 );
        soft( enamel, Green6, place( 0.0f, 0.95f, 0.0f ), 4.1f, 0.52f, 0.9f, 0.16f );
        box( enamel, Brass, place( 0.0f, 1.48f, 0.0f ), 4.12f, 0.035f, 0.92f );
        soft( enamel, Cream, place( 0.0f, 2.05f, 0.0f ), 3.95f, 0.55f, 0.82f, 0.08f );
        soft( enamel, Cream, place( 0.0f, 2.72f, 0.0f ), 4.15f, 0.12f, 0.96f, 0.11f );
        soft( enamel, Green6, place( 0.0f, 2.92f, 0.0f ), 3.0f, 0.1f, 0.5f, 0.09f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -3.4f + i * 0.85f;
            box( enamel, Green6, place( x, 2.05f, 0.83f ), 0.36f, 0.42f, 0.012f );
            glow( x, 2.05f, 0.85f, { 0.3f, 0.34f, 0.006f }, { 2.4f, 1.6f, 0.7f, 0.0f } );
            box( metal, Brass, place( x, 2.05f, 0.87f ), 0.012f, 0.36f, 0.006f );
            box( metal, Brass, place( x, 2.18f, 0.87f ), 0.3f, 0.012f, 0.006f );
        }
        for ( float x : { -4.13f, 4.13f } )
        {
            glow( x, 1.0f, 0.55f, { 0.02f, 0.08f, 0.08f }, Gas );
            glow( x, 1.0f, -0.55f, { 0.02f, 0.08f, 0.08f }, Gas );
        }
        // The wax driver in the front window.
        someone( cloth, Color{ 52, 62, 92, 255 }, Color{ 214, 184, 156, 255 }, 3.6f, 1.2f, 0.45f, 0.0f );
        box( enamel, Char, place( 0.0f, 2.95f, 0.94f ), 0.8f, 0.2f, 0.04f );
        show( "display_bt_tram", place( 0.0f, 2.95f, 0.99f ), 0.0f, 0.74f, 0.17f, 0.012f, false );
        pipe( metal, Iron6, { { 0.0f, 3.0f, 0.0f }, { 0.5f, 3.6f, 0.0f }, { 0.1f, 4.1f, 0.0f } }, 0.03f );
        rod( metal, Char, 0.0f, 4.12f, 0.0f, 0.015f, 9.6f, 6 );
        for ( float x : { -4.85f, 4.85f } )
        {
            cyl( metal, Iron6, x, 0.0f, -0.95f, 0.08f, 4.2f, 10 );
            pipe( metal, Iron6, { { x, 4.1f, -0.95f }, { x, 4.12f, 0.0f } }, 0.03f );
        }
        gaslamp( -4.6f, 1.6f, 2.4f );
        gaslamp( 4.6f, 1.6f, 2.4f );
        light( -1.8f, 2.0f, 1.8f, "amber", 3.0f, 4.5f );
        light( 1.8f, 2.0f, 1.8f, "amber", 3.0f, 4.5f );
        for ( int i = 0; i <= 8; ++i ) block( -3.8f + i * 0.95f, 0.0f, 0.95f );
    }
    else if ( name == "bt_window" )
    {
        // The shop window: a brick front with a wide lit window and a striped awning; in it a family of wax at a table,
        // a child with a hoop, all of them smiling at the street.
        brickwork( -3.9f, 1.6f, -0.5f, 0.7f, 1.6f );
        brickwork( 3.9f, 1.6f, -0.5f, 0.7f, 1.6f );
        brickwork( 0.0f, 3.0f, -0.5f, 3.2f, 0.28f );
        brickwork( 0.0f, 0.25f, 0.15f, 3.2f, 0.25f );
        soft( enamel, Stone, place( 0.0f, 3.35f, -0.45f ), 4.75f, 0.09f, 0.24f, 0.03f );
        box( enamel, Color{ 214, 180, 140, 255 }, place( 0.0f, 1.6f, -0.75f ), 3.2f, 1.2f, 0.04f );
        box( enamel, Oak, place( 0.0f, 0.5f, -0.3f ), 3.2f, 0.02f, 0.5f );
        for ( float x : { -3.2f, -1.07f, 1.07f, 3.2f } )
            box( metal, Brass, place( x, 1.6f, 0.2f ), 0.035f, 1.15f, 0.035f );
        box( metal, Brass, place( 0.0f, 2.72f, 0.2f ), 3.22f, 0.035f, 0.035f );
        for ( int i = 0; i < 19; ++i )
            box( cloth, i % 2 ? Cream : Velvet, place( -3.42f + i * 0.38f, 2.98f, 0.15f, 0.0f, 0.5f ), 0.19f, 0.02f,
                 0.45f );
        cyl( enamel, Oak, 0.0f, 0.52f, -0.25f, 0.06f, 0.55f, 10 );
        cyl( enamel, Cream, 0.0f, 1.07f, -0.25f, 0.55f, 0.04f, 24 );
        ball( enamel, Color{ 190, 80, 50, 255 }, 0.0f, 1.2f, -0.25f, { 0.2f, 0.09f, 0.16f } );
        someone( cloth, Color{ 60, 90, 130, 255 }, Color{ 226, 196, 160, 255 }, -0.85f, 0.85f, -0.25f, 1.2f, true );
        someone( cloth, Color{ 150, 60, 90, 255 }, Color{ 226, 196, 160, 255 }, 0.85f, 0.85f, -0.25f, -1.2f, true );
        someone( cloth, Color{ 70, 110, 70, 255 }, Color{ 226, 196, 160, 255 }, -2.2f, 0.52f, -0.15f, 0.2f );
        someone( cloth, Color{ 130, 100, 60, 255 }, Color{ 226, 196, 160, 255 }, 2.0f, 0.52f, -0.3f, -0.1f );
        hoop( metal, Brass, 2.55f, 0.95f, -0.05f, 0.34f, 0.0f, 2.0f * PI, 0.03f );
        for ( float x : { -2.1f, 0.0f, 2.1f } )
        {
            glow( x, 2.62f, -0.2f, { 0.5f, 0.02f, 0.06f }, Day );
            light( x, 2.3f, 0.3f, "soft", 2.8f, 3.2f );
        }
        // The sign over the door.
        box( enamel, Green6, place( 0.0f, 3.62f, -0.4f ), 1.5f, 0.22f, 0.05f );
        for ( int i = 0; i < 9; ++i )
            box( enamel, Brass, place( -1.2f + i * 0.3f, 3.62f, -0.34f ), 0.09f, 0.11f, 0.006f );
        gaslamp( -4.3f, 1.4f, 2.4f );
        gaslamp( 4.3f, 1.4f, 2.4f );
        for ( int i = 0; i <= 10; ++i ) block( -4.5f + i * 0.9f, -0.2f, 0.55f );
    }
    else if ( name == "bt_plaque" )
    {
        // The plaque on the market square: a pale stele with its words and the Konkordanz's ring above it, a stone
        // bench for the last who speak the old tongue, planters of copper bush.
        soft( rock, Stone, place( 0.0f, 0.18f, -0.5f ), 2.4f, 0.18f, 0.7f, 0.05f );
        soft( rock, Stone, place( 0.0f, 0.5f, -0.6f ), 1.7f, 0.16f, 0.45f, 0.05f );
        soft( enamel, Pearl, place( 0.0f, 1.8f, -0.7f ), 1.35f, 1.15f, 0.14f, 0.1f );
        show( "display_bt_plaque", place( 0.0f, 1.85f, -0.54f ), 0.0f, 1.2f, 0.85f, 0.012f, false );
        hoop( enamel, Pearl, 0.0f, 3.45f, -0.7f, 0.5f, 0.0f, 2.0f * PI, 0.07f );
        glow( 0.0f, 3.45f, -0.7f, { 0.16f, 0.16f, 0.04f }, Cool );
        for ( float x : { -1.55f, 1.55f } ) glow( x, 0.75f, -0.15f, { 0.09f, 0.05f, 0.09f }, Gas );
        soft( rock, Stone, place( 0.0f, 0.48f, 1.3f ), 1.5f, 0.09f, 0.3f, 0.04f );
        for ( float x : { -1.1f, 1.1f } )
            soft( rock, Color{ 150, 142, 126, 255 }, place( x, 0.2f, 1.3f ), 0.16f, 0.2f, 0.26f, 0.03f );
        for ( float x : { -3.4f, 3.4f } )
        {
            lathe( enamel, BrickDark, x, 0.0f, -0.2f,
                   { { 0.0f, 0.0f }, { 0.55f, 0.01f }, { 0.72f, 0.6f }, { 0.0f, 0.6f } }, 20 );
            crown( x, 1.1f, -0.2f, 0.85f, 16, (unsigned)( x + 20 ) );
            block( x, -0.2f, 0.75f );
        }
        gaslamp( -2.4f, 1.2f, 2.2f, 3.0f );
        light( 0.0f, 2.6f, 0.8f, "white", 4.0f, 5.0f );
        for ( float x : { -1.6f, 0.0f, 1.6f } ) block( x, -0.55f, 0.75f );
        for ( float x : { -0.8f, 0.8f } ) block( x, 1.3f, 0.45f );
    }
    else if ( name == "bt_model" )
    {
        // The model of the old town under its lit frame: street by street, the town hall, the river; round it a brass
        // rail and the little labels.
        soft( enamel, Slate, place( 0.0f, 0.45f, 0.3f ), 3.2f, 0.45f, 1.7f, 0.08f );
        box( enamel, Color{ 110, 128, 88, 255 }, place( 0.0f, 0.93f, 0.3f ), 3.0f, 0.03f, 1.55f );
        box( enamel, Color{ 74, 140, 170, 255 }, place( -0.3f, 0.965f, 0.3f, 0.22f ), 3.0f, 0.004f, 0.14f );
        for ( int i = 0; i < 70; ++i )
        {
            const float x = -2.7f + ( i % 14 ) * 0.41f + 0.08f * rnd( i ),
                        z = -1.0f + ( i / 14 ) * 0.56f + 0.32f * ( i / 14 > 1 );
            const float h = 0.08f + 0.14f * rnd( i + 9 ) + ( i == 34 ? 0.34f : 0.0f );
            box( enamel, i % 4 ? Brick : Cream, place( x, 0.96f + h, z ), 0.13f, h, 0.14f );
            box( enamel, i % 3 ? BrickDark : Copper, place( x, 0.96f + 2.0f * h + 0.04f, z ), 0.14f, 0.04f, 0.1f );
            if ( i % 6 == 0 ) glow( x, 0.96f + h, z + 0.15f, { 0.03f, 0.03f, 0.005f }, Gas );
        }
        for ( float x : { -3.05f, 3.05f } )
            for ( float z : { -1.3f, 1.9f } ) box( metal, Brass, place( x, 1.7f, z ), 0.03f, 0.8f, 0.03f );
        for ( float z : { -1.3f, 1.9f } ) box( metal, Brass, place( 0.0f, 2.5f, z ), 3.08f, 0.03f, 0.03f );
        for ( float x : { -3.05f, 3.05f } ) box( metal, Brass, place( x, 2.5f, 0.3f ), 0.03f, 0.03f, 1.6f );
        for ( float x : { -1.8f, 0.0f, 1.8f } )
        {
            box( metal, Char, place( x, 2.46f, -1.3f ), 0.34f, 0.05f, 0.1f );
            glow( x, 2.4f, -1.26f, { 0.3f, 0.012f, 0.05f }, Day );
            light( x, 2.3f, 0.2f, "white", 2.4f, 3.4f );
        }
        for ( float x : { -3.7f, 3.7f } )
        {
            cyl( metal, Brass, x, 0.0f, 1.9f, 0.05f, 1.0f, 10 );
            ball( metal, Brass, x, 1.05f, 1.9f, { 0.09f, 0.09f, 0.09f } );
        }
        for ( float x : { -2.3f, -0.8f, 0.8f, 2.3f } )
        {
            box( enamel, Cream, place( x, 0.75f, 2.02f, 0.0f, -0.35f ), 0.35f, 0.16f, 0.015f );
            block( x, 0.3f, 1.75f * 0.95f );
        }
    }
    else if ( name == "bt_mind" )
    {
        // The city mind in its case: on a stepped plinth the old cabinet with its one green line, a case of thin brass
        // and glass edges about it, two spots from above, rope posts before it.
        for ( int i = 0; i < 3; ++i )
            soft( enamel, i == 1 ? Teal : Slate, place( 0.0f, 0.1f + i * 0.2f, -0.2f ), 2.3f - i * 0.3f, 0.1f,
                  1.4f - i * 0.18f, 0.04f );
        soft( enamel, Color{ 150, 140, 114, 255 }, place( 0.0f, 1.5f, -0.3f ), 0.9f, 0.9f, 0.5f, 0.1f );
        for ( int i = 0; i < 5; ++i )
            box( metal, Char, place( -0.45f, 1.0f + i * 0.14f, 0.22f ), 0.32f, 0.03f, 0.012f );
        box( enamel, Char, place( 0.0f, 1.95f, 0.22f ), 0.66f, 0.28f, 0.015f );
        show( "display_bt_mind", place( 0.0f, 1.95f, 0.25f ), 0.0f, 0.6f, 0.24f, 0.012f, false );
        for ( int i = 0; i < 4; ++i ) ball( metal, Brass, 0.2f + i * 0.18f, 1.2f, 0.22f, { 0.055f, 0.055f, 0.04f } );
        for ( float x : { -1.35f, 1.35f } )
        {
            for ( float z : { -1.0f, 0.55f } ) box( metal, Brass, place( x, 1.75f, z ), 0.035f, 1.15f, 0.035f );
            box( metal, Brass, place( x, 2.9f, -0.22f ), 0.035f, 0.035f, 0.82f );
        }
        for ( float z : { -1.0f, 0.55f } ) box( metal, Brass, place( 0.0f, 2.9f, z ), 1.38f, 0.035f, 0.035f );
        glow( 0.0f, 0.63f, 0.66f, { 1.3f, 0.012f, 0.012f }, Mind );
        for ( float x : { -2.9f, 2.9f } )
        {
            pipe( metal, Iron6, { { x, 0.0f, -0.9f }, { x, 3.2f, -0.9f }, { x * 0.6f, 3.4f, -0.3f } }, 0.07f );
            lathe( enamel, Char, x * 0.6f, 3.2f, -0.3f, { { 0.2f, 0.0f }, { 0.12f, 0.24f }, { 0.0f, 0.26f } }, 14 );
            glow( x * 0.6f, 3.2f, -0.3f, { 0.13f, 0.012f, 0.13f }, Day );
            light( x * 0.55f, 2.9f, 0.4f, "white", 3.4f, 4.0f );
            block( x, -0.9f, 0.3f );
        }
        light( 0.0f, 1.4f, 1.0f, "green", 1.8f, 3.0f );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -2.8f + i * 1.4f;
            cyl( metal, Brass, x, 0.0f, 1.9f, 0.05f, 0.95f, 10 );
            cyl( metal, Brass, x, 0.0f, 1.9f, 0.18f, 0.05f, 14 );
            if ( i < 4 )
                pipe( cloth, Velvet, { { x, 0.92f, 1.9f }, { x + 0.7f, 0.7f, 1.9f }, { x + 1.4f, 0.92f, 1.9f } },
                      0.045f );
        }
        for ( float x : { -1.4f, 0.0f, 1.4f } ) block( x, -0.2f, 1.1f );
    }
    else if ( name == "bt_petitions" )
    {
        // The wall of petitions: a long pale wall hung with the framed sheets, row upon row, one lit by itself; a rail
        // and a lectern with the index.
        soft( enamel, Color{ 214, 220, 216, 255 }, place( 0.0f, 1.6f, -0.3f ), 4.7f, 1.6f, 0.14f, 0.06f );
        soft( enamel, Teal, place( 0.0f, 3.28f, -0.25f ), 4.8f, 0.1f, 0.2f, 0.05f );
        for ( int r = 0; r < 4; ++r )
            for ( int i = 0; i < 15; ++i )
            {
                const float x = -4.2f + i * 0.6f, y = 0.55f + r * 0.66f;
                const bool  one = r == 2 && i == 7;
                box( enamel, one ? Brass : Oak, place( x, y, -0.14f ), 0.24f, 0.28f, 0.015f );
                box( enamel, Paper, place( x + ( rnd( r * 15 + i ) - 0.5f ) * 0.02f, y, -0.12f ), 0.2f, 0.24f, 0.006f );
                for ( int k = 0; k < 4; ++k )
                    box( enamel, Slate, place( x - 0.02f * ( k % 2 ), y + 0.14f - k * 0.08f, -0.11f ),
                         0.13f - 0.02f * ( k % 3 ), 0.009f, 0.004f );
                if ( rnd( r * 15 + i + 90 ) > 0.8f )
                    box( enamel, Velvet, place( x + 0.1f, y - 0.16f, -0.105f ), 0.04f, 0.04f, 0.004f );
                if ( one ) glow( x, y + 0.36f, -0.08f, { 0.2f, 0.02f, 0.02f }, Gas );
            }
        for ( float x : { -3.0f, 0.0f, 3.0f } )
        {
            rod( metal, Brass, x, 3.0f, 0.3f, 0.07f, 1.4f, 12 );
            pipe( metal, Brass, { { x, 3.25f, -0.15f }, { x, 3.0f, 0.3f } }, 0.025f );
            glow( x, 2.92f, 0.3f, { 0.65f, 0.012f, 0.04f }, Day );
            light( x, 2.6f, 0.9f, "white", 3.4f, 4.4f );
        }
        rod( metal, Brass, 0.0f, 0.95f, 0.8f, 0.04f, 9.0f, 10 );
        for ( float x : { -4.4f, -2.2f, 0.0f, 2.2f, 4.4f } ) cyl( metal, Brass, x, 0.0f, 0.8f, 0.04f, 0.95f, 8 );
        soft( enamel, Oak, place( 0.0f, 0.55f, 1.7f ), 0.22f, 0.55f, 0.18f, 0.04f );
        box( enamel, Paper, place( 0.0f, 1.14f, 1.74f, 0.0f, 0.45f ), 0.42f, 0.03f, 0.3f );
        block( 0.0f, 1.7f, 0.4f );
        for ( int i = 0; i <= 9; ++i ) block( -4.4f + i * 0.98f, 0.0f, 0.55f );
    }
    else if ( name == "bt_reading" )
    {
        // The reading room: two long tables with green-shaded lamps, the readers of the old logs, chairs pushed back as
        // if someone had just gone.
        for ( float x : { -2.5f, 2.5f } )
        {
            soft( enamel, Oak, place( x, 0.78f, 0.3f ), 1.9f, 0.05f, 0.8f, 0.02f );
            for ( float s : { -1.65f, 1.65f } ) box( enamel, Oak, place( x + s, 0.38f, 0.3f ), 0.09f, 0.38f, 0.65f );
            for ( float s : { -1.0f, 0.2f } )
            {
                cyl( metal, Brass, x + s, 0.83f, 0.0f, 0.1f, 0.05f, 14 );
                cyl( metal, Brass, x + s, 0.86f, 0.0f, 0.025f, 0.42f, 8 );
                rod( enamel, Green6, x + s, 1.3f, 0.05f, 0.11f, 0.5f, 14 );
                glow( x + s, 1.19f, 0.07f, { 0.22f, 0.008f, 0.07f }, Gas );
                box( enamel, Paper, place( x + s, 0.845f, 0.55f, 0.12f ), 0.26f, 0.008f, 0.18f );
            }
            soft( enamel, Slate, place( x + 1.2f, 1.14f, 0.05f ), 0.4f, 0.3f, 0.26f, 0.05f );
            show( "display_bt_reader", place( x + 1.2f, 1.16f, 0.33f ), 0.0f, 0.32f, 0.22f, 0.012f, false );
            for ( float s : { -0.95f, 0.55f } )
            {
                const float spin = ( rnd( (unsigned)( x + s + 9 ) ) - 0.5f ) * 0.8f;
                soft( enamel, Velvet, place( x + s, 0.46f, 1.45f, spin ), 0.28f, 0.05f, 0.28f, 0.03f );
                soft( enamel, Oak, place( x + s, 0.88f, 1.72f, spin ), 0.28f, 0.32f, 0.04f, 0.02f );
                for ( float c : { -0.2f, 0.2f } )
                    box( enamel, Oak, place( x + s + c, 0.22f, 1.45f, spin ), 0.03f, 0.22f, 0.22f );
            }
            light( x, 1.7f, 0.4f, "amber", 2.6f, 3.6f );
            for ( float s : { -1.2f, 0.0f, 1.2f } ) block( x + s, 0.3f, 0.75f );
        }
        // The catalogue between them.
        soft( enamel, Oak, place( 0.0f, 1.0f, -1.3f ), 4.2f, 1.0f, 0.3f, 0.04f );
        for ( int r = 0; r < 4; ++r )
            for ( int i = 0; i < 18; ++i )
            {
                box( enamel, Color{ 164, 118, 72, 255 }, place( -3.9f + i * 0.46f, 0.3f + r * 0.44f, -0.98f ), 0.2f,
                     0.19f, 0.012f );
                box( metal, Brass, place( -3.9f + i * 0.46f, 0.3f + r * 0.44f, -0.96f ), 0.06f, 0.025f, 0.012f );
            }
        light( 0.0f, 2.8f, -0.2f, "soft", 3.0f, 5.5f );
        for ( int i = 0; i <= 8; ++i ) block( -3.9f + i * 0.98f, -1.3f, 0.5f );
    }
    else if ( name == "bt_compact" )
    {
        // Rolling shelves on their rails: six ranges, each with a great handwheel on its end face, one aisle wound open
        // and lit from inside.
        for ( float z : { -1.2f, 0.6f } )
            box( metal, Color{ 130, 136, 140, 255 }, place( 0.0f, 0.03f, z ), 4.8f, 0.03f, 0.05f );
        const float at[6] = { -4.2f, -2.9f, -1.6f, 1.0f, 2.3f, 3.6f };
        for ( int k = 0; k < 6; ++k )
        {
            const float x = at[k];
            soft( enamel, k % 2 ? Teal : Color{ 150, 164, 160, 255 }, place( x, 1.35f, -0.3f ), 0.58f, 1.3f, 1.15f,
                  0.04f );
            box( enamel, Cream, place( x, 2.1f, 0.87f ), 0.34f, 0.24f, 0.008f );
            for ( int i = 0; i < 3; ++i )
                box( enamel, Char, place( x, 2.2f - i * 0.11f, 0.885f ), 0.24f, 0.016f, 0.004f );
            hoop( metal, Char, x, 1.15f, 0.99f, 0.36f, 0.0f, 2.0f * PI, 0.035f );
            for ( int i = 0; i < 3; ++i )
            {
                const float a = i * PI * 2.0f / 3.0f + k;
                pipe( metal, Brass,
                      { { x, 1.15f, 0.96f }, { x + 0.36f * cosf( a ), 1.15f + 0.36f * sinf( a ), 0.99f } }, 0.022f );
            }
            // The boxes on top, seen from above.
            for ( int i = 0; i < 4; ++i )
                box( cloth, i % 3 ? Paper : Color{ 180, 150, 110, 255 },
                     place( x + ( rnd( k * 4 + i ) - 0.5f ) * 0.3f, 2.77f, -1.2f + i * 0.5f ), 0.28f, 0.12f, 0.2f );
            for ( float z : { -0.85f, 0.25f } ) block( x, z, 0.65f );
        }
        for ( float x : { -0.95f, 0.35f } )
        {
            for ( int r = 0; r < 4; ++r )
                for ( int i = 0; i < 9; ++i )
                    box( cloth,
                         ( i + r ) % 3 == 0   ? Velvet
                         : ( i + r ) % 3 == 1 ? Paper
                                              : Teal,
                         place( x, 0.45f + r * 0.58f, -1.3f + i * 0.24f ), 0.05f, 0.2f, 0.09f );
        }
        glow( -0.3f, 0.02f, -0.3f, { 0.45f, 0.008f, 1.1f }, { 1.4f, 2.6f, 2.2f, 0.0f } );
        light( -0.3f, 2.0f, 0.2f, "teal", 3.4f, 3.6f );
        light( -3.0f, 3.0f, 1.8f, "cold", 3.0f, 5.0f );
        light( 3.0f, 3.0f, 1.8f, "cold", 3.0f, 5.0f );
    }
    else if ( name == "bt_file" )
    {
        // The file: in a round pool of light one table, the open folder, one chair; over it the Konkordanz's soft ring,
        // and the pages of the petition standing in the light.
        cyl( enamel, Slate, 0.0f, 0.0f, 0.3f, 2.4f, 0.06f, 40 );
        arc( enamel, Brass, 0.0f, 0.08f, 0.3f, 2.15f, 0.0f, 2.0f * PI, 0.035f );
        cyl( enamel, Oak, 0.0f, 0.82f, 0.3f, 1.35f, 0.07f, 36 );
        cyl( metal, Brass, 0.0f, 0.06f, 0.3f, 0.2f, 0.76f, 16 );
        for ( float s : { -0.36f, 0.36f } )
        {
            box( enamel, Paper, place( s, 0.905f, 0.3f, s * 0.1f ), 0.34f, 0.012f, 0.46f );
            for ( int i = 0; i < 7; ++i )
                box( enamel, Slate, place( s, 0.92f, -0.03f + i * 0.11f, s * 0.1f ), 0.25f - 0.03f * ( i % 2 ), 0.003f,
                     0.014f );
        }
        box( enamel, Velvet, place( 0.86f, 0.92f, 0.0f, 0.5f ), 0.2f, 0.035f, 0.28f );
        soft( enamel, Velvet, place( 0.0f, 0.5f, 1.95f ), 0.34f, 0.05f, 0.3f, 0.03f );
        soft( enamel, Oak, place( 0.0f, 0.95f, 2.22f ), 0.34f, 0.34f, 0.04f, 0.02f );
        for ( float c : { -0.25f, 0.25f } ) box( enamel, Oak, place( c, 0.24f, 1.95f ), 0.03f, 0.24f, 0.24f );
        arc( enamel, Pearl, 0.0f, 3.2f, 0.3f, 1.5f, 0.0f, 2.0f * PI, 0.1f );
        for ( int i = 0; i < 12; ++i )
            glow( 1.5f * cosf( i * PI / 6.0f ), 3.08f, 0.3f + 1.5f * sinf( i * PI / 6.0f ), { 0.12f, 0.015f, 0.12f },
                  Day );
        for ( float x : { -2.5f, 0.0f, 2.5f } )
        {
            const float z = x == 0.0f ? -1.55f : -0.9f;
            box( metal, Char, place( x, 0.12f, z ), 0.7f, 0.12f, 0.12f );
            show( "display_bt_page", place( x, 1.6f, z ), 0.0f, 0.68f, 0.95f, 0.012f, false );
            glow( x, 0.26f, z + 0.05f, { 0.55f, 0.012f, 0.03f }, Cool );
            block( x, z, 0.5f );
        }
        light( 0.0f, 2.6f, 0.5f, "white", 6.0f, 4.6f );
        light( -3.0f, 1.8f, 0.0f, "violet", 1.8f, 3.6f );
        light( 3.0f, 1.8f, 0.0f, "violet", 1.8f, 3.6f );
        block( 0.0f, 0.3f, 1.35f );
    }
    else if ( name == "bt_store" )
    {
        // The store of the city's memory: a great drum of brass plates stacked high, a lit slot in each, cables into the
        // floor, four lamp pillars; what the squad has come to empty.
        cyl( metal, Color{ 80, 86, 90, 255 }, 0.0f, 0.0f, 0.1f, 2.5f, 0.2f, 40 );
        cyl( metal, Char, 0.0f, 0.2f, 0.1f, 1.45f, 3.0f, 32 );
        for ( int k = 0; k < 8; ++k )
        {
            cyl( metal, k % 2 ? Brass : Color{ 168, 126, 62, 255 }, 0.0f, 0.4f + k * 0.36f, 0.1f, 1.65f, 0.14f, 32 );
            for ( int i = 0; i < 16; ++i )
            {
                const float a = i * PI / 8.0f + k * 0.13f;
                if ( sinf( a ) < -0.2f ) continue;
                glow( 1.53f * cosf( a ), 0.63f + k * 0.36f, 0.1f + 1.53f * sinf( a ), { 0.07f, 0.035f, 0.07f },
                      rnd( k * 16 + i ) > 0.82f ? Cinder : Mind );
            }
        }
        lathe( metal, Brass, 0.0f, 3.2f, 0.1f, { { 1.75f, 0.0f }, { 1.2f, 0.3f }, { 0.4f, 0.55f }, { 0.0f, 0.6f } },
               32 );
        glow( 0.0f, 3.86f, 0.1f, { 0.22f, 0.08f, 0.22f }, Day );
        for ( float x : { -3.8f, 3.8f } )
        {
            for ( float z : { -1.2f, 1.5f } )
            {
                soft( enamel, Pearl, place( x, 1.25f, z ), 0.24f, 1.25f, 0.24f, 0.1f );
                glow( x, 2.6f, z, { 0.18f, 0.1f, 0.18f }, Cool );
                block( x, z, 0.4f );
            }
            pipe( metal, Char, { { x * 0.4f, 1.1f, 0.1f }, { x * 0.75f, 0.12f, 0.2f }, { x, 0.1f, 1.0f } }, 0.13f );
            pipe( metal, Color{ 120, 60, 130, 255 },
                  { { x * 0.4f, 2.1f, -0.2f }, { x * 0.8f, 0.14f, -0.6f }, { x, 0.1f, -1.2f } }, 0.1f );
            light( x * 0.75f, 2.6f, 0.2f, "white", 3.6f, 5.0f );
        }
        light( 0.0f, 2.2f, 2.6f, "green", 3.6f, 5.0f );
        light( 0.0f, 4.2f, 1.2f, "accent", 3.0f, 6.0f );
        block( 0.0f, 0.1f, 2.0f );
    }
    // Small things, a kind of its own for each part of the town.
    else if ( name == "bt_stump" )
    {
        lathe( enamel, Bark, -0.3f, 0.0f, 0.4f, { { 0.5f, 0.0f }, { 0.32f, 0.25f }, { 0.3f, 0.6f }, { 0.0f, 0.62f } },
               12 );
        cyl( enamel, Color{ 190, 150, 110, 255 }, -0.3f, 0.62f, 0.4f, 0.26f, 0.015f, 16 );
        crown( 0.55f, 0.3f, 0.5f, 0.45f, 9, v );
        litter( 0.0f, 0.6f, 0.9f, 0.5f, 14, v + 3 );
        block( -0.3f, 0.4f, 0.5f );
        block( 0.55f, 0.5f, 0.35f );
    }
    else if ( name == "bt_fungus" )
    {
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -0.6f + i * 0.24f, h = 0.2f + 0.35f * rnd( v + i ), z = 0.3f + 0.3f * rnd( v + i + 9 );
            cyl( enamel, Cream, x, 0.0f, z, 0.05f, h, 8 );
            ball( enamel, i % 2 ? Lilac : Plum, x, h, z, { 0.17f, 0.09f, 0.17f } );
        }
        glow( 0.0f, 0.04f, 0.45f, { 0.4f, 0.006f, 0.2f }, Violet );
    }
    else if ( name == "bt_gas" )
    {
        gaslamp( 0.0f, 0.4f, 2.2f, 2.6f );
        block( 0.0f, 0.4f, 0.25f );
    }
    else if ( name == "bt_pots" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.65f + i * 0.65f;
            lathe( enamel, BrickDark, x, 0.0f, 0.35f,
                   { { 0.0f, 0.0f }, { 0.18f, 0.01f }, { 0.26f, 0.36f }, { 0.0f, 0.36f } }, 14 );
            crown( x, 0.55f, 0.35f, 0.3f, 6, v + i * 9 );
        }
        block( 0.0f, 0.35f, 0.6f );
    }
    else if ( name == "bt_case" )
    {
        // A small show case with a thing of the old town in it.
        soft( enamel, Slate, place( 0.0f, 0.42f, 0.4f ), 0.6f, 0.42f, 0.34f, 0.04f );
        for ( float x : { -0.55f, 0.55f } )
            for ( float z : { 0.12f, 0.68f } ) box( metal, Brass, place( x, 1.1f, z ), 0.014f, 0.26f, 0.014f );
        for ( float z : { 0.12f, 0.68f } ) box( metal, Brass, place( 0.0f, 1.36f, z ), 0.56f, 0.014f, 0.014f );
        for ( float x : { -0.55f, 0.55f } ) box( metal, Brass, place( x, 1.36f, 0.4f ), 0.014f, 0.014f, 0.28f );
        if ( v % 2 )
            lathe( enamel, Copper, 0.0f, 0.85f, 0.4f,
                   { { 0.0f, 0.0f }, { 0.16f, 0.01f }, { 0.2f, 0.18f }, { 0.06f, 0.34f }, { 0.0f, 0.35f } }, 16 );
        else
        {
            box( enamel, Paper, place( 0.0f, 0.9f, 0.4f, 0.3f ), 0.28f, 0.04f, 0.2f );
            ball( metal, Brass, 0.3f, 0.93f, 0.4f, { 0.08f, 0.08f, 0.08f } );
        }
        glow( 0.0f, 0.86f, 0.66f, { 0.4f, 0.008f, 0.01f }, Day );
        block( 0.0f, 0.4f, 0.65f );
    }
    else if ( name == "bt_boxes" )
    {
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -0.55f + ( i % 3 ) * 0.55f, y = 0.18f + ( i / 3 ) * 0.36f;
            box( cloth, i % 2 ? Color{ 180, 150, 110, 255 } : Teal,
                 place( x, y, 0.35f, ( rnd( v + i ) - 0.5f ) * 0.25f ), 0.25f, 0.17f, 0.3f );
            box( enamel, Paper, place( x, y, 0.66f, ( rnd( v + i ) - 0.5f ) * 0.25f ), 0.12f, 0.06f, 0.006f );
        }
        block( 0.0f, 0.35f, 0.7f );
    }
    else if ( name == "bt_cart" )
    {
        // A cart of files and the step stool beside it.
        for ( float y : { 0.3f, 0.85f } ) soft( enamel, Slate, place( -0.25f, y, 0.45f ), 0.55f, 0.03f, 0.3f, 0.02f );
        for ( float x : { -0.75f, 0.25f } )
            for ( float z : { 0.2f, 0.7f } )
            {
                box( metal, Brass, place( x, 0.55f, z ), 0.018f, 0.5f, 0.018f );
                ball( metal, Char, x, 0.07f, z, { 0.07f, 0.07f, 0.04f } );
            }
        for ( int i = 0; i < 8; ++i )
            box( cloth,
                 i % 3 == 0   ? Velvet
                 : i % 3 == 1 ? Paper
                              : Teal,
                 place( -0.68f + i * 0.12f, 1.07f, 0.45f ), 0.045f, 0.18f, 0.22f );
        for ( int i = 0; i < 2; ++i )
            box( enamel, Oak, place( 0.7f, 0.14f + i * 0.24f, 0.55f - i * 0.16f ), 0.24f, 0.12f, 0.16f );
        block( -0.25f, 0.45f, 0.6f );
        block( 0.7f, 0.5f, 0.3f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

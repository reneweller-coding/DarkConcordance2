/**
 * @file LevelTaleKasimir.cpp
 * @brief   What the rooms of Kasimir's last night aboard the Not Our Concern are known by (sets/tale_kasimir.txt): the
 *          desk in his cabin where the letters are written, the arms rack with its one long rifle, the service record,
 *          the chair they would reset him in, the mess table, the observation scope, the suit lockers, the vault of
 *          transcripts, the boat berth and, in the last hall, the boat that flies to the Hanse.
 * @details Built with a piece's frame (LevelPieces.h). A patrol ship of the Konkordanz: clean white polymer, steel,
 *          red light where the ship stands to.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::taleKasimir( const std::string &name, unsigned v )
{
    if ( name.rfind( "tk_", 0 ) != 0 ) return false;
    const Vector4 White9 = { 3.2f, 3.4f, 3.7f, 0.0f }, Blue9 = { 0.7f, 1.8f, 4.2f, 0.0f },
                  Stop = { 5.0f, 0.35f, 0.2f, 0.0f }, Go = { 0.4f, 3.6f, 1.4f, 0.0f },
                  Warm = { 4.4f, 2.8f, 1.2f, 0.0f };
    const Color   Pearl = { 226, 230, 232, 255 }, Pale = { 180, 190, 198, 255 }, Steel6 = { 122, 130, 140, 255 },
                  Deep = { 56, 66, 80, 255 }, Navy = { 38, 52, 92, 255 }, Char = { 22, 24, 28, 255 },
                  Red7 = { 172, 46, 40, 255 }, Sand = { 196, 176, 132, 255 }, Olive = { 96, 110, 84, 255 },
                  Paper = { 232, 224, 196, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &grate = m_kit.m_grate;

    // A red stripe of the standing-to set in the deck.
    auto lane = [&]( float x, float z, float half )
    {
        box( enamel, Red7, place( x, 0.008f, z ), half, 0.008f, 0.07f );
        for ( int i = 0; i < (int)( half * 2 ); ++i )
            box( enamel, Pearl, place( x - half + 0.5f + i, 0.013f, z ), 0.14f, 0.006f, 0.07f );
    };
    // A lamp strip on a post, white or red.
    auto post = [&]( float x, float z, bool red, float power = 3.0f )
    {
        soft( enamel, Pearl, place( x, 1.3f, z ), 0.11f, 1.3f, 0.11f, 0.05f );
        glow( x, 1.8f, z + 0.115f, { 0.035f, 0.6f, 0.008f }, red ? Stop : White9 );
        light( x, 2.1f, z + 0.5f, red ? "red" : "white", power, 4.6f );
    };
    // A white bulkhead panel behind a room's thing: framed, with seams and a light strip on its top.
    auto panel = [&]( float x, float z, float hw, float hh, bool red = false )
    {
        soft( enamel, Pearl, place( x, hh, z ), hw, hh, 0.1f, 0.05f );
        const int n = std::max( 2, (int)( hw * 1.4f ) );
        for ( int i = 1; i < n; ++i )
            box( enamel, Pale, place( x - hw + i * 2.0f * hw / n, hh, z + 0.102f ), 0.012f, hh - 0.08f, 0.004f );
        soft( metal, Steel6, place( x, 2.0f * hh + 0.06f, z + 0.05f ), hw + 0.06f, 0.07f, 0.17f, 0.03f );
        glow( x, 2.0f * hh - 0.03f, z + 0.18f, { hw - 0.3f, 0.018f, 0.025f }, red ? Stop : White9 );
    };

    m_painted = true;
    // The room's own mood: two broad lamps of its colour to either side of its landmark, that no two rooms look alike.
    static const std::pair<const char *, const char *> Mood[] = { { "tk_desk", "amber" },  { "tk_rifle", "red" },
                                                                  { "tk_record", "teal" }, { "tk_reset", "violet" },
                                                                  { "tk_mess", "amber" },  { "tk_scope", "violet" },
                                                                  { "tk_suits", "red" },   { "tk_copy", "green" },
                                                                  { "tk_boats", "red" },   { "tk_hopper", "red" } };
    for ( const auto &mood : Mood )
        if ( name == mood.first )
            for ( float x : { -3.6f, 3.6f } ) light( x, 2.4f, 2.0f, mood.second, 5.0f, 6.5f );
    if ( name == "tk_desk" )
    {
        // His cabin: the bunk made up square, the fold-down desk with the letters under its lamp, a picture panel, the
        // empty rifle brackets.
        panel( 0.0f, -0.9f, 3.9f, 1.4f );
        soft( enamel, Steel6, place( -2.4f, 0.3f, -0.2f ), 1.45f, 0.24f, 0.6f, 0.05f );
        soft( cloth, Navy, place( -2.3f, 0.61f, -0.2f ), 1.25f, 0.1f, 0.54f, 0.08f );
        soft( cloth, Pearl, place( -3.55f, 0.72f, -0.2f ), 0.22f, 0.09f, 0.4f, 0.08f );
        box( cloth, Red7, place( -1.35f, 0.72f, -0.2f ), 0.12f, 0.012f, 0.55f );
        // The desk.
        soft( enamel, Pearl, place( 1.3f, 0.86f, -0.35f ), 1.6f, 0.05f, 0.45f, 0.02f );
        for ( float s : { -1.4f, 1.4f } )
            pipe( metal, Steel6, { { 1.3f + s, 0.82f, 0.0f }, { 1.3f + s, 0.35f, -0.78f } }, 0.045f );
        for ( int i = 0; i < 4; ++i )
        {
            const float x = 0.4f + i * 0.55f, spin = ( rnd( i ) - 0.5f ) * 0.5f;
            box( enamel, Paper, place( x, 0.92f + 0.003f * i, -0.3f, spin ), 0.21f, 0.004f, 0.29f );
            for ( int k = 0; k < 5; ++k )
                box( enamel, Deep, place( x, 0.928f + 0.003f * i, -0.45f + k * 0.075f, spin ),
                     0.16f - 0.04f * ( k == 4 ), 0.001f, 0.007f );
        }
        box( metal, Char, place( 1.95f, 0.93f, -0.15f, 0.9f ), 0.16f, 0.012f, 0.012f );
        cyl( metal, Steel6, 2.6f, 0.91f, -0.6f, 0.12f, 0.05f, 14 );
        pipe( metal, Steel6, { { 2.6f, 0.94f, -0.6f }, { 2.6f, 1.6f, -0.65f }, { 2.0f, 1.62f, -0.4f } }, 0.028f );
        lathe( enamel, Sand, 1.95f, 1.45f, -0.4f, { { 0.22f, 0.0f }, { 0.08f, 0.17f }, { 0.0f, 0.18f } }, 18 );
        glow( 1.95f, 1.46f, -0.4f, { 0.13f, 0.008f, 0.13f }, Warm );
        soft( enamel, Navy, place( 1.1f, 0.5f, 0.55f ), 0.3f, 0.06f, 0.28f, 0.04f );
        soft( enamel, Navy, place( 1.1f, 0.95f, 0.83f ), 0.28f, 0.3f, 0.05f, 0.03f );
        cyl( metal, Steel6, 1.1f, 0.0f, 0.55f, 0.07f, 0.45f, 10 );
        // The picture of a sky, the empty brackets.
        box( enamel, Char, place( 0.6f, 2.0f, -0.78f ), 0.85f, 0.45f, 0.02f );
        show( "display_tk_letter", place( 0.6f, 2.0f, -0.75f ), 0.0f, 0.8f, 0.4f, 0.012f, false );
        for ( float x : { 2.5f, 3.4f } )
        {
            box( metal, Steel6, place( x, 1.9f, -0.72f ), 0.05f, 0.14f, 0.09f );
            box( metal, Char, place( x, 1.82f, -0.66f ), 0.04f, 0.03f, 0.1f );
        }
        for ( int i = 0; i < 2; ++i )
            soft( enamel, Olive, place( 3.0f + i * 0.45f, 0.28f + i * 0.04f, -0.35f ), 0.2f, 0.28f + i * 0.04f, 0.4f,
                  0.05f );
        light( 1.8f, 1.6f, 0.0f, "soft", 4.4f, 4.2f );
        light( -2.4f, 2.3f, 0.3f, "cold", 2.4f, 4.0f );
        for ( float x : { -3.3f, -2.3f, -1.4f } ) block( x, -0.2f, 0.65f );
        for ( float x : { 0.2f, 1.3f, 2.4f } ) block( x, -0.4f, 0.55f );
        block( 3.2f, -0.35f, 0.5f );
    }
    else if ( name == "tk_rifle" )
    {
        // The arms rack: rows of short security carbines behind bars, and before it on its own lit bench the one long
        // rifle with the scope, taken apart and wiped, its magazines beside it.
        panel( 0.0f, -0.9f, 4.4f, 1.45f, true );
        for ( int i = 0; i < 14; ++i )
        {
            const float x = -3.9f + i * 0.6f;
            box( metal, Char, place( x, 1.45f, -0.72f ), 0.06f, 0.55f, 0.05f );
            box( metal, Deep, place( x, 1.0f, -0.69f ), 0.1f, 0.17f, 0.07f );
            box( metal, Steel6, place( x, 2.12f, -0.72f ), 0.022f, 0.16f, 0.022f );
            glow( x, 2.45f, -0.76f, { 0.03f, 0.03f, 0.008f }, i == 9 ? Stop : Go );
        }
        for ( float y : { 0.75f, 1.75f } ) rod( metal, Steel6, 0.0f, y, -0.55f, 0.03f, 8.3f, 8 );
        soft( enamel, Deep, place( 0.0f, 0.45f, 0.5f ), 2.3f, 0.45f, 0.55f, 0.06f );
        soft( cloth, Olive, place( 0.0f, 0.93f, 0.5f ), 2.2f, 0.025f, 0.5f, 0.01f );
        // The long rifle.
        rod( metal, Char, 0.5f, 1.04f, 0.4f, 0.045f, 2.4f, 12 );
        rod( metal, Steel6, 1.55f, 1.04f, 0.4f, 0.062f, 0.3f, 12 );
        box( metal, Deep, place( -0.6f, 1.04f, 0.4f ), 0.42f, 0.085f, 0.07f );
        box( enamel, Sand, place( -1.35f, 1.02f, 0.45f, 0.14f ), 0.4f, 0.075f, 0.065f );
        rod( metal, Char, -0.35f, 1.24f, 0.4f, 0.09f, 0.95f, 16 );
        for ( float s : { -0.85f, 0.15f } ) rod( metal, Steel6, s, 1.24f, 0.4f, 0.11f, 0.1f, 16 );
        glow( 0.21f, 1.24f, 0.4f, { 0.012f, 0.06f, 0.06f }, Blue9 );
        for ( int i = 0; i < 4; ++i )
            box( metal, Char, place( 1.0f + i * 0.22f, 0.99f, 0.82f, 0.1f ), 0.06f, 0.04f, 0.15f );
        for ( int i = 0; i < 9; ++i )
            cyl( metal, Color{ 208, 168, 82, 255 }, -1.8f + i * 0.09f, 0.95f, 0.85f, 0.026f, 0.13f, 8 );
        for ( float x : { -1.3f, 1.3f } )
        {
            box( metal, Char, place( x, 2.95f, 0.1f ), 0.5f, 0.06f, 0.16f );
            glow( x, 2.87f, 0.13f, { 0.42f, 0.012f, 0.09f }, White9 );
        }
        light( 0.0f, 2.3f, 0.8f, "white", 5.0f, 3.8f );
        light( -3.6f, 2.4f, 0.4f, "red", 3.0f, 4.2f );
        light( 3.6f, 2.4f, 0.4f, "red", 3.0f, 4.2f );
        lane( 0.0f, 1.55f, 4.4f );
        for ( float x : { -1.7f, -0.6f, 0.6f, 1.7f } ) block( x, 0.5f, 0.65f );
        for ( int i = 0; i <= 9; ++i ) block( -4.1f + i * 0.91f, -0.75f, 0.45f );
    }
    else if ( name == "tk_record" )
    {
        // The service record: a broad curved console with three tall screens, the middle one with his file and the red
        // mark on it, data stacks to both sides.
        panel( 0.0f, -0.9f, 4.0f, 1.45f );
        for ( int k = -1; k <= 1; ++k )
        {
            const float x = k * 1.9f, z = -0.55f + 0.25f * k * k;
            soft( enamel, Char, place( x, 1.85f, z, -k * 0.3f ), 0.86f, 0.72f, 0.06f, 0.03f );
            show( k == 0 ? "display_tk_record" : "display_tk_rows", place( x, 1.85f, z + 0.075f, -k * 0.3f ), 0.0f,
                  0.8f, 0.66f, 0.012f, false );
            soft( enamel, Pearl, place( x, 0.82f, z + 0.55f, -k * 0.3f ), 0.92f, 0.07f, 0.42f, 0.03f );
            soft( enamel, Deep, place( x, 0.38f, z + 0.42f, -k * 0.3f ), 0.55f, 0.38f, 0.2f, 0.06f );
            glow( x, 0.9f, z + 0.6f, { 0.55f, 0.006f, 0.16f }, { 0.25f, 0.8f, 1.6f, 0.0f } );
        }
        for ( float x : { -3.75f, 3.75f } )
        {
            soft( enamel, Deep, place( x, 1.2f, -0.45f ), 0.45f, 1.2f, 0.35f, 0.06f );
            for ( int r = 0; r < 9; ++r )
            {
                box( metal, Char, place( x, 0.3f + r * 0.23f, -0.09f ), 0.36f, 0.08f, 0.012f );
                if ( rnd( r + (int)x + 20 ) > 0.35f )
                    glow( x - 0.26f, 0.3f + r * 0.23f, -0.07f, { 0.025f, 0.018f, 0.005f }, r % 4 == 1 ? Stop : Go );
                if ( rnd( r + (int)x + 40 ) > 0.55f )
                    glow( x + 0.1f, 0.3f + r * 0.23f, -0.07f, { 0.12f, 0.012f, 0.005f }, Blue9 );
            }
        }
        soft( enamel, Navy, place( 0.3f, 0.48f, 1.35f ), 0.32f, 0.06f, 0.3f, 0.05f );
        soft( enamel, Navy, place( 0.3f, 0.95f, 1.66f ), 0.3f, 0.34f, 0.06f, 0.04f );
        cyl( metal, Steel6, 0.3f, 0.0f, 1.35f, 0.07f, 0.43f, 10 );
        cyl( metal, Steel6, 0.3f, 0.0f, 1.35f, 0.3f, 0.05f, 20 );
        light( 0.0f, 1.9f, 0.6f, "cold", 4.0f, 4.4f );
        light( -3.2f, 2.6f, 0.6f, "white", 2.6f, 4.0f );
        light( 3.2f, 2.6f, 0.6f, "white", 2.6f, 4.0f );
        for ( int i = 0; i <= 8; ++i ) block( -3.9f + i * 0.98f, -0.3f, 0.6f );
        block( 0.3f, 1.35f, 0.4f );
    }
    else if ( name == "tk_reset" )
    {
        // Where they would reset him: a long white chair on a lit round dais, a halo of pale emitters on a jointed arm
        // over its head, the soft voice's console, two straps hanging open.
        cyl( enamel, Pearl, 0.0f, 0.0f, 0.3f, 2.2f, 0.14f, 40 );
        arc( enamel, Pale, 0.0f, 0.16f, 0.3f, 1.9f, 0.0f, 2.0f * PI, 0.035f );
        for ( int i = 0; i < 24; ++i )
            glow( 2.05f * cosf( i * PI / 12.0f ), 0.15f, 0.3f + 2.05f * sinf( i * PI / 12.0f ),
                  { 0.07f, 0.006f, 0.07f }, Blue9 );
        soft( enamel, Steel6, place( 0.0f, 0.42f, 0.4f ), 0.4f, 0.28f, 0.34f, 0.08f );
        soft( enamel, Pearl, place( 0.1f, 0.78f, 0.4f ), 0.7f, 0.12f, 0.46f, 0.1f );
        soft( enamel, Pearl, by( place( -0.85f, 1.15f, 0.4f ), 0.0f, 0.0f, 0.0f, -0.85f ), 0.62f, 0.11f, 0.44f, 0.09f );
        soft( enamel, Pearl, by( place( 1.1f, 0.66f, 0.4f ), 0.0f, 0.0f, 0.0f, -0.3f ), 0.45f, 0.09f, 0.4f, 0.08f );
        for ( float s : { -0.55f, 0.55f } )
            soft( enamel, Pale, place( 0.0f, 1.0f, 0.4f + s ), 0.55f, 0.06f, 0.08f, 0.05f );
        for ( float x : { -0.3f, 0.45f } ) box( cloth, Navy, place( x, 0.93f, 0.4f ), 0.07f, 0.03f, 0.5f );
        // The halo.
        pipe( metal, Steel6,
              { { -2.0f, 0.1f, -0.7f }, { -2.0f, 2.3f, -0.7f }, { -1.55f, 2.75f, -0.2f }, { -1.2f, 2.35f, 0.4f } },
              0.11f );
        hoop( enamel, Pearl, -1.2f, 1.85f, 0.4f, 0.55f, 0.0f, 2.0f * PI, 0.11f );
        for ( int i = 0; i < 10; ++i )
            glow( -1.2f + 0.42f * cosf( i * PI / 5.0f ), 1.85f + 0.42f * sinf( i * PI / 5.0f ), 0.4f,
                  { 0.035f, 0.035f, 0.08f }, Blue9 );
        soft( enamel, Deep, place( 2.9f, 0.65f, -0.3f ), 0.55f, 0.65f, 0.35f, 0.08f );
        box( enamel, Char, place( 2.9f, 1.65f, -0.2f, -0.3f ), 0.68f, 0.42f, 0.04f );
        show( "display_tk_reset", place( 2.9f, 1.65f, -0.15f, -0.3f ), 0.0f, 0.62f, 0.37f, 0.012f, false );
        panel( 0.0f, -1.45f, 3.6f, 1.35f );
        light( -0.6f, 2.7f, 0.7f, "cold", 5.0f, 4.4f );
        light( 2.9f, 1.8f, 0.6f, "cold", 1.8f, 3.0f );
        post( -3.8f, -0.2f, true, 3.4f );
        post( 3.9f, 0.9f, true, 2.6f );
        for ( float x : { -0.9f, 0.0f, 0.9f } ) block( x, 0.4f, 0.65f );
        block( -2.0f, -0.7f, 0.35f );
        block( 2.9f, -0.3f, 0.6f );
    }
    else if ( name == "tk_mess" )
    {
        // The mess: a long bolted table with benches, trays and cups of last evening, two places still laid face to
        // face, the dispenser wall.
        panel( 0.0f, -1.2f, 4.2f, 1.35f );
        for ( float x : { -3.0f, -1.7f } )
        {
            soft( enamel, Deep, place( x, 1.05f, -0.9f ), 0.55f, 1.05f, 0.25f, 0.05f );
            box( metal, Char, place( x, 1.0f, -0.64f ), 0.3f, 0.2f, 0.012f );
            for ( int i = 0; i < 3; ++i )
                glow( x - 0.2f + i * 0.2f, 1.55f, -0.64f, { 0.05f, 0.04f, 0.006f }, i == 1 ? Go : White9 );
            block( x, -0.9f, 0.6f );
        }
        box( enamel, Char, place( 1.8f, 1.85f, -1.08f ), 1.2f, 0.5f, 0.02f );
        show( "display_tk_rows", place( 1.8f, 1.85f, -1.05f ), 0.0f, 1.12f, 0.44f, 0.012f, false );
        soft( enamel, Pearl, place( 0.0f, 0.8f, 0.45f ), 3.4f, 0.06f, 0.55f, 0.03f );
        for ( float x : { -2.6f, 0.0f, 2.6f } )
        {
            cyl( metal, Steel6, x, 0.0f, 0.45f, 0.11f, 0.76f, 12 );
            cyl( metal, Steel6, x, 0.0f, 0.45f, 0.4f, 0.04f, 20 );
        }
        for ( float z : { -0.45f, 1.35f } )
        {
            soft( enamel, Navy, place( 0.0f, 0.46f, z ), 3.2f, 0.06f, 0.22f, 0.04f );
            for ( float x : { -2.8f, -1.0f, 1.0f, 2.8f } ) cyl( metal, Steel6, x, 0.0f, z, 0.06f, 0.42f, 8 );
        }
        for ( int i = 0; i < 5; ++i )
        {
            const float x = -2.6f + i * 1.3f, z = i == 2 ? 0.2f : 0.45f + 0.3f * ( i % 2 ? 1.0f : -1.0f ) * 0.5f;
            soft( enamel, Pale, place( x, 0.875f, z, ( rnd( i ) - 0.5f ) * 0.3f ), 0.32f, 0.018f, 0.22f, 0.012f );
            ball( enamel, i % 2 ? Sand : Olive, x - 0.1f, 0.91f, z, { 0.1f, 0.04f, 0.08f } );
            cyl( enamel, i == 2 ? Red7 : Pearl, x + 0.18f, 0.89f, z, 0.07f, 0.14f, 14 );
        }
        soft( enamel, Pale, place( 0.0f, 0.875f, 0.75f ), 0.32f, 0.018f, 0.22f, 0.012f );
        cyl( enamel, Pearl, 0.25f, 0.89f, 0.75f, 0.07f, 0.14f, 14 );
        for ( float x : { -2.0f, 2.0f } )
        {
            rod( metal, Steel6, x, 2.55f, 0.45f, 0.12f, 1.6f, 14 );
            glow( x, 2.42f, 0.45f, { 0.7f, 0.012f, 0.08f }, Warm );
            pipe( metal, Steel6, { { x, 2.65f, 0.45f }, { x, 2.75f, -1.1f } }, 0.035f );
            light( x, 2.2f, 0.6f, "soft", 3.6f, 4.2f );
        }
        for ( int i = 0; i <= 6; ++i ) block( -3.0f + i * 1.0f, 0.45f, 0.65f );
    }
    else if ( name == "tk_scope" )
    {
        // The observation post: a long window on the stars, under it the great telescope on its gimbal pointed out, the
        // plot of a year ago on the table.
        soft( enamel, Pearl, place( 0.0f, 0.5f, -1.0f ), 4.3f, 0.5f, 0.14f, 0.05f );
        box( enamel, Char, place( 0.0f, 1.9f, -1.08f ), 4.1f, 0.9f, 0.03f );
        for ( int i = 0; i < 70; ++i )
            glow( -3.95f + 7.9f * rnd( i ), 1.1f + 1.6f * rnd( i + 100 ), -1.03f,
                  { 0.012f + 0.012f * ( i % 9 == 0 ), 0.012f + 0.012f * ( i % 9 == 0 ), 0.004f },
                  i % 7 == 0 ? Warm : White9 );
        for ( float x : { -4.15f, -1.4f, 1.4f, 4.15f } )
            soft( metal, Steel6, place( x, 1.9f, -0.98f ), 0.09f, 0.95f, 0.1f, 0.03f );
        soft( metal, Steel6, place( 0.0f, 2.9f, -0.98f ), 4.25f, 0.1f, 0.12f, 0.03f );
        // The telescope.
        cyl( metal, Deep, -1.6f, 0.0f, 0.4f, 0.55f, 0.15f, 24 );
        cyl( metal, Steel6, -1.6f, 0.15f, 0.4f, 0.16f, 1.0f, 14 );
        for ( float s : { -0.42f, 0.42f } ) box( metal, Deep, place( -1.6f + s, 1.45f, 0.4f ), 0.06f, 0.36f, 0.1f );
        {
            const Matrix m = place( -1.6f, 1.6f, 0.35f, PI, -0.22f );
            soft( enamel, Pearl, by( m, 0.0f, 0.0f, 0.1f ), 0.3f, 0.3f, 1.1f, 0.26f );
            soft( metal, Char, by( m, 0.0f, 0.0f, 1.22f ), 0.36f, 0.36f, 0.12f, 0.3f );
            soft( metal, Char, by( m, 0.0f, 0.0f, -1.12f ), 0.11f, 0.11f, 0.18f, 0.08f );
            for ( float s : { -0.4f, 0.55f } ) soft( metal, Deep, by( m, 0.0f, 0.0f, s ), 0.34f, 0.34f, 0.06f, 0.28f );
        }
        // The plot table.
        soft( enamel, Deep, place( 2.0f, 0.42f, 0.4f ), 1.35f, 0.42f, 0.8f, 0.1f );
        show( "display_tk_plot", place( 2.0f, 0.855f, 0.4f ), 0.0f, 1.2f, 0.68f, 0.012f, true );
        light( 2.0f, 1.6f, 0.7f, "cold", 3.2f, 3.8f );
        light( -1.6f, 2.5f, 1.0f, "white", 3.0f, 3.8f );
        light( 0.0f, 2.2f, -0.4f, "cold", 2.4f, 5.0f );
        post( -4.0f, 0.6f, true, 2.4f );
        post( 4.1f, 0.6f, false, 2.6f );
        for ( int i = 0; i <= 9; ++i ) block( -4.1f + i * 0.91f, -0.95f, 0.45f );
        block( -1.6f, 0.4f, 0.7f );
        for ( float x : { 1.4f, 2.6f } ) block( x, 0.4f, 0.8f );
    }
    else if ( name == "tk_suits" )
    {
        // The white way aft: eight suit lockers in a row, each open on a clean white suit and its helmet, the deck
        // grating before them, the sign of the boats overhead.
        for ( int i = 0; i < 8; ++i )
        {
            const float x = -4.2f + i * 1.2f;
            soft( enamel, Pearl, place( x, 1.35f, -0.7f ), 0.56f, 1.35f, 0.28f, 0.06f );
            box( enamel, Deep, place( x, 1.3f, -0.41f ), 0.44f, 1.15f, 0.012f );
            const bool gone = i == 5;
            if ( !gone )
            {
                soft( enamel, i == 2 ? Sand : Pearl, place( x, 1.35f, -0.3f ), 0.22f, 0.36f, 0.14f, 0.08f );
                for ( float s : { -0.11f, 0.11f } )
                    soft( enamel, Pearl, place( x + s, 0.6f, -0.3f ), 0.08f, 0.4f, 0.1f, 0.05f );
                for ( float s : { -0.3f, 0.3f } )
                    soft( enamel, Pearl, place( x + s, 1.28f, -0.3f ), 0.065f, 0.36f, 0.08f, 0.04f );
                ball( enamel, Pale, x, 1.92f, -0.27f, { 0.2f, 0.2f, 0.18f } );
                ball( metal, Char, x, 1.92f, -0.15f, { 0.13f, 0.11f, 0.09f } );
                box( enamel, Navy, place( x, 1.45f, -0.15f ), 0.1f, 0.06f, 0.012f );
            }
            glow( x, 2.53f, -0.39f, { 0.3f, 0.025f, 0.012f }, gone ? Stop : White9 );
            block( x, -0.65f, 0.55f );
        }
        for ( int i = 0; i < 9; ++i ) box( grate, Steel6, place( -4.4f + i * 1.1f, 0.02f, 0.55f ), 0.5f, 0.02f, 0.62f );
        lane( 0.0f, 1.4f, 4.8f );
        box( enamel, Red7, place( 0.0f, 3.0f, -0.55f ), 1.2f, 0.22f, 0.06f );
        show( "display_tk_boats", place( 0.0f, 3.0f, -0.48f ), 0.0f, 1.1f, 0.19f, 0.012f, false );
        for ( float x : { -3.0f, 0.0f, 3.0f } ) light( x, 2.3f, 0.6f, "white", 3.2f, 4.4f );
        light( 1.8f, 2.6f, 0.2f, "red", 2.8f, 3.6f );
    }
    else if ( name == "tk_copy" )
    {
        // The transcript vault: a lit cylinder where the copies of the crew's minds rest, rows of small dark glass in a
        // white ring of drawers; one bay open, its slot empty, his.
        panel( 0.0f, -1.3f, 4.3f, 1.4f );
        cyl( metal, Steel6, 0.0f, 0.0f, -0.2f, 1.05f, 0.18f, 32 );
        cyl( enamel, Deep, 0.0f, 0.18f, -0.2f, 0.55f, 2.4f, 24 );
        for ( int k = 0; k < 6; ++k )
        {
            cyl( enamel, Pearl, 0.0f, 0.35f + k * 0.4f, -0.2f, 0.72f, 0.1f, 28 );
            for ( int i = 0; i < 12; ++i )
            {
                const float a = i * PI / 6.0f;
                if ( sinf( a ) < -0.3f ) continue;
                glow( 0.6f * cosf( a ), 0.58f + k * 0.4f, -0.2f + 0.6f * sinf( a ), { 0.045f, 0.09f, 0.045f },
                      k == 3 && i == 3 ? Stop : Blue9 );
            }
        }
        lathe( enamel, Pearl, 0.0f, 2.65f, -0.2f, { { 0.8f, 0.0f }, { 0.55f, 0.25f }, { 0.0f, 0.32f } }, 28 );
        for ( float side : { -1.0f, 1.0f } )
        {
            const float x = side * 2.85f;
            soft( enamel, Pearl, place( x, 1.0f, -0.85f ), 1.35f, 1.0f, 0.32f, 0.06f );
            for ( int r = 0; r < 4; ++r )
                for ( int i = 0; i < 5; ++i )
                {
                    const float dx = x - 1.04f + i * 0.52f, dy = 0.3f + r * 0.45f;
                    const bool  open = side > 0.0f && r == 2 && i == 1;
                    box( enamel, open ? Char : Pale, place( dx, dy, -0.52f ), 0.22f, 0.18f, 0.012f );
                    if ( open )
                    {
                        box( enamel, Pale, place( dx, dy - 0.19f, -0.3f ), 0.22f, 0.03f, 0.24f );
                        glow( dx, dy, -0.5f, { 0.14f, 0.012f, 0.008f }, Stop );
                    }
                    else
                        glow( dx + 0.12f, dy + 0.08f, -0.5f, { 0.022f, 0.022f, 0.006f }, Go );
                }
            light( x, 2.4f, 0.2f, "white", 2.6f, 4.0f );
        }
        light( 0.0f, 1.8f, 1.1f, "cold", 4.6f, 4.6f );
        post( -4.6f, 0.3f, true, 2.0f );
        for ( int i = 0; i <= 8; ++i ) block( -3.9f + i * 0.98f, -0.8f, 0.5f );
        block( 0.0f, -0.2f, 1.0f );
    }
    else if ( name == "tk_boats" )
    {
        // The berth: a ship's boat in its cradle, its hatch open with light inside, the fuel hose, the clamps, the red
        // and white deck marks.
        for ( float x : { -2.2f, 1.6f } )
        {
            box( metal, Deep, place( x, 0.22f, -0.2f ), 0.18f, 0.22f, 1.15f );
            for ( float z : { -1.0f, 0.6f } )
                pipe( metal, Steel6, { { x, 0.3f, z }, { x, 1.0f, -0.2f + ( z + 0.2f ) * 0.7f } }, 0.09f );
        }
        soft( enamel, Pearl, place( -0.3f, 1.35f, -0.2f ), 2.9f, 0.68f, 0.82f, 0.55f );
        soft( enamel, Pearl, place( 2.85f, 1.2f, -0.2f ), 0.8f, 0.45f, 0.6f, 0.4f );
        soft( metal, Char, by( place( 2.5f, 1.72f, -0.2f ), 0.0f, 0.0f, 0.0f, -0.35f ), 0.55f, 0.16f, 0.5f, 0.14f );
        box( enamel, Navy, place( -0.3f, 1.05f, 0.63f ), 2.5f, 0.09f, 0.012f );
        box( enamel, Red7, place( -0.3f, 0.9f, 0.62f ), 2.5f, 0.045f, 0.012f );
        box( metal, Char, place( -0.6f, 1.38f, 0.63f ), 0.5f, 0.5f, 0.012f );
        glow( -0.6f, 1.38f, 0.65f, { 0.42f, 0.42f, 0.006f }, Warm );
        box( enamel, Pale, place( -0.6f, 0.45f, 1.05f, 0.0f, 0.55f ), 0.5f, 0.03f, 0.55f );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Steel6, place( -2.2f, 1.45f, -0.2f + s * 1.05f ), 0.8f, 0.3f, 0.28f, 0.2f );
            drum( metal, Char, -3.1f, 1.45f, -0.2f + s * 1.05f, 0.23f, 0.25f, PI * 0.5f, 18 );
            glow( -3.2f, 1.45f, -0.2f + s * 1.05f, { 0.012f, 0.13f, 0.13f }, Blue9 );
        }
        soft( enamel, Red7, place( -4.3f, 0.55f, 0.7f ), 0.35f, 0.55f, 0.35f, 0.08f );
        pipe( metal, Char,
              { { -4.3f, 1.0f, 0.7f }, { -3.6f, 0.2f, 1.35f }, { -2.5f, 0.12f, 1.1f }, { -2.0f, 1.0f, 0.62f } },
              0.075f );
        panel( 0.0f, -1.7f, 4.6f, 1.45f, true );
        lane( 0.0f, 1.85f, 4.6f );
        post( -4.7f, -0.9f, false, 3.0f );
        post( 4.5f, -0.6f, true, 3.4f );
        light( -0.6f, 1.6f, 1.4f, "amber", 3.0f, 3.6f );
        light( 1.2f, 3.0f, 1.2f, "white", 3.6f, 5.0f );
        for ( int i = 0; i <= 6; ++i ) block( -2.8f + i * 1.0f, -0.2f, 0.95f );
        block( -4.3f, 0.7f, 0.45f );
    }
    else if ( name == "tk_hopper" )
    {
        // The boat that flies to the Hanse, broad and blunt on its pad: the ramp down, lamps round the pad, the fuel
        // bowsers drawn back; the last thing between him and it is the security.
        cyl( metal, Deep, 0.0f, 0.0f, 0.2f, 3.2f, 0.1f, 48 );
        arc( enamel, Red7, 0.0f, 0.12f, 0.2f, 2.95f, 0.0f, 2.0f * PI, 0.06f );
        for ( int i = 0; i < 16; ++i )
            glow( 3.1f * cosf( i * PI / 8.0f ), 0.12f, 0.2f + 3.1f * sinf( i * PI / 8.0f ), { 0.09f, 0.035f, 0.09f },
                  i % 2 ? Warm : White9 );
        for ( float x : { -1.5f, 1.5f } )
            for ( float z : { -0.9f, 0.7f } )
            {
                pipe( metal, Steel6, { { x * 0.75f, 1.1f, z * 0.6f }, { x, 0.15f, z } }, 0.12f );
                cyl( metal, Char, x, 0.05f, z, 0.28f, 0.14f, 16 );
            }
        soft( enamel, Pearl, place( 0.0f, 1.75f, -0.25f ), 1.7f, 0.72f, 1.25f, 0.55f );
        soft( enamel, Pale, place( 0.0f, 2.45f, -0.45f ), 1.05f, 0.32f, 0.8f, 0.28f );
        soft( metal, Char, place( 0.0f, 2.1f, 0.85f ), 0.95f, 0.26f, 0.22f, 0.18f );
        glow( 0.0f, 2.1f, 1.08f, { 0.75f, 0.1f, 0.006f }, Blue9 );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Steel6, place( s * 2.5f, 1.55f, -0.6f ), 0.95f, 0.16f, 0.7f, 0.12f );
            soft( enamel, Pearl, place( s * 3.3f, 1.65f, -0.6f ), 0.42f, 0.42f, 0.9f, 0.32f );
            drum( metal, Char, s * 3.3f, 1.65f, -1.55f, 0.32f, 0.2f, 0.0f, 20 );
            glow( s * 3.3f, 1.65f, 0.33f, { 0.17f, 0.17f, 0.012f }, Blue9 );
            box( enamel, Navy, place( s * 2.5f, 1.73f, -0.3f ), 0.8f, 0.012f, 0.09f );
        }
        box( enamel, Red7, place( 0.0f, 1.6f, 1.01f ), 1.45f, 0.055f, 0.012f );
        box( metal, Char, place( 0.0f, 1.3f, 0.98f ), 0.55f, 0.42f, 0.02f );
        glow( 0.0f, 1.3f, 1.01f, { 0.45f, 0.34f, 0.006f }, Warm );
        box( enamel, Pale, place( 0.0f, 0.55f, 1.75f, 0.0f, 0.62f ), 0.6f, 0.035f, 0.85f );
        for ( float s : { -0.55f, 0.55f } )
            for ( int i = 0; i < 4; ++i )
                glow( s, 0.25f + i * 0.22f, 2.3f - i * 0.36f, { 0.035f, 0.018f, 0.035f }, Go );
        for ( float x : { -4.9f, 4.9f } )
        {
            post( x, -1.6f, true, 4.0f );
            post( x, 1.6f, false, 3.4f );
            block( x, -1.6f, 0.3f );
            block( x, 1.6f, 0.3f );
        }
        light( 0.0f, 1.2f, 2.2f, "amber", 3.4f, 4.0f );
        light( 0.0f, 3.8f, 1.2f, "white", 4.0f, 6.5f );
        for ( float x : { -2.8f, -1.4f, 0.0f, 1.4f, 2.8f } ) block( x, -0.35f, 1.0f );
    }
    // Small things aboard.
    else if ( name == "tk_crate" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.5f + ( i % 2 ) * 0.9f, y = 0.26f + ( i / 2 ) * 0.52f;
            soft( enamel, i == 2 ? Sand : Pale, place( x, y, 0.4f ), 0.4f, 0.25f, 0.34f, 0.05f );
            box( enamel, Navy, place( x, y, 0.75f ), 0.18f, 0.08f, 0.006f );
        }
        block( 0.0f, 0.4f, 0.75f );
    }
    else if ( name == "tk_canister" )
    {
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.6f + i * 0.4f;
            cyl( enamel, i == ( (int)v % 4 ) ? Red7 : Pearl, x, 0.06f, 0.35f, 0.15f, 0.85f, 16 );
            ball( metal, Steel6, x, 0.93f, 0.35f, { 0.1f, 0.08f, 0.1f } );
        }
        rod( metal, Steel6, 0.0f, 0.55f, 0.52f, 0.025f, 1.75f, 8 );
        block( 0.0f, 0.35f, 0.7f );
    }
    else if ( name == "tk_cleaner" )
    {
        // The little cleaner that keeps everything white.
        lathe( enamel, Pearl, 0.0f, 0.05f, 0.5f, { { 0.42f, 0.0f }, { 0.4f, 0.14f }, { 0.22f, 0.3f }, { 0.0f, 0.32f } },
               24 );
        arc( metal, Steel6, 0.0f, 0.1f, 0.5f, 0.43f, 0.0f, 2.0f * PI, 0.03f );
        glow( 0.0f, 0.28f, 0.75f, { 0.09f, 0.02f, 0.012f }, Go );
        for ( float x : { -0.6f, 0.65f } )
        {
            cyl( enamel, Pale, x, 0.0f, 0.3f, 0.14f, 0.55f, 14 );
            cyl( metal, Steel6, x, 0.55f, 0.3f, 0.16f, 0.05f, 14 );
        }
        block( 0.0f, 0.45f, 0.65f );
    }
    else if ( name == "tk_locker" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.65f + i * 0.65f;
            soft( enamel, Pearl, place( x, 0.9f, 0.3f ), 0.3f, 0.9f, 0.24f, 0.05f );
            box( metal, Steel6, place( x + 0.18f, 0.95f, 0.555f ), 0.02f, 0.12f, 0.012f );
            box( enamel, Navy, place( x, 1.5f, 0.55f ), 0.16f, 0.07f, 0.006f );
        }
        block( 0.0f, 0.3f, 0.85f );
    }
    else if ( name == "tk_seat" )
    {
        for ( float x : { -0.5f, 0.5f } )
        {
            cyl( metal, Steel6, x, 0.0f, 0.45f, 0.24f, 0.05f, 16 );
            cyl( metal, Steel6, x, 0.05f, 0.45f, 0.05f, 0.4f, 10 );
            soft( enamel, Navy, place( x, 0.5f, 0.45f ), 0.28f, 0.07f, 0.28f, 0.06f );
            soft( enamel, Navy, place( x, 0.9f, 0.18f ), 0.26f, 0.3f, 0.06f, 0.05f );
        }
        block( 0.0f, 0.4f, 0.75f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

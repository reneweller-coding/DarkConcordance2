/**
 * @file LevelTaleMalin.cpp
 * @brief   What the places of Malin's third examination are known by (sets/tale_malin.txt): the crawler she came with,
 *          the tomato house, the gardeners' bench with the note, the broken house the crystals grow into, the drone
 *          roost, the pumps and tank, the main to the computer, the crystals themselves and, in the last hall, the
 *          irrigation computer with its one green light.
 * @details Built with a piece's frame (LevelPieces.h). Tamar's east field: greenhouses between crystals under an orange
 *          and a blue-white star.
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::taleMalin( const std::string &name, unsigned v )
{
    if ( name.rfind( "tm_", 0 ) != 0 ) return false;
    const Vector4 Green9 = { 0.4f, 4.2f, 1.0f, 0.0f }, Grow = { 3.2f, 1.0f, 3.8f, 0.0f },
                  Day = { 3.8f, 3.2f, 2.0f, 0.0f }, Teal9 = { 0.4f, 2.8f, 2.6f, 0.0f },
                  Amber9 = { 5.0f, 2.6f, 0.5f, 0.0f }, Ice = { 1.2f, 2.0f, 4.2f, 0.0f };
    const Color   Frame9 = { 214, 208, 188, 255 }, Rust = { 150, 92, 60, 255 }, Iron6 = { 96, 92, 90, 255 },
                  Char = { 30, 30, 32, 255 }, Soil = { 72, 48, 34, 255 }, Leaf = { 66, 132, 60, 255 },
                  LeafLight = { 116, 162, 68, 255 }, Tomato = { 214, 52, 34, 255 }, Terra = { 176, 98, 62, 255 },
                  Clay = { 196, 160, 116, 255 }, Blue9 = { 66, 118, 150, 255 }, Sand = { 206, 176, 128, 255 },
                  Amethyst = { 168, 116, 200, 255 }, Aqua = { 100, 186, 200, 255 }, Rose = { 214, 130, 150, 255 },
                  Canvas9 = { 190, 170, 126, 255 }, Paper = { 232, 224, 196, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &rock = m_kit.m_rock;

    // A tomato plant on its stake, its fruit.
    auto plant = [&]( float x, float y, float z, float h, unsigned salt )
    {
        cyl( metal, Clay, x, y, z, 0.015f, h, 6 );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * 2.4f + salt, t = ( i + 1 ) / 6.0f;
            ball( cloth, i % 2 ? Leaf : LeafLight, x + 0.13f * cosf( a ), y + h * t * 0.95f, z + 0.11f * sinf( a ),
                  { 0.19f, 0.1f, 0.17f }, 0.55f, 6 );
            if ( i > 0 && rnd( salt + i ) > 0.35f )
                ball( enamel, Tomato, x + 0.2f * cosf( a + 1.3f ), y + h * t * 0.85f,
                      z + 0.18f * fabsf( sinf( a + 1.3f ) ), { 0.075f, 0.072f, 0.075f }, 0.0f, 6 );
        }
    };
    // A raised bed of soil with a row of plants.
    auto bed = [&]( float x, float z, float hw, unsigned salt, float h = 1.0f )
    {
        soft( enamel, Terra, place( x, 0.2f, z ), hw, 0.2f, 0.34f, 0.05f );
        box( rock, Soil, place( x, 0.41f, z ), hw - 0.06f, 0.015f, 0.28f );
        const int n = std::max( 1, (int)( hw * 2.4f ) );
        for ( int i = 0; i < n; ++i )
            plant( x - hw + ( i + 0.5f ) * 2.0f * hw / n, 0.4f, z, h * ( 0.75f + 0.4f * rnd( salt + i ) ),
                   salt * 7u + i );
    };
    // A greenhouse frame: posts, eaves, the gables' rafters; no glass to hide what grows.
    auto house = [&]( float x, float z, float hw, float hd, float h, bool broken = false )
    {
        for ( int i = 0; i <= 4; ++i )
        {
            const float px = x - hw + i * hw * 0.5f;
            const bool  gone = broken && ( i == 1 || i == 3 );
            box( metal, Frame9, place( px, h * ( gone ? 0.3f : 0.5f ), z - hd ), 0.045f, h * ( gone ? 0.3f : 0.5f ),
                 0.045f );
            if ( !gone )
            {
                pipe( metal, Frame9, { { px, h, z - hd }, { px, h + 0.75f, z }, { px, h, z + hd } }, 0.04f );
            }
            if ( i == 0 || i == 4 ) box( metal, Frame9, place( px, h * 0.5f, z + hd ), 0.045f, h * 0.5f, 0.045f );
        }
        for ( float y : { 0.9f, h } ) rod( metal, Frame9, x, y, z - hd, 0.035f, 2.0f * hw, 8 );
        rod( metal, Frame9, x, h + 0.75f, z, 0.045f, 2.0f * hw, 8 );
        rod( metal, Frame9, x, h, z + hd, 0.035f, 2.0f * hw, 8 );
    };
    // A crystal: a six-sided shaft with its point, leaning.
    auto crystal = [&]( float x, float z, float h, float r, Color k, float lean, float spin )
    {
        const Matrix m = place( x, 0.0f, z, spin, lean );
        enamel.m_color = tone( enamel, k );
        enamel.cylinder( m, r, h, 6 );
        enamel.lathe( MatrixMultiply( MatrixTranslate( 0.0f, h, 0.0f ), m ), { { r, 0.0f }, { 0.0f, r * 2.2f } }, 6 );
        const Vector3 g = Vector3Transform( { 0.0f, h * 0.55f, r * 0.9f }, m );
        m_kit.m_glows.push_back( { g,
                                   { r * 0.12f, h * 0.28f, r * 0.12f },
                                   { k.r / 255.0f * 1.6f, k.g / 255.0f * 1.6f, k.b / 255.0f * 1.9f, 0.0f } } );
    };
    // A watering lamp on a bent pipe.
    auto lantern = [&]( float x, float z, float h, const char *colour = "soft", float power = 3.0f )
    {
        pipe( metal, Iron6, { { x, 0.0f, z }, { x, h, z }, { x, h + 0.2f, z + 0.3f } }, 0.045f );
        lathe( enamel, Blue9, x, h + 0.06f, z + 0.3f, { { 0.22f, 0.0f }, { 0.1f, 0.15f }, { 0.0f, 0.17f } }, 14 );
        glow( x, h + 0.07f, z + 0.3f, { 0.14f, 0.012f, 0.14f }, Day );
        light( x, h - 0.1f, z + 0.5f, colour, power, 4.8f );
    };

    m_painted = true;
    if ( name == "tm_rover" )
    {
        // The crawler that brought her: a low sand-coloured car on six fat wheels with a glass cab, the ramp down, her
        // case and the probe in its box set on the ground.
        for ( float x : { -1.9f, -0.1f, 1.7f } )
            for ( float z : { -1.0f, 0.75f } )
            {
                drum( metal, Char, x, 0.55f, z, 0.55f, 0.36f, 0.0f, 24 );
                drum( metal, Clay, x, 0.55f, z + ( z > 0.0f ? 0.2f : -0.2f ), 0.24f, 0.05f, 0.0f, 12 );
            }
        soft( enamel, Sand, place( -0.2f, 1.2f, -0.12f ), 2.5f, 0.38f, 0.82f, 0.22f );
        soft( enamel, Sand, place( -1.0f, 1.95f, -0.12f ), 1.5f, 0.45f, 0.76f, 0.2f );
        soft( enamel, Color{ 70, 96, 108, 255 }, place( 1.35f, 1.9f, -0.12f ), 0.72f, 0.42f, 0.7f, 0.36f );
        box( enamel, Rust, place( -0.2f, 1.2f, 0.71f ), 2.35f, 0.07f, 0.012f );
        for ( int i = 0; i < 3; ++i )
        {
            box( metal, Char, place( -1.9f + i * 0.85f, 2.0f, 0.65f ), 0.3f, 0.22f, 0.012f );
            glow( -1.9f + i * 0.85f, 2.0f, 0.67f, { 0.24f, 0.16f, 0.006f }, Day );
        }
        for ( float z : { -0.6f, 0.4f } ) glow( 2.34f, 1.25f, z, { 0.02f, 0.1f, 0.14f }, Day );
        cyl( metal, Iron6, -2.2f, 2.35f, -0.4f, 0.035f, 1.1f, 8 );
        ball( enamel, Tomato, -2.2f, 3.5f, -0.4f, { 0.09f, 0.09f, 0.09f } );
        for ( float x : { -1.3f, -0.6f } ) soft( enamel, Canvas9, place( x, 2.55f, -0.2f ), 0.3f, 0.16f, 0.45f, 0.1f );
        box( metal, Iron6, place( 2.95f, 0.45f, 0.5f, 0.0f, 0.0f ), 0.55f, 0.04f, 0.4f );
        soft( enamel, Rust, place( 3.2f, 0.34f, 1.35f, 0.25f ), 0.42f, 0.32f, 0.2f, 0.07f );
        box( metal, Char, place( 3.2f, 0.72f, 1.35f, 0.25f ), 0.14f, 0.05f, 0.03f );
        soft( enamel, Blue9, place( 2.3f, 0.22f, 1.55f, -0.2f ), 0.34f, 0.22f, 0.24f, 0.05f );
        glow( 2.3f, 0.3f, 1.82f, { 0.07f, 0.02f, 0.008f }, Green9 );
        box( enamel, Char, place( 1.2f, 0.035f, 1.65f, 0.3f ), 0.2f, 0.03f, 0.27f );
        box( enamel, Paper, place( 1.2f, 0.07f, 1.65f, 0.3f ), 0.18f, 0.008f, 0.25f );
        crystal( -4.4f, -0.7f, 2.0f, 0.32f, Amethyst, -0.15f, 0.4f );
        crystal( -3.8f, -0.2f, 1.2f, 0.22f, Aqua, 0.3f, 1.2f );
        crystal( 4.4f, -0.9f, 2.4f, 0.34f, Aqua, 0.12f, -0.5f );
        lantern( -3.7f, 1.3f, 2.3f );
        lantern( 4.2f, 0.3f, 2.3f );
        light( 2.6f, 1.6f, 1.8f, "soft", 3.0f, 4.0f );
        light( -4.0f, 1.6f, 0.4f, "violet", 2.6f, 4.0f );
        for ( int i = 0; i <= 5; ++i ) block( -2.2f + i * 0.92f, -0.12f, 0.95f );
        block( -4.2f, -0.6f, 0.55f );
        block( 4.4f, -0.9f, 0.45f );
    }
    else if ( name == "tm_house" )
    {
        // The tomato house: an open frame of pale bars over three long beds red with fruit, the drip pipes above them,
        // violet lamps in the ridge.
        house( 0.0f, -0.2f, 4.5f, 1.6f, 2.5f );
        bed( -2.35f, -1.1f, 1.95f, 3, 1.25f );
        bed( 2.35f, -1.1f, 1.95f, 11, 1.25f );
        bed( -2.6f, 0.5f, 1.55f, 23, 0.95f );
        bed( 2.6f, 0.5f, 1.55f, 37, 0.95f );
        for ( float z : { -1.1f, 0.5f } )
        {
            rod( metal, Blue9, 0.0f, 2.0f, z, 0.045f, 8.6f, 8 );
            for ( int i = 0; i < 12; ++i )
                box( metal, Iron6, place( -3.9f + i * 0.71f, 1.9f, z ), 0.015f, 0.08f, 0.015f );
        }
        for ( float x : { -2.4f, 0.0f, 2.4f } )
        {
            rod( metal, Char, x, 2.95f, -0.2f, 0.09f, 1.5f, 10 );
            glow( x, 2.86f, -0.2f, { 0.66f, 0.012f, 0.05f }, Grow );
            light( x, 2.4f, 0.1f, "violet", 2.6f, 3.6f );
        }
        soft( enamel, Canvas9, place( 0.0f, 0.25f, 1.45f ), 0.34f, 0.25f, 0.24f, 0.08f );
        for ( int i = 0; i < 8; ++i )
            ball( enamel, Tomato, -0.21f + ( i % 4 ) * 0.14f, 0.52f, 1.37f + ( i / 4 ) * 0.14f, { 0.08f, 0.07f, 0.08f },
                  0.0f, 6 );
        light( 0.0f, 2.2f, 2.0f, "soft", 3.0f, 5.0f );
        for ( int i = 0; i <= 8; ++i )
        {
            const float x = -3.9f + i * 0.98f;
            block( x, -1.1f, 0.5f );
            if ( fabsf( x ) > 0.9f ) block( x, 0.5f, 0.45f );
        }
    }
    else if ( name == "tm_potting" )
    {
        // The gardeners' corner: a long potting bench with its pots and seed drawers, the water butt, the watering cans,
        // and the note pinned up where all may read it.
        for ( float x : { -3.6f, 3.6f } ) box( metal, Iron6, place( x, 1.4f, -0.9f ), 0.07f, 1.4f, 0.07f );
        soft( enamel, Color{ 120, 150, 130, 255 }, place( 0.0f, 1.85f, -0.9f ), 3.7f, 0.75f, 0.06f, 0.03f );
        soft( enamel, Terra, place( 0.0f, 2.95f, -0.65f, 0.0f ), 3.9f, 0.07f, 0.55f, 0.04f );
        soft( enamel, Clay, place( -0.4f, 0.9f, -0.3f ), 2.9f, 0.07f, 0.55f, 0.03f );
        for ( float x : { -3.1f, -0.4f, 2.3f } ) box( metal, Iron6, place( x, 0.43f, -0.3f ), 0.06f, 0.43f, 0.45f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -3.0f + i * 0.6f;
            lathe( enamel, Terra, x, 0.97f, -0.45f,
                   { { 0.0f, 0.0f }, { 0.11f, 0.01f }, { 0.16f, 0.22f }, { 0.0f, 0.22f } }, 12 );
            if ( i % 3 != 2 )
                ball( cloth, i % 2 ? Leaf : LeafLight, x, 1.3f, -0.45f, { 0.16f, 0.12f, 0.16f }, 0.5f, 6 );
        }
        for ( int i = 0; i < 12; ++i )
        {
            const float x = -2.9f + ( i % 6 ) * 0.55f, y = 0.3f + ( i / 6 ) * 0.3f;
            box( enamel, Canvas9, place( x, y, 0.12f ), 0.24f, 0.12f, 0.012f );
            box( metal, Iron6, place( x, y, 0.14f ), 0.06f, 0.015f, 0.012f );
        }
        // The note.
        box( enamel, Paper, place( 0.2f, 2.05f, -0.82f ), 0.5f, 0.38f, 0.012f );
        show( "display_tm_note", place( 0.2f, 2.05f, -0.8f ), 0.0f, 0.46f, 0.34f, 0.012f, false );
        ball( metal, Tomato, 0.2f, 2.4f, -0.8f, { 0.045f, 0.045f, 0.03f } );
        cyl( enamel, Blue9, 3.3f, 0.0f, -0.1f, 0.6f, 1.15f, 20 );
        for ( float y : { 0.2f, 0.9f } ) cyl( metal, Iron6, 3.3f, y, -0.1f, 0.63f, 0.06f, 20 );
        cyl( enamel, Aqua, 3.3f, 1.14f, -0.1f, 0.52f, 0.02f, 20 );
        for ( float x : { -4.2f, 1.9f } )
        {
            soft( enamel, x < 0 ? Rust : Blue9, place( x, 0.26f, 0.7f ), 0.24f, 0.26f, 0.17f, 0.11f );
            pipe( metal, Iron6, { { x + 0.2f, 0.25f, 0.7f }, { x + 0.55f, 0.55f, 0.7f } }, 0.035f );
            hoop( metal, Iron6, x - 0.05f, 0.54f, 0.7f, 0.17f, 0.0f, PI, 0.025f );
        }
        for ( int i = 0; i < 3; ++i )
            soft( cloth, Canvas9, place( -2.4f + i * 0.45f, 0.17f, 1.0f, 0.3f * i ), 0.28f, 0.17f, 0.2f, 0.1f );
        for ( float x : { -2.0f, 1.6f } )
        {
            glow( x, 2.84f, -0.2f, { 0.55f, 0.015f, 0.08f }, Day );
            light( x, 2.4f, 0.2f, "soft", 3.6f, 4.2f );
        }
        light( 3.3f, 1.8f, 0.8f, "teal", 2.0f, 3.0f );
        crystal( -4.6f, -0.8f, 1.7f, 0.25f, Rose, -0.2f, 0.2f );
        crystal( 4.6f, -0.9f, 2.2f, 0.3f, Aqua, 0.15f, 0.9f );
        for ( int i = 0; i <= 6; ++i ) block( -3.1f + i * 0.9f, -0.35f, 0.6f );
        block( 3.3f, -0.1f, 0.65f );
    }
    else if ( name == "tm_broken" )
    {
        // The house the crawlers got into: bars bent and fallen, the beds rooted up, crystals grown right through them,
        // squashed fruit and shards on the ground.
        house( -0.2f, -0.3f, 4.3f, 1.5f, 2.4f, true );
        pipe( metal, Frame9, { { -2.3f, 2.4f, -1.8f }, { -1.4f, 1.3f, -0.4f }, { -0.7f, 0.08f, 0.9f } }, 0.045f );
        pipe( metal, Frame9, { { 2.0f, 2.4f, -1.8f }, { 1.6f, 0.9f, -0.8f }, { 2.7f, 0.08f, 0.4f } }, 0.045f );
        bed( -3.1f, -1.1f, 1.2f, 41, 0.9f );
        bed( 3.0f, -1.1f, 1.1f, 53, 0.55f );
        crystal( -0.2f, -0.9f, 2.6f, 0.45f, Amethyst, 0.1f, 0.3f );
        crystal( 0.55f, -0.5f, 1.8f, 0.3f, Aqua, 0.42f, 1.6f );
        crystal( -1.0f, -0.6f, 1.5f, 0.26f, Rose, -0.45f, -0.9f );
        crystal( 0.1f, -0.2f, 1.0f, 0.2f, Amethyst, 0.6f, 0.1f );
        crystal( 3.9f, -0.2f, 1.7f, 0.28f, Aqua, 0.25f, -1.3f );
        crystal( -4.3f, 0.5f, 1.3f, 0.22f, Rose, -0.35f, 0.8f );
        for ( float x : { -1.9f, 1.8f } )
        {
            soft( enamel, Terra, place( x, 0.18f, 0.6f, x * 0.4f ), 0.85f, 0.17f, 0.3f, 0.05f );
            for ( int i = 0; i < 9; ++i )
                ball( rock, Soil, x + 0.9f * ( rnd( i + (int)x + 9 ) - 0.5f ) * 2.0f, 0.06f,
                      0.95f + 0.4f * rnd( i + 31 ), { 0.17f, 0.09f, 0.16f }, 0.5f, 6 );
        }
        for ( int i = 0; i < 24; ++i )
            ball( enamel, i % 4 == 0 ? LeafLight : Tomato, -3.5f + 7.0f * rnd( i ), 0.035f, 0.3f + 1.5f * rnd( i + 60 ),
                  { 0.11f, 0.035f, 0.09f }, 0.6f, 6 );
        for ( int i = 0; i < 22; ++i )
            box( enamel, Color{ 190, 226, 230, 255 },
                 place( -3.0f + 6.0f * rnd( i + 100 ), 0.015f + 0.0003f * i, 0.0f + 1.8f * rnd( i + 130 ),
                        rnd( i ) * 3.0f ),
                 0.11f, 0.008f, 0.05f );
        lantern( -4.6f, 1.2f, 2.4f, "amber", 2.8f );
        light( 0.0f, 1.8f, 0.6f, "violet", 3.0f, 4.0f );
        light( 3.6f, 1.6f, 0.8f, "teal", 2.8f, 3.6f );
        light( -2.6f, 2.0f, 1.2f, "soft", 2.6f, 4.0f );
        for ( int i = 0; i <= 8; ++i ) block( -3.9f + i * 0.98f, -1.0f, 0.55f );
        for ( float x : { -1.9f, 1.8f } ) block( x, 0.6f, 0.75f );
    }
    else if ( name == "tm_drones" )
    {
        // The drones' roost: a rack of pads in two tiers, the little water drones squatting on them with their tanks,
        // one in the air over the middle, spraying.
        auto drone = [&]( float x, float y, float z, bool flying )
        {
            soft( enamel, Color{ 224, 214, 190, 255 }, place( x, y + 0.2f, z ), 0.32f, 0.13f, 0.32f, 0.13f );
            ball( enamel, Aqua, x, y + 0.05f, z, { 0.2f, 0.17f, 0.2f } );
            glow( x, y + 0.22f, z + 0.33f, { 0.07f, 0.03f, 0.008f }, flying ? Green9 : Amber9 );
            for ( float sx : { -0.46f, 0.46f } )
                for ( float sz : { -0.34f, 0.34f } )
                {
                    pipe( metal, Iron6, { { x + sx * 0.4f, y + 0.22f, z + sz * 0.4f }, { x + sx, y + 0.32f, z + sz } },
                          0.025f );
                    arc( metal, Blue9, x + sx, y + 0.34f, z + sz, 0.2f, 0.0f, 2.0f * PI, 0.022f );
                }
        };
        for ( float x : { -4.2f, -1.4f, 1.4f, 4.2f } )
            box( metal, Iron6, place( x, 1.35f, -0.95f ), 0.08f, 1.35f, 0.08f );
        for ( float y : { 0.55f, 1.75f } )
        {
            soft( metal, Rust, place( 0.0f, y, -0.6f ), 4.3f, 0.05f, 0.5f, 0.02f );
            for ( int k = 0; k < 6; ++k )
            {
                const float x = -3.5f + k * 1.4f;
                arc( enamel, Terra, x, y + 0.06f, -0.6f, 0.4f, 0.0f, 2.0f * PI, 0.025f );
                if ( !( y > 1.0f && k == 3 ) ) drone( x, y + 0.08f, -0.6f, false );
            }
        }
        drone( 0.7f, 2.2f, 0.9f, true );
        for ( int i = 0; i < 26; ++i )
            glow( 0.7f + ( rnd( i ) - 0.5f ) * 1.3f * ( i / 26.0f ), 2.1f - i * 0.075f,
                  0.9f + ( rnd( i + 30 ) - 0.5f ) * 1.1f * ( i / 26.0f ), { 0.012f, 0.045f, 0.012f }, Teal9 );
        cyl( enamel, Aqua, 0.7f, 0.0f, 0.9f, 0.85f, 0.025f, 28 );
        pipe( metal, Blue9, { { -4.6f, 2.7f, -0.95f }, { 4.6f, 2.7f, -0.95f } }, 0.11f );
        for ( int k = 0; k < 6; ++k )
            pipe( metal, Blue9, { { -3.5f + k * 1.4f, 2.7f, -0.95f }, { -3.5f + k * 1.4f, 2.45f, -0.65f } }, 0.04f );
        lantern( -4.7f, 0.6f, 2.5f, "cold", 3.0f );
        lantern( 4.7f, 0.6f, 2.5f, "cold", 3.0f );
        light( 0.7f, 1.6f, 1.8f, "teal", 4.0f, 4.4f );
        light( -2.2f, 2.8f, 0.4f, "soft", 2.6f, 4.0f );
        light( 2.6f, 2.8f, 0.4f, "soft", 2.6f, 4.0f );
        for ( int i = 0; i <= 8; ++i ) block( -3.9f + i * 0.98f, -0.7f, 0.55f );
    }
    else if ( name == "tm_pumps" )
    {
        // The field's water: the round tank on its legs, two pumps thumping beside it, the blue pipes out to the beds,
        // a puddle that should not be there.
        for ( float x : { -2.8f, -1.0f } )
            for ( float z : { -1.2f, 0.0f } ) cyl( metal, Iron6, x, 0.0f, z, 0.11f, 1.2f, 10 );
        cyl( enamel, Sand, -1.9f, 1.2f, -0.6f, 1.45f, 1.7f, 32 );
        for ( float y : { 1.35f, 2.05f, 2.75f } ) cyl( metal, Rust, -1.9f, y, -0.6f, 1.49f, 0.08f, 32 );
        lathe( enamel, Terra, -1.9f, 2.9f, -0.6f, { { 1.55f, 0.0f }, { 0.6f, 0.4f }, { 0.0f, 0.48f } }, 32 );
        box( enamel, Char, place( -1.9f, 2.05f, 0.88f ), 0.11f, 0.7f, 0.02f );
        glow( -1.9f, 1.75f, 0.91f, { 0.06f, 0.38f, 0.008f }, Teal9 );
        for ( int k = 0; k < 2; ++k )
        {
            const float x = 1.0f + k * 1.9f;
            soft( metal, Char, place( x, 0.14f, 0.0f ), 0.75f, 0.14f, 0.55f, 0.04f );
            rod( enamel, Blue9, x - 0.12f, 0.7f, 0.0f, 0.4f, 0.9f, 20 );
            for ( int i = 0; i < 4; ++i ) rod( metal, Iron6, x - 0.4f + i * 0.19f, 0.7f, 0.0f, 0.44f, 0.05f, 20 );
            drum( metal, Iron6, x + 0.48f, 0.7f, 0.1f, 0.34f, 0.24f, PI * 0.5f, 20 );
            wheel( Tomato, x - 0.1f, 0.85f, 0.55f, 0.24f );
            gauge( x + 0.3f, 1.3f, 0.3f, 0.16f, k ? 0.6f : -0.1f, k == 1 );
            pipe( metal, Blue9, { { x, 1.0f, -0.1f }, { x, 2.1f, -0.5f }, { -0.5f, 2.1f, -0.8f } }, 0.12f );
            block( x, 0.0f, 0.8f );
        }
        for ( int i = 0; i < 3; ++i )
            pipe( metal, Blue9,
                  { { 1.0f + i * 1.3f, 0.12f, 0.4f },
                    { 1.4f + i * 1.3f, 0.12f, 1.3f },
                    { 1.4f + i * 1.4f, 0.12f, 2.1f } },
                  0.09f );
        cyl( enamel, Color{ 90, 160, 170, 255 }, -0.3f, 0.0f, 1.2f, 0.8f, 0.018f, 28 );
        for ( int i = 0; i < 6; ++i )
            glow( -0.7f + 0.8f * rnd( i ), 0.024f, 0.8f + 0.8f * rnd( i + 7 ), { 0.14f, 0.003f, 0.012f }, Teal9 );
        crystal( -4.4f, -0.4f, 2.1f, 0.3f, Amethyst, -0.18f, 0.5f );
        crystal( 4.6f, -0.9f, 1.9f, 0.3f, Aqua, 0.2f, -0.5f );
        lantern( -4.2f, 1.2f, 2.3f );
        lantern( 4.5f, 1.1f, 2.3f );
        light( -1.9f, 2.0f, 1.6f, "teal", 3.4f, 4.4f );
        light( 2.0f, 2.4f, 0.8f, "amber", 3.6f, 4.6f );
        for ( float x : { -2.6f, -1.2f } ) block( x, -0.6f, 0.95f );
    }
    else if ( name == "tm_main" )
    {
        // The main to the computer: a pipe as thick as a child is tall, on saddles, with its great valve wheel; beside
        // it the signal cable on posts with green beads running along it towards the back.
        rod( enamel, Blue9, 0.0f, 0.95f, -0.3f, 0.6f, 9.6f, 28 );
        for ( float x : { -4.3f, -2.3f, 2.3f, 4.3f } )
        {
            rod( metal, Iron6, x, 0.95f, -0.3f, 0.7f, 0.16f, 28 );
            box( rock, Clay, place( x, 0.2f, -0.3f ), 0.3f, 0.2f, 0.65f );
        }
        rod( metal, Rust, 0.0f, 0.95f, -0.3f, 0.82f, 0.9f, 28 );
        cyl( metal, Iron6, 0.0f, 1.6f, -0.3f, 0.2f, 0.9f, 14 );
        arc( enamel, Tomato, 0.0f, 2.55f, -0.3f, 0.85f, 0.0f, 2.0f * PI, 0.09f );
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * PI / 3.0f;
            pipe( enamel, Tomato,
                  { { -0.85f * cosf( a ), 2.55f, -0.3f - 0.85f * sinf( a ) },
                    { 0.85f * cosf( a ), 2.55f, -0.3f + 0.85f * sinf( a ) } },
                  0.05f );
        }
        gauge( -1.2f, 1.85f, 0.0f, 0.22f, 0.45f, true );
        gauge( 1.2f, 1.85f, 0.0f, 0.22f, -0.3f );
        for ( float x : { -4.6f, -2.3f, 0.0f, 2.3f, 4.6f } ) cyl( metal, Iron6, x, 0.0f, -1.5f, 0.06f, 2.7f, 8 );
        rod( metal, Char, 0.0f, 2.65f, -1.5f, 0.05f, 9.4f, 8 );
        for ( int i = 0; i < 16; ++i )
            glow( -4.4f + i * 0.59f, 2.65f, -1.43f, { 0.07f, 0.045f, 0.03f },
                  i % 3 == 0 ? Green9 : Vector4{ 0.1f, 0.9f, 0.25f, 0.0f } );
        cyl( enamel, Color{ 90, 160, 170, 255 }, 1.4f, 0.0f, 0.9f, 0.6f, 0.018f, 24 );
        for ( int i = 0; i < 8; ++i )
            glow( 1.3f + 0.2f * rnd( i ), 0.9f - 0.1f * i, 0.35f + 0.06f * i, { 0.015f, 0.04f, 0.015f }, Teal9 );
        crystal( -3.4f, 1.5f, 1.1f, 0.2f, Rose, -0.3f, 0.5f );
        crystal( 3.6f, -2.0f, 2.8f, 0.36f, Amethyst, 0.14f, -0.3f );
        crystal( -3.0f, -2.1f, 2.3f, 0.3f, Aqua, -0.1f, 0.9f );
        lantern( -4.8f, 0.7f, 2.5f, "green", 2.6f );
        lantern( 4.8f, 0.7f, 2.5f, "green", 2.6f );
        light( 0.0f, 3.0f, 0.9f, "soft", 4.0f, 5.0f );
        light( 0.0f, 2.4f, -1.0f, "green", 3.0f, 4.0f );
        for ( int i = 0; i <= 10; ++i ) block( -4.5f + i * 0.9f, -0.3f, 0.7f );
    }
    else if ( name == "tm_crystals" )
    {
        // The crystals: a stand of them taller than a house, violet, sea green and rose, a hot spring at their foot and
        // the little survey stake with its flag.
        crystal( 0.0f, -0.9f, 3.6f, 0.62f, Amethyst, 0.06f, 0.2f );
        crystal( -1.2f, -0.6f, 2.5f, 0.42f, Aqua, -0.3f, 0.7f );
        crystal( 1.25f, -0.65f, 2.8f, 0.46f, Rose, 0.3f, -0.4f );
        crystal( -2.2f, -0.2f, 1.6f, 0.3f, Amethyst, -0.5f, 1.3f );
        crystal( 2.3f, -0.1f, 1.4f, 0.28f, Aqua, 0.55f, -1.1f );
        crystal( 0.55f, -0.05f, 1.3f, 0.24f, Aqua, 0.45f, 0.3f );
        crystal( -0.7f, -0.1f, 1.0f, 0.2f, Rose, -0.35f, -0.2f );
        crystal( -3.8f, -0.9f, 2.2f, 0.36f, Rose, -0.12f, 0.1f );
        crystal( 3.9f, -0.8f, 2.4f, 0.38f, Amethyst, 0.16f, 0.6f );
        for ( int i = 0; i < 26; ++i )
        {
            const float a = i * PI / 13.0f;
            ball( rock, Clay, 1.55f * cosf( a ), 0.09f, 1.2f + 0.85f * sinf( a ), { 0.22f, 0.17f, 0.2f }, 0.45f, 6 );
        }
        cyl( enamel, Color{ 80, 170, 176, 255 }, 0.0f, 0.0f, 1.2f, 0.9f, 0.08f, 28 );
        for ( int i = 0; i < 10; ++i )
            glow( ( rnd( i ) - 0.5f ) * 1.5f, 0.09f, 0.75f + 0.9f * rnd( i + 20 ), { 0.14f, 0.003f, 0.014f }, Teal9 );
        for ( int i = 0; i < 40; ++i )
            ball( enamel,
                  i % 3 == 0   ? Aqua
                  : i % 3 == 1 ? Amethyst
                               : Rose,
                  ( rnd( i + 200 ) - 0.5f ) * 8.0f, 0.04f, -0.2f + 2.3f * rnd( i + 300 ), { 0.07f, 0.05f, 0.06f }, 0.7f,
                  4 );
        cyl( metal, Iron6, 3.1f, 0.0f, 1.3f, 0.035f, 1.5f, 8 );
        box( cloth, Tomato, place( 3.35f, 1.36f, 1.3f ), 0.24f, 0.14f, 0.01f );
        light( 0.0f, 2.6f, 0.8f, "violet", 3.0f, 5.0f );
        light( -3.0f, 1.8f, 0.6f, "accent", 2.6f, 4.0f );
        light( 3.0f, 1.8f, 0.6f, "teal", 3.0f, 4.0f );
        light( 0.0f, 0.9f, 2.2f, "teal", 2.6f, 3.4f );
        glow( 0.0f, 0.03f, -0.6f, { 1.6f, 0.008f, 0.06f }, Ice );
        for ( float x : { -2.0f, -0.8f, 0.4f, 1.6f } ) block( x, -0.6f, 0.75f );
        for ( float x : { -3.8f, 3.9f } ) block( x, -0.85f, 0.45f );
        block( 0.0f, 1.2f, 1.2f );
    }
    else if ( name == "tm_machine" )
    {
        // The irrigation computer: an old squat cabinet as broad as a barn end in faded paint, fed by the pipes, its
        // little valves, its chart drums, a fan, and in the middle of the dark one green light.
        soft( enamel, Color{ 96, 108, 92, 255 }, place( 0.0f, 1.55f, -0.7f ), 3.0f, 1.55f, 0.55f, 0.14f );
        soft( enamel, Color{ 70, 80, 70, 255 }, place( 0.0f, 3.22f, -0.7f ), 3.2f, 0.12f, 0.68f, 0.07f );
        for ( float x : { -3.95f, 3.95f } )
        {
            soft( enamel, Color{ 110, 118, 100, 255 }, place( x, 1.1f, -0.7f ), 0.8f, 1.1f, 0.45f, 0.1f );
            for ( int i = 0; i < 3; ++i )
            {
                drum( enamel, Paper, x - 0.45f + i * 0.45f, 1.65f, -0.22f, 0.18f, 0.03f, 0.0f, 20 );
                box( metal, Char, place( x - 0.45f + i * 0.45f, 1.7f, -0.19f ), 0.008f, 0.08f, 0.004f );
            }
            rod( enamel, Paper, x, 0.85f, -0.2f, 0.2f, 1.2f, 18 );
            for ( int i = 0; i < 9; ++i )
                box( metal, Tomato, place( x - 0.5f + i * 0.125f, 0.85f + 0.07f * sinf( i * 1.3f ), 0.01f ), 0.055f,
                     0.008f, 0.004f );
            block( x, -0.7f, 0.85f );
        }
        box( enamel, Char, place( 0.0f, 2.2f, -0.13f ), 0.75f, 0.55f, 0.02f );
        ball( metal, Iron6, 0.0f, 2.2f, -0.1f, { 0.3f, 0.3f, 0.08f } );
        glow( 0.0f, 2.2f, -0.02f, { 0.15f, 0.15f, 0.015f }, Green9 );
        light( 0.0f, 2.1f, 0.5f, "green", 5.0f, 5.0f );
        show( "display_tm_plan", place( 0.0f, 1.1f, -0.12f ), 0.0f, 0.85f, 0.36f, 0.012f, false );
        for ( float x : { -1.9f, 1.9f } )
        {
            drum( metal, Iron6, x, 2.25f, -0.13f, 0.58f, 0.08f, 0.0f, 28 );
            for ( int i = 0; i < 6; ++i )
                box( metal, Char, by( place( x, 2.25f, -0.06f ), 0.0f, 0.0f, 0.0f, i * PI / 6.0f ), 0.52f, 0.045f,
                     0.008f );
            for ( int i = 0; i < 5; ++i )
            {
                wheel( i % 2 ? Tomato : Blue9, x - 0.64f + i * 0.32f, 0.75f, 0.0f, 0.12f );
                box( metal, Clay, place( x - 0.64f + i * 0.32f, 1.2f, -0.13f ), 0.08f, 0.06f, 0.008f );
            }
        }
        for ( float x : { -2.4f, -1.2f, 1.2f, 2.4f } )
            pipe( metal, Blue9,
                  { { x, 3.3f, -0.8f }, { x, 3.8f, -0.8f }, { x * 1.9f, 3.9f, -0.7f }, { x * 2.0f, 0.1f, -1.1f } },
                  0.11f );
        soft( enamel, Clay, place( 0.9f, 0.25f, 1.1f, 0.4f ), 0.26f, 0.25f, 0.26f, 0.06f );
        box( enamel, Char, place( -0.6f, 0.02f, 1.3f, -0.2f ), 0.2f, 0.02f, 0.27f );
        box( enamel, Paper, place( -0.6f, 0.045f, 1.3f, -0.2f ), 0.18f, 0.006f, 0.25f );
        arc( enamel, Color{ 90, 160, 170, 255 }, 0.0f, 0.02f, 0.2f, 2.6f, 0.0f, PI, 0.05f );
        for ( float x : { -2.2f, 2.2f } ) light( x, 2.8f, 1.0f, "soft", 2.4f, 4.4f );
        lantern( -4.6f, 1.2f, 2.6f, "amber", 2.4f );
        lantern( 4.6f, 1.2f, 2.6f, "amber", 2.4f );
        for ( int i = 0; i <= 6; ++i ) block( -2.7f + i * 0.9f, -0.7f, 0.75f );
    }
    // Small things of the field.
    else if ( name == "tm_baskets" )
    {
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -0.55f + k * 0.55f, z = 0.4f + 0.14f * ( k % 2 );
            lathe( enamel, Canvas9, x, 0.0f, z, { { 0.0f, 0.0f }, { 0.19f, 0.01f }, { 0.27f, 0.34f }, { 0.0f, 0.34f } },
                   14 );
            for ( int i = 0; i < 7; ++i )
                ball( enamel, Tomato, x + 0.13f * cosf( i * 1.05f ) * ( i > 0 ), 0.38f,
                      z + 0.13f * sinf( i * 1.05f ) * ( i > 0 ), { 0.085f, 0.075f, 0.085f }, 0.0f, 6 );
        }
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "tm_sprouts" )
    {
        crystal( -0.35f, 0.4f, 0.75f, 0.16f, ( v % 2 ) ? Amethyst : Aqua, -0.2f, 0.3f );
        crystal( 0.1f, 0.5f, 0.45f, 0.11f, Rose, 0.3f, 1.0f );
        crystal( 0.5f, 0.3f, 0.6f, 0.13f, ( v % 2 ) ? Aqua : Amethyst, 0.45f, -0.6f );
        block( 0.0f, 0.4f, 0.6f );
    }
    else if ( name == "tm_hose" )
    {
        for ( int k = 0; k < 3; ++k )
            arc( enamel, Blue9, -0.3f, 0.06f + k * 0.08f, 0.55f, 0.45f - k * 0.04f, 0.0f, 2.0f * PI, 0.05f );
        pipe( enamel, Blue9, { { 0.15f, 0.06f, 0.55f }, { 0.6f, 0.06f, 0.75f }, { 0.8f, 0.3f, 0.5f } }, 0.045f );
        cyl( metal, Iron6, 0.8f, 0.0f, 0.45f, 0.05f, 0.55f, 8 );
        wheel( Tomato, 0.8f, 0.55f, 0.52f, 0.13f );
        block( -0.3f, 0.55f, 0.5f );
    }
    else if ( name == "tm_seedbed" )
    {
        bed( 0.0f, 0.5f, 0.85f, v + 5, 0.6f );
        block( 0.0f, 0.5f, 0.75f );
    }
    else if ( name == "tm_sacks" )
    {
        for ( int i = 0; i < 4; ++i )
        {
            const float x = -0.55f + ( i % 3 ) * 0.55f;
            soft( cloth, i % 2 ? Canvas9 : Clay,
                  place( i == 3 ? -0.3f : x, 0.17f + ( i / 3 ) * 0.3f, 0.45f, ( rnd( v + i ) - 0.5f ) * 0.5f ), 0.27f,
                  0.16f, 0.34f, 0.11f );
        }
        block( 0.0f, 0.45f, 0.75f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

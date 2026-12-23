/**
 * @file LevelGeschenk.cpp
 * @brief   What the rooms of the Gift are known by (sets/geschenk.txt): the welcome desk that knows one's name, the
 *          pier with the boats that never sink, the playground without edges, the water that falls upwards, the house
 *          fronts one plate thick, the market whose fruit is all alike, Merle's kitchen, the warm tubs, the couch where
 *          they take away what hurts, and behind the sky the pumps of the lake, the back of the sun band, the feeder of
 *          the Kollegium's node and the node in the last hall.
 * @details Built with a piece's frame (LevelPieces.h).
 * @author  Rene Weller
 */
#include "LevelPieces.h"

namespace spaceopera
{

bool Level::PieceFrame::geschenk( const std::string &name, unsigned v )
{
    if ( name.rfind( "gs_", 0 ) != 0 ) return false;
    const Vector4 Day = { 3.4f, 3.3f, 3.0f, 0.0f }, Warm = { 4.6f, 3.0f, 1.3f, 0.0f },
                  Aqua = { 0.3f, 2.6f, 2.4f, 0.0f }, Rose = { 3.6f, 0.6f, 2.0f, 0.0f },
                  Sun = { 8.0f, 5.6f, 2.2f, 0.0f }, Alarm = { 5.0f, 0.4f, 0.3f, 0.0f }, Go = { 0.5f, 3.6f, 1.2f, 0.0f };
    const Color   Pearl = { 236, 234, 226, 255 }, PearlDim = { 196, 198, 194, 255 }, Mint = { 158, 208, 180, 255 },
                  Sky = { 128, 188, 224, 255 }, Coral = { 232, 134, 122, 255 }, Butter = { 244, 212, 120, 255 },
                  Plum = { 190, 58, 130, 255 }, Water = { 40, 150, 160, 255 }, Apple = { 206, 36, 44, 255 },
                  Stem = { 70, 130, 60, 255 }, Timber = { 92, 60, 50, 255 }, Steel6 = { 126, 132, 138, 255 },
                  Deep = { 52, 62, 72, 255 }, Char = { 24, 26, 30, 255 }, Ochre = { 224, 160, 52, 255 };
    MeshBuilder  &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth;

    // A slim white lamp stem with a round head.
    auto lantern = [&]( float x, float z, float h, const char *colour = "soft", float power = 2.8f )
    {
        cyl( enamel, Pearl, x, 0.0f, z, 0.06f, h, 10 );
        cyl( enamel, PearlDim, x, 0.0f, z, 0.2f, 0.06f, 16 );
        ball( enamel, Pearl, x, h + 0.1f, z, { 0.24f, 0.12f, 0.24f } );
        glow( x, h - 0.02f, z, { 0.17f, 0.03f, 0.17f }, Day );
        light( x, h - 0.2f, z + 0.3f, colour, power, 5.0f );
    };
    // A planting tub with the same flowers everywhere: seven magenta heads, all alike.
    auto flowers = [&]( float x, float z, float s = 1.0f )
    {
        lathe( enamel, Pearl, x, 0.0f, z,
               { { 0.0f, 0.0f }, { 0.36f * s, 0.01f }, { 0.46f * s, 0.5f * s }, { 0.0f, 0.5f * s } }, 20 );
        ball( cloth, Stem, x, 0.62f * s, z, { 0.44f * s, 0.24f * s, 0.44f * s }, 0.3f, 8 );
        for ( int i = 0; i < 7; ++i )
        {
            const float a = i * 2.0f * PI / 6.0f, d = i == 6 ? 0.0f : 0.26f * s;
            ball( enamel, Plum, x + d * cosf( a ), ( i == 6 ? 0.92f : 0.82f ) * s, z + d * sinf( a ),
                  { 0.1f * s, 0.07f * s, 0.1f * s }, 0.0f, 6 );
        }
    };
    // Water in a low rim: deep colour, two lines of light under the surface.
    auto pool = [&]( float x, float z, float hw, float hd )
    {
        box( enamel, Water, place( x, 0.1f, z ), hw, 0.03f, hd );
        for ( float s : { -1.0f, 1.0f } )
        {
            soft( enamel, Pearl, place( x, 0.14f, z + s * ( hd + 0.14f ) ), hw + 0.28f, 0.14f, 0.14f, 0.07f );
            soft( enamel, Pearl, place( x + s * ( hw + 0.14f ), 0.14f, z ), 0.14f, 0.14f, hd, 0.07f );
            glow( x, 0.135f, z + s * ( hd - 0.08f ), { hw - 0.15f, 0.006f, 0.035f }, Aqua );
        }
        for ( int i = 0; i < 6; ++i )
            glow( x - hw + 0.4f + rnd( 40 + i ) * ( 2.0f * hw - 0.8f ), 0.135f,
                  z - hd + 0.3f + rnd( 50 + i ) * ( 2.0f * hd - 0.6f ), { 0.25f, 0.003f, 0.012f }, Aqua );
    };
    // One of the little white boats: hull, deck, mast, a sail of one colour.
    auto boat = [&]( float x, float z, float spin )
    {
        const Matrix m = place( x, 0.26f, z, spin );
        soft( enamel, Pearl, by( m, 0.0f, 0.0f, 0.0f ), 0.85f, 0.17f, 0.36f, 0.14f );
        soft( enamel, Coral, by( m, 0.0f, 0.13f, 0.0f ), 0.87f, 0.03f, 0.38f, 0.02f );
        soft( enamel, Butter, by( m, 0.0f, 0.2f, 0.0f ), 0.62f, 0.03f, 0.24f, 0.02f );
        box( metal, Steel6, by( m, 0.1f, 1.0f, 0.0f ), 0.025f, 0.85f, 0.025f );
        for ( int i = 0; i < 6; ++i )
            box( cloth, i % 2 ? Sky : Pearl, by( m, 0.12f + 0.3f - i * 0.045f, 0.45f + i * 0.22f, 0.0f ),
                 0.3f - i * 0.045f, 0.11f, 0.012f );
    };

    // A strip of two colours in turn, let into the floor.
    auto stripesAt = [&]( MeshBuilder &b, Color one, Color other, float x, float z, float half, float wide )
    {
        const int n = std::max( 2, (int)( half * 4.0f ) );
        for ( int i = 0; i < n; ++i )
            box( b, i % 2 ? one : other, place( x - half + ( i + 0.5f ) * 2.0f * half / n, 0.008f, z ), half / n,
                 0.008f, wide );
    };

    m_painted = true;
    if ( name == "gs_desk" )
    {
        // The welcome desk: a tall pale wall with the screen that says one's name, a round counter before it, a ring of
        // light over the whole, flowers to both sides, a trolley of new neighbours' cases.
        soft( enamel, Pearl, place( 0.0f, 1.7f, 0.0f ), 3.6f, 1.7f, 0.14f, 0.1f );
        soft( enamel, Mint, place( 0.0f, 3.46f, 0.05f ), 3.7f, 0.12f, 0.2f, 0.08f );
        for ( float x : { -2.9f, 2.9f } ) box( enamel, Plum, place( x, 1.7f, 0.16f ), 0.18f, 1.55f, 0.02f );
        box( enamel, Deep, place( 0.0f, 2.3f, 0.16f ), 2.3f, 0.82f, 0.03f );
        show( "display_gs_name", place( 0.0f, 2.3f, 0.19f ), 0.0f, 2.2f, 0.74f, 0.012f, false );
        for ( int i = -4; i <= 4; ++i )
        {
            const float a = i * 0.2f, r = 3.0f, x = r * sinf( a ), z = 2.55f - r * cosf( a ) * 0.62f;
            soft( enamel, Pearl, place( x, 0.55f, z, a * 0.62f ), 0.34f, 0.55f, 0.3f, 0.07f );
            soft( enamel, Mint, place( x, 1.14f, z, a * 0.62f ), 0.36f, 0.05f, 0.36f, 0.03f );
            glow( x, 0.1f, z + 0.31f, { 0.24f, 0.02f, 0.012f }, Aqua );
        }
        for ( float x : { -1.0f, 1.0f } )
        {
            box( metal, Char, place( x, 1.38f, 1.05f, 0.0f, -0.35f ), 0.34f, 0.2f, 0.025f );
            glow( x, 1.38f, 1.09f, { 0.28f, 0.14f, 0.006f }, { 0.4f, 1.6f, 2.2f, 0.0f } );
        }
        hoop( enamel, Pearl, 0.0f, 3.3f, 0.7f, 1.6f, 0.0f, 2.0f * PI, 0.09f );
        arc( enamel, Pearl, 0.0f, 3.0f, 1.2f, 2.6f, 0.15f, PI - 0.15f, 0.08f );
        for ( int i = 1; i < 12; ++i )
        {
            const float a = 0.15f + i * ( PI - 0.3f ) / 12.0f;
            glow( 2.6f * cosf( a ), 2.93f, 1.2f + 2.6f * sinf( a ), { 0.09f, 0.02f, 0.09f }, Day );
        }
        light( 0.0f, 2.9f, 1.8f, "key", 7.0f, 7.0f );
        flowers( -4.3f, 0.7f, 1.15f );
        flowers( 4.3f, 0.7f, 1.15f );
        for ( int i = 0; i < 3; ++i )
        {
            const Color k = i == 0 ? Sky : i == 1 ? Coral : Butter;
            soft( enamel, k, place( 3.8f, 0.42f + i * 0.42f, 2.2f, 0.12f * i ), 0.5f - i * 0.07f, 0.2f, 0.32f, 0.08f );
            box( metal, Char, place( 3.8f, 0.66f + i * 0.42f, 2.2f, 0.12f * i ), 0.12f, 0.035f, 0.03f );
        }
        for ( float x : { 3.2f, 4.4f } ) drum( metal, Char, x, 0.11f, 2.2f, 0.11f, 0.5f, PI * 0.5f, 12 );
        lantern( -3.6f, 2.6f, 2.5f );
        for ( int i = -3; i <= 3; ++i ) block( i * 0.9f, 1.0f - 0.12f * ( 3 - std::abs( i ) ), 0.5f );
        for ( float x : { -2.6f, 0.0f, 2.6f } ) block( x, 0.1f, 0.5f );
        block( 3.8f, 2.2f, 0.55f );
    }
    else if ( name == "gs_pier" )
    {
        // The pier: a long basin of clear water, three boats that are all the same, a jetty out into it, lifebuoys.
        pool( 0.0f, -0.3f, 4.4f, 1.9f );
        boat( -2.6f, -0.9f, 0.25f );
        boat( 0.3f, -0.2f, -0.35f );
        boat( 2.9f, -0.9f, 0.12f );
        for ( int i = 0; i < 9; ++i )
            soft( enamel, i % 2 ? PearlDim : Pearl, place( 0.0f - 1.2f, 0.3f, 2.5f - i * 0.34f ), 0.6f, 0.06f, 0.15f,
                  0.03f );
        for ( float z : { -0.2f, 1.2f, 2.5f } )
            for ( float x : { -1.85f, -0.55f } )
            {
                cyl( enamel, Deep, x, 0.0f, z, 0.1f, 0.72f, 12 );
                ball( enamel, Butter, x, 0.76f, z, { 0.12f, 0.09f, 0.12f } );
            }
        for ( float x : { -4.3f, 1.6f, 4.3f } )
        {
            cyl( enamel, Pearl, x, 0.0f, 2.1f, 0.07f, 1.5f, 10 );
            hoop( enamel, Coral, x, 1.2f, 2.2f, 0.34f, 0.0f, 2.0f * PI, 0.09f );
            for ( int k = 0; k < 4; ++k )
                ball( enamel, Pearl, x + 0.34f * cosf( k * PI * 0.5f + 0.78f ),
                      1.2f + 0.34f * sinf( k * PI * 0.5f + 0.78f ), 2.2f, { 0.1f, 0.1f, 0.1f } );
        }
        lantern( -4.7f, -2.2f, 3.0f, "white", 3.4f );
        lantern( 4.7f, -2.2f, 3.0f, "white", 3.4f );
        light( 0.0f, 2.4f, 0.4f, "teal", 3.0f, 6.0f );
        flowers( 3.0f, 2.5f );
        for ( float x : { -3.6f, -1.8f, 0.0f, 1.8f, 3.6f } ) block( x, -0.4f, 1.2f );
    }
    else if ( name == "gs_play" )
    {
        // The playground without edges: every corner rounded away, a soft slide, swings, a basin of balls, a dome to
        // climb, on a thick pale mat.
        soft( enamel, Mint, place( 0.0f, 0.05f, 0.0f ), 4.6f, 0.05f, 2.3f, 0.04f );
        // The slide: a tower of pillows and a chute.
        soft( enamel, Butter, place( -3.2f, 0.85f, -0.9f ), 0.75f, 0.8f, 0.75f, 0.3f );
        soft( enamel, Coral, place( -3.2f, 1.75f, -0.9f ), 0.85f, 0.1f, 0.85f, 0.09f );
        ball( enamel, Sky, -3.2f, 2.55f, -0.9f, { 0.9f, 0.45f, 0.9f }, 0.0f, 14 );
        for ( float x : { -3.8f, -2.6f } ) cyl( enamel, Pearl, x, 1.8f, -0.9f, 0.08f, 0.7f, 10 );
        {
            const Matrix m = place( -1.7f, 0.95f, -0.9f );
            soft( enamel, Coral, by( m, 0.0f, 0.0f, 0.0f, -0.55f ), 1.15f, 0.07f, 0.45f, 0.06f );
            for ( float s : { -0.45f, 0.45f } )
                soft( enamel, Pearl, by( m, 0.0f, 0.17f, s, -0.55f ), 1.15f, 0.13f, 0.08f, 0.06f );
        }
        // Swings: an arch of tube, two seats like cushions.
        for ( float x : { 0.6f, 2.6f } )
        {
            pipe( enamel, Plum, { { x, 0.05f, -0.4f }, { x, 2.3f, -1.2f }, { x, 2.3f, -1.4f }, { x, 0.05f, -2.0f } },
                  0.11f );
        }
        rod( enamel, Plum, 1.6f, 2.34f, -1.3f, 0.12f, 2.2f, 14 );
        for ( float x : { 1.15f, 2.05f } )
        {
            for ( float s : { -0.2f, 0.2f } ) box( metal, Steel6, place( x + s, 1.55f, -1.3f ), 0.012f, 0.76f, 0.012f );
            soft( enamel, Sky, place( x, 0.75f, -1.3f ), 0.28f, 0.07f, 0.17f, 0.06f );
        }
        // The basin of balls.
        for ( int i = 0; i < 20; ++i )
        {
            const float a = i * PI / 10.0f;
            ball( enamel, Sky, -1.0f + 1.25f * cosf( a ), 0.28f, 0.95f + 0.9f * sinf( a ), { 0.26f, 0.22f, 0.26f } );
        }
        for ( int i = 0; i < 40; ++i )
        {
            const float a = i * 2.4f, r = 1.05f * sqrtf( rnd( i + 3 ) );
            const Color k = i % 4 == 0 ? Coral : i % 4 == 1 ? Butter : i % 4 == 2 ? Pearl : Plum;
            ball( enamel, k, -1.0f + r * cosf( a ), 0.2f + 0.16f * rnd( i ), 0.95f + 0.72f * r * sinf( a ),
                  { 0.16f, 0.16f, 0.16f }, 0.0f, 6 );
        }
        // The climbing dome.
        for ( int k = 0; k < 4; ++k )
        {
            const float          a = k * PI * 0.25f;
            std::vector<Vector3> path;
            for ( int i = 0; i <= 12; ++i )
            {
                const float t = i * PI / 12.0f;
                path.push_back(
                    { 3.0f + 1.3f * cosf( t ) * cosf( a ), 1.3f * sinf( t ), 0.7f + 1.3f * cosf( t ) * sinf( a ) } );
            }
            pipe( enamel, k % 2 ? Butter : Coral, path, 0.09f );
        }
        ball( enamel, Pearl, 3.0f, 1.34f, 0.7f, { 0.22f, 0.14f, 0.22f } );
        lantern( -4.4f, 1.9f, 3.0f, "key", 3.4f );
        lantern( 4.5f, -1.9f, 3.0f, "key", 3.4f );
        lantern( -0.3f, -2.2f, 3.0f, "white", 3.0f );
        block( -3.2f, -0.9f, 0.9f );
        block( -1.7f, -0.9f, 0.6f );
        block( -1.0f, 0.95f, 1.2f );
        for ( float x : { 0.8f, 2.4f } ) block( x, -1.3f, 0.6f );
        block( 3.0f, 0.7f, 1.3f );
    }
    else if ( name == "gs_fall" )
    {
        // The water that falls upwards: a basin below, a broad curtain of bright threads rising into a ring-shaped
        // trough high above it, two pale rocks as if nature had put them there.
        pool( 0.0f, 0.5f, 2.9f, 1.3f );
        soft( enamel, Pearl, place( 0.0f, 1.8f, -1.15f ), 3.2f, 1.8f, 0.16f, 0.12f );
        for ( int i = 0; i < 25; ++i )
        {
            const float x = -2.75f + i * 0.23f, h = 1.2f + 0.45f * rnd( i + 1 );
            box( enamel, i % 3 ? Water : Sky, place( x, 0.2f + h, -0.95f ), 0.09f, h, 0.02f );
            for ( int k = 0; k < 3; ++k )
                glow( x + ( rnd( i * 5 + k ) - 0.5f ) * 0.08f, 0.35f + rnd( i * 7 + k + 9 ) * 2.6f, -0.91f,
                      { 0.018f, 0.09f + 0.14f * rnd( k + i ), 0.006f }, Aqua );
        }
        rod( enamel, Pearl, 0.0f, 3.55f, -0.85f, 0.3f, 6.2f, 20 );
        rod( enamel, Mint, 0.0f, 3.55f, -0.85f, 0.33f, 5.4f, 20 );
        glow( 0.0f, 3.22f, -0.7f, { 2.7f, 0.025f, 0.05f }, Aqua );
        // Drops that go up past it, and the foam where it leaves the basin.
        for ( int i = 0; i < 26; ++i )
        {
            ball( enamel, Pearl, -2.7f + 5.4f * rnd( i ), 0.18f, -0.75f + 0.4f * rnd( i + 30 ), { 0.11f, 0.07f, 0.11f },
                  0.3f, 5 );
            if ( i < 14 )
                ball( enamel, Sky, -2.8f + 5.6f * rnd( i + 60 ), 0.7f + 2.4f * rnd( i + 90 ), -0.6f,
                      { 0.04f, 0.07f, 0.04f }, 0.0f, 5 );
        }
        for ( float x : { -3.9f, 3.9f } )
        {
            ball( enamel, PearlDim, x, 0.55f, -0.4f, { 0.75f, 0.75f, 0.65f }, 0.18f, 12 );
            ball( enamel, Pearl, x * 1.08f, 0.3f, 0.6f, { 0.45f, 0.38f, 0.42f }, 0.18f, 10 );
            flowers( x * 1.05f, 1.6f, 0.9f );
        }
        light( -1.5f, 2.2f, 0.4f, "teal", 4.5f, 5.5f );
        light( 1.5f, 2.2f, 0.4f, "teal", 4.5f, 5.5f );
        light( 0.0f, 3.4f, 1.8f, "white", 3.0f, 6.0f );
        for ( float x : { -2.4f, -0.8f, 0.8f, 2.4f } ) block( x, 0.1f, 1.1f );
        for ( float x : { -3.9f, 3.9f } ) block( x, -0.3f, 0.75f );
    }
    else if ( name == "gs_fronts" )
    {
        // Three house fronts of the old town, one plate thick. The middle one has been turned round: bare sheet, the
        // struts that hold it, the lamp's cable, a ladder. The others still smile.
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.3f + k * 3.3f, h = k == 1 ? 2.8f : 2.55f;
            const Color wall = k == 0 ? Color{ 244, 222, 176, 255 } : Color{ 196, 226, 232, 255 };
            if ( k == 1 )
            {
                box( metal, Steel6, place( x, h * 0.5f, 0.0f ), 1.5f, h * 0.5f, 0.05f );
                for ( float s : { -1.3f, 0.0f, 1.3f } )
                {
                    box( metal, Deep, place( x + s, h * 0.5f, 0.09f ), 0.05f, h * 0.5f, 0.04f );
                    pipe( metal, Ochre, { { x + s, 0.05f, 1.25f }, { x + s, h * 0.85f, 0.1f } }, 0.055f );
                    box( metal, Char, place( x + s, 0.05f, 1.25f ), 0.16f, 0.05f, 0.16f );
                }
                for ( float y : { 0.9f, 1.9f } ) box( metal, Deep, place( x, y, 0.1f ), 1.5f, 0.05f, 0.03f );
                for ( int i = 0; i < 8; ++i )
                    box( metal, PearlDim, place( x + 0.65f, 0.25f + i * 0.32f, 0.38f ), 0.24f, 0.025f, 0.025f );
                for ( float s : { 0.4f, 0.9f } )
                    box( metal, PearlDim, place( x + s, 1.38f, 0.38f ), 0.025f, 1.3f, 0.025f );
                box( enamel, Ochre, place( x - 0.6f, 1.4f, 0.12f ), 0.34f, 0.24f, 0.05f );
                pipe( metal, Char, { { x - 0.6f, 1.2f, 0.18f }, { x - 0.9f, 0.3f, 0.5f }, { x - 1.4f, 0.03f, 1.5f } },
                      0.035f );
                stripesAt( enamel, Ochre, Char, x, 1.55f, 1.5f, 0.1f );
            }
            else
            {
                box( enamel, wall, place( x, h * 0.5f, 0.0f ), 1.5f, h * 0.5f, 0.05f );
                // Painted timbering.
                for ( float y : { 0.1f, 1.25f, h - 0.06f } )
                    box( enamel, Timber, place( x, y, 0.06f ), 1.5f, 0.06f, 0.012f );
                for ( float s : { -1.44f, -0.48f, 0.48f, 1.44f } )
                    box( enamel, Timber, place( x + s, h * 0.5f, 0.062f ), 0.05f, h * 0.5f, 0.012f );
                for ( float s : { -0.96f, 0.96f } )
                    box( enamel, Timber, by( place( x + s, 0.66f, 0.064f ), 0.0f, 0.0f, 0.0f, s > 0 ? 0.68f : -0.68f ),
                         0.68f, 0.04f, 0.01f );
                for ( float s : { -0.96f, 0.0f, 0.96f } )
                {
                    box( enamel, Pearl, place( x + s, 1.85f, 0.08f ), 0.34f, 0.42f, 0.02f );
                    glow( x + s, 1.85f, 0.11f, { 0.27f, 0.35f, 0.006f }, Warm );
                    box( enamel, Timber, place( x + s, 1.85f, 0.13f ), 0.02f, 0.36f, 0.006f );
                    box( enamel, Timber, place( x + s, 1.85f, 0.13f ), 0.28f, 0.02f, 0.006f );
                    soft( enamel, Timber, place( x + s, 1.34f, 0.2f ), 0.38f, 0.08f, 0.12f, 0.03f );
                    for ( int i = 0; i < 4; ++i )
                        ball( enamel, Plum, x + s - 0.27f + i * 0.18f, 1.47f, 0.22f, { 0.085f, 0.07f, 0.085f }, 0.0f,
                              5 );
                }
                box( enamel, k == 0 ? Water : Coral, place( x, 0.55f, 0.08f ), 0.3f, 0.55f, 0.02f );
                ball( metal, Ochre, x + 0.18f, 0.55f, 0.13f, { 0.045f, 0.045f, 0.03f } );
                glow( x, 1.18f, 0.12f, { 0.1f, 0.03f, 0.02f }, Warm );
                light( x, 1.7f, 1.0f, "soft", 2.6f, 4.0f );
            }
            // The gable: two slopes of roof and the triangle under them.
            for ( int i = 0; i < 5; ++i )
                box( k == 1 ? metal : enamel, k == 1 ? Steel6 : wall, place( x, h + 0.1f + i * 0.2f, 0.0f ),
                     1.35f - i * 0.3f, 0.1f, 0.045f );
            for ( float s : { -1.0f, 1.0f } )
                box( enamel, Coral, by( place( x + s * 0.78f, h + 0.55f, 0.03f ), 0.0f, 0.0f, 0.0f, -s * 0.6f ), 1.0f,
                     0.09f, 0.12f );
        }
        flowers( -1.65f, 0.75f, 0.85f );
        flowers( 4.95f, 0.75f, 0.85f );
        lantern( -4.9f, 1.5f, 2.6f );
        light( 0.0f, 3.2f, 1.6f, "white", 3.0f, 5.0f );
        for ( int i = 0; i <= 10; ++i ) block( -4.6f + i * 0.92f, 0.1f, 0.45f );
    }
    else if ( name == "gs_market" )
    {
        // The market: three stalls alike under striped roofs, on each the same pyramid of the same red apple, the same
        // price board, the same basket.
        for ( int k = 0; k < 3; ++k )
        {
            const float x = -3.3f + k * 3.3f;
            soft( enamel, Pearl, place( x, 0.45f, 0.1f ), 1.35f, 0.45f, 0.65f, 0.08f );
            box( enamel, Mint, place( x, 0.6f, 0.76f ), 1.36f, 0.09f, 0.012f );
            soft( enamel, Timber, place( x, 0.94f, 0.1f ), 1.4f, 0.04f, 0.72f, 0.02f );
            for ( int row = 0; row < 4; ++row )
                for ( int i = 0; i < 9 - row * 2; ++i )
                    for ( int j = 0; j < 4 - row; ++j )
                    {
                        const float ax = x - 0.72f + row * 0.17f + i * 0.17f, az = -0.16f + row * 0.085f + j * 0.17f,
                                    ay = 1.07f + row * 0.14f;
                        ball( enamel, Apple, ax, ay, az, { 0.09f, 0.09f, 0.09f }, 0.0f, 5 );
                        if ( j == 3 - row ) box( enamel, Stem, place( ax, ay + 0.1f, az ), 0.012f, 0.025f, 0.012f );
                    }
            for ( float s : { -1.3f, 1.3f } )
                for ( float z : { -0.5f, 0.65f } )
                    cyl( enamel, Pearl, x + s, 0.9f, z, 0.04f, z > 0.0f ? 1.35f : 1.7f, 10 );
            for ( int i = 0; i < 9; ++i )
            {
                const float sx = x - 1.36f + i * 0.34f;
                box( cloth, i % 2 ? Pearl : Plum, place( sx, 2.44f, 0.05f, 0.0f, 0.34f ), 0.17f, 0.025f, 0.72f );
                box( cloth, i % 2 ? Pearl : Plum, place( sx, 2.12f, 0.73f ), 0.17f, 0.11f, 0.012f );
            }
            box( enamel, Char, place( x - 0.85f, 1.25f, 0.68f, 0.0f, -0.2f ), 0.27f, 0.2f, 0.02f );
            for ( int i = 0; i < 2; ++i )
                box( enamel, Pearl, place( x - 0.85f, 1.3f - i * 0.11f, 0.72f ), 0.18f, 0.022f, 0.004f );
            lathe( enamel, Butter, x + 0.9f, 0.98f, 0.45f,
                   { { 0.0f, 0.0f }, { 0.2f, 0.01f }, { 0.27f, 0.2f }, { 0.0f, 0.2f } }, 14 );
            for ( int i = 0; i < 4; ++i )
                ball( enamel, Apple, x + 0.82f + ( i % 2 ) * 0.17f, 1.24f, 0.37f + ( i / 2 ) * 0.17f,
                      { 0.09f, 0.09f, 0.09f }, 0.0f, 5 );
            glow( x, 2.12f, 0.55f, { 0.6f, 0.015f, 0.025f }, Warm );
            light( x, 2.0f, 1.0f, "soft", 2.8f, 3.6f );
            block( x - 0.7f, 0.1f, 0.75f );
            block( x + 0.7f, 0.1f, 0.75f );
        }
        light( 0.0f, 3.0f, 2.2f, "key", 3.0f, 6.0f );
    }
    else if ( name == "gs_kitchen" )
    {
        // Merle's kitchen: half a wall with a window, the counter with the kettle that knows when to stop, the house
        // panel, a round table with two cups, two chairs.
        soft( enamel, Color{ 240, 204, 160, 255 }, place( 0.0f, 1.35f, -0.4f ), 3.4f, 1.35f, 0.1f, 0.06f );
        soft( enamel, Mint, place( 0.0f, 2.74f, -0.36f ), 3.45f, 0.08f, 0.16f, 0.05f );
        box( enamel, Pearl, place( -1.2f, 1.85f, -0.28f ), 0.85f, 0.6f, 0.03f );
        glow( -1.2f, 1.85f, -0.24f, { 0.76f, 0.5f, 0.006f }, { 1.4f, 2.6f, 3.4f, 0.0f } );
        for ( float s : { -0.28f, 0.28f } )
            box( enamel, Pearl, place( -1.2f + s, 1.85f, -0.22f ), 0.025f, 0.52f, 0.008f );
        soft( enamel, Pearl, place( 0.4f, 0.45f, 0.05f ), 2.7f, 0.45f, 0.38f, 0.06f );
        soft( enamel, Deep, place( 0.4f, 0.94f, 0.05f ), 2.75f, 0.04f, 0.42f, 0.02f );
        for ( int i = 0; i < 6; ++i )
        {
            box( enamel, Mint, place( -1.9f + i * 0.92f, 0.45f, 0.44f ), 0.41f, 0.36f, 0.012f );
            box( metal, Steel6, place( -1.9f + i * 0.92f, 0.7f, 0.47f ), 0.14f, 0.018f, 0.018f );
        }
        // The kettle, its little lamp, the fennel.
        lathe( enamel, Coral, 1.0f, 0.98f, 0.05f,
               { { 0.0f, 0.0f }, { 0.24f, 0.01f }, { 0.27f, 0.2f }, { 0.14f, 0.38f }, { 0.0f, 0.4f } }, 20 );
        hoop( metal, Char, 1.0f, 1.33f, 0.05f, 0.18f, 0.0f, PI, 0.028f );
        pipe( enamel, Coral, { { 1.22f, 1.14f, 0.05f }, { 1.45f, 1.34f, 0.05f } }, 0.045f );
        glow( 1.0f, 1.08f, 0.32f, { 0.04f, 0.025f, 0.006f }, Go );
        lathe( enamel, Butter, 1.9f, 0.98f, 0.0f,
               { { 0.0f, 0.0f }, { 0.12f, 0.01f }, { 0.15f, 0.22f }, { 0.0f, 0.22f } }, 14 );
        for ( int i = 0; i < 9; ++i )
            pipe(
                cloth, Stem,
                { { 1.9f, 1.2f, 0.0f },
                  { 1.9f + ( rnd( i ) - 0.5f ) * 0.5f, 1.55f + 0.2f * rnd( i + 9 ), ( rnd( i + 4 ) - 0.5f ) * 0.3f } },
                0.018f );
        // The house panel: what it may remember.
        box( enamel, Pearl, place( 2.45f, 1.9f, -0.27f ), 0.66f, 0.48f, 0.035f );
        show( "display_gs_haus", place( 2.45f, 1.9f, -0.23f ), 0.0f, 0.58f, 0.4f, 0.012f, false );
        // The table, the two cups, two chairs.
        cyl( enamel, Pearl, -0.2f, 0.0f, 1.9f, 0.34f, 0.06f, 20 );
        cyl( metal, Steel6, -0.2f, 0.06f, 1.9f, 0.08f, 0.66f, 12 );
        cyl( enamel, Timber, -0.2f, 0.72f, 1.9f, 0.85f, 0.07f, 32 );
        for ( float s : { -0.36f, 0.36f } )
        {
            cyl( enamel, Sky, -0.2f + s, 0.79f, 1.9f + s * 0.3f, 0.09f, 0.15f, 14 );
            hoop( enamel, Sky, -0.2f + s + 0.1f, 0.865f, 1.9f + s * 0.3f, 0.055f, -1.6f, 1.6f, 0.018f );
        }
        for ( float s : { -1.45f, 1.45f } )
        {
            const float x = -0.2f + s;
            soft( enamel, Coral, place( x, 0.46f, 1.9f ), 0.32f, 0.06f, 0.32f, 0.05f );
            soft( enamel, Coral, place( x + ( s > 0 ? 0.3f : -0.3f ), 0.85f, 1.9f ), 0.05f, 0.34f, 0.3f, 0.04f );
            cyl( metal, Steel6, x, 0.0f, 1.9f, 0.05f, 0.4f, 8 );
            block( x, 1.9f, 0.4f );
        }
        flowers( -3.0f, 0.6f );
        flowers( 3.6f, 0.8f, 0.8f );
        // A lamp hung low over the table.
        pipe( metal, Steel6, { { -0.2f, 3.0f, 0.1f }, { -0.2f, 2.85f, 1.9f }, { -0.2f, 2.3f, 1.9f } }, 0.02f );
        lathe( enamel, Butter, -0.2f, 2.05f, 1.9f, { { 0.55f, 0.0f }, { 0.34f, 0.2f }, { 0.06f, 0.28f } }, 24 );
        glow( -0.2f, 2.06f, 1.9f, { 0.34f, 0.012f, 0.34f }, Warm );
        light( -0.2f, 1.9f, 1.9f, "soft", 4.0f, 4.6f );
        light( 1.4f, 2.2f, 1.0f, "amber", 2.4f, 4.0f );
        block( -0.2f, 1.9f, 0.85f );
        for ( float x : { -1.8f, -0.6f, 0.6f, 1.8f, 2.8f } ) block( x, 0.0f, 0.55f );
    }
    else if ( name == "gs_tubs" )
    {
        // The warm tubs: four alike, teal water, steam, a warm lamp on a bent arm over each, towels on a rail.
        for ( int k = 0; k < 4; ++k )
        {
            const float x = -3.45f + k * 2.3f;
            soft( enamel, Pearl, place( x, 0.42f, 0.5f ), 0.85f, 0.42f, 1.35f, 0.38f );
            soft( enamel, Water, place( x, 0.82f, 0.5f ), 0.62f, 0.04f, 1.08f, 0.03f );
            glow( x, 0.87f, 0.5f, { 0.42f, 0.004f, 0.75f }, { 0.12f, 0.75f, 0.75f, 0.0f } );
            soft( enamel, Coral, place( x, 0.92f, -0.55f ), 0.34f, 0.09f, 0.16f, 0.08f );
            for ( int i = 0; i < 7; ++i )
                ball( cloth, Pearl, x + ( rnd( k * 9 + i ) - 0.5f ) * 0.9f, 1.05f + 0.07f * i,
                      0.2f + ( rnd( k * 5 + i + 40 ) - 0.5f ) * 1.2f, { 0.1f, 0.07f, 0.1f }, 0.5f, 5 );
            pipe( metal, PearlDim, { { x - 0.95f, 0.0f, -1.1f }, { x - 0.95f, 2.4f, -1.1f }, { x, 2.55f, -0.2f } },
                  0.055f );
            lathe( enamel, Pearl, x, 2.3f, 0.0f, { { 0.4f, 0.0f }, { 0.26f, 0.18f }, { 0.04f, 0.24f } }, 20 );
            glow( x, 2.31f, 0.0f, { 0.24f, 0.012f, 0.24f }, Warm );
            light( x, 1.9f, 0.4f, "soft", 2.2f, 3.0f );
            block( x, -0.2f, 0.8f );
            block( x, 1.2f, 0.8f );
        }
        rod( metal, Steel6, 0.0f, 1.55f, -1.45f, 0.035f, 8.6f, 8 );
        for ( float x : { -4.2f, -1.4f, 1.4f, 4.2f } ) cyl( metal, Steel6, x, 0.0f, -1.45f, 0.04f, 1.55f, 8 );
        for ( int i = 0; i < 7; ++i )
            box( cloth, i % 2 ? Mint : Coral, place( -3.6f + i * 1.2f, 1.2f, -1.4f ), 0.34f, 0.36f, 0.05f );
    }
    else if ( name == "gs_couch" )
    {
        // Where they take away what hurts: a couch that leans back, a wide ring of soft light over it with slender arms
        // reaching down, and a tall case of little lit flasks, one for everything that was taken.
        cyl( enamel, Pearl, 0.0f, 0.0f, 0.7f, 1.9f, 0.08f, 40 );
        arc( enamel, Plum, 0.0f, 0.1f, 0.7f, 1.65f, 0.0f, 2.0f * PI, 0.05f );
        soft( enamel, PearlDim, place( 0.0f, 0.35f, 0.7f ), 0.5f, 0.28f, 0.4f, 0.1f );
        soft( enamel, Coral, place( 0.2f, 0.72f, 0.7f ), 0.95f, 0.14f, 0.5f, 0.12f );
        soft( enamel, Coral, by( place( -0.95f, 0.98f, 0.7f ), 0.0f, 0.0f, 0.0f, -0.6f ), 0.5f, 0.13f, 0.48f, 0.11f );
        soft( enamel, Pearl, by( place( -1.2f, 1.25f, 0.7f ), 0.0f, 0.0f, 0.0f, -0.6f ), 0.17f, 0.09f, 0.28f, 0.08f );
        soft( enamel, Coral, by( place( 1.35f, 0.64f, 0.7f ), 0.0f, 0.0f, 0.0f, -0.25f ), 0.32f, 0.11f, 0.42f, 0.1f );
        arc( enamel, Pearl, 0.0f, 2.8f, 0.7f, 1.7f, 0.0f, 2.0f * PI, 0.13f );
        for ( int i = 0; i < 16; ++i )
        {
            const float a = i * PI / 8.0f;
            glow( 1.7f * cosf( a ), 2.66f, 0.7f + 1.7f * sinf( a ), { 0.12f, 0.02f, 0.12f }, Rose );
        }
        pipe( metal, PearlDim, { { 0.0f, 0.0f, -1.3f }, { 0.0f, 3.1f, -1.2f }, { 0.0f, 3.0f, -0.95f } }, 0.11f );
        for ( int i = 0; i < 4; ++i )
        {
            const float a = 0.6f + i * PI * 0.5f, c = cosf( a ), s = sinf( a );
            pipe( metal, Steel6,
                  { { 1.6f * c, 2.75f, 0.7f + 1.6f * s },
                    { 1.1f * c, 2.3f, 0.7f + 1.1f * s },
                    { 0.55f * c, 1.6f, 0.7f + 0.55f * s } },
                  0.035f );
            ball( enamel, Pearl, 0.55f * c, 1.57f, 0.7f + 0.55f * s, { 0.09f, 0.09f, 0.09f } );
            glow( 0.55f * c, 1.5f, 0.7f + 0.55f * s, { 0.03f, 0.03f, 0.03f }, Rose );
        }
        light( 0.0f, 2.3f, 0.8f, "accent", 5.0f, 5.0f );
        light( 0.0f, 2.8f, 2.2f, "white", 2.6f, 4.5f );
        for ( float x : { -3.3f, 3.3f } )
        {
            soft( enamel, Pearl, place( x, 1.15f, -0.9f ), 0.95f, 1.15f, 0.25f, 0.08f );
            box( enamel, Deep, place( x, 1.2f, -0.62f ), 0.85f, 1.0f, 0.012f );
            for ( int row = 0; row < 4; ++row )
            {
                box( metal, PearlDim, place( x, 0.42f + row * 0.48f, -0.55f ), 0.86f, 0.018f, 0.09f );
                for ( int i = 0; i < 6; ++i )
                {
                    const float fx = x - 0.7f + i * 0.28f, fy = 0.56f + row * 0.48f;
                    glow( fx, fy, -0.55f, { 0.05f, 0.11f, 0.04f },
                          rnd( row * 6 + i + (int)x ) > 0.55f ? Rose : Vector4{ 1.2f, 1.8f, 2.8f, 0.0f } );
                    cyl( metal, Steel6, fx, fy + 0.11f, -0.55f, 0.03f, 0.05f, 8 );
                }
            }
            light( x, 1.6f, 0.2f, "accent", 1.8f, 3.0f );
            block( x, -0.8f, 0.75f );
        }
        block( -0.6f, 0.7f, 0.75f );
        block( 0.7f, 0.7f, 0.75f );
    }
    else if ( name == "gs_pumps" )
    {
        // Behind the sky: the two pumps that keep the lake up there, drums as high as a person, flanged pipes going up
        // into the dark, handwheels, gauges, and floods as on a building site.
        box( metal, Deep, place( 0.0f, 0.12f, 0.2f ), 4.7f, 0.12f, 1.6f );
        for ( float x : { -2.3f, 2.3f } )
        {
            rod( enamel, Color{ 66, 128, 150, 255 }, x, 1.15f, 0.3f, 0.92f, 2.7f, 28 );
            for ( float s : { -1.4f, -0.45f, 0.45f, 1.4f } ) rod( metal, Steel6, x + s, 1.15f, 0.3f, 1.02f, 0.14f, 28 );
            for ( float s : { -1.55f, 1.55f } ) rod( metal, Char, x + s, 1.15f, 0.3f, 0.5f, 0.2f, 20 );
            for ( float s : { -0.9f, 0.9f } ) box( metal, Char, place( x + s, 0.34f, 0.3f ), 0.2f, 0.34f, 0.8f );
            cyl( metal, Steel6, x, 1.9f, -0.3f, 0.42f, 2.2f, 20 );
            for ( float y : { 2.15f, 3.0f, 3.9f } ) cyl( metal, Deep, x, y, -0.3f, 0.52f, 0.1f, 20 );
            wheel( Color{ 196, 60, 40, 255 }, x + 0.45f, 1.35f, 1.3f, 0.36f );
            gauge( x - 0.45f, 1.5f, 1.22f, 0.2f, x > 0 ? 0.5f : -0.2f, x > 0 );
            stripesAt( enamel, Ochre, Char, x, 1.6f, 1.85f, 0.12f );
        }
        pipe( metal, Color{ 66, 128, 150, 255 },
              { { -0.9f, 1.15f, 0.3f }, { 0.0f, 1.15f, 0.3f }, { 0.9f, 1.15f, 0.3f } }, 0.34f );
        wheel( Color{ 196, 60, 40, 255 }, 0.0f, 1.15f, 0.85f, 0.45f );
        pipe( metal, Steel6, { { -4.6f, 2.7f, -0.7f }, { 0.0f, 2.7f, -0.7f }, { 4.6f, 2.7f, -0.7f } }, 0.2f );
        for ( float x : { -4.5f, 0.0f, 4.5f } )
        {
            box( metal, Char, place( x, 1.6f, -0.9f ), 0.1f, 1.6f, 0.1f );
            box( metal, Char, place( x, 3.3f, -0.6f ), 0.45f, 0.18f, 0.2f );
            glow( x, 3.3f, -0.37f, { 0.38f, 0.12f, 0.01f }, Day );
            light( x, 3.0f, 0.6f, "white", 4.0f, 5.5f );
        }
        for ( float x : { -3.3f, -1.6f, 1.6f, 3.3f } ) block( x, 0.3f, 1.05f );
        block( 0.0f, 0.3f, 0.6f );
    }
    else if ( name == "gs_band" )
    {
        // The back of the sun band: a trough of light ten metres long in its iron cradle, cooling fins above and below,
        // a walk in front with its rail.
        for ( int i = 0; i < 7; ++i )
        {
            const float x = -4.5f + i * 1.5f;
            box( metal, Deep, place( x, 1.5f, -0.6f ), 0.1f, 1.5f, 0.14f );
            pipe( metal, Deep, { { x, 0.05f, 0.5f }, { x, 1.4f, -0.5f } }, 0.07f );
        }
        rod( metal, Steel6, 0.0f, 1.75f, -0.35f, 0.62f, 9.4f, 24 );
        for ( int i = 0; i < 24; ++i )
            box( metal, i % 2 ? Steel6 : Deep, place( -4.5f + i * 0.39f, 2.62f, -0.4f ), 0.05f, 0.34f, 0.55f );
        for ( int i = 0; i < 9; ++i )
        {
            const float x = -4.2f + i * 1.05f;
            box( metal, Char, place( x, 1.75f, 0.2f ), 0.5f, 0.42f, 0.1f );
            glow( x, 1.75f, 0.32f, { 0.42f, 0.3f, 0.012f }, Sun );
            box( metal, Char, place( x, 1.75f, 0.34f ), 0.015f, 0.36f, 0.012f );
            box( metal, Char, place( x, 1.75f, 0.34f ), 0.44f, 0.015f, 0.012f );
        }
        rod( metal, Ochre, 0.0f, 1.0f, 1.2f, 0.045f, 9.6f, 10 );
        for ( float x : { -4.6f, -2.3f, 0.0f, 2.3f, 4.6f } ) cyl( metal, Ochre, x, 0.0f, 1.2f, 0.04f, 1.0f, 8 );
        for ( float x : { -3.0f, 0.0f, 3.0f } ) light( x, 1.8f, 1.4f, "amber", 5.0f, 5.5f );
        for ( int i = 0; i <= 10; ++i ) block( -4.6f + i * 0.92f, 0.2f, 0.6f );
    }
    else if ( name == "gs_feed" )
    {
        // The node's feeder: three black cabinets of the Kollegium, thick cables running out of their heads, a narrow
        // green pulse down each.
        for ( float x : { -2.4f, 0.0f, 2.4f } )
        {
            soft( enamel, Char, place( x, 1.35f, -0.2f ), 0.85f, 1.35f, 0.55f, 0.1f );
            box( metal, Deep, place( x, 1.3f, 0.37f ), 0.7f, 1.15f, 0.02f );
            for ( int row = 0; row < 8; ++row )
            {
                box( metal, Char, place( x, 0.34f + row * 0.27f, 0.41f ), 0.64f, 0.09f, 0.012f );
                for ( int i = 0; i < 4; ++i )
                    if ( rnd( (int)( x * 3 ) + row * 4 + i + 30 ) > 0.45f )
                        glow( x - 0.45f + i * 0.12f, 0.34f + row * 0.27f, 0.43f, { 0.025f, 0.02f, 0.006f }, Go );
            }
            glow( x + 0.45f, 1.3f, 0.43f, { 0.03f, 1.0f, 0.008f }, Rose );
            for ( float s : { -0.4f, 0.4f } )
                pipe( enamel, s > 0 ? Plum : Deep,
                      { { x + s, 2.65f, -0.2f },
                        { x + s * 1.6f, 3.2f, -0.5f },
                        { x + s * 2.0f, 2.2f, -0.9f },
                        { x + s * 2.4f, 0.1f, -0.9f } },
                      0.1f );
            light( x, 2.0f, 1.2f, x == 0.0f ? "accent" : "green", 2.8f, 4.0f );
            block( x, -0.1f, 0.9f );
        }
        for ( int i = 0; i < 5; ++i )
            pipe( enamel, i % 2 ? Char : Plum,
                  { { -3.4f + i * 1.7f, 0.06f, 0.5f },
                    { -2.6f + i * 1.4f, 0.06f, 1.2f + 0.3f * rnd( i ) },
                    { -1.0f + i * 0.5f, 0.06f, 2.2f } },
                  0.07f );
        lantern( -4.2f, 0.8f, 2.6f, "cold", 2.6f );
        lantern( 4.2f, 0.8f, 2.6f, "cold", 2.6f );
    }
    else if ( name == "gs_node" )
    {
        // The node of the Kollegium: an eight-sided column of black glass with one eye, round it on their arms the
        // holding drones that have not yet let go of their perches, a ring let into the floor.
        cyl( metal, Deep, 0.0f, 0.0f, 0.3f, 2.5f, 0.12f, 40 );
        arc( enamel, Plum, 0.0f, 0.14f, 0.3f, 2.25f, 0.0f, 2.0f * PI, 0.07f );
        lathe( enamel, Char, 0.0f, 0.0f, 0.3f,
               { { 1.45f, 0.1f }, { 1.15f, 0.6f }, { 0.8f, 2.6f }, { 1.05f, 3.2f }, { 0.55f, 3.9f }, { 0.0f, 4.1f } },
               8 );
        for ( float y : { 0.75f, 1.5f, 2.25f } )
            arc( metal, Steel6, 0.0f, y, 0.3f, 1.15f - ( y - 0.6f ) * 0.17f, 0.0f, 2.0f * PI, 0.05f );
        ball( metal, Steel6, 0.0f, 3.1f, 1.25f, { 0.5f, 0.5f, 0.2f }, 0.0f, 14 );
        glow( 0.0f, 3.1f, 1.46f, { 0.22f, 0.22f, 0.02f }, Alarm );
        for ( float y : { 1.0f, 1.8f } )
            glow( 0.0f, y, 0.3f + 1.12f - ( y - 0.6f ) * 0.17f, { 0.5f, 0.035f, 0.02f }, Rose );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI / 4.0f + PI / 8.0f, c = cosf( a ), s = sinf( a ), x = 3.2f * c, z = 0.3f + 2.4f * s;
            pipe( metal, Deep,
                  { { 0.9f * c, 2.8f, 0.3f + 0.9f * s }, { 2.2f * c, 3.1f, 0.3f + 1.7f * s }, { x, 2.2f, z } }, 0.07f );
            ball( enamel, Pearl, x, 1.85f, z, { 0.42f, 0.3f, 0.42f }, 0.0f, 14 );
            arc( enamel, Plum, x, 1.85f, z, 0.43f, 0.0f, 2.0f * PI, 0.035f );
            glow( x, 1.85f, z + 0.41f, { 0.07f, 0.06f, 0.02f }, Aqua );
            for ( float t : { -0.3f, 0.3f } )
                pipe( metal, Steel6,
                      { { x + t, 1.7f, z }, { x + t * 1.7f, 1.35f, z + 0.1f }, { x + t * 0.9f, 1.05f, z + 0.15f } },
                      0.035f );
        }
        for ( float x : { -4.6f, 4.6f } )
        {
            box( metal, Deep, place( x, 1.6f, -0.6f ), 0.16f, 1.6f, 0.16f );
            box( metal, Char, place( x, 3.3f, -0.45f ), 0.4f, 0.2f, 0.2f );
            glow( x, 3.3f, -0.23f, { 0.3f, 0.12f, 0.01f }, Day );
            light( x * 0.8f, 3.0f, 0.8f, "white", 4.0f, 6.0f );
            block( x, -0.6f, 0.35f );
        }
        light( 0.0f, 3.0f, 2.4f, "accent", 6.0f, 7.0f );
        light( -2.6f, 1.6f, 2.4f, "red", 2.6f, 4.0f );
        light( 2.6f, 1.6f, 2.4f, "red", 2.6f, 4.0f );
        block( 0.0f, 0.3f, 1.7f );
    }
    // Small things, a kind of its own for each part of the habitat.
    else if ( name == "gs_cases" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const Color k = i == 0 ? Sky : i == 1 ? Butter : Coral;
            soft( enamel, k, place( -0.55f + i * 0.55f, 0.36f + 0.08f * ( i == 1 ), 0.3f ), 0.22f, 0.36f, 0.14f,
                  0.07f );
            box( metal, Char, place( -0.55f + i * 0.55f, 0.76f + 0.16f * ( i == 1 ), 0.3f ), 0.1f, 0.03f, 0.02f );
        }
        block( 0.0f, 0.3f, 0.55f );
    }
    else if ( name == "gs_tubpot" )
    {
        flowers( -0.5f, 0.45f, 0.9f );
        flowers( 0.5f, 0.45f, 0.9f );
        block( 0.0f, 0.45f, 0.75f );
    }
    else if ( name == "gs_seat" )
    {
        soft( enamel, Pearl, place( 0.0f, 0.38f, 0.45f ), 1.0f, 0.12f, 0.34f, 0.11f );
        soft( enamel, Mint, place( 0.0f, 0.75f, 0.18f ), 1.0f, 0.24f, 0.08f, 0.07f );
        for ( float s : { -0.75f, 0.75f } ) cyl( enamel, PearlDim, s, 0.0f, 0.45f, 0.1f, 0.3f, 12 );
        block( -0.55f, 0.4f, 0.45f );
        block( 0.55f, 0.4f, 0.45f );
    }
    else if ( name == "gs_balls" )
    {
        const Color k[5] = { Coral, Butter, Sky, Plum, Pearl };
        for ( int i = 0; i < 5; ++i )
        {
            const float r = 0.18f + 0.12f * rnd( v + i );
            ball( enamel, k[i], -0.7f + i * 0.36f + 0.15f * rnd( i ), r, 0.3f + 0.5f * rnd( i + 8 ), { r, r, r }, 0.0f,
                  10 );
        }
    }
    else if ( name == "gs_fruit" )
    {
        for ( int c = 0; c < 2; ++c )
        {
            const float x = -0.45f + c * 0.9f;
            soft( enamel, Butter, place( x, 0.18f, 0.4f ), 0.4f, 0.18f, 0.32f, 0.04f );
            for ( int i = 0; i < 4; ++i )
                for ( int j = 0; j < 3; ++j )
                    ball( enamel, Apple, x - 0.27f + i * 0.18f, 0.42f, 0.22f + j * 0.18f, { 0.09f, 0.09f, 0.09f }, 0.0f,
                          5 );
        }
        block( 0.0f, 0.4f, 0.65f );
    }
    else if ( name == "gs_towels" )
    {
        soft( enamel, Pearl, place( 0.0f, 0.5f, 0.35f ), 0.6f, 0.4f, 0.3f, 0.06f );
        for ( int i = 0; i < 3; ++i )
            for ( int k = 0; k < 2; ++k )
                rod( cloth, ( i + k ) % 2 ? Mint : Coral, -0.3f + k * 0.6f, 1.0f + i * 0.17f, 0.35f, 0.085f, 0.52f,
                     10 );
        for ( float s : { -0.45f, 0.45f } ) ball( metal, Char, s, 0.08f, 0.55f, { 0.08f, 0.08f, 0.05f } );
        block( 0.0f, 0.35f, 0.6f );
    }
    else if ( name == "gs_valve" )
    {
        for ( float x : { -0.5f, 0.5f } )
        {
            cyl( metal, Color{ 66, 128, 150, 255 }, x, 0.0f, 0.4f, 0.17f, 1.3f, 14 );
            cyl( metal, Steel6, x, 0.5f, 0.4f, 0.23f, 0.1f, 14 );
            wheel( Color{ 196, 60, 40, 255 }, x, 1.0f, 0.68f, 0.22f );
        }
        rod( metal, Steel6, 0.0f, 1.3f, 0.4f, 0.14f, 1.2f, 12 );
        block( 0.0f, 0.4f, 0.7f );
    }
    else if ( name == "gs_drum" )
    {
        // A cable drum lying on its cheeks, and a case of spare lamp glasses.
        for ( float s : { -0.34f, 0.34f } ) drum( metal, Ochre, -0.45f, 0.55f, 0.45f + s, 0.55f, 0.08f, 0.0f, 24 );
        drum( enamel, Char, -0.45f, 0.55f, 0.45f, 0.34f, 0.6f, 0.0f, 20 );
        box( metal, Deep, place( 0.6f, 0.3f, 0.45f ), 0.34f, 0.3f, 0.34f );
        stripesAt( enamel, Ochre, Char, 0.6f, 0.95f, 0.45f, 0.06f );
        block( -0.45f, 0.45f, 0.55f );
        block( 0.6f, 0.45f, 0.45f );
    }
    else
        return false;
    return true;
}

}   // namespace spaceopera

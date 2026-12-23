/**
 * @file LevelBrise.cpp
 * @brief   What the rooms of Brise are known by (sets/brise.txt): the landing raft of drums with its wind sock, the hut
 *          under its bladder, the cooking place and the drying frames; on the catch deck the harpoon winch, the
 *          flensing table and the oil vats; a living drifter moored at the edge and a calf in a net; the harvest firm's
 *          debt board and oil press; the great mooring in the last hall.
 * @details Built with a piece's frame (LevelPieces.h). The slaughter is shown soberly: cut membrane, ribs, gutters and
 *          what has run into them.
 * @author  Rene Weller
 */
#include "LevelPieces.h"
#include "LevelSundKit.h"

#include <utility>

namespace spaceopera
{

bool Level::PieceFrame::brise( const std::string &name, unsigned v )
{
    if ( name.rfind( "br_", 0 ) != 0 ) return false;
    using namespace sund;
    MeshBuilder &metal = m_kit.m_metal, &enamel = m_kit.m_enamel, &cloth = m_kit.m_cloth, &grate = m_kit.m_grate;
    const Color  Flesh = { 214, 128, 138, 255 }, Skin4 = { 238, 168, 160, 255 }, Gold = { 232, 178, 84, 255 };
    const Color  Blood = { 104, 22, 26, 255 }, Oil = { 62, 40, 14, 255 }, Sail = { 228, 214, 176, 255 };
    const Color  Rust4 = { 140, 74, 44, 255 }, Harvest = { 138, 134, 56, 255 }, Orange4 = { 226, 108, 46, 255 };
    const Color  Bone = { 226, 214, 188, 255 }, Sea = { 72, 142, 134, 255 }, Deep = { 58, 66, 78, 255 };
    const Color  Warm = { 190, 148, 116, 255 };

    m_painted = true;
    const Mark from = mark();

    auto lantern = [&]( float x, float y, float z, float reach, float strength = 3.0f )
    {
        cyl( metal, Deep, x, y - 0.13f, z, 0.1f, 0.04f, 10 );
        glow( x, y, z, { 0.08f, 0.11f, 0.08f }, { 5.0f, 2.8f, 0.9f, 0.0f } );
        cyl( metal, Deep, x, y + 0.13f, z, 0.13f, 0.06f, 10 );
        light( x, y + 0.1f, z, "soft", strength, reach, 0.1f );
    };
    // A rope or cable between two points, sagging.
    auto rope = [&]( Vector3 a, Vector3 b, float sag, float thick = 0.035f, Color k = sund::Rope )
    {
        std::vector<Vector3> path;
        for ( int i = 0; i <= 8; ++i )
        {
            const float t = i / 8.0f;
            path.push_back( { a.x + ( b.x - a.x ) * t, a.y + ( b.y - a.y ) * t - sag * 4.0f * t * ( 1.0f - t ),
                              a.z + ( b.z - a.z ) * t } );
        }
        pipe( enamel, k, path, thick );
    };
    // A floating bladder: its skin, the net over it, the light on its shoulder.
    auto bladder = [&]( float x, float y, float z, float rx, float ry, float rz, Color k, bool netted )
    {
        ball( enamel, k, x, y, z, { rx, ry, rz }, 0.03f, 16 );
        ball( enamel, ColorBrightness( k, 0.35f ), x - rx * 0.35f, y + ry * 0.55f, z + rz * 0.35f,
              { rx * 0.36f, ry * 0.3f, rz * 0.36f }, 0.0f, 10 );
        if ( !netted ) return;
        for ( int i = 0; i < 8; ++i )
        {
            const float          a = i * PI / 4.0f + 0.2f;
            std::vector<Vector3> path;
            for ( int n = 0; n <= 8; ++n )
            {
                const float b = -1.3f + 2.85f * n / 8.0f;
                path.push_back( { x + rx * 1.02f * cosf( b ) * cosf( a ), y + ry * 1.02f * sinf( b ),
                                  z + rz * 1.02f * cosf( b ) * sinf( a ) } );
            }
            pipe( enamel, Rope, path, 0.03f );
        }
    };
    // What has run on the deck.
    auto spill = [&]( float x, float z, float rx, float rz, Color k, int salt )
    {
        for ( int i = 0; i < 7; ++i )
            cyl( metal, k, x + rx * 1.3f * ( rnd( salt + i ) - 0.5f ), 0.002f + 0.0012f * i,
                 z + rz * 1.3f * ( rnd( salt + 9 + i ) - 0.5f ),
                 std::min( rx, rz ) * ( 0.3f + 0.35f * rnd( salt + 18 + i ) ), 0.005f, 14 );
    };
    auto drumFloat = [&]( float x, float y, float z, float len, Color k )
    {
        rod( enamel, k, x, y, z, 0.36f, len, 18 );
        for ( float s : { -0.4f, 0.4f } ) rod( metal, Deep, x + s * len, y, z, 0.38f, 0.07f, 18 );
    };

    if ( name == "br_raft" )
    {
        // The landing raft: drums lashed under a frame of composite, the mast with its striped wind sock, the mooring
        // bollards with lines out into the air.
        for ( int i = 0; i < 4; ++i )
            for ( int k = 0; k < 2; ++k )
                drumFloat( -2.6f + i * 1.55f, 0.3f, -0.85f + k * 1.7f, 1.25f, ( i + k ) % 2 ? Orange4 : Sea );
        for ( int i = 0; i < 11; ++i )
            soft( enamel, i % 4 ? Sail : Canvas, place( -3.0f + i * 0.56f, 0.72f, 0.0f ), 0.25f, 0.06f, 1.35f, 0.02f );
        for ( float z : { -1.42f, 1.42f } ) rod( metal, Deep, -0.2f, 0.82f, z, 0.08f, 6.4f, 10 );
        for ( float x : { -3.0f, -0.2f, 2.6f } )
            for ( float z : { -1.42f, 1.42f } )
            {
                cyl( metal, Deep, x, 0.7f, z, 0.11f, 0.45f, 10 );
                cyl( metal, Gold, x, 1.15f, z, 0.17f, 0.09f, 12 );
            }
        rope( { -3.0f, 1.0f, 1.42f }, { -0.2f, 1.0f, 1.42f }, 0.3f );
        rope( { -0.2f, 1.0f, 1.42f }, { 2.6f, 1.0f, 1.42f }, 0.3f );
        rope( { -3.0f, 1.0f, -1.42f }, { -4.6f, 0.05f, -0.4f }, 0.1f, 0.06f );
        rope( { 2.6f, 1.0f, 1.42f }, { 4.4f, 0.05f, 1.6f }, 0.1f, 0.06f );
        cyl( metal, Steel, 3.4f, 0.0f, -0.6f, 0.13f, 4.2f, 12 );
        for ( float s : { -1.0f, 1.0f } )
            rope( { 3.4f, 3.9f, -0.6f }, { 3.4f + s * 1.4f, 0.05f, 0.6f }, 0.0f, 0.02f, Deep );
        for ( int i = 0; i < 6; ++i )
        {
            enamel.m_color = tone( enamel, i % 2 ? White : Orange4 );
            enamel.cylinder( lieX( 3.45f - 0.46f * ( i + 1 ), 4.1f - 0.07f * i, -0.6f + 0.04f * i ), 0.42f - 0.045f * i,
                             0.46f, 14 );
        }
        arc( metal, Deep, 3.45f, 4.1f, -0.6f, 0.45f, 0.0f, 2.0f * PI, 0.035f );
        for ( int i = 0; i < 3; ++i )
            soft( cloth, i % 2 ? Harvest : Canvas,
                  place( -2.0f + i * 0.65f, 1.02f, -0.5f + 0.2f * ( i % 2 ), 0.4f * i ), 0.33f, 0.24f, 0.28f, 0.14f );
        for ( int i = 0; i < 2; ++i ) cyl( enamel, Gold, 0.4f + i * 0.55f, 0.78f, 0.5f, 0.24f, 0.62f, 14 );
        lantern( -3.0f, 1.45f, 1.42f, 4.5f );
        lantern( 2.6f, 1.45f, 1.42f, 4.5f );
        light( 0.0f, 3.2f, 1.8f, "white", 2.4f, 6.0f );
        for ( float x : { -2.4f, -0.9f, 0.6f, 2.1f } ) block( x, 0.0f, 1.35f );
        block( 3.4f, -0.6f, 0.4f );
    }
    else if ( name == "br_hut" )
    {
        // A hut under its bladder: a half round of canvas over ribs, the round door lit, the bladder above and behind
        // on its ropes, holding the whole thing light.
        bladder( 0.2f, 4.1f, -0.7f, 2.0f, 1.45f, 1.5f, Skin4, true );
        for ( float s : { -1.0f, 1.0f } )
        {
            rope( { 0.2f + s * 1.6f, 3.2f, -0.3f }, { s * 2.9f, 0.1f, 0.9f }, 0.0f );
            rope( { 0.2f + s * 0.9f, 2.9f, -1.6f }, { s * 2.6f, 2.0f, -0.6f }, 0.0f );
            cyl( metal, Deep, s * 2.9f, 0.0f, 0.9f, 0.12f, 0.3f, 10 );
        }
        for ( int i = 0; i < 8; ++i )
        {
            const float  a = PI * ( i + 0.5f ) / 8.0f;
            const Matrix m = place( 2.4f * cosf( a ), 2.1f * sinf( a ), 0.0f );
            soft( cloth, i % 2 ? Sail : Color{ 196, 120, 84, 255 }, by( m, 0.0f, 0.0f, 0.0f, a - PI * 0.5f ), 0.49f,
                  0.05f, 1.0f, 0.02f );
        }
        for ( float z : { -1.0f, 0.0f, 1.02f } ) hoop( metal, Deep, 0.0f, 0.0f, z, 2.47f, 0.0f, PI, 0.06f );
        box( enamel, Canvas, place( 0.0f, 0.85f, -0.95f ), 1.9f, 0.85f, 0.05f );
        box( enamel, Canvas, place( -1.3f, 0.7f, 0.95f ), 0.7f, 0.7f, 0.05f );
        box( enamel, Canvas, place( 1.4f, 0.7f, 0.95f ), 0.6f, 0.7f, 0.05f );
        drum( metal, Gold, 0.05f, 0.95f, 1.0f, 0.72f, 0.1f );
        drum( enamel, Color{ 62, 34, 20, 255 }, 0.05f, 0.95f, 1.04f, 0.6f, 0.08f );
        glow( 0.05f, 0.95f, 1.1f, { 0.34f, 0.4f, 0.015f }, { 4.0f, 2.0f, 0.6f, 0.0f } );
        for ( float x : { -1.35f, 1.4f } )
        {
            drum( metal, Deep, x, 0.95f, 1.0f, 0.26f, 0.1f );
            glow( x, 0.95f, 1.08f, { 0.14f, 0.14f, 0.012f }, { 4.0f, 2.6f, 1.0f, 0.0f } );
        }
        cyl( enamel, Sea, -2.9f, 0.0f, -0.2f, 0.42f, 0.95f, 16 );
        cyl( metal, Deep, -2.9f, 0.95f, -0.2f, 0.45f, 0.06f, 16 );
        for ( int i = 0; i < 4; ++i )
            ball( enamel, i % 2 ? Orange4 : Gold, 2.85f, 0.25f + 0.32f * ( i / 2 ), -0.5f + 0.42f * ( i % 2 ),
                  { 0.22f, 0.2f, 0.22f }, 0.0f, 10 );
        box( cloth, Color{ 200, 70, 90, 255 }, place( 2.7f, 1.7f, 0.2f, 0.3f, 0.6f ), 0.28f, 0.34f, 0.012f );
        rope( { 2.7f, 1.4f, 0.2f }, { 2.9f, 0.2f, 0.4f }, 0.1f, 0.012f, White );
        lantern( 0.95f, 1.75f, 1.2f, 4.0f );
        light( 0.0f, 0.9f, 1.8f, "amber", 2.6f, 3.6f );
        light( 0.2f, 3.6f, 1.6f, "soft", 2.4f, 4.5f );
        for ( float x : { -1.6f, 0.0f, 1.6f } ) block( x, 0.0f, 1.25f );
        block( -2.9f, -0.2f, 0.5f );
    }
    else if ( name == "br_cook" )
    {
        // The village's cooking place: a round hearth of hull plate with its fire, the great pot, rolled canvas seats
        // round it, a canvas lee behind hung with what dries.
        cyl( metal, Deep, 0.0f, 0.0f, 0.0f, 1.2f, 0.35f, 24 );
        cyl( metal, Rust4, 0.0f, 0.35f, 0.0f, 1.28f, 0.08f, 24 );
        cyl( metal, Black, 0.0f, 0.4f, 0.0f, 1.0f, 0.04f, 24 );
        for ( int i = 0; i < 26; ++i )
        {
            const float a = rnd( i ) * 6.28f, r = sqrtf( rnd( i + 30 ) ) * 0.8f;
            glow( r * cosf( a ), 0.46f + 0.05f * rnd( i + 60 ), r * sinf( a ), { 0.07f, 0.04f, 0.07f },
                  i % 3 ? Vector4{ 5.0f, 1.6f, 0.2f, 0.0f } : Vector4{ 6.0f, 3.0f, 0.5f, 0.0f } );
        }
        for ( int i = 0; i < 3; ++i )
        {
            const float a = i * 2.0944f + 0.5f;
            pipe( metal, Iron, { { 1.3f * cosf( a ), 0.05f, 1.3f * sinf( a ) }, { 0.0f, 2.35f, 0.0f } }, 0.05f );
        }
        rope( { 0.0f, 2.3f, 0.0f }, { 0.0f, 1.6f, 0.0f }, 0.0f, 0.02f, Black );
        lathe( metal, Iron, 0.0f, 0.85f, 0.0f, { { 0.2f, 0.0f }, { 0.55f, 0.18f }, { 0.62f, 0.45f }, { 0.48f, 0.7f } },
               20 );
        cyl( enamel, Gold, 0.0f, 1.46f, 0.0f, 0.46f, 0.03f, 20 );
        for ( int i = 0; i < 5; ++i )
        {
            const float a = PI * 0.25f * i, x = 2.35f * cosf( a ), z = 1.75f * sinf( a );
            soft( cloth, i % 2 ? Harvest : Color{ 176, 92, 70, 255 }, place( x, 0.24f, z, atan2f( -x, -z ) ), 0.55f,
                  0.22f, 0.25f, 0.2f );
            block( x, z, 0.45f );
        }
        for ( float x : { -2.8f, 2.8f } ) cyl( metal, Steel, x, 0.0f, -1.7f, 0.08f, 2.7f, 10 );
        for ( int i = 0; i < 7; ++i )
            box( cloth, i % 2 ? Sail : Canvas, place( -2.4f + 0.8f * i, 1.75f - 0.1f * sinf( i * 0.52f ), -1.75f ),
                 0.41f, 0.8f, 0.02f );
        rod( metal, Deep, 0.0f, 2.62f, -1.7f, 0.05f, 5.7f, 8 );
        for ( int i = 0; i < 6; ++i )
            ball( enamel, i % 2 ? Flesh : Gold, -2.2f + 0.88f * i, 2.2f - 0.15f * ( i % 3 ), -1.62f,
                  { 0.13f, 0.3f, 0.09f }, 0.2f, 8 );
        light( 0.0f, 1.0f, 0.6f, "fire", 5.0f, 5.0f, 0.5f );
        light( -2.0f, 2.6f, 0.0f, "soft", 2.0f, 4.0f );
        block( 0.0f, 0.0f, 1.3f );
    }
    else if ( name == "br_drying" )
    {
        // Drying frames: rows of tall frames with strips of membrane stretched in them.
        for ( int f = 0; f < 3; ++f )
        {
            const float x = -2.9f + f * 2.9f, z = f == 1 ? -0.5f : 0.4f;
            for ( float s : { -1.0f, 1.0f } )
            {
                cyl( metal, Steel, x + s * 1.15f, 0.0f, z, 0.07f, 3.0f, 10 );
                box( metal, Deep, place( x + s * 1.15f, 0.04f, z ), 0.08f, 0.04f, 0.6f );
            }
            for ( float y : { 2.95f, 0.45f } ) rod( metal, Deep, x, y, z, 0.05f, 2.4f, 8 );
            for ( int i = 0; i < 4; ++i )
            {
                const float sx = x - 0.78f + i * 0.52f, len = 0.85f + 0.3f * rnd( f * 4 + i );
                const Color k = ( f + i ) % 3 == 0 ? Gold : ( ( f + i ) % 3 == 1 ? Flesh : Skin4 );
                soft( cloth, k, place( sx, 2.85f - len, z, 0.0f, 0.06f * ( i % 2 ) ), 0.2f, len, 0.025f, 0.015f );
                for ( int r = 0; r < 4; ++r )
                    box( enamel, Color{ 150, 70, 84, 255 }, place( sx, 2.4f - r * 0.34f, z + 0.035f ), 0.15f, 0.012f,
                         0.006f );
                rope( { sx, 2.95f, z }, { sx, 2.85f, z }, 0.0f, 0.015f );
                rope( { sx, 2.85f - 2.0f * len, z }, { sx, 0.45f, z }, 0.0f, 0.012f );
            }
            block( x, z, 1.2f );
        }
        spill( 0.0f, 1.5f, 2.4f, 0.7f, Color{ 96, 62, 30, 255 }, 80 );
        lantern( -4.2f, 2.4f, 0.4f, 4.0f );
        light( -1.5f, 2.4f, -1.2f, "amber", 3.6f, 5.0f );
        light( 1.8f, 2.4f, 1.6f, "soft", 2.6f, 5.0f );
    }
    else if ( name == "br_harpoon" )
    {
        // The harpoon winch: the great drum of cable, its motor, the gun on its turntable laid out over the side, spare
        // harpoons in their rack.
        box( metal, Deep, place( -1.6f, 0.12f, 0.0f ), 2.0f, 0.12f, 1.25f );
        rod( enamel, Deep, -1.6f, 1.15f, 0.0f, 0.62f, 2.2f, 24 );
        for ( int i = 0; i < 17; ++i ) rod( metal, Iron, -2.55f + i * 0.12f, 1.15f, 0.0f, 0.7f, 0.07f, 24 );
        for ( float x : { -2.85f, -0.35f } )
        {
            rod( enamel, Harvest, x, 1.15f, 0.0f, 1.0f, 0.14f, 28 );
            soft( enamel, Harvest, place( x, 0.55f, 0.0f ), 0.16f, 0.55f, 0.75f, 0.05f );
        }
        soft( enamel, Orange4, place( -3.55f, 0.75f, 0.0f ), 0.5f, 0.62f, 0.7f, 0.14f );
        for ( int i = 0; i < 6; ++i )
            box( metal, Deep, place( -3.55f, 0.35f + i * 0.18f, 0.0f ), 0.54f, 0.025f, 0.73f );
        cyl( metal, Deep, 1.7f, 0.0f, 0.0f, 0.95f, 0.22f, 28 );
        arc( enamel, Signal, 1.7f, 0.25f, 0.0f, 0.85f, 0.0f, 2.0f * PI, 0.04f );
        cyl( enamel, Harvest, 1.7f, 0.22f, 0.0f, 0.34f, 0.9f, 18 );
        soft( enamel, Harvest, place( 1.7f, 1.35f, 0.0f ), 0.55f, 0.3f, 0.42f, 0.12f );
        rod( metal, Deep, 2.95f, 1.5f, 0.0f, 0.2f, 2.0f, 16 );
        rod( metal, Steel, 3.6f, 1.5f, 0.0f, 0.085f, 1.8f, 10 );
        lathe( metal, Iron, 4.55f, 1.5f, 0.0f, { { 0.0f, -0.1f }, { 0.14f, 0.0f }, { 0.0f, 0.3f } }, 8 );
        for ( float a : { 0.6f, -0.6f } )
            pipe( metal, Steel, { { 4.5f, 1.5f, 0.0f }, { 4.15f, 1.5f + 0.3f * a, 0.3f * a } }, 0.04f );
        soft( cloth, Deep, place( 0.85f, 1.15f, 0.0f ), 0.14f, 0.2f, 0.3f, 0.08f );
        rope( { -1.6f, 1.85f, 0.0f }, { 1.6f, 1.72f, 0.0f }, 0.45f, 0.06f, Black );
        rope( { 1.9f, 1.62f, 0.15f }, { 4.4f, 1.45f, 0.1f }, 0.35f, 0.035f, Black );
        for ( int i = 0; i < 4; ++i )
        {
            const float z = -1.9f + 0.05f * i, y = 0.35f + i * 0.28f;
            rod( metal, Steel, -0.4f, y, z, 0.05f, 2.6f, 8 );
            box( metal, Iron, place( 1.0f, y, z ), 0.2f, 0.07f, 0.03f );
        }
        for ( float x : { -1.5f, 0.7f } ) box( metal, Deep, place( x, 0.65f, -1.95f ), 0.07f, 0.65f, 0.1f );
        spill( 3.0f, 1.0f, 1.6f, 1.0f, Blood, 120 );
        cyl( metal, Iron, -0.2f, 0.0f, 1.9f, 0.07f, 2.6f, 8 );
        lantern( -0.2f, 2.75f, 1.9f, 5.0f, 3.4f );
        light( 3.0f, 2.6f, 1.2f, "white", 3.4f, 4.5f );
        light( -2.0f, 2.4f, 1.4f, "amber", 2.6f, 4.0f );
        for ( float x : { -3.5f, -2.2f, -0.9f, 1.7f, 3.0f } ) block( x, 0.0f, 0.95f );
    }
    else if ( name == "br_flense" )
    {
        // The flensing deck: a long table with a cut piece of a drifter on it, its ribs of gristle bare, the gutter
        // underneath running to the drain, long blades in their stand, hooks on a rail over it.
        box( metal, Black, place( 0.0f, 0.012f, 1.25f ), 3.9f, 0.006f, 0.22f );
        box( metal, Blood, place( 0.3f, 0.02f, 1.25f ), 3.4f, 0.004f, 0.15f );
        for ( float x : { -3.2f, -1.1f, 1.1f, 3.2f } )
            for ( float z : { -0.7f, 0.7f } ) box( metal, Iron, place( x, 0.4f, z ), 0.08f, 0.4f, 0.08f );
        soft( metal, Steel, place( 0.0f, 0.85f, 0.0f ), 3.6f, 0.07f, 0.95f, 0.03f );
        for ( float z : { -0.95f, 0.95f } ) rod( metal, Deep, 0.0f, 0.95f, z, 0.06f, 7.2f, 8 );
        ball( enamel, Skin4, -1.3f, 1.15f, -0.2f, { 1.8f, 0.45f, 0.65f }, 0.12f, 14 );
        ball( enamel, Blood, -0.5f, 1.2f, 0.05f, { 1.35f, 0.32f, 0.55f }, 0.2f, 12 );
        for ( int i = 0; i < 7; ++i )
            hoop( enamel, Bone, -1.5f + 0.32f * i, 1.1f, 0.12f + 0.02f * i, 0.46f - 0.012f * i, 0.15f, 2.6f, 0.04f );
        soft( cloth, Flesh, place( 1.4f, 1.0f, 0.1f, 0.2f ), 0.75f, 0.09f, 0.6f, 0.08f );
        soft( cloth, Skin4, place( 2.6f, 0.98f, -0.2f, -0.3f ), 0.5f, 0.07f, 0.42f, 0.06f );
        box( cloth, Skin4, place( 2.1f, 0.6f, 1.0f, 0.0f, 0.15f ), 0.6f, 0.34f, 0.04f );
        for ( int i = 0; i < 8; ++i )
            box( metal, Blood, place( -2.8f + 0.8f * i, 0.93f, 0.55f ), 0.2f + 0.2f * rnd( i ), 0.004f, 0.2f );
        spill( -0.4f, 1.6f, 2.6f, 0.6f, Blood, 140 );
        spill( 3.4f, 0.6f, 0.9f, 0.9f, Blood, 160 );
        for ( float x : { -3.9f, 3.9f } ) cyl( metal, Harvest, x, 0.0f, -0.9f, 0.11f, 3.2f, 10 );
        girder( metal, Harvest, 0.0f, 3.25f, -0.9f, 3.95f, 0.11f, 0.2f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -3.0f + 1.2f * i, len = 0.55f + 0.25f * rnd( 180 + i );
            rope( { x, 3.15f, -0.9f }, { x, 3.15f - len, -0.9f }, 0.0f, 0.016f, Black );
            hoop( metal, Steel, x, 3.05f - len, -0.9f, 0.11f, PI * 0.6f, PI * 2.1f, 0.025f );
            if ( i % 3 == 1 ) ball( enamel, Flesh, x, 2.65f - len, -0.9f, { 0.2f, 0.42f, 0.14f }, 0.25f, 8 );
        }
        soft( enamel, Harvest, place( 4.3f, 0.3f, 0.9f ), 0.28f, 0.3f, 0.35f, 0.04f );
        for ( int i = 0; i < 4; ++i )
        {
            const float z = 0.65f + 0.17f * i;
            pipe( enamel, Rust4, { { 4.3f, 0.3f, z }, { 4.3f + 0.08f * i, 1.7f, z } }, 0.03f );
            box( metal, Steel, place( 4.31f + 0.09f * i, 2.0f, z ), 0.09f, 0.32f, 0.01f );
        }
        light( -1.6f, 2.8f, 0.8f, "white", 4.0f, 4.2f );
        light( 1.8f, 2.8f, 0.8f, "white", 3.4f, 4.2f );
        light( 0.0f, 1.2f, 2.2f, "red", 1.6f, 3.0f );
        for ( float x : { -2.8f, -1.4f, 0.0f, 1.4f, 2.8f } ) block( x, 0.0f, 1.0f );
    }
    else if ( name == "br_vats" )
    {
        // Three open vats of oil with their ladder walk, the skimming pole, the taps.
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -2.7f + i * 2.7f;
            cyl( metal, i == 1 ? Rust4 : Harvest, x, 0.0f, 0.6f, 1.2f, 1.55f, 28 );
            for ( float h : { 0.2f, 0.9f, 1.5f } ) cyl( metal, Deep, x, h, 0.6f, 1.23f, 0.09f, 28 );
            cyl( metal, Oil, x, 1.56f, 0.6f, 1.08f, 0.02f, 28 );
            arc( metal, Gold, x, 1.64f, 0.6f, 1.14f, 0.0f, 2.0f * PI, 0.06f );
            for ( int k = 0; k < 8; ++k )
                glow( x + 0.7f * ( rnd( i * 8 + k ) - 0.5f ), 1.59f, 0.6f + 0.7f * ( rnd( i * 8 + k + 40 ) - 0.5f ),
                      { 0.06f, 0.003f, 0.025f }, { 2.6f, 1.6f, 0.4f, 0.0f } );
            drum( metal, Deep, x, 0.6f, 1.82f, 0.2f, 0.14f );
            pipe( metal, Gold, { { x, 0.55f, 1.85f }, { x, 0.25f, 2.3f }, { x + 0.9f, 0.2f, 2.35f } }, 0.08f );
            block( x, 0.6f, 1.22f );
        }
        box( grate, Steel, place( 0.0f, 1.9f, -0.85f ), 4.2f, 0.03f, 0.4f );
        rod( metal, Signal, 0.0f, 2.75f, -1.2f, 0.035f, 8.4f, 8 );
        for ( int i = 0; i < 9; ++i )
        {
            cyl( metal, Signal, -4.1f + i * 1.02f, 1.9f, -1.2f, 0.025f, 0.85f, 6 );
            if ( i % 2 == 0 ) cyl( metal, Iron, -4.1f + i * 1.02f, 0.0f, -0.85f, 0.06f, 1.9f, 8 );
        }
        someone( cloth, Harvest, Warm, -1.3f, 1.93f, -0.85f, 0.3f, false );
        pipe( metal, Steel, { { -1.2f, 3.0f, -0.8f }, { -2.3f, 2.5f, 0.3f }, { -2.6f, 1.6f, 0.7f } }, 0.035f );
        spill( 1.3f, 2.3f, 1.6f, 0.5f, Oil, 200 );
        cyl( metal, Iron, 4.4f, 0.0f, -0.6f, 0.07f, 3.0f, 8 );
        lantern( 4.4f, 3.15f, -0.6f, 5.0f, 3.4f );
        light( -1.4f, 2.6f, 1.6f, "amber", 4.0f, 4.8f );
        light( 1.8f, 2.6f, 1.6f, "amber", 3.2f, 4.8f );
    }
    else if ( name == "br_drifter" )
    {
        // A living drifter moored at the raft's edge: its gas bags rose and gold, the soft underside, the fishing
        // threads coiled on the deck, three mooring cables to the bollards. It gives a faint light of its own.
        bladder( 0.0f, 3.4f, -0.5f, 3.0f, 2.0f, 1.7f, Flesh, false );
        bladder( -2.9f, 2.5f, -0.3f, 1.5f, 1.25f, 1.2f, Skin4, false );
        bladder( 2.8f, 2.7f, -0.6f, 1.7f, 1.35f, 1.3f, Gold, false );
        ball( enamel, Color{ 186, 92, 120, 255 }, 0.1f, 1.7f, 0.0f, { 2.2f, 0.75f, 1.2f }, 0.2f, 14 );
        for ( int i = 0; i < 22; ++i )
        {
            const float a = i * 0.93f, x = 1.8f * cosf( a ), z = 0.2f + 0.64f * sinf( a );
            const float ex = x * 1.6f + 1.2f * ( rnd( i ) - 0.5f ), ez = 0.9f + 1.5f * rnd( 30 + i );
            pipe( enamel, i % 3 ? Color{ 222, 120, 150, 255 } : Color{ 150, 90, 170, 255 },
                  { { x, 1.4f, z },
                    { x * 1.15f, 0.55f, z + 0.35f },
                    { ex * 0.85f, 0.07f, ez },
                    { ex, 0.06f, ez + 0.5f * rnd( 60 + i ) } },
                  0.055f - 0.001f * i );
            if ( i % 2 == 0 )
                glow( ex, 0.11f, ez + 0.5f * rnd( 60 + i ), { 0.05f, 0.03f, 0.05f }, { 0.4f, 3.4f, 3.0f, 0.0f } );
        }
        for ( int i = 0; i < 40; ++i )
        {
            const float a = rnd( 100 + i ) * 6.28f, b = rnd( 140 + i ) * 1.3f;
            glow( 3.0f * cosf( b ) * cosf( a ), 3.4f + 2.0f * sinf( b ), -0.5f + 1.7f * cosf( b ) * sinf( a ),
                  { 0.035f, 0.035f, 0.035f },
                  i % 3 ? Vector4{ 3.0f, 1.0f, 1.4f, 0.0f } : Vector4{ 0.4f, 3.0f, 2.8f, 0.0f } );
        }
        for ( float x : { -4.4f, 0.4f, 4.4f } )
        {
            const float z = 1.9f;
            cyl( metal, Deep, x, 0.0f, z, 0.22f, 0.5f, 14 );
            cyl( metal, Gold, x, 0.5f, z, 0.3f, 0.12f, 14 );
            rope( { x, 0.55f, z }, { x * 0.55f, x == 0.4f ? 1.9f : 2.4f, 0.2f }, 0.15f, 0.07f );
            block( x, z, 0.3f );
        }
        light( 0.0f, 1.0f, 1.8f, "teal", 3.4f, 4.5f );
        light( -2.6f, 4.0f, 1.8f, "soft", 3.0f, 5.0f );
        light( 2.8f, 4.2f, 1.6f, "amber", 3.0f, 5.0f );
        for ( float x : { -2.8f, -1.4f, 0.0f, 1.4f, 2.8f } ) block( x, 0.0f, 1.15f );
    }
    else if ( name == "br_calf" )
    {
        // A calf in a net: a small drifter pressed to the deck under the cords, its floats, the threads coming out
        // through the mesh.
        bladder( 0.0f, 1.15f, 0.0f, 1.55f, 1.05f, 1.25f, Skin4, false );
        ball( enamel, Flesh, 0.75f, 0.75f, 0.55f, { 0.8f, 0.55f, 0.65f }, 0.1f, 10 );
        for ( float x : { 0.55f, 1.1f } )
        {
            ball( enamel, Black, x, 1.6f - 0.3f * x, 1.2f - 0.25f * x, { 0.13f, 0.13f, 0.1f }, 0.0f, 8 );
            glow( x + 0.02f, 1.64f - 0.3f * x, 1.31f - 0.25f * x, { 0.028f, 0.028f, 0.01f },
                  { 3.0f, 3.4f, 3.6f, 0.0f } );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float          a = i * PI / 9.0f, c = cosf( a ), s = sinf( a );
            std::vector<Vector3> path;
            for ( int k = 0; k <= 10; ++k )
            {
                const float t = -1.0f + 0.2f * k, y = 2.32f * sqrtf( std::max( 0.0f, 1.0f - t * t ) );
                path.push_back( { 2.0f * t * c, std::max( 0.06f, y ), 1.75f * t * s } );
            }
            pipe( enamel, Black, path, 0.028f );
        }
        for ( float h : { 0.6f, 1.4f, 2.0f } )
        {
            const float r = sqrtf( std::max( 0.05f, 1.0f - ( h / 2.32f ) * ( h / 2.32f ) ) );
            arc( enamel, Black, 0.0f, h, 0.0f, 1.85f * r, 0.0f, 2.0f * PI, 0.024f );
        }
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI / 4.0f;
            ball( enamel, Orange4, 2.15f * cosf( a ), 0.17f, 1.9f * sinf( a ), { 0.2f, 0.17f, 0.2f }, 0.0f, 8 );
        }
        for ( int i = 0; i < 9; ++i )
        {
            const float a = i * 0.7f;
            pipe( enamel, Color{ 222, 120, 150, 255 },
                  { { 1.3f * cosf( a ), 0.5f, 1.1f * sinf( a ) },
                    { 2.4f * cosf( a ), 0.06f, 1.9f * sinf( a ) },
                    { 3.0f * cosf( a + 0.35f ), 0.05f, 2.2f * sinf( a + 0.35f ) } },
                  0.04f );
        }
        for ( float x : { -3.3f, 3.3f } )
        {
            cyl( metal, Deep, x, 0.0f, -1.3f, 0.09f, 2.4f, 10 );
            rope( { x, 2.35f, -1.3f }, { x * 0.25f, 2.3f, 0.0f }, 0.2f, 0.04f );
            lantern( x, 2.55f, -1.3f, 4.5f );
            block( x, -1.3f, 0.2f );
        }
        light( 0.0f, 3.0f, 1.4f, "white", 2.6f, 4.5f );
        light( 0.0f, 0.5f, 2.2f, "teal", 2.4f, 3.5f );
        block( 0.0f, 0.0f, 1.85f );
    }
    else if ( name == "br_board" )
    {
        // The firm's debt board over the counter: the great red figure, rows of names with what each still owes, the
        // cage of the till, a queue's rope.
        soft( enamel, Harvest, place( 0.0f, 1.85f, 0.12f ), 4.2f, 1.85f, 0.12f, 0.05f );
        for ( float x : { -4.2f, 4.2f } ) soft( enamel, Rust4, place( x, 1.9f, 0.24f ), 0.12f, 1.9f, 0.2f, 0.04f );
        soft( enamel, Rust4, place( 0.0f, 3.8f, 0.24f ), 4.35f, 0.14f, 0.22f, 0.05f );
        show( "display_br_debt", place( -1.25f, 2.35f, 0.25f ), 0.0f, 2.6f, 1.15f, 0.006f, false );
        for ( int r = 0; r < 9; ++r )
        {
            const float y = 1.1f + r * 0.28f;
            box( enamel, Black, place( 2.75f, y, 0.26f ), 1.15f, 0.11f, 0.012f );
            box( enamel, White, place( 2.15f, y, 0.278f ), 0.3f + 0.2f * rnd( r ), 0.035f, 0.004f );
            glow( 3.6f, y, 0.28f, { 0.18f + 0.06f * rnd( 20 + r ), 0.035f, 0.008f },
                  r % 4 ? Vector4{ 4.0f, 0.4f, 0.2f, 0.0f } : Vector4{ 4.0f, 2.4f, 0.4f, 0.0f } );
        }
        soft( enamel, Deep, place( -0.6f, 0.55f, 1.0f ), 3.0f, 0.55f, 0.3f, 0.07f );
        soft( metal, Gold, place( -0.6f, 1.13f, 1.04f ), 3.1f, 0.035f, 0.36f, 0.015f );
        for ( int i = 0; i < 9; ++i ) cyl( metal, Gold, -1.6f + i * 0.25f, 1.15f, 1.05f, 0.018f, 0.85f, 6 );
        rod( metal, Gold, -0.6f, 2.0f, 1.05f, 0.04f, 2.1f, 8 );
        someone( cloth, Deep, Warm, -0.6f, 0.0f, 0.55f, 0.0f, false );
        soft( enamel, Rust4, place( 1.5f, 1.32f, 1.0f ), 0.3f, 0.16f, 0.22f, 0.05f );
        for ( float x : { -3.2f, -1.0f, 1.2f } )
        {
            cyl( metal, Steel, x, 0.0f, 2.35f, 0.05f, 0.95f, 8 );
            block( x, 2.35f, 0.15f );
        }
        rope( { -3.2f, 0.92f, 2.35f }, { -1.0f, 0.92f, 2.35f }, 0.18f );
        rope( { -1.0f, 0.92f, 2.35f }, { 1.2f, 0.92f, 2.35f }, 0.18f );
        light( -1.2f, 3.2f, 1.7f, "red", 3.0f, 4.5f );
        light( 2.8f, 2.8f, 1.5f, "white", 2.6f, 4.0f );
        light( -0.6f, 1.8f, 1.6f, "soft", 2.4f, 3.5f );
        for ( float x : { -2.8f, -1.4f, 0.0f, 1.4f, 2.8f } ) block( x, 0.6f, 0.75f );
    }
    else if ( name == "br_press" )
    {
        // The oil press: a great screw in its frame over the basket, the capstan bar, casks standing full and unsold.
        box( metal, Deep, place( -0.8f, 0.14f, 0.0f ), 1.7f, 0.14f, 1.2f );
        for ( float x : { -2.2f, 0.6f } ) soft( enamel, Harvest, place( x, 1.75f, 0.0f ), 0.2f, 1.75f, 0.28f, 0.06f );
        soft( enamel, Harvest, place( -0.8f, 3.4f, 0.0f ), 1.7f, 0.25f, 0.36f, 0.08f );
        cyl( metal, Steel, -0.8f, 1.6f, 0.0f, 0.18f, 2.5f, 14 );
        for ( int i = 0; i < 12; ++i ) cyl( metal, Iron, -0.8f, 1.75f + i * 0.13f, 0.0f, 0.28f, 0.05f, 16 );
        cyl( metal, Rust4, -0.8f, 1.45f, 0.0f, 0.92f, 0.2f, 28 );
        for ( int i = 0; i < 18; ++i )
        {
            const float a = i * PI / 9.0f;
            box( metal, Deep, place( -0.8f + 0.9f * cosf( a ), 0.78f, 0.9f * sinf( a ), -a ), 0.035f, 0.55f, 0.09f );
        }
        for ( float y : { 0.45f, 1.1f } ) arc( metal, Gold, -0.8f, y, 0.0f, 0.95f, 0.0f, 2.0f * PI, 0.035f );
        cyl( enamel, Flesh, -0.8f, 0.3f, 0.0f, 0.82f, 0.75f, 20 );
        pipe( enamel, Rust4, { { -2.9f, 4.05f, 0.9f }, { -0.8f, 4.1f, 0.0f }, { 1.3f, 4.05f, -0.9f } }, 0.07f );
        pipe( metal, Gold, { { 0.0f, 0.3f, 0.8f }, { 0.9f, 0.3f, 1.1f }, { 1.7f, 0.25f, 1.1f } }, 0.11f );
        for ( int i = 0; i < 7; ++i )
        {
            const float x = i < 4 ? 1.9f + i * 0.72f : 2.26f + ( i - 4 ) * 0.72f, z = i < 4 ? 0.7f : -0.2f;
            cyl( enamel, i % 3 ? Color{ 152, 100, 40, 255 } : Rust4, x, 0.0f, z, 0.32f, 0.95f, 16 );
            for ( float h : { 0.18f, 0.72f } ) cyl( metal, Deep, x, h, z, 0.34f, 0.06f, 16 );
            block( x, z, 0.36f );
        }
        spill( 0.8f, 1.4f, 1.3f, 0.6f, Oil, 240 );
        lantern( -2.2f, 2.6f, 0.45f, 4.0f );
        light( -0.8f, 2.6f, 1.6f, "amber", 3.6f, 4.5f );
        light( 3.0f, 2.2f, 1.2f, "white", 2.0f, 3.5f );
        light( -3.4f, 3.0f, 2.4f, "soft", 3.6f, 6.0f );
        light( 3.4f, 3.0f, 2.6f, "amber", 3.6f, 6.0f );
        block( -0.8f, 0.0f, 1.25f );
    }
    else if ( name == "br_mooring" )
    {
        // Where the ship of the firm lies alongside: fenders as big as huts, great bitts with hawsers, the berth painted
        // on the deck.
        for ( int i = 0; i < 17; ++i )
            box( enamel, i % 2 ? Signal : Black, place( -4.8f + 0.6f * i, 0.008f, 1.6f ), 0.3f, 0.006f, 0.16f );
        for ( float x : { -3.4f, 0.0f, 3.4f } )
        {
            rod( enamel, Black, x, 1.05f, 0.35f, 0.62f, 2.6f, 18 );
            for ( float s : { -1.0f, 0.0f, 1.0f } ) rod( metal, Iron, x + s * 0.9f, 1.05f, 0.35f, 0.66f, 0.12f, 18 );
            rope( { x, 1.65f, 0.35f }, { x, 2.9f, 0.05f }, 0.0f, 0.05f, Black );
            block( x, 0.35f, 1.1f );
        }
        for ( float x : { -5.2f, 5.2f } )
        {
            box( metal, Deep, place( x, 0.1f, 1.0f ), 0.8f, 0.1f, 0.6f );
            for ( float s : { -0.35f, 0.35f } )
            {
                cyl( metal, Harvest, x + s, 0.2f, 1.0f, 0.24f, 0.9f, 16 );
                cyl( metal, Gold, x + s, 1.1f, 1.0f, 0.33f, 0.14f, 16 );
            }
            rope( { x - 0.35f, 0.7f, 1.0f }, { x + 0.35f, 0.9f, 1.0f }, 0.1f, 0.12f );
            rope( { x, 0.9f, 1.0f }, { x * 0.55f, 2.4f, 0.1f }, 0.5f, 0.11f );
            cyl( metal, Iron, x, 0.0f, 0.3f, 0.1f, 3.4f, 10 );
            lantern( x, 3.55f, 0.3f, 6.0f, 4.0f );
            block( x, 1.0f, 0.8f );
        }
        light( 0.0f, 3.2f, 2.4f, "white", 3.4f, 7.0f );
        light( 0.0f, 0.8f, 2.6f, "red", 1.6f, 4.0f );
    }
    else if ( name == "br_cargo" )
    {
        // The bale store's derrick: a leaning jib with a net of bales in its sling, the winch, the stack waiting.
        box( metal, Deep, place( -1.7f, 0.1f, 0.0f ), 0.6f, 0.1f, 0.7f );
        cyl( metal, Harvest, -1.7f, 0.2f, 0.0f, 0.18f, 3.6f, 14 );
        pipe( metal, Harvest, { { -1.7f, 1.0f, 0.0f }, { 0.6f, 4.3f, 0.0f } }, 0.12f );
        rope( { -1.7f, 3.8f, 0.0f }, { 0.6f, 4.3f, 0.0f }, 0.0f, 0.04f, Black );
        rope( { 0.6f, 4.3f, 0.0f }, { 0.6f, 2.8f, 0.0f }, 0.0f, 0.03f, Black );
        for ( int i = 0; i < 4; ++i )
            soft( cloth, i % 2 ? Sail : Orange4,
                  place( 0.6f + ( i % 2 ? 0.3f : -0.3f ), 1.8f + 0.28f * i, ( i / 2 ) * 0.3f - 0.15f, 0.3f * i ), 0.45f,
                  0.26f, 0.35f, 0.2f );
        for ( int i = 0; i < 6; ++i )
        {
            const float a = i * PI / 3.0f;
            pipe( enamel, Black,
                  { { 0.6f, 2.95f, 0.0f }, { 0.6f + 0.85f * cosf( a ), 2.1f, 0.6f * sinf( a ) }, { 0.6f, 1.5f, 0.0f } },
                  0.02f );
        }
        rod( enamel, Deep, -1.7f, 1.0f, 0.45f, 0.3f, 0.7f, 18 );
        for ( int i = 0; i < 5; ++i )
        {
            const float x = i < 3 ? 1.5f + 0.0f * i : 1.5f, y = 0.3f + 0.55f * ( i % 3 ), z = i < 3 ? -0.45f : 0.45f;
            soft( cloth, i % 2 ? Canvas : Harvest, place( x + 0.12f * ( i % 3 ), y, z, 0.1f * i ), 0.55f, 0.27f, 0.4f,
                  0.16f );
        }
        lantern( -1.7f, 4.0f, 0.0f, 5.0f, 3.4f );
        light( 0.6f, 3.4f, 1.2f, "amber", 2.8f, 4.5f );
        block( -1.7f, 0.0f, 0.7f );
        block( 1.6f, 0.0f, 0.8f );
    }
    // What fills the walls left: each section's own.
    else if ( name == "br_floats" )
    {
        for ( int i = 0; i < 5; ++i )
        {
            const float x = i < 3 ? -0.7f + i * 0.65f : -0.38f + ( i - 3 ) * 0.65f, y = i < 3 ? 0.3f : 0.8f;
            ball( enamel, i % 2 ? Orange4 : Sea, x, y, 0.5f, { 0.32f, 0.3f, 0.32f }, 0.0f, 10 );
            arc( enamel, Rope, x, y, 0.5f, 0.33f, 0.0f, 2.0f * PI, 0.025f );
        }
        block( 0.0f, 0.5f, 0.85f );
    }
    else if ( name == "br_bales" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = i == 2 ? -0.15f : -0.5f + i * 0.9f, y = i == 2 ? 0.82f : 0.3f;
            soft( cloth, i == 1 ? Sail : Canvas, place( x, y, 0.5f, 0.12f * i ), 0.42f, 0.3f, 0.34f, 0.18f );
            for ( float s : { -0.18f, 0.18f } )
                box( enamel, Rope, place( x + s, y, 0.5f, 0.12f * i ), 0.025f, 0.31f, 0.355f );
        }
        block( 0.0f, 0.5f, 0.85f );
    }
    else if ( name == "br_jars" )
    {
        soft( enamel, Deep, place( 0.0f, 0.45f, 0.35f ), 0.9f, 0.04f, 0.3f, 0.015f );
        for ( float x : { -0.8f, 0.8f } ) box( metal, Iron, place( x, 0.22f, 0.35f ), 0.04f, 0.22f, 0.26f );
        for ( int i = 0; i < 6; ++i )
            lathe( enamel, i % 3 == 0 ? Sea : ( i % 3 == 1 ? Orange4 : Sail ), -0.7f + 0.28f * i, 0.49f, 0.35f,
                   { { 0.08f, 0.0f }, { 0.13f, 0.12f }, { 0.11f, 0.24f }, { 0.05f, 0.32f } }, 12 );
        cyl( enamel, Sea, 0.4f, 0.0f, 0.75f, 0.24f, 0.4f, 14 );
        block( 0.0f, 0.45f, 0.8f );
    }
    else if ( name == "br_bedroll" )
    {
        soft( cloth, Harvest, place( 0.0f, 0.1f, 0.55f ), 0.95f, 0.09f, 0.45f, 0.06f );
        soft( cloth, Color{ 176, 92, 70, 255 }, place( 0.2f, 0.2f, 0.55f ), 0.65f, 0.09f, 0.42f, 0.08f );
        rod( cloth, Sail, -0.75f, 0.3f, 0.55f, 0.16f, 0.35f, 14 );
        ball( enamel, Gold, 0.95f, 0.2f, 0.95f, { 0.16f, 0.2f, 0.16f }, 0.0f, 8 );
        block( 0.0f, 0.55f, 0.75f );
    }
    else if ( name == "br_hooks" )
    {
        soft( enamel, Harvest, place( 0.0f, 1.2f, 0.08f ), 1.0f, 0.6f, 0.05f, 0.02f );
        for ( int i = 0; i < 6; ++i )
        {
            const float x = -0.8f + 0.32f * i;
            pipe( metal, Steel, { { x, 1.6f, 0.16f }, { x, 1.05f - 0.1f * ( i % 2 ), 0.18f } }, 0.02f );
            hoop( metal, Steel, x + 0.09f, 1.05f - 0.1f * ( i % 2 ), 0.18f, 0.09f, PI, PI * 2.2f, 0.022f );
        }
        for ( int i = 0; i < 2; ++i ) cyl( metal, Iron, -0.45f + 0.9f * i, 0.0f, 0.45f, 0.28f, 0.38f, 14 );
        cyl( metal, Blood, -0.45f, 0.385f, 0.45f, 0.24f, 0.01f, 14 );
        block( 0.0f, 0.4f, 0.85f );
    }
    else if ( name == "br_casks" )
    {
        for ( int i = 0; i < 3; ++i )
        {
            const float x = -0.62f + 0.62f * i;
            cyl( enamel, i == 1 ? Rust4 : Color{ 152, 100, 40, 255 }, x, 0.0f, 0.45f, 0.29f, 0.85f, 16 );
            for ( float h : { 0.15f, 0.65f } ) cyl( metal, Deep, x, h, 0.45f, 0.305f, 0.05f, 16 );
            cyl( metal, Oil, x, 0.85f, 0.45f, 0.24f, 0.008f, 16 );
        }
        block( 0.0f, 0.45f, 0.9f );
    }
    else if ( name == "br_bitt" )
    {
        for ( float x : { -0.5f, 0.5f } )
        {
            cyl( metal, Deep, x, 0.0f, 0.5f, 0.17f, 0.55f, 14 );
            cyl( metal, Gold, x, 0.55f, 0.5f, 0.24f, 0.1f, 14 );
        }
        for ( int i = 0; i < 4; ++i )
            arc( enamel, Rope, 0.0f, 0.07f + 0.08f * i, 0.75f, 0.4f - 0.02f * i, 0.0f, 2.0f * PI, 0.05f );
        rope( { -0.5f, 0.45f, 0.5f }, { 0.5f, 0.4f, 0.5f }, 0.08f, 0.06f );
        block( 0.0f, 0.6f, 0.85f );
    }
    else if ( name == "br_ledgers" )
    {
        soft( enamel, Harvest, place( 0.0f, 0.9f, 0.25f ), 0.95f, 0.9f, 0.22f, 0.04f );
        for ( int r = 0; r < 3; ++r )
        {
            box( metal, Deep, place( 0.0f, 0.35f + 0.5f * r, 0.48f ), 0.85f, 0.015f, 0.03f );
            for ( int i = 0; i < 9; ++i )
                box( enamel, ( i + r ) % 3 ? Rust4 : Sail, place( -0.76f + 0.19f * i, 0.55f + 0.5f * r, 0.47f ), 0.07f,
                     0.18f, 0.025f );
        }
        block( 0.0f, 0.25f, 0.85f );
    }
    else
        return false;
    // Larger than drawn: a room is known by what one sees from its door.
    static const std::pair<const char *, float> Larger[] = {
        { "br_raft", 1.3f },    { "br_hut", 1.3f },    { "br_cook", 1.3f },  { "br_drying", 1.0f },
        { "br_harpoon", 1.0f }, { "br_flense", 1.0f }, { "br_vats", 1.0f },  { "br_drifter", 1.2f },
        { "br_calf", 1.35f },   { "br_board", 1.2f },  { "br_press", 1.3f }, { "br_mooring", 1.2f },
    };
    float k = 1.2f;
    for ( const auto &[what, by] : Larger )
        if ( name == what ) k = by;
    (void)v;   // (one of each: no variants)
    grow( from, k );
    return true;
}

}   // namespace spaceopera

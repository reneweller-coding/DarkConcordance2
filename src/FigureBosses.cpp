/**
 * @file FigureBosses.cpp
 * @brief The bosses' own frames: each built whole out of gear (no boarder's plates, no body), after its name, its place
 *        and what it does. Heights are those of a man of 1.8 m; the figure's own scale makes them giants.
 * @author Rene Weller
 */
#include "FigureKinds.h"

#include <raymath.h>

#include <cmath>

namespace spaceopera
{

namespace
{

using V = Vector3;

const Color Steel = { 120, 126, 134, 255 };
const Color Soot = { 34, 34, 38, 255 };
const Color Skin = { 188, 140, 112, 255 };
const Color Rope = { 170, 144, 98, 255 };

/** @brief A closed ring of tube. */
std::vector<V> hoop( V middle, V a, V b, int n = 24 )
{
    std::vector<V> p;
    for ( int i = 0; i <= n; ++i )
    {
        const float t = 2.0f * PI * i / n;
        p.push_back( Vector3Add( middle, Vector3Add( Vector3Scale( a, cosf( t ) ), Vector3Scale( b, sinf( t ) ) ) ) );
    }
    return p;
}

/** @brief A frame's colours and lamps. */
struct Paint
{
    Color   m_plate;   ///< its plates
    Color   m_trim;    ///< stripes, second plates
    Vector4 m_light;   ///< what glows
};

/** @brief The legs and arms: struts of a given girth with a joint at each end, feet with soles. */
void limbs( GearKit &kit, const Paint &p, float leg, float arm, bool leftArm = true )
{
    for ( int side = 0; side < 2; ++side )
    {
        const BoneE thigh = side ? BoneE::THIGH_R : BoneE::THIGH_L, shin = side ? BoneE::SHIN_R : BoneE::SHIN_L;
        const BoneE foot = side ? BoneE::FOOT_R : BoneE::FOOT_L;
        kit.box( thigh, GearE::CLOTH, p.m_plate, { 0.0f, -0.2f, 0.0f }, { leg, 0.17f, leg * 1.05f }, leg * 0.45f );
        kit.turned( thigh, GearE::DARK, WHITE, { -leg - 0.01f, 0.0f, 0.0f }, { 0.0f, 0.0f, -PI * 0.5f },
                    { { 0.0f, 0.0f }, { leg * 0.9f, 0.0f }, { leg * 0.9f, leg * 2.1f }, { 0.0f, leg * 2.1f } }, 14 );
        kit.box( shin, GearE::CLOTH, p.m_plate, { 0.0f, -0.21f, 0.01f }, { leg * 1.1f, 0.17f, leg * 1.15f },
                 leg * 0.4f );
        kit.box( shin, GearE::CLOTH, p.m_trim, { 0.0f, -0.02f, leg * 1.05f }, { leg * 0.8f, 0.065f, 0.028f }, 0.02f );
        kit.tube( shin, GearE::METAL, WHITE, { { 0.0f, -0.05f, -leg * 1.3f }, { 0.0f, -0.33f, -leg * 0.8f } }, 0.022f );
        kit.box( foot, GearE::DARK, WHITE, { 0.0f, -0.035f, 0.05f }, { leg * 1.15f, 0.045f, 0.17f }, 0.02f );
        if ( !side && !leftArm ) continue;
        const BoneE up = side ? BoneE::UPPER_R : BoneE::UPPER_L, fore = side ? BoneE::FORE_R : BoneE::FORE_L;
        kit.box( up, GearE::DARK, WHITE, { 0.0f, -0.02f, 0.0f }, { arm * 1.1f, arm * 1.1f, arm * 1.1f }, arm * 0.8f );
        kit.box( up, GearE::CLOTH, p.m_plate, { 0.0f, -0.17f, 0.0f }, { arm, 0.13f, arm }, arm * 0.5f );
        kit.box( fore, GearE::CLOTH, p.m_plate, { 0.0f, -0.15f, 0.0f }, { arm * 1.15f, 0.13f, arm * 1.15f },
                 arm * 0.45f );
        kit.box( fore, GearE::DARK, WHITE, { 0.0f, -0.31f, 0.0f }, { arm * 0.9f, 0.05f, arm * 0.9f }, 0.02f );
    }
    kit.box( BoneE::PELVIS, GearE::DARK, WHITE, { 0.0f, 0.0f, 0.0f }, { 0.15f, 0.09f, 0.11f }, 0.04f );
}

/** @brief The pilot's head in the frame: a bare face, a cap of hair. */
void pilot( GearKit &kit, V at, Color hair )
{
    kit.box( BoneE::HEAD, GearE::CLOTH, Skin, at, { 0.082f, 0.105f, 0.09f }, 0.07f );
    kit.box( BoneE::HEAD, GearE::CLOTH, hair, { at.x, at.y + 0.075f, at.z - 0.015f }, { 0.09f, 0.05f, 0.095f },
             0.045f );
    kit.box( BoneE::HEAD, GearE::DARK, WHITE, { at.x, at.y + 0.015f, at.z + 0.085f }, { 0.055f, 0.012f, 0.008f },
             0.005f );
}

/** @brief A heavy haft along the weapon's axis. */
void haft( GearKit &kit, float to, float r )
{
    kit.tube( BoneE::WEAPON, GearE::DARK, WHITE, { { 0.0f, 0.0f, -0.14f }, { 0.0f, 0.0f, to } }, r, 10 );
}

/** @brief A drum about the weapon's axis (profile: radius, place along it). */
void along( GearKit &kit, GearE what, Color c, V at, std::vector<Vector2> profile, int sides = 16 )
{
    kit.turned( BoneE::WEAPON, what, c, at, { PI * 0.5f, 0.0f, 0.0f }, std::move( profile ), sides );
}

// --------------------------------------------------------------------------------------------------------- the frames

/** @brief The Dyke Breaker: squat, a roll cage round a sunk head, charges on its back, a pile driver. */
void dyke( GearKit &kit )
{
    const Paint p = { { 52, 46, 40, 255 }, { 34, 150, 140, 255 }, { 0.5f, 3.6f, 3.2f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.13f, 0.11f );
    kit.box( s, GearE::CLOTH, p.m_plate, { 0.0f, 0.3f, 0.0f }, { 0.33f, 0.25f, 0.24f }, 0.09f );
    kit.box( s, GearE::CLOTH, p.m_trim, { 0.0f, 0.2f, 0.235f }, { 0.25f, 0.06f, 0.02f }, 0.015f );
    pilot( kit, { 0.0f, 0.04f, 0.1f }, { 60, 40, 28, 255 } );
    for ( float z : { -0.12f, 0.06f, 0.2f } )
        kit.tube( s, GearE::RUST, WHITE,
                  { { -0.3f, 0.45f, z }, { -0.18f, 0.83f, z }, { 0.18f, 0.83f, z }, { 0.3f, 0.45f, z } }, 0.032f, 8 );
    for ( float x : { -0.4f, 0.4f } )
        kit.box( s, GearE::RUST, WHITE, { x, 0.53f, 0.0f }, { 0.16f, 0.11f, 0.2f }, 0.05f, { 0, 0, -x * 0.7f } );
    // The charges: a rack of five, their fuses red.
    for ( int i = 0; i < 5; ++i )
    {
        const float x = -0.28f + i * 0.14f, h = 0.78f + 0.08f * ( 2 - std::abs( i - 2 ) );
        kit.tube( s, GearE::CLOTH, { 150, 46, 30, 255 }, { { x, 0.15f, -0.34f }, { x, h, -0.38f } }, 0.06f, 10 );
        kit.lamp( s, { 5.0f, 0.6f, 0.2f, 0.0f }, { x, h + 0.045f, -0.38f }, { 0.032f, 0.032f, 0.032f } );
    }
    kit.lamp( s, p.m_light, { 0.0f, 0.4f, 0.245f }, { 0.13f, 0.022f, 0.008f } );
    // The pile driver.
    haft( kit, 0.3f, 0.055f );
    along( kit, GearE::RUST, WHITE, { 0, 0, 0.24f }, { { 0, 0 }, { 0.14f, 0 }, { 0.14f, 0.38f }, { 0, 0.38f } } );
    along( kit, GearE::METAL, WHITE, { 0, 0, 0.62f }, { { 0, 0 }, { 0.07f, 0 }, { 0.07f, 0.2f }, { 0, 0.2f } } );
    kit.box( BoneE::WEAPON, GearE::DARK, WHITE, { 0, 0, 0.9f }, { 0.17f, 0.17f, 0.09f }, 0.03f );
    for ( float z : { 0.34f, 0.52f } ) kit.lamp( BoneE::WEAPON, p.m_light, { 0, 0.145f, z }, { 0.04f, 0.012f, 0.03f } );
}

/** @brief Jens Brock's shutdown exoskeleton: white struts round a bare-headed man, a great fork over him, a maul. */
void jens( GearKit &kit )
{
    const Paint p = { { 222, 226, 232, 255 }, { 70, 90, 130, 255 }, { 0.6f, 2.0f, 5.0f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.07f, 0.065f );
    kit.box( s, GearE::CLOTH, { 62, 56, 52, 255 }, { 0.0f, 0.28f, 0.0f }, { 0.17f, 0.24f, 0.12f }, 0.09f );
    pilot( kit, { 0.0f, 0.12f, 0.02f }, { 110, 72, 40, 255 } );
    // The ribs: open hoops round him, the spine's pack.
    for ( int i = 0; i < 3; ++i )
        kit.tube( s, GearE::CLOTH, p.m_plate,
                  { { 0.0f, 0.1f + i * 0.16f, -0.2f },
                    { 0.25f, 0.14f + i * 0.16f, -0.06f },
                    { 0.23f, 0.12f + i * 0.14f, 0.15f },
                    { 0.07f, 0.1f + i * 0.13f, 0.18f } },
                  0.028f, 7 );
    for ( int i = 0; i < 3; ++i )
        kit.tube( s, GearE::CLOTH, p.m_plate,
                  { { 0.0f, 0.1f + i * 0.16f, -0.2f },
                    { -0.25f, 0.14f + i * 0.16f, -0.06f },
                    { -0.23f, 0.12f + i * 0.14f, 0.15f },
                    { -0.07f, 0.1f + i * 0.13f, 0.18f } },
                  0.028f, 7 );
    kit.box( s, GearE::CLOTH, p.m_plate, { 0.0f, 0.3f, -0.24f }, { 0.12f, 0.27f, 0.07f }, 0.035f );
    // The fork: two tines far above the head, the shutdown's rings between.
    for ( float x : { -1.0f, 1.0f } )
        kit.tube( s, GearE::CLOTH, p.m_plate,
                  { { x * 0.08f, 0.5f, -0.27f }, { x * 0.36f, 0.75f, -0.27f }, { x * 0.34f, 1.35f, -0.24f } }, 0.045f,
                  8 );
    for ( int i = 0; i < 3; ++i )
    {
        const float y = 0.88f + i * 0.17f;
        kit.tube( s, GearE::METAL, WHITE, { { -0.34f, y, -0.25f }, { 0.34f, y, -0.25f } }, 0.014f, 6 );
        kit.lamp( s, p.m_light, { 0.0f, y, -0.25f }, { 0.11f - i * 0.02f, 0.026f, 0.026f } );
    }
    for ( float x : { -0.34f, 0.34f } ) kit.lamp( s, p.m_light, { x, 1.39f, -0.24f }, { 0.05f, 0.05f, 0.05f } );
    for ( float x : { -0.32f, 0.32f } )
        kit.box( s, GearE::CLOTH, p.m_plate, { x, 0.5f, 0.0f }, { 0.1f, 0.05f, 0.13f }, 0.04f, { 0, 0, -x * 0.8f } );
    // The maul: a long haft, a drum of a head with rings of light.
    haft( kit, 0.82f, 0.032f );
    kit.turned( BoneE::WEAPON, GearE::CLOTH, p.m_plate, { -0.2f, 0.0f, 0.86f }, { 0.0f, 0.0f, -PI * 0.5f },
                { { 0, 0 }, { 0.1f, 0 }, { 0.13f, 0.06f }, { 0.13f, 0.34f }, { 0.1f, 0.4f }, { 0, 0.4f } }, 16 );
    for ( float x : { -0.11f, 0.11f } )
        kit.tube( BoneE::WEAPON, GearE::GLOW, WHITE, hoop( { x, 0, 0.86f }, { 0, 0.14f, 0 }, { 0, 0, 0.14f }, 16 ),
                  0.006f, 4 );
}

/** @brief Inspector Oltmanns: a lacquered cabinet with a great seal-ring behind the head, an emitter dish. */
void oltmanns( GearKit &kit, bool heavy )
{
    const Paint p = { { 96, 100, 106, 255 }, { 36, 138, 128, 255 }, { 4.4f, 3.0f, 0.8f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.105f, 0.09f );
    kit.box( s, GearE::CLOTH, p.m_plate, { 0.0f, 0.3f, -0.01f }, { 0.27f, 0.28f, 0.18f }, 0.025f );
    kit.box( s, GearE::BRASS, WHITE, { 0.0f, 0.58f, -0.01f }, { 0.29f, 0.025f, 0.2f }, 0.012f );
    kit.drape( p.m_trim, { { 1.05f, 0.24f, 0.2f }, { 0.75f, 0.28f, 0.24f }, { 0.36f, 0.33f, 0.29f } }, -0.75f, 0.75f );
    kit.drape( p.m_trim, { { 1.05f, 0.24f, 0.2f }, { 0.75f, 0.28f, 0.24f }, { 0.36f, 0.33f, 0.29f } }, PI - 0.9f,
               PI + 0.9f );
    kit.turned( s, GearE::BRASS, WHITE, { 0.0f, 0.3f, 0.165f }, { PI * 0.5f, 0, 0 },
                { { 0, 0 }, { 0.11f, 0 }, { 0.095f, 0.03f }, { 0, 0.04f } }, 20 );
    pilot( kit, { 0.0f, 0.13f, 0.01f }, { 150, 146, 140, 255 } );
    kit.box( BoneE::HEAD, GearE::CLOTH, p.m_trim, { 0.0f, 0.27f, -0.005f }, { 0.11f, 0.075f, 0.12f }, 0.025f );
    kit.lamp( BoneE::HEAD, p.m_light, { 0.0f, 0.28f, 0.118f }, { 0.03f, 0.03f, 0.008f } );
    // The ring behind the head (the heavy device: three, one in the other, and dishes on the shoulders).
    const int rings = heavy ? 3 : 1;
    for ( int i = 0; i < rings; ++i )
    {
        const float r = heavy ? 0.68f - i * 0.14f : 0.42f;
        kit.tube( s, GearE::BRASS, WHITE, hoop( { 0.0f, 0.78f, -0.26f - i * 0.04f }, { r, 0, 0 }, { 0, r, 0 }, 32 ),
                  0.033f, 8 );
        for ( int k = 0; k < 8; ++k )
        {
            const float a = k * PI * 0.25f + i * 0.4f;
            kit.lamp( s, i == 1 ? Vector4{ 0.6f, 2.0f, 5.0f, 0.0f } : p.m_light,
                      { cosf( a ) * r, 0.78f + sinf( a ) * r, -0.23f - i * 0.04f }, { 0.03f, 0.03f, 0.014f } );
        }
    }
    kit.tube( s, GearE::METAL, WHITE, { { 0, 0.4f, -0.22f }, { 0, 0.78f, -0.3f } }, 0.05f );
    for ( float x : { -0.36f, 0.36f } )
    {
        kit.box( s, GearE::CLOTH, p.m_plate, { x, 0.52f, 0.0f }, { 0.11f, 0.09f, 0.14f }, 0.02f );
        if ( !heavy ) continue;
        kit.turned( s, GearE::METAL, WHITE, { x * 1.25f, 0.66f, 0.0f }, { -0.5f, 0, -x * 1.3f },
                    { { 0.02f, 0 }, { 0.1f, 0.03f }, { 0.19f, 0.09f }, { 0.17f, 0.095f }, { 0, 0.04f } }, 18 );
        kit.lamp( s, { 0.6f, 2.0f, 5.0f, 0.0f }, { x * 1.3f, 0.76f, 0.04f }, { 0.04f, 0.04f, 0.04f } );
    }
    // The emitter: a stock, a funnel of rings.
    kit.box( BoneE::WEAPON, GearE::DARK, WHITE, { 0, 0, 0.06f }, { 0.07f, 0.09f, 0.24f }, 0.02f );
    along( kit, GearE::BRASS, WHITE, { 0, 0.01f, 0.3f },
           { { 0.04f, 0 }, { 0.055f, 0.14f }, { 0.13f, 0.32f }, { 0.11f, 0.33f }, { 0.02f, 0.2f } }, 20 );
    kit.lamp( BoneE::WEAPON, p.m_light, { 0, 0.01f, 0.56f }, { 0.04f, 0.04f, 0.02f } );
}

/** @brief The harbour militia's walker: a wide low head like a militia cap with a searchlight bar, net cannon. */
void enforcer( GearKit &kit )
{
    const Paint p = { { 36, 52, 86, 255 }, { 220, 164, 36, 255 }, { 4.6f, 2.6f, 0.4f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.115f, 0.1f );
    kit.box( s, GearE::CLOTH, p.m_plate, { 0.0f, 0.26f, 0.0f }, { 0.28f, 0.23f, 0.21f }, 0.06f );
    for ( int i = -2; i <= 2; ++i )
        kit.box( s, GearE::CLOTH, p.m_trim, { i * 0.11f, 0.12f, 0.212f }, { 0.024f, 0.075f, 0.008f }, 0.004f,
                 { 0, 0, 0.6f } );
    // The head: no man, a flat wide turret with a peak, the searchlights in a row under it.
    kit.turned( s, GearE::CLOTH, p.m_plate, { 0.0f, 0.55f, 0.02f }, {},
                { { 0.14f, 0 }, { 0.16f, 0.08f }, { 0.42f, 0.14f }, { 0.4f, 0.2f }, { 0.2f, 0.26f }, { 0, 0.27f } },
                28 );
    kit.box( s, GearE::DARK, WHITE, { 0.0f, 0.62f, 0.3f }, { 0.25f, 0.03f, 0.12f }, 0.02f, { 0.2f, 0, 0 } );
    for ( int i = -2; i <= 2; ++i )
        kit.lamp( s, { 5.0f, 4.6f, 3.4f, 0.0f }, { i * 0.09f, 0.575f, 0.26f }, { 0.032f, 0.032f, 0.025f } );
    kit.lamp( s, p.m_light, { 0.0f, 0.84f, 0.02f }, { 0.07f, 0.035f, 0.07f } );
    // The net drum lying across the back.
    kit.turned( s, GearE::CLOTH, { 96, 92, 78, 255 }, { -0.4f, 0.34f, -0.34f }, { 0, 0, -PI * 0.5f },
                { { 0, 0 }, { 0.2f, 0 }, { 0.2f, 0.8f }, { 0, 0.8f } }, 18 );
    for ( int i = 0; i < 5; ++i )
        kit.tube( s, GearE::CLOTH, Rope,
                  hoop( { -0.34f + i * 0.17f, 0.34f, -0.34f }, { 0, 0.215f, 0 }, { 0, 0, 0.215f } ), 0.018f, 5 );
    for ( float x : { -0.38f, 0.38f } )
        kit.box( s, GearE::CLOTH, p.m_trim, { x, 0.48f, 0.0f }, { 0.1f, 0.08f, 0.17f }, 0.03f );
    // The net cannon: a fat barrel with a bell mouth.
    kit.box( BoneE::WEAPON, GearE::DARK, WHITE, { 0, 0, 0.02f }, { 0.09f, 0.11f, 0.2f }, 0.03f );
    along( kit, GearE::METAL, WHITE, { 0, 0, 0.18f },
           { { 0.09f, 0 }, { 0.09f, 0.3f }, { 0.15f, 0.44f }, { 0.12f, 0.45f }, { 0.02f, 0.36f } } );
    for ( int i = 0; i < 6; ++i )
    {
        const float a = i * PI / 3.0f;
        kit.box( BoneE::WEAPON, GearE::BRASS, WHITE, { cosf( a ) * 0.13f, sinf( a ) * 0.13f, 0.62f },
                 { 0.028f, 0.028f, 0.028f }, 0.012f );
    }
}

/** @brief Fenja Roloff's archive frame: tall and thin, the archive's spools rising from her back, a pick. */
void fenja( GearKit &kit )
{
    const Paint p = { { 150, 184, 214, 255 }, { 60, 80, 120, 255 }, { 2.4f, 3.6f, 5.0f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.062f, 0.055f );
    kit.box( s, GearE::CLOTH, p.m_plate, { 0.0f, 0.3f, 0.0f }, { 0.15f, 0.25f, 0.11f }, 0.08f );
    kit.drape( p.m_trim, { { 1.06f, 0.18f, 0.15f }, { 0.7f, 0.22f, 0.2f }, { 0.22f, 0.3f, 0.28f } }, 1.0f,
               2.0f * PI - 1.0f, 0.1f );
    pilot( kit, { 0.0f, 0.13f, 0.02f }, { 208, 200, 186, 255 } );
    kit.lamp( BoneE::HEAD, p.m_light, { 0.043f, 0.145f, 0.112f }, { 0.028f, 0.018f, 0.006f } );
    // Three columns of spools, the middle one highest.
    for ( int c = -1; c <= 1; ++c )
    {
        const float x = c * 0.26f, top = c == 0 ? 1.4f : 1.05f;
        kit.tube( s, GearE::METAL, WHITE, { { x * 0.4f, 0.25f, -0.2f }, { x, 0.55f, -0.34f }, { x, top, -0.34f } },
                  0.026f, 6 );
        for ( float y = 0.62f; y < top; y += 0.15f )
        {
            kit.turned(
                s, GearE::CLOTH, p.m_plate, { x, y, -0.34f }, {},
                { { 0, 0 }, { 0.115f, 0 }, { 0.115f, 0.028f }, { 0.06f, 0.04f }, { 0.06f, 0.085f }, { 0, 0.085f } },
                16 );
            kit.lamp( s, p.m_light, { x, y + 0.062f, -0.34f }, { 0.05f, 0.012f, 0.05f } );
        }
    }
    // Frost standing off the shoulders.
    for ( float side : { -1.0f, 1.0f } )
        for ( int i = 0; i < 3; ++i )
            kit.turned( s, GearE::CLOTH, { 216, 238, 255, 255 },
                        { side * ( 0.22f + i * 0.07f ), 0.48f, 0.04f - i * 0.05f },
                        { 0.2f * ( i - 1 ), 0, -side * ( 0.45f + i * 0.3f ) },
                        { { 0.055f, 0 }, { 0.022f, 0.14f }, { 0.0f, 0.32f - i * 0.05f } }, 5 );
    // The pick: a long curved beak and a spike behind.
    haft( kit, 0.82f, 0.028f );
    kit.tube( BoneE::WEAPON, GearE::CLOTH, { 216, 238, 255, 255 },
              { { 0, 0.14f, 0.82f }, { 0, 0.0f, 0.9f }, { 0, -0.2f, 0.84f }, { 0, -0.36f, 0.68f } }, 0.036f, 6 );
    kit.tube( BoneE::WEAPON, GearE::METAL, WHITE, { { 0, 0.1f, 0.83f }, { 0, 0.3f, 0.8f } }, 0.026f, 6 );
    kit.lamp( BoneE::WEAPON, p.m_light, { 0, 0, 0.84f }, { 0.045f, 0.045f, 0.045f } );
}

/** @brief The Unconditionals' inspection squad: a dock loader, hull plates, a searchlight, drone guns on its back. */
void squad( GearKit &kit )
{
    const Paint p = { { 112, 66, 40, 255 }, { 190, 48, 32, 255 }, { 4.8f, 0.7f, 0.2f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.11f, 0.1f );
    kit.box( s, GearE::RUST, WHITE, { 0.0f, 0.24f, -0.02f }, { 0.25f, 0.21f, 0.17f }, 0.02f );
    kit.box( s, GearE::METAL, WHITE, { -0.07f, 0.3f, 0.17f }, { 0.16f, 0.19f, 0.018f }, 0.006f, { 0, 0, 0.12f } );
    kit.box( s, GearE::CLOTH, p.m_trim, { 0.1f, 0.17f, 0.19f }, { 0.11f, 0.14f, 0.012f }, 0.004f, { 0, 0, -0.2f } );
    pilot( kit, { 0.0f, 0.13f, 0.03f }, { 40, 30, 24, 255 } );
    kit.box( BoneE::HEAD, GearE::CLOTH, p.m_trim, { 0.0f, 0.2f, 0.015f }, { 0.095f, 0.03f, 0.1f }, 0.025f );
    // The loader's high square shoulders: a gantry over the pilot's head.
    for ( float x : { -0.42f, 0.42f } )
    {
        kit.box( s, GearE::CLOTH, p.m_plate, { x, 0.6f, -0.02f }, { 0.12f, 0.2f, 0.16f }, 0.025f );
        kit.box( s, GearE::DARK, WHITE, { x, 0.82f, -0.02f }, { 0.13f, 0.025f, 0.17f }, 0.01f );
    }
    kit.tube( s, GearE::RUST, WHITE, { { -0.42f, 0.8f, -0.12f }, { 0.42f, 0.8f, -0.12f } }, 0.045f, 8 );
    // One searchlight on the right shoulder.
    kit.turned( s, GearE::DARK, WHITE, { -0.42f, 0.98f, -0.08f }, { PI * 0.5f, 0, 0 },
                { { 0, 0 }, { 0.1f, 0.02f }, { 0.16f, 0.2f }, { 0.14f, 0.21f }, { 0, 0.18f } }, 18 );
    kit.lamp( s, { 5.0f, 4.8f, 3.8f, 0.0f }, { -0.42f, 0.98f, 0.12f }, { 0.09f, 0.09f, 0.012f } );
    // Four barrels aimed at the sky (for the rescue drones).
    for ( float x : { 0.12f, 0.24f } )
        for ( float z : { -0.3f, -0.4f } )
        {
            kit.tube( s, GearE::METAL, WHITE, { { x, 0.3f, z }, { x + 0.22f, 1.35f, z - 0.12f } }, 0.042f, 8 );
            kit.lamp( s, p.m_light, { x + 0.222f, 1.36f, z - 0.121f }, { 0.022f, 0.012f, 0.022f } );
        }
    kit.box( s, GearE::DARK, WHITE, { 0.18f, 0.35f, -0.33f }, { 0.15f, 0.2f, 0.12f }, 0.02f );
    // A wrench as long as a man.
    haft( kit, 0.78f, 0.04f );
    for ( float y : { -0.13f, 0.13f } )
        kit.box( BoneE::WEAPON, GearE::METAL, WHITE, { 0, y, 0.92f }, { 0.05f, 0.05f, 0.15f }, 0.02f );
    kit.box( BoneE::WEAPON, GearE::METAL, WHITE, { 0, 0, 0.78f }, { 0.055f, 0.17f, 0.06f }, 0.02f );
}

/** @brief The Looter King: one giant grab for an arm, a crown of torn hull over his head, his hoard on his back. */
void king( GearKit &kit )
{
    const Paint p = { { 168, 124, 48, 255 }, { 62, 108, 118, 255 }, { 4.6f, 2.8f, 0.4f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.1f, 0.085f, false );
    kit.box( s, GearE::RUST, WHITE, { 0.0f, 0.28f, 0.0f }, { 0.24f, 0.25f, 0.16f }, 0.05f );
    kit.box( s, GearE::CLOTH, p.m_trim, { 0.06f, 0.33f, 0.155f }, { 0.13f, 0.13f, 0.02f }, 0.01f, { 0, 0, 0.3f } );
    pilot( kit, { 0.0f, 0.13f, 0.02f }, { 160, 160, 156, 255 } );
    // The crown: jagged plates standing round behind his head.
    for ( int i = -3; i <= 3; ++i )
    {
        const float h = 0.36f - 0.06f * std::abs( i ) + ( i % 2 ? 0.1f : 0.0f );
        kit.turned( s, GearE::BRASS, WHITE, { i * 0.11f, 0.72f - 0.022f * i * i, -0.2f }, { -0.1f, 0, -i * 0.17f },
                    { { 0.07f, 0 }, { 0.05f, h * 0.5f }, { 0.0f, h } }, 4 );
    }
    kit.tube( s, GearE::BRASS, WHITE,
              { { -0.36f, 0.52f, -0.2f }, { -0.18f, 0.72f, -0.2f }, { 0.18f, 0.72f, -0.2f }, { 0.36f, 0.52f, -0.2f } },
              0.045f, 8 );
    // The hoard: sacks, a porthole, a coil of pipe.
    kit.on( s, GearE::CLOTH, { 158, 142, 112, 255 } )
        .blob( place( { 0.12f, 0.3f, -0.4f } ), { 0.3f, 0.33f, 0.2f }, 0.25f, 5u, 9 );
    kit.on( s, GearE::CLOTH, { 120, 96, 72, 255 } )
        .blob( place( { -0.24f, 0.14f, -0.34f } ), { 0.19f, 0.22f, 0.16f }, 0.3f, 9u, 8 );
    kit.tube( s, GearE::BRASS, WHITE, hoop( { -0.2f, 0.56f, -0.36f }, { 0.15f, 0, 0 }, { 0, 0.15f, 0.04f } ), 0.035f,
              8 );
    kit.lamp( s, p.m_light, { -0.2f, 0.56f, -0.36f }, { 0.07f, 0.07f, 0.02f } );
    // The left arm: a scrapyard grab, far thicker than the man.
    kit.box( BoneE::UPPER_L, GearE::RUST, WHITE, { 0.04f, -0.08f, 0.0f }, { 0.18f, 0.16f, 0.18f }, 0.07f );
    kit.box( BoneE::FORE_L, GearE::CLOTH, p.m_plate, { 0.03f, -0.13f, 0.0f }, { 0.15f, 0.17f, 0.15f }, 0.05f );
    kit.box( BoneE::FORE_L, GearE::DARK, WHITE, { 0.03f, -0.32f, 0.0f }, { 0.17f, 0.05f, 0.17f }, 0.02f );
    for ( int i = 0; i < 3; ++i )
    {
        const float a = i * 2.0f * PI / 3.0f + 0.5f, x = cosf( a ), z = sinf( a );
        kit.tube( BoneE::FORE_L, GearE::METAL, WHITE,
                  { { 0.03f + x * 0.12f, -0.33f, z * 0.12f },
                    { 0.03f + x * 0.3f, -0.48f, z * 0.3f },
                    { 0.03f + x * 0.22f, -0.66f, z * 0.22f },
                    { 0.03f + x * 0.08f, -0.7f, z * 0.08f } },
                  0.045f, 7 );
    }
    kit.lamp( BoneE::FORE_L, p.m_light, { 0.03f, -0.1f, 0.155f }, { 0.05f, 0.08f, 0.008f } );
    // His gun: a rivet cannon of three pipes.
    kit.box( BoneE::WEAPON, GearE::RUST, WHITE, { 0, 0, 0.05f }, { 0.08f, 0.1f, 0.22f }, 0.03f );
    for ( int i = 0; i < 3; ++i )
    {
        const float a = i * 2.0f * PI / 3.0f + PI * 0.5f;
        kit.tube(
            BoneE::WEAPON, GearE::METAL, WHITE,
            { { cosf( a ) * 0.045f, sinf( a ) * 0.045f, 0.25f }, { cosf( a ) * 0.045f, sinf( a ) * 0.045f, 0.66f } },
            0.03f, 8 );
    }
}

/** @brief The Collegium's clearing party: a tall white shroud, an incinerator's tanks, a burner for the files. */
void cleaner( GearKit &kit )
{
    const Paint p = { { 214, 218, 224, 255 }, { 110, 118, 132, 255 }, { 3.2f, 3.6f, 4.4f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.085f, 0.075f );
    kit.box( s, GearE::CLOTH, p.m_plate, { 0.0f, 0.3f, 0.0f }, { 0.2f, 0.27f, 0.14f }, 0.09f );
    kit.drape( p.m_plate, { { 1.5f, 0.22f, 0.17f },
                            { 1.3f, 0.29f, 0.22f },
                            { 0.95f, 0.27f, 0.23f },
                            { 0.55f, 0.33f, 0.3f },
                            { 0.25f, 0.38f, 0.34f } } );
    // A tall blank cowl with one upright light.
    kit.turned( BoneE::HEAD, GearE::CLOTH, p.m_plate, { 0, -0.03f, 0.0f }, {},
                { { 0.13f, 0 }, { 0.16f, 0.14f }, { 0.13f, 0.34f }, { 0.06f, 0.5f }, { 0, 0.54f } }, 22,
                { 1.0f, 1.1f } );
    kit.lamp( BoneE::HEAD, p.m_light, { 0.0f, 0.2f, 0.176f }, { 0.016f, 0.17f, 0.012f } );
    // Two tanks higher than the shoulders, the pilot flame between.
    for ( float x : { -0.24f, 0.24f } )
    {
        kit.turned(
            s, GearE::METAL, WHITE, { x, 0.12f, -0.34f }, {},
            { { 0, 0 }, { 0.11f, 0.03f }, { 0.125f, 0.12f }, { 0.125f, 0.68f }, { 0.08f, 0.76f }, { 0, 0.78f } }, 18 );
        kit.tube( s, GearE::CLOTH, { 214, 96, 40, 255 },
                  hoop( { x, 0.62f, -0.34f }, { 0.132f, 0, 0 }, { 0, 0, 0.132f } ), 0.02f, 6 );
    }
    kit.tube( s, GearE::DARK, WHITE, { { 0, 0.45f, -0.34f }, { 0, 1.0f, -0.36f } }, 0.035f );
    kit.lamp( s, { 5.0f, 2.0f, 0.3f, 0.0f }, { 0, 1.05f, -0.36f }, { 0.05f, 0.07f, 0.05f } );
    // The burner.
    kit.box( BoneE::WEAPON, GearE::CLOTH, p.m_plate, { 0, 0, 0.04f }, { 0.07f, 0.08f, 0.2f }, 0.035f );
    along( kit, GearE::METAL, WHITE, { 0, 0, 0.22f },
           { { 0.035f, 0 }, { 0.035f, 0.3f }, { 0.08f, 0.42f }, { 0.06f, 0.43f }, { 0, 0.36f } } );
    kit.lamp( BoneE::WEAPON, { 5.0f, 2.0f, 0.3f, 0.0f }, { 0, -0.085f, 0.6f }, { 0.022f, 0.022f, 0.04f } );
}

/** @brief "Kein Grund Zur Sorge": a smooth friendly egg with a smiling screen, a halo of little wake-up pods. */
void noworry( GearKit &kit )
{
    const Paint p = { { 226, 230, 232, 255 }, { 80, 190, 196, 255 }, { 0.8f, 4.2f, 4.4f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.06f, 0.055f );
    kit.turned( s, GearE::CLOTH, p.m_plate, { 0, -0.02f, 0 }, {},
                { { 0, 0 },
                  { 0.2f, 0.04f },
                  { 0.34f, 0.2f },
                  { 0.37f, 0.4f },
                  { 0.31f, 0.62f },
                  { 0.19f, 0.77f },
                  { 0, 0.83f } },
                28, { 1.0f, 0.86f } );
    kit.tube( s, GearE::CLOTH, p.m_trim, hoop( { 0, 0.16f, 0 }, { 0.32f, 0, 0 }, { 0, 0, 0.275f } ), 0.022f, 6 );
    // The face on its belly: a dark screen, two eyes, a smile.
    kit.box( s, GearE::DARK, WHITE, { 0, 0.46f, 0.29f }, { 0.2f, 0.16f, 0.04f }, 0.035f );
    for ( float x : { -0.08f, 0.08f } ) kit.lamp( s, p.m_light, { x, 0.52f, 0.336f }, { 0.028f, 0.038f, 0.006f } );
    for ( int i = -3; i <= 3; ++i )
        kit.lamp( s, p.m_light, { i * 0.038f, 0.405f + 0.007f * i * i, 0.336f }, { 0.022f, 0.012f, 0.006f } );
    // The halo of pods on their stalks.
    for ( int i = 0; i < 9; ++i )
    {
        const float a = -0.35f + i * ( PI + 0.7f ) / 8.0f;
        const V     at = { cosf( a ) * 0.66f, 0.52f + sinf( a ) * 0.66f, -0.3f };
        kit.tube( s, GearE::METAL, WHITE, { { cosf( a ) * 0.22f, 0.45f + sinf( a ) * 0.22f, -0.25f }, at }, 0.012f, 5 );
        kit.box( s, GearE::CLOTH, p.m_plate, at, { 0.065f, 0.085f, 0.05f }, 0.045f );
        kit.lamp( s, p.m_light, { at.x, at.y, at.z + 0.052f }, { 0.024f, 0.034f, 0.006f } );
    }
    // A polite pointer: a rod with a soft lamp.
    haft( kit, 0.5f, 0.022f );
    kit.box( BoneE::WEAPON, GearE::CLOTH, p.m_plate, { 0, 0, 0.56f }, { 0.08f, 0.08f, 0.09f }, 0.07f );
    kit.lamp( BoneE::WEAPON, p.m_light, { 0, 0, 0.65f }, { 0.035f, 0.035f, 0.01f } );
}

/** @brief The Unconditionals' flagship, walking: a prow for a chest, a bridge tower above, two drive bells behind. */
void flagship( GearKit &kit )
{
    const Paint p = { { 104, 100, 98, 255 }, { 168, 46, 34, 255 }, { 5.0f, 1.2f, 0.3f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.12f, 0.085f );
    kit.box( s, GearE::CLOTH, p.m_plate, { 0, 0.26f, -0.05f }, { 0.3f, 0.19f, 0.27f }, 0.03f );
    // The prow.
    for ( float x : { -1.0f, 1.0f } )
        kit.box( s, GearE::CLOTH, p.m_plate, { x * 0.15f, 0.26f, 0.29f }, { 0.04f, 0.19f, 0.22f }, 0.015f,
                 { 0, -x * 0.74f, 0 } );
    kit.box( s, GearE::CLOTH, p.m_trim, { 0, 0.26f, 0.45f }, { 0.025f, 0.21f, 0.03f }, 0.01f );
    kit.box( s, GearE::CLOTH, p.m_trim, { 0, 0.46f, 0.1f }, { 0.2f, 0.012f, 0.24f }, 0.006f );
    // The bridge tower: three decks of lit windows, a mast.
    for ( int i = 0; i < 3; ++i )
    {
        const float w = 0.2f - i * 0.045f, y = 0.54f + i * 0.17f;
        kit.box( s, GearE::CLOTH, p.m_plate, { 0, y, -0.14f }, { w, 0.075f, 0.11f }, 0.02f );
        for ( float x = -w + 0.04f; x <= w - 0.03f; x += 0.065f )
            kit.lamp( s, { 4.4f, 3.4f, 1.4f, 0.0f }, { x, y, -0.026f }, { 0.018f, 0.022f, 0.006f } );
    }
    kit.tube( s, GearE::METAL, WHITE, { { 0, 0.95f, -0.14f }, { 0, 1.35f, -0.14f } }, 0.016f, 6 );
    kit.tube( s, GearE::METAL, WHITE, { { -0.17f, 1.17f, -0.14f }, { 0.17f, 1.17f, -0.14f } }, 0.012f, 5 );
    kit.lamp( s, p.m_light, { 0, 1.38f, -0.14f }, { 0.03f, 0.03f, 0.03f } );
    // The drive bells.
    for ( float x : { -0.34f, 0.34f } )
    {
        kit.turned( s, GearE::DARK, WHITE, { x, 0.28f, -0.22f }, { -PI * 0.5f, 0, 0 },
                    { { 0.08f, 0 }, { 0.11f, 0.18f }, { 0.19f, 0.42f }, { 0.17f, 0.43f }, { 0, 0.3f } }, 20 );
        kit.lamp( s, p.m_light, { x, 0.28f, -0.59f }, { 0.08f, 0.08f, 0.015f } );
        kit.box( s, GearE::RUST, WHITE, { x * 1.15f, 0.47f, 0.02f }, { 0.09f, 0.06f, 0.2f }, 0.025f );
        kit.tube( s, GearE::METAL, WHITE, { { x * 1.15f, 0.55f, -0.02f }, { x * 1.15f, 0.55f, 0.42f } }, 0.035f, 8 );
    }
    // A ram.
    haft( kit, 0.55f, 0.055f );
    along( kit, GearE::RUST, WHITE, { 0, 0, 0.5f }, { { 0, 0 }, { 0.14f, 0 }, { 0.14f, 0.12f }, { 0, 0.5f } }, 6 );
}

/** @brief A lattice beam from a to b: two chords and their braces. */
void lattice( GearKit &kit, GearE what, Color c, V a, V b, V across, int fields )
{
    const V a2 = Vector3Add( a, across ), b2 = Vector3Add( b, across );
    kit.tube( BoneE::SPINE, what, c, { a, b }, 0.028f, 6 );
    kit.tube( BoneE::SPINE, what, c, { a2, b2 }, 0.028f, 6 );
    for ( int i = 0; i < fields; ++i )
    {
        const V lo = Vector3Lerp( a, b, (float)i / fields ), hi = Vector3Lerp( a2, b2, ( i + 1.0f ) / fields );
        kit.tube( BoneE::SPINE, what, c, { lo, hi }, 0.014f, 5 );
        kit.tube( BoneE::SPINE, what, c, { hi, Vector3Lerp( a, b, ( i + 1.0f ) / fields ) }, 0.014f, 5 );
    }
}

/** @brief Gantry crane number four: a yellow mast, a long jib over its head with the hook, a figure four in lights. */
void gantry( GearKit &kit )
{
    const Paint p = { { 214, 170, 30, 255 }, { 40, 40, 44, 255 }, { 5.0f, 3.2f, 0.4f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.085f, 0.07f );
    kit.box( s, GearE::CLOTH, p.m_plate, { 0, 0.28f, 0 }, { 0.26f, 0.22f, 0.18f }, 0.025f );
    kit.box( s, GearE::DARK, WHITE, { 0, 0.36f, 0.175f }, { 0.19f, 0.11f, 0.014f }, 0.008f );
    // The number.
    const Vector4 white = { 4.0f, 4.0f, 3.6f, 0.0f };
    kit.lamp( s, white, { 0.03f, 0.36f, 0.194f }, { 0.012f, 0.085f, 0.006f } );
    kit.lamp( s, white, { 0.0f, 0.335f, 0.194f }, { 0.062f, 0.011f, 0.006f } );
    kit.lamp( s, white, { -0.016f, 0.39f, 0.194f }, { 0.011f, 0.066f, 0.006f }, { 0, 0, -0.62f } );
    // The mast and the jib.
    lattice( kit, GearE::CLOTH, p.m_plate, { -0.08f, 0.45f, -0.24f }, { -0.08f, 1.45f, -0.24f }, { 0.16f, 0, 0 }, 5 );
    lattice( kit, GearE::CLOTH, p.m_plate, { -0.07f, 1.4f, -0.6f }, { -0.07f, 1.4f, 0.75f }, { 0.14f, 0, 0 }, 7 );
    kit.tube( s, GearE::METAL, WHITE, { { 0, 1.72f, -0.24f }, { 0, 1.45f, 0.72f } }, 0.012f, 5 );
    kit.tube( s, GearE::METAL, WHITE, { { 0, 1.72f, -0.24f }, { 0, 1.45f, -0.58f } }, 0.012f, 5 );
    kit.tube( s, GearE::CLOTH, p.m_plate, { { 0, 1.42f, -0.24f }, { 0, 1.74f, -0.24f } }, 0.03f, 6 );
    kit.box( s, GearE::DARK, WHITE, { 0, 1.33f, -0.58f }, { 0.17f, 0.1f, 0.13f }, 0.015f );
    kit.tube( s, GearE::DARK, WHITE, { { 0, 1.38f, 0.66f }, { 0, 0.98f, 0.66f } }, 0.012f, 5 );
    kit.tube( s, GearE::METAL, WHITE,
              { { 0, 0.98f, 0.66f }, { 0, 0.86f, 0.66f }, { 0, 0.82f, 0.73f }, { 0, 0.91f, 0.77f } }, 0.03f, 7 );
    kit.lamp( s, p.m_light, { 0, 1.78f, -0.24f }, { 0.05f, 0.04f, 0.05f } );
    kit.lamp( s, p.m_light, { 0, 1.33f, 0.76f }, { 0.04f, 0.03f, 0.04f } );
    // The operator's cab for a head.
    kit.box( BoneE::HEAD, GearE::CLOTH, p.m_plate, { 0, 0.11f, 0.03f }, { 0.13f, 0.11f, 0.12f }, 0.02f );
    kit.lamp( BoneE::HEAD, { 2.4f, 3.0f, 3.2f, 0.0f }, { 0, 0.125f, 0.155f }, { 0.1f, 0.05f, 0.006f } );
    // The spreader it strikes with.
    haft( kit, 0.6f, 0.035f );
    kit.box( BoneE::WEAPON, GearE::CLOTH, p.m_plate, { 0, 0, 0.72f }, { 0.3f, 0.05f, 0.09f }, 0.015f );
    for ( float x : { -0.27f, 0.27f } )
        kit.box( BoneE::WEAPON, GearE::DARK, WHITE, { x, 0, 0.86f }, { 0.03f, 0.045f, 0.07f }, 0.01f );
}

/** @brief The Long Grete, torn loose: the oldest crane, rust and lichen, a counterweight, torn cables, a wrecking ball. */
void grete( GearKit &kit )
{
    const Paint p = { { 96, 112, 78, 255 }, { 120, 66, 40, 255 }, { 4.6f, 2.4f, 0.5f, 0.0f } };
    const BoneE s = BoneE::SPINE;
    limbs( kit, p, 0.075f, 0.065f );
    kit.box( s, GearE::RUST, WHITE, { 0, 0.26f, 0 }, { 0.22f, 0.2f, 0.16f }, 0.02f );
    // The counterweight: stacked stones far out behind.
    for ( int i = 0; i < 3; ++i )
        kit.box( s, GearE::CLOTH, p.m_plate, { 0, 0.16f + i * 0.15f, -0.52f }, { 0.34f - i * 0.04f, 0.066f, 0.17f },
                 0.02f );
    kit.tube( s, GearE::RUST, WHITE, { { -0.2f, 0.3f, -0.1f }, { -0.2f, 0.3f, -0.5f } }, 0.035f );
    kit.tube( s, GearE::RUST, WHITE, { { 0.2f, 0.3f, -0.1f }, { 0.2f, 0.3f, -0.5f } }, 0.035f );
    // One long leaning jib, far to one side and high: her name.
    lattice( kit, GearE::RUST, WHITE, { -0.1f, 0.45f, -0.2f }, { 0.85f, 1.9f, -0.2f }, { 0.2f, -0.04f, 0 }, 9 );
    kit.tube( s, GearE::METAL, WHITE, { { 0.9f, 1.92f, -0.2f }, { 0, 0.62f, -0.55f } }, 0.011f, 5 );
    kit.tube( s, GearE::DARK, WHITE, { { 0.93f, 1.88f, -0.2f }, { 0.98f, 1.4f, -0.16f }, { 0.9f, 1.05f, -0.1f } },
              0.014f, 5 );
    kit.tube( s, GearE::DARK, WHITE, { { 0.55f, 1.4f, -0.2f }, { 0.62f, 0.95f, -0.12f }, { 0.55f, 0.75f, -0.14f } },
              0.012f, 5 );
    kit.lamp( s, p.m_light, { 0.95f, 2.0f, -0.2f }, { 0.07f, 0.09f, 0.07f } );
    // An old lantern for a head.
    kit.box( BoneE::HEAD, GearE::BRASS, WHITE, { 0, 0.02f, 0.03f }, { 0.11f, 0.025f, 0.11f }, 0.01f );
    kit.lamp( BoneE::HEAD, p.m_light, { 0, 0.12f, 0.03f }, { 0.07f, 0.08f, 0.07f } );
    for ( float x : { -0.085f, 0.085f } )
        for ( float z : { -0.055f, 0.115f } )
            kit.tube( BoneE::HEAD, GearE::BRASS, WHITE, { { x, 0.02f, z }, { x, 0.22f, z } }, 0.012f, 5 );
    kit.turned( BoneE::HEAD, GearE::BRASS, WHITE, { 0, 0.215f, 0.03f }, {},
                { { 0.14f, 0 }, { 0.05f, 0.08f }, { 0, 0.11f } }, 4 );
    // The wrecking ball on its chain.
    haft( kit, 0.4f, 0.035f );
    for ( int i = 0; i < 5; ++i )
        kit.tube( BoneE::WEAPON, GearE::METAL, WHITE,
                  hoop( { 0, 0, 0.44f + i * 0.08f }, { 0, 0, 0.052f },
                        { i % 2 ? 0.038f : 0.0f, i % 2 ? 0.0f : 0.038f, 0 }, 8 ),
                  0.013f, 5 );
    kit.box( BoneE::WEAPON, GearE::DARK, WHITE, { 0, 0, 0.98f }, { 0.16f, 0.16f, 0.16f }, 0.14f );
}

}   // namespace

bool bossRecipe( const FigureAsk &ask, GearKit &kit, FigureRecipe &out )
{
    if ( ask.m_faction != "boss" ) return false;
    static const std::pair<const char *, void ( * )( GearKit & )> frames[] = {
        { "l6.boss", dyke },
        { "l11.boss", jens },
        { "l9.boss", []( GearKit &k ) { oltmanns( k, false ); } },
        { "l19.boss", []( GearKit &k ) { oltmanns( k, true ); } },
        { "l3.boss", enforcer },
        { "l5.boss", fenja },
        { "l13.boss", squad },
        { "l17.boss", king },
        { "l14.boss", cleaner },
        { "l20.boss", noworry },
        { "l17c.boss", flagship },
        { "l2.boss", gantry },
        { "tale.hedda.boss", grete }
    };
    for ( const auto &[name, build] : frames )
        if ( ask.m_kind == name )
        {
            build( kit );
            out.m_gear.m_plates = false;
            out.m_gear.m_weapon = false;
            out.m_gear.m_shield = false;
            out.m_body.clear();
            return true;
        }
    return false;
}

std::vector<FigureSheet> bossSheets()
{
    return { { "boss", { "l6.boss", "l11.boss", "l9.boss", "l19.boss" } },
             { "boss", { "l3.boss", "l5.boss", "l13.boss", "l17.boss" } },
             { "boss", { "l14.boss", "l20.boss", "l17c.boss" } },
             { "boss", { "l2.boss", "tale.hedda.boss" } } };
}

}   // namespace spaceopera

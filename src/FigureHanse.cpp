/**
 * @file FigureHanse.cpp
 * @brief The looks of part 2's people: what each faction wears (the dockers who fight as the Unconditionals, the
 *        militia's long rubber coats, the wreckers' patched suits, the Collegium's white observers, the inspectorate,
 *        the harvest company's oilskins, the founders' guard), and what each kind carries over it.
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

const Vector4 Amber = { 4.4f, 2.4f, 0.5f, 0.0f };   ///< a lantern
const Vector4 Cold = { 3.2f, 3.6f, 4.2f, 0.0f };    ///< the Collegium's white
const Vector4 Blue = { 0.5f, 1.8f, 5.0f, 0.0f };    ///< the shutdown's blue
const Vector4 Red = { 4.6f, 0.5f, 0.2f, 0.0f };     ///< a warning
const Vector4 Green = { 0.6f, 4.0f, 2.4f, 0.0f };   ///< the founders' green
const Vector4 Fire = { 5.0f, 1.6f, 0.2f, 0.0f };    ///< a burning rag

const Color Strap = { 34, 30, 28, 255 };
const Color Leather = { 112, 74, 44, 255 };
const Color Rope = { 178, 150, 100, 255 };
const Color Canvas = { 158, 142, 112, 255 };

/** @brief A faction's cloth and lights. */
struct Style
{
    Color   m_main;     ///< the coats, hoods and cloth
    Color   m_second;   ///< caps, sashes, scarves
    Color   m_accent;   ///< armbands, stripes
    Vector4 m_light;    ///< what glows on them
};

/** @brief A closed ring of tube: a coil, a loop of rope, a wheel. */
std::vector<V> loop( V middle, V a, V b, int n = 18 )
{
    std::vector<V> p;
    for ( int i = 0; i <= n; ++i )
    {
        const float t = 2.0f * PI * i / n;
        p.push_back( Vector3Add( middle, Vector3Add( Vector3Scale( a, cosf( t ) ), Vector3Scale( b, sinf( t ) ) ) ) );
    }
    return p;
}

// ---------------------------------------------------------------------------------------------------------- the parts

/** @brief A long coat from the shoulders down, closed, with a belt, buttons and a collar. */
void longCoat( GearKit &kit, const Style &s, float hem, float flare, Color collar, bool buttons )
{
    kit.drape( s.m_main, { { 1.52f, 0.17f, 0.12f },
                           { 1.45f, 0.24f, 0.17f },
                           { 1.30f, 0.245f, 0.19f, 0.01f },
                           { 1.08f, 0.215f, 0.165f },
                           { 0.92f, 0.25f, 0.195f },
                           { 0.70f, 0.27f + flare * 0.5f, 0.22f + flare * 0.5f },
                           { hem, 0.29f + flare, 0.24f + flare } } );
    kit.turned( BoneE::PELVIS, GearE::DARK, WHITE, { 0.0f, 0.1f, 0.0f }, {},
                { { 1.0f, 0.0f }, { 1.02f, 0.035f }, { 1.0f, 0.07f } }, 20, { 0.225f, 0.175f } );
    kit.box( BoneE::PELVIS, GearE::BRASS, WHITE, { 0.0f, 0.135f, 0.18f }, { 0.035f, 0.028f, 0.01f }, 0.008f );
    kit.turned( BoneE::SPINE, GearE::CLOTH, collar, { 0.0f, 0.46f, -0.01f }, { 0.12f, 0.0f, 0.0f },
                { { 0.12f, 0.0f }, { 0.135f, 0.05f }, { 0.155f, 0.1f } }, 18 );
    if ( buttons )
        for ( int i = 0; i < 4; ++i )
            for ( float side : { -0.06f, 0.06f } )
                kit.box( BoneE::SPINE, GearE::BRASS, WHITE, { side, 0.12f + i * 0.09f, 0.19f },
                         { 0.014f, 0.014f, 0.008f }, 0.006f );
}

/** @brief A flat cap: wide and round, a band, a peak, a badge. */
void flatCap( GearKit &kit, Color top, Color band, int variant )
{
    const float tilt = variant == 1 ? 0.14f : ( variant == 2 ? -0.1f : 0.0f );
    kit.turned( BoneE::HEAD, GearE::CLOTH, band, { 0.0f, 0.185f, 0.0f }, {}, { { 0.112f, 0.0f }, { 0.118f, 0.05f } },
                20, { 1.0f, 1.1f } );
    kit.turned( BoneE::HEAD, GearE::CLOTH, top, { tilt * 0.18f, 0.235f, -0.005f }, { -0.08f, 0.0f, -tilt },
                { { 0.11f, -0.005f }, { 0.178f, 0.012f }, { 0.17f, 0.04f }, { 0.1f, 0.058f }, { 0.0f, 0.06f } }, 22 );
    kit.box( BoneE::HEAD, GearE::DARK, WHITE, { 0.0f, 0.185f, 0.15f }, { 0.085f, 0.008f, 0.052f }, 0.006f,
             { 0.25f, 0.0f, 0.0f } );
    kit.box( BoneE::HEAD, GearE::BRASS, WHITE, { 0.0f, 0.225f, 0.128f }, { 0.024f, 0.028f, 0.008f }, 0.006f );
}

/** @brief A hood up: a deep cowl, open ahead, a short cape over the shoulders. */
void hood( GearKit &kit, Color c, bool deep )
{
    const float open = deep ? 0.75f : 0.95f;
    kit.on( BoneE::HEAD, GearE::CLOTH, c )
        .lathe( MatrixMultiply( MatrixScale( 1.0f, 1.0f, 1.1f ), MatrixTranslate( 0.0f, 0.0f, -0.012f ) ),
                { { 0.1f, -0.01f },
                  { 0.138f, 0.07f },
                  { 0.148f, 0.15f },
                  { 0.135f, 0.235f },
                  { 0.09f, 0.29f },
                  { 0.0f, 0.305f } },
                18, PI * 0.5f + open, PI * 0.5f + 2.0f * PI - open );
    // The crown's point falls back, the brim juts out over the brow.
    kit.box( BoneE::HEAD, GearE::CLOTH, c, { 0.0f, 0.22f, -0.15f }, { 0.055f, 0.06f, 0.06f }, 0.04f,
             { -0.6f, 0.0f, 0.0f } );
    kit.box( BoneE::HEAD, GearE::CLOTH, c, { 0.0f, 0.27f, 0.075f }, { 0.095f, 0.018f, 0.075f }, 0.014f,
             { 0.22f, 0.0f, 0.0f } );
    kit.turned( BoneE::SPINE, GearE::CLOTH, c, { 0.0f, 0.37f, -0.02f }, {},
                { { 0.25f, 0.0f }, { 0.215f, 0.08f }, { 0.11f, 0.17f } }, 20, { 1.05f, 0.82f } );
}

/** @brief Sleeves over the arms and gloves (the bodies' work suits leave the arms bare). */
void sleeves( GearKit &kit, Color c, bool left = true, bool right = true )
{
    for ( int side = 0; side < 2; ++side )
    {
        if ( !( side ? right : left ) ) continue;
        const BoneE up = side ? BoneE::UPPER_R : BoneE::UPPER_L, fore = side ? BoneE::FORE_R : BoneE::FORE_L;
        kit.turned( up, GearE::CLOTH, c, { 0.0f, -0.33f, 0.0f }, {},
                    { { 0.054f, 0.0f }, { 0.064f, 0.18f }, { 0.075f, 0.3f }, { 0.04f, 0.37f } }, 10 );
        kit.turned( fore, GearE::CLOTH, c, { 0.0f, -0.27f, 0.0f }, {},
                    { { 0.058f, 0.0f }, { 0.047f, 0.02f }, { 0.056f, 0.2f }, { 0.056f, 0.29f } }, 10 );
        kit.box( fore, GearE::DARK, WHITE, { 0.0f, -0.31f, 0.0f }, { 0.043f, 0.052f, 0.038f }, 0.022f );
    }
}

/** @brief A band round the upper arm (a house's colour). */
void armband( GearKit &kit, Color c, BoneE upper )
{
    kit.turned( upper, GearE::CLOTH, c, { 0.0f, -0.2f, 0.0f }, {}, { { 0.072f, 0.0f }, { 0.074f, 0.085f } }, 14 );
    kit.box( upper, GearE::CLOTH, c, { 0.02f, -0.24f, -0.075f }, { 0.012f, 0.065f, 0.012f }, 0.008f,
             { 0.35f, 0.0f, 0.0f } );
}

/** @brief A docker's harness: two straps crossed over chest and back, a ring where they meet, a broad belt. */
void harness( GearKit &kit )
{
    for ( float side : { -1.0f, 1.0f } )
        kit.tube( BoneE::SPINE, GearE::CLOTH, Strap,
                  { { side * 0.15f, 0.04f, 0.13f },
                    { side * 0.02f, 0.27f, 0.168f },
                    { -side * 0.13f, 0.47f, 0.115f },
                    { -side * 0.16f, 0.53f, 0.0f },
                    { -side * 0.12f, 0.45f, -0.125f },
                    { side * 0.02f, 0.27f, -0.155f },
                    { side * 0.15f, 0.04f, -0.12f } },
                  0.024f );
    kit.tube( BoneE::SPINE, GearE::METAL, WHITE, loop( { 0.0f, 0.27f, 0.19f }, { 0.05f, 0, 0 }, { 0, 0.05f, 0 }, 12 ),
              0.012f );
    kit.turned( BoneE::PELVIS, GearE::CLOTH, Leather, { 0.0f, 0.05f, 0.0f }, {},
                { { 1.0f, 0.0f }, { 1.03f, 0.04f }, { 1.0f, 0.085f } }, 20, { 0.19f, 0.145f } );
    for ( float side : { -1.0f, 1.0f } )
        kit.box( BoneE::PELVIS, GearE::CLOTH, Leather, { side * 0.19f, 0.02f, 0.05f }, { 0.035f, 0.07f, 0.055f },
                 0.02f );
}

/** @brief A sack on the back, tied at the neck, lumpy. */
void sack( GearKit &kit, Color c, float size, V at )
{
    MeshBuilder &b = kit.on( BoneE::SPINE, GearE::CLOTH, c );
    b.blob( place( at ), { 0.22f * size, 0.27f * size, 0.17f * size }, 0.22f, 7u, 8 );
    b.blob( place( { at.x + 0.05f, at.y + 0.24f * size, at.z + 0.03f } ), { 0.07f * size, 0.09f * size, 0.07f * size },
            0.35f, 11u, 6 );
    kit.tube( BoneE::SPINE, GearE::CLOTH, Rope,
              { { at.x + 0.05f, at.y + 0.2f * size, at.z },
                { 0.14f, 0.5f, -0.1f },
                { 0.13f, 0.45f, 0.13f },
                { 0.05f, 0.15f, 0.17f } },
              0.016f );
}

/** @brief Magnet boots: thick soles, clamps, a glowing strip. */
void magnetBoots( GearKit &kit, const Vector4 &light )
{
    for ( BoneE foot : { BoneE::FOOT_L, BoneE::FOOT_R } )
    {
        kit.box( foot, GearE::RUST, WHITE, { 0.0f, -0.055f, 0.045f }, { 0.095f, 0.05f, 0.165f }, 0.02f );
        kit.box( foot, GearE::DARK, WHITE, { 0.0f, 0.03f, -0.02f }, { 0.085f, 0.07f, 0.085f }, 0.025f );
        for ( float side : { -1.0f, 1.0f } )
            kit.lamp( foot, light, { side * 0.097f, -0.05f, 0.045f }, { 0.006f, 0.014f, 0.11f } );
    }
}

/** @brief A lantern on the chest and a whistle on its cord. */
void chestLamp( GearKit &kit, const Vector4 &light )
{
    kit.box( BoneE::SPINE, GearE::BRASS, WHITE, { 0.085f, 0.36f, 0.2f }, { 0.048f, 0.062f, 0.03f }, 0.012f );
    kit.lamp( BoneE::SPINE, light, { 0.085f, 0.36f, 0.232f }, { 0.032f, 0.042f, 0.008f } );
    kit.tube( BoneE::SPINE, GearE::CLOTH, { 190, 40, 36, 255 },
              { { -0.14f, 0.47f, 0.13f }, { -0.09f, 0.32f, 0.205f }, { -0.02f, 0.3f, 0.21f } }, 0.008f );
    kit.turned( BoneE::SPINE, GearE::BRASS, WHITE, { -0.045f, 0.29f, 0.215f }, { 0.0f, 0.0f, PI * 0.5f },
                { { 0.0f, -0.05f }, { 0.022f, -0.04f }, { 0.022f, 0.02f }, { 0.012f, 0.05f }, { 0.0f, 0.05f } }, 8 );
}

// ---------------------------------------------------------------------------------------------------------- weapons

/** @brief A baton man's thing in the hand, by faction (grip at the origin, its business end about 0.5 ahead). */
void handWeapon( GearKit &kit, const std::string &faction, const Style &s, int variant )
{
    const BoneE w = BoneE::WEAPON;
    auto        haft = [&]( float from, float to, float r, GearE what, Color c = WHITE )
    { kit.tube( w, what, c, { { 0, 0, from }, { 0, 0, to } }, r, 8 ); };
    if ( faction == "unbedingt" )
    {
        if ( variant == 2 )
        {
            // A chain swung from the fist, a lump of iron at its end.
            haft( -0.08f, 0.1f, 0.025f, GearE::DARK );
            for ( int i = 0; i < 9; ++i )
            {
                const V at = { 0.0f, -0.0036f * i * i, 0.13f + i * 0.062f };
                kit.tube( w, GearE::METAL, WHITE,
                          loop( at, { 0.0f, 0.0f, 0.042f }, { i % 2 ? 0.0f : 0.032f, i % 2 ? 0.032f : 0.0f, 0.0f }, 8 ),
                          0.011f, 5 );
            }
            kit.box( w, GearE::RUST, WHITE, { 0.0f, -0.29f, 0.72f }, { 0.055f, 0.06f, 0.055f }, 0.02f );
            return;
        }
        // A cargo hook: a long iron with a curved beak.
        haft( -0.12f, 0.46f, 0.02f, GearE::RUST );
        haft( -0.12f, 0.1f, 0.03f, GearE::DARK );
        kit.tube(
            w, GearE::METAL, WHITE,
            { { 0, 0, 0.44f }, { 0, 0.02f, 0.58f }, { 0, 0.12f, 0.64f }, { 0, 0.2f, 0.56f }, { 0, 0.18f, 0.47f } },
            0.024f, 8 );
        return;
    }
    if ( faction == "salvage" )
    {
        // A cutter's bar: a pipe with a saw disc.
        haft( -0.1f, 0.5f, 0.028f, GearE::RUST );
        kit.turned( w, GearE::METAL, WHITE, { 0.0f, 0.0f, 0.55f }, { 0.0f, 0.0f, PI * 0.5f },
                    { { 0.0f, -0.012f }, { 0.13f, -0.012f }, { 0.13f, 0.012f }, { 0.0f, 0.012f } }, 14 );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI * 0.25f;
            kit.box( w, GearE::METAL, WHITE, { 0.0f, sinf( a ) * 0.14f, 0.55f + cosf( a ) * 0.14f },
                     { 0.01f, 0.022f, 0.022f }, 0.004f, { a, 0.0f, 0.0f } );
        }
        return;
    }
    if ( faction == "collegium" )
    {
        // A thin white rod with a ring of light.
        haft( -0.15f, 0.62f, 0.014f, GearE::METAL );
        kit.tube( w, GearE::METAL, WHITE, loop( { 0, 0, 0.7f }, { 0.0f, 0.095f, 0 }, { 0, 0, 0.095f } ), 0.008f, 5 );
        kit.lamp( w, s.m_light, { 0, 0, 0.7f }, { 0.012f, 0.05f, 0.05f } );
        return;
    }
    if ( faction == "harvest" )
    {
        // A gaff: a long pole with a sickle.
        haft( -0.2f, 0.66f, 0.022f, GearE::CLOTH, Leather );
        kit.tube( w, GearE::METAL, WHITE,
                  { { 0, 0, 0.6f }, { 0, 0.1f, 0.72f }, { 0, 0.24f, 0.7f }, { 0, 0.3f, 0.58f } }, 0.02f, 6 );
        return;
    }
    if ( faction == "founders" )
    {
        // A mace of office, brass.
        haft( -0.1f, 0.46f, 0.022f, GearE::BRASS );
        kit.turned( w, GearE::BRASS, WHITE, { 0, 0, 0.46f }, { PI * 0.5f, 0, 0 },
                    { { 0.02f, 0.0f }, { 0.08f, 0.05f }, { 0.08f, 0.11f }, { 0.03f, 0.15f }, { 0.0f, 0.22f } }, 8 );
        kit.lamp( w, s.m_light, { 0, 0, 0.54f }, { 0.085f, 0.085f, 0.012f } );
        return;
    }
    // The militia's and the inspectorate's: a shock baton with a lantern at its end.
    haft( -0.1f, 0.44f, 0.022f, GearE::DARK );
    kit.box( w, GearE::METAL, WHITE, { 0, 0, 0.02f }, { 0.036f, 0.036f, 0.09f }, 0.012f );
    for ( int i = 0; i < 4; ++i )
    {
        const float a = i * PI * 0.5f;
        kit.tube( w, GearE::BRASS, WHITE,
                  { { cosf( a ) * 0.02f, sinf( a ) * 0.02f, 0.42f },
                    { cosf( a ) * 0.06f, sinf( a ) * 0.06f, 0.5f },
                    { cosf( a ) * 0.02f, sinf( a ) * 0.02f, 0.6f } },
                  0.007f, 5 );
    }
    kit.lamp( w, s.m_light, { 0, 0, 0.51f }, { 0.034f, 0.034f, 0.06f } );
}

/** @brief A gunner's gun by faction: the stock and body, then what is its own (the muzzle at z 0.64). */
void gun( GearKit &kit, const std::string &faction, const Style &s )
{
    const BoneE w = BoneE::WEAPON;
    auto        barrel = [&]( float from, float to, float r, GearE what = GearE::METAL )
    { kit.tube( w, what, WHITE, { { 0, 0.015f, from }, { 0, 0.015f, to } }, r, 8 ); };
    kit.box( w, GearE::DARK, WHITE, { 0.0f, 0.0f, 0.02f }, { 0.04f, 0.062f, 0.2f }, 0.014f );
    kit.box( w, GearE::DARK, WHITE, { 0.0f, -0.1f, -0.08f }, { 0.022f, 0.06f, 0.03f }, 0.01f, { 0.3f, 0, 0 } );
    if ( faction == "unbedingt" )
    {
        // A bolt driver: a fat piston housing, an air bottle under it, the bolts' rack on top.
        kit.box( w, GearE::RUST, WHITE, { 0.0f, 0.015f, 0.28f }, { 0.062f, 0.07f, 0.1f }, 0.02f );
        barrel( 0.36f, 0.64f, 0.028f );
        kit.turned( w, GearE::BRASS, WHITE, { 0.0f, -0.085f, 0.08f }, { PI * 0.5f, 0, 0 },
                    { { 0.0f, 0.0f }, { 0.05f, 0.02f }, { 0.05f, 0.24f }, { 0.0f, 0.27f } }, 12 );
        for ( int i = 0; i < 5; ++i )
            kit.box( w, GearE::METAL, WHITE, { 0.0f, 0.1f, 0.14f + i * 0.045f }, { 0.012f, 0.035f, 0.012f }, 0.004f );
        kit.box( w, GearE::CLOTH, s.m_accent, { 0.0f, 0.015f, 0.4f }, { 0.036f, 0.036f, 0.025f }, 0.01f );
        return;
    }
    if ( faction == "salvage" )
    {
        // Pieced together: two pipes, a drum, tape.
        barrel( 0.2f, 0.62f, 0.022f, GearE::RUST );
        kit.tube( w, GearE::METAL, WHITE, { { 0, -0.035f, 0.2f }, { 0, -0.035f, 0.5f } }, 0.018f, 8 );
        kit.turned( w, GearE::RUST, WHITE, { -0.03f, -0.1f, 0.1f }, { 0, 0, PI * 0.5f },
                    { { 0.0f, 0.0f }, { 0.075f, 0.0f }, { 0.075f, 0.06f }, { 0.0f, 0.06f } }, 12 );
        kit.box( w, GearE::CLOTH, s.m_accent, { 0.0f, -0.01f, 0.3f }, { 0.04f, 0.05f, 0.02f }, 0.008f );
        return;
    }
    if ( faction == "collegium" )
    {
        // A smooth white lance of a gun.
        kit.turned( w, GearE::CLOTH, s.m_main, { 0.0f, 0.02f, 0.12f }, { PI * 0.5f, 0, 0 },
                    { { 0.0f, -0.12f }, { 0.06f, 0.0f }, { 0.045f, 0.3f }, { 0.018f, 0.52f }, { 0.0f, 0.52f } }, 12,
                    { 0.8f, 1.2f } );
        kit.lamp( w, s.m_light, { 0.0f, 0.075f, 0.28f }, { 0.006f, 0.006f, 0.2f } );
        return;
    }
    if ( faction == "harvest" )
    {
        barrel( 0.2f, 0.64f, 0.02f );
        for ( int i = 0; i < 3; ++i ) barrel( 0.34f + i * 0.09f, 0.37f + i * 0.09f, 0.036f, GearE::BRASS );
        kit.box( w, GearE::CLOTH, Leather, { 0.0f, -0.02f, -0.3f }, { 0.03f, 0.06f, 0.13f }, 0.02f );
        return;
    }
    if ( faction == "founders" )
    {
        // A long brass-banded musket of the old guard.
        barrel( 0.2f, 0.72f, 0.018f, GearE::BRASS );
        kit.box( w, GearE::CLOTH, Leather, { 0.0f, -0.035f, -0.28f }, { 0.028f, 0.065f, 0.15f }, 0.02f );
        kit.turned( w, GearE::BRASS, WHITE, { 0.0f, 0.015f, 0.66f }, { PI * 0.5f, 0, 0 },
                    { { 0.02f, 0.0f }, { 0.04f, 0.08f } }, 10 );
        kit.lamp( w, s.m_light, { 0.0f, 0.09f, 0.1f }, { 0.012f, 0.02f, 0.05f } );
        return;
    }
    // The militia's and the inspectorate's carbine: a box magazine, a lantern under the barrel.
    kit.box( w, GearE::METAL, WHITE, { 0.0f, 0.015f, 0.3f }, { 0.034f, 0.038f, 0.11f }, 0.012f );
    barrel( 0.4f, 0.64f, 0.017f );
    kit.box( w, GearE::METAL, WHITE, { 0.0f, -0.11f, 0.08f }, { 0.024f, 0.075f, 0.036f }, 0.01f );
    kit.box( w, GearE::DARK, WHITE, { 0.0f, -0.01f, -0.3f }, { 0.028f, 0.055f, 0.11f }, 0.015f );
    kit.box( w, GearE::BRASS, WHITE, { 0.0f, -0.05f, 0.42f }, { 0.032f, 0.032f, 0.045f }, 0.01f );
    kit.lamp( w, s.m_light, { 0.0f, -0.05f, 0.47f }, { 0.024f, 0.024f, 0.008f } );
}

/** @brief A shield on the left forearm, by faction (its face ahead). */
void shield( GearKit &kit, const std::string &faction, const Style &s )
{
    const BoneE f = BoneE::FORE_L;
    const V     c = { 0.0f, -0.16f, 0.115f };
    // A disc facing ahead: a profile about the bone's z.
    auto disc = [&]( GearE what, Color colour, float r, float z, float thick, Vector2 stretch = { 1.0f, 1.0f } )
    {
        kit.turned( f, what, colour, { c.x, c.y, c.z + z }, { PI * 0.5f, 0.0f, 0.0f },
                    { { 0.0f, 0.0f },
                      { r, 0.0f },
                      { r, 0.0f },
                      { r * 0.96f, thick },
                      { r * 0.96f, thick },
                      { 0.0f, thick + 0.015f } },
                    24, stretch );
    };
    kit.box( f, GearE::DARK, WHITE, { 0.0f, -0.16f, 0.07f }, { 0.04f, 0.14f, 0.03f }, 0.012f );
    if ( faction == "unbedingt" )
    {
        // A boiler's lid with its bolts, a stripe of the house's colour.
        disc( GearE::RUST, WHITE, 0.33f, 0.0f, 0.03f );
        for ( int i = 0; i < 10; ++i )
        {
            const float a = i * PI * 0.2f;
            kit.box( f, GearE::METAL, WHITE, { cosf( a ) * 0.28f, c.y + sinf( a ) * 0.28f, c.z + 0.04f },
                     { 0.022f, 0.022f, 0.016f }, 0.008f );
        }
        kit.box( f, GearE::CLOTH, s.m_accent, { 0.0f, c.y, c.z + 0.047f }, { 0.055f, 0.23f, 0.005f }, 0.003f,
                 { 0, 0, 0.7f } );
        return;
    }
    if ( faction == "salvage" )
    {
        // Plates off a hull, lapped over one another, torn edges.
        kit.box( f, GearE::RUST, WHITE, { -0.04f, c.y + 0.05f, c.z }, { 0.2f, 0.27f, 0.02f }, 0.006f, { 0, 0, 0.14f } );
        kit.box( f, GearE::METAL, WHITE, { 0.11f, c.y - 0.1f, c.z + 0.028f }, { 0.15f, 0.2f, 0.016f }, 0.005f,
                 { 0, 0, -0.3f } );
        kit.box( f, GearE::DARK, WHITE, { -0.1f, c.y + 0.3f, c.z + 0.01f }, { 0.09f, 0.09f, 0.014f }, 0.004f,
                 { 0, 0, 0.75f } );
        kit.box( f, GearE::CLOTH, s.m_second, { 0.0f, c.y + 0.1f, c.z + 0.04f }, { 0.12f, 0.02f, 0.005f }, 0.003f,
                 { 0, 0, 0.5f } );
        return;
    }
    if ( faction == "collegium" )
    {
        disc( GearE::CLOTH, s.m_main, 0.3f, 0.0f, 0.025f, { 0.72f, 1.45f } );
        kit.lamp( f, s.m_light, { 0.0f, c.y, c.z + 0.045f }, { 0.008f, 0.3f, 0.006f } );
        return;
    }
    if ( faction == "founders" )
    {
        disc( GearE::BRASS, WHITE, 0.3f, 0.0f, 0.025f );
        disc( GearE::CLOTH, s.m_main, 0.23f, 0.02f, 0.02f );
        for ( int i = 0; i < 8; ++i )
        {
            const float a = i * PI * 0.25f;
            kit.box( f, GearE::BRASS, WHITE, { cosf( a ) * 0.13f, c.y + sinf( a ) * 0.13f, c.z + 0.05f },
                     { 0.09f, 0.012f, 0.006f }, 0.003f, { 0, 0, a } );
        }
        disc( GearE::BRASS, WHITE, 0.07f, 0.045f, 0.03f );
        return;
    }
    if ( faction == "harvest" )
    {
        kit.box( f, GearE::RUST, WHITE, { 0.0f, c.y, c.z }, { 0.27f, 0.3f, 0.018f }, 0.008f );
        for ( float y : { -0.2f, 0.0f, 0.2f } )
            kit.box( f, GearE::CLOTH, s.m_second, { 0.0f, c.y + y, c.z + 0.025f }, { 0.27f, 0.045f, 0.01f }, 0.006f );
        return;
    }
    if ( faction == "citizen" )
    {
        kit.box( f, GearE::CLOTH, s.m_main, { 0.0f, c.y, c.z }, { 0.23f, 0.43f, 0.022f }, 0.018f );
        kit.box( f, GearE::DARK, WHITE, { 0.0f, c.y + 0.27f, c.z + 0.025f }, { 0.15f, 0.035f, 0.006f }, 0.003f );
        disc( GearE::BRASS, WHITE, 0.085f, 0.025f, 0.012f );
        kit.lamp( f, s.m_light, { 0.0f, c.y - 0.3f, c.z + 0.026f }, { 0.13f, 0.012f, 0.006f } );
        return;
    }
    // The militia's: a hatch cover, its wheel and its rivets.
    kit.box( f, GearE::METAL, WHITE, { 0.0f, c.y, c.z }, { 0.28f, 0.38f, 0.026f }, 0.025f );
    kit.box( f, GearE::DARK, WHITE, { 0.0f, c.y, c.z + 0.02f }, { 0.235f, 0.335f, 0.02f }, 0.018f );
    kit.tube( f, GearE::METAL, WHITE, loop( { 0.0f, c.y, c.z + 0.085f }, { 0.13f, 0, 0 }, { 0, 0.13f, 0 }, 16 ), 0.018f,
              6 );
    for ( int i = 0; i < 3; ++i )
    {
        const float a = i * PI / 3.0f;
        kit.tube( f, GearE::METAL, WHITE,
                  { { -cosf( a ) * 0.13f, c.y - sinf( a ) * 0.13f, c.z + 0.085f },
                    { 0, c.y, c.z + 0.07f },
                    { cosf( a ) * 0.13f, c.y + sinf( a ) * 0.13f, c.z + 0.085f } },
                  0.011f, 5 );
    }
    for ( float x : { -0.24f, 0.24f } )
        for ( float y : { -0.33f, -0.11f, 0.11f, 0.33f } )
            kit.box( f, GearE::BRASS, WHITE, { x, c.y + y, c.z + 0.035f }, { 0.016f, 0.016f, 0.012f }, 0.007f );
    kit.box( f, GearE::CLOTH, s.m_accent, { 0.0f, c.y + 0.25f, c.z + 0.045f }, { 0.17f, 0.03f, 0.004f }, 0.002f );
}

/** @brief The mirror shield: a fan of bright blades opened upward from the forearm, their tips lit. */
void mirrorFan( GearKit &kit, const Style &s )
{
    const BoneE f = BoneE::FORE_L;
    const V     root = { 0.0f, -0.28f, 0.1f };
    for ( int i = 0; i < 9; ++i )
    {
        const float a = ( i - 4 ) * 0.27f, z = root.z + ( i % 2 ) * 0.012f;
        const V     d = { sinf( a ), cosf( a ), 0.0f };
        kit.box( f, GearE::METAL, WHITE, { root.x + d.x * 0.36f, root.y + d.y * 0.36f, z }, { 0.052f, 0.25f, 0.006f },
                 0.004f, { 0.0f, 0.0f, -a } );
        kit.lamp( f, { 1.6f, 2.6f, 3.4f, 0.0f }, { root.x + d.x * 0.63f, root.y + d.y * 0.63f, z },
                  { 0.05f, 0.012f, 0.008f }, { 0.0f, 0.0f, -a } );
    }
    kit.turned( f, GearE::DARK, WHITE, root, { PI * 0.5f, 0, 0 },
                { { 0.0f, -0.02f }, { 0.1f, -0.02f }, { 0.1f, 0.035f }, { 0.0f, 0.045f } }, 14 );
    kit.lamp( f, s.m_light, { root.x, root.y, root.z + 0.05f }, { 0.03f, 0.03f, 0.008f } );
}

// ---------------------------------------------------------------------------------------------------------- the kinds

/** @brief What a special kind carries that says what it does. */
void kindKit( GearKit &kit, const std::string &kind, const Style &s )
{
    const BoneE sp = BoneE::SPINE, pe = BoneE::PELVIS;
    if ( kind == "netter" )
    {
        // A bag of nets high on the back, over the right shoulder, weights dangling.
        const V at = { -0.17f, 0.47f, -0.27f };
        kit.on( sp, GearE::CLOTH, { 96, 92, 78, 255 } ).blob( place( at ), { 0.23f, 0.25f, 0.19f }, 0.15f, 3u, 8 );
        for ( int i = 0; i < 5; ++i )
        {
            const float a = i * PI / 5.0f;
            kit.tube( sp, GearE::CLOTH, Rope,
                      loop( at, { cosf( a ) * 0.25f, 0.0f, sinf( a ) * 0.21f }, { 0.0f, 0.27f, 0.0f } ), 0.011f, 5 );
        }
        for ( int i = 0; i < 4; ++i )
        {
            const V top = { at.x - 0.15f + i * 0.1f, at.y - 0.2f, at.z - 0.06f };
            const V end = { top.x, top.y - 0.19f - 0.03f * ( i % 2 ), top.z - 0.03f };
            kit.tube( sp, GearE::CLOTH, Rope, { top, end }, 0.008f, 4 );
            kit.box( sp, GearE::METAL, WHITE, end, { 0.032f, 0.032f, 0.032f }, 0.02f );
        }
    }
    else if ( kind == "pulser" )
    {
        // A great coil upright on the back, lit, its cable to the gun.
        kit.box( sp, GearE::DARK, WHITE, { 0.0f, 0.24f, -0.21f }, { 0.13f, 0.17f, 0.06f }, 0.02f );
        kit.tube( sp, GearE::METAL, WHITE, { { 0.0f, 0.3f, -0.27f }, { 0.0f, 0.95f, -0.3f } }, 0.035f, 8 );
        for ( int i = 0; i < 5; ++i )
        {
            const float y = 0.52f + i * 0.085f, r = 0.19f - 0.018f * i;
            kit.tube( sp, GearE::BRASS, WHITE, loop( { 0.0f, y, -0.3f }, { r, 0, 0 }, { 0, 0, r }, 18 ), 0.022f, 6 );
        }
        for ( int i = 0; i < 2; ++i )
            kit.lamp( sp, Blue, { 0.0f, 0.565f + i * 0.17f, -0.3f }, { 0.12f, 0.016f, 0.12f } );
        kit.lamp( sp, Blue, { 0.0f, 0.98f, -0.3f }, { 0.055f, 0.055f, 0.055f } );
        kit.tube( sp, GearE::DARK, WHITE,
                  { { -0.11f, 0.2f, -0.23f }, { -0.27f, 0.12f, -0.1f }, { -0.2f, 0.14f, 0.2f } }, 0.022f );
    }
    else if ( kind == "harpooner" )
    {
        // The line's drum on the left hip, spare irons standing over the back.
        const V d = { 0.31f, -0.02f, -0.02f };
        for ( float x : { -0.075f, 0.075f } )
            kit.tube( pe, GearE::RUST, WHITE, loop( { d.x + x, d.y, d.z }, { 0, 0.19f, 0 }, { 0, 0, 0.19f } ), 0.02f,
                      6 );
        for ( int i = 0; i < 4; ++i )
            kit.tube( pe, GearE::CLOTH, Rope,
                      loop( { d.x - 0.048f + i * 0.032f, d.y, d.z }, { 0, 0.14f, 0 }, { 0, 0, 0.14f } ), 0.02f, 5 );
        kit.tube( pe, GearE::METAL, WHITE, { { 0.16f, d.y, d.z }, { d.x + 0.11f, d.y, d.z } }, 0.028f, 8 );
        for ( int i = 0; i < 3; ++i )
        {
            const V a = { -0.12f + i * 0.02f, -0.02f, -0.21f }, b = { -0.3f + i * 0.14f, 1.02f, -0.3f };
            kit.tube( sp, GearE::METAL, WHITE, { a, b }, 0.017f, 6 );
            for ( float side : { -1.0f, 1.0f } )
                kit.tube( sp, GearE::METAL, WHITE, { b, { b.x + side * 0.075f, b.y - 0.1f, b.z } }, 0.015f, 5 );
            kit.tube( sp, GearE::METAL, WHITE, { b, { b.x, b.y + 0.08f, b.z } }, 0.022f, 5 );
        }
        kit.box( sp, GearE::CLOTH, Leather, { -0.09f, 0.2f, -0.22f }, { 0.11f, 0.17f, 0.06f }, 0.03f );
    }
    else if ( kind == "firebrand" )
    {
        // Bottles round the waist, their rags alight; a leather apron against his own fire.
        for ( int i = 0; i < 9; ++i )
        {
            const float a = 0.55f + i * ( 2.0f * PI - 1.1f ) / 8.0f;   // round the sides and the back
            const V     at = { sinf( a ) * 0.27f, -0.11f, cosf( a ) * 0.22f };
            kit.turned( pe, GearE::BRASS, WHITE, at, {},
                        { { 0.0f, 0.0f },
                          { 0.045f, 0.0f },
                          { 0.045f, 0.13f },
                          { 0.018f, 0.17f },
                          { 0.018f, 0.22f },
                          { 0.0f, 0.22f } },
                        8 );
            kit.lamp( pe, Fire, { at.x, at.y + 0.25f, at.z }, { 0.02f, 0.035f, 0.02f } );
        }
        kit.drape( Leather, { { 1.06f, 0.21f, 0.19f }, { 0.75f, 0.24f, 0.24f }, { 0.45f, 0.26f, 0.27f } }, -1.1f, 1.1f,
                   0.02f );
        // The great jar of spirit on the back.
        kit.turned( sp, GearE::RUST, WHITE, { 0.0f, 0.04f, -0.27f }, {},
                    { { 0.0f, 0.0f },
                      { 0.12f, 0.02f },
                      { 0.15f, 0.2f },
                      { 0.12f, 0.4f },
                      { 0.05f, 0.46f },
                      { 0.05f, 0.54f },
                      { 0.0f, 0.54f } },
                    16 );
        kit.lamp( sp, Fire, { 0.0f, 0.62f, -0.27f }, { 0.035f, 0.05f, 0.035f } );
    }
    else if ( kind == "roper" )
    {
        // A climber: leg loops, a coil across the body, a winch mast with its hook above the head.
        for ( BoneE t : { BoneE::THIGH_L, BoneE::THIGH_R } )
            kit.tube( t, GearE::CLOTH, s.m_accent, loop( { 0, -0.14f, 0 }, { 0.108f, 0, 0 }, { 0, 0, 0.115f }, 14 ),
                      0.022f, 5 );
        for ( int i = 0; i < 4; ++i )
            kit.tube( sp, GearE::CLOTH, Rope,
                      loop( { 0.02f * i - 0.03f, 0.27f, 0.015f * i - 0.02f }, { 0.2f, 0.23f, 0.0f },
                            { 0.0f, 0.0f, 0.205f + 0.008f * i }, 20 ),
                      0.022f, 5 );
        kit.box( sp, GearE::RUST, WHITE, { 0.0f, 0.3f, -0.22f }, { 0.11f, 0.2f, 0.06f }, 0.02f );
        kit.tube( sp, GearE::METAL, WHITE, { { 0.0f, 0.4f, -0.27f }, { 0.0f, 0.95f, -0.3f }, { 0.0f, 1.08f, -0.12f } },
                  0.03f, 8 );
        kit.tube( sp, GearE::BRASS, WHITE, loop( { 0.0f, 1.04f, -0.09f }, { 0, 0.075f, 0 }, { 0, 0, 0.075f } ), 0.022f,
                  6 );
        kit.tube( sp, GearE::CLOTH, Rope, { { 0.0f, 1.0f, -0.03f }, { 0.0f, 0.82f, -0.05f } }, 0.011f, 4 );
        kit.tube( sp, GearE::METAL, WHITE,
                  { { 0.0f, 0.83f, -0.05f }, { 0.0f, 0.74f, -0.05f }, { 0.0f, 0.71f, 0.01f }, { 0.0f, 0.77f, 0.04f } },
                  0.014f, 5 );
    }
    else if ( kind == "cloak" )
    {
        // The cloak: a hood and a wide cape to the calves, open ahead, its hem torn.
        kit.drape( { 40, 46, 60, 255 },
                   { { 1.54f, 0.19f, 0.14f },
                     { 1.44f, 0.33f, 0.21f, 0.02f },
                     { 1.15f, 0.34f, 0.24f, 0.04f },
                     { 0.80f, 0.40f, 0.31f, 0.07f },
                     { 0.34f, 0.47f, 0.36f, 0.12f } },
                   0.95f, 2.0f * PI - 0.95f, 0.11f );
        hood( kit, { 40, 46, 60, 255 }, true );
        kit.lamp( sp, { 0.6f, 1.6f, 3.4f, 0.0f }, { 0.0f, 0.42f, 0.17f }, { 0.025f, 0.025f, 0.01f } );
    }
}

/** @brief A heavy's bulk: shoulders of his faction's make and what he carries on his back. */
void heavyKit( GearKit &kit, const std::string &faction, const Style &s )
{
    const BoneE sp = BoneE::SPINE;
    if ( faction == "security" )
    {
        // The militia's shutter: the shutdown set on his back with its masts, a steel bib, shoulder plates.
        kit.box( sp, GearE::METAL, WHITE, { 0.0f, 0.33f, -0.3f }, { 0.24f, 0.29f, 0.11f }, 0.03f );
        for ( float x : { -0.17f, 0.17f } )
        {
            kit.tube( sp, GearE::METAL, WHITE, { { x, 0.6f, -0.32f }, { x * 1.5f, 1.0f, -0.34f } }, 0.02f, 6 );
            kit.lamp( sp, Blue, { x * 1.55f, 1.04f, -0.342f }, { 0.04f, 0.055f, 0.04f } );
        }
        kit.lamp( sp, Blue, { 0.0f, 0.5f, -0.415f }, { 0.13f, 0.03f, 0.008f } );
        kit.box( sp, GearE::DARK, WHITE, { 0.0f, 0.24f, 0.2f }, { 0.2f, 0.2f, 0.035f }, 0.02f );
        for ( float x : { -1.0f, 1.0f } )
            kit.box( sp, GearE::DARK, WHITE, { x * 0.3f, 0.5f, 0.0f }, { 0.13f, 0.06f, 0.17f }, 0.04f,
                     { 0, 0, -x * 0.35f } );
    }
    else if ( faction == "unbedingt" )
    {
        // A ship's shackle on one shoulder, chain across, a coil of hawser on the other.
        kit.box( sp, GearE::RUST, WHITE, { 0.34f, 0.52f, 0.0f }, { 0.17f, 0.11f, 0.19f }, 0.05f, { 0, 0, -0.3f } );
        kit.tube( sp, GearE::METAL, WHITE, loop( { 0.36f, 0.68f, 0.0f }, { 0.08f, 0, 0 }, { 0, 0.09f, 0 } ), 0.028f );
        for ( int i = 0; i < 3; ++i )
            kit.tube( sp, GearE::CLOTH, Rope,
                      loop( { -0.33f, 0.47f + i * 0.04f, 0.0f }, { 0.13f, 0.05f, 0 }, { 0, 0, 0.15f } ), 0.032f, 6 );
        for ( int i = 0; i < 11; ++i )
        {
            const float t = i / 10.0f;
            const V     at = { 0.26f - 0.46f * t, 0.5f - 0.44f * t, 0.19f + 0.045f * sinf( PI * t ) };
            const V     b = i % 2 ? V{ 0.02f, 0.021f, 0.0f } : V{ 0.0f, 0.0f, 0.03f };
            kit.tube( sp, GearE::METAL, WHITE, loop( at, { 0.042f, -0.04f, 0 }, b, 8 ), 0.014f, 5 );
        }
        kit.box( sp, GearE::DARK, WHITE, { 0.0f, 0.3f, -0.27f }, { 0.2f, 0.24f, 0.09f }, 0.03f );
    }
    else if ( faction == "salvage" )
    {
        // An engine block strapped to the back, one exhaust up.
        kit.box( sp, GearE::RUST, WHITE, { 0.04f, 0.34f, -0.33f }, { 0.26f, 0.24f, 0.15f }, 0.025f );
        for ( int i = 0; i < 4; ++i )
            kit.box( sp, GearE::METAL, WHITE, { -0.14f + i * 0.12f, 0.6f, -0.33f }, { 0.032f, 0.05f, 0.11f }, 0.01f );
        kit.tube( sp, GearE::METAL, WHITE,
                  { { 0.26f, 0.3f, -0.36f }, { 0.36f, 0.6f, -0.36f }, { 0.36f, 1.05f, -0.34f } }, 0.055f, 8 );
        kit.lamp( sp, s.m_light, { 0.36f, 1.07f, -0.34f }, { 0.04f, 0.012f, 0.04f } );
        kit.box( sp, GearE::METAL, WHITE, { -0.33f, 0.53f, 0.0f }, { 0.16f, 0.07f, 0.2f }, 0.03f, { 0, 0, 0.4f } );
    }
    else if ( faction == "collegium" )
    {
        // A tall fan of a collar behind the head, two lamps on the shoulders.
        for ( int i = -3; i <= 3; ++i )
            kit.box( sp, GearE::CLOTH, s.m_main, { i * 0.085f, 0.72f - 0.012f * i * i, -0.19f + 0.012f * i * i },
                     { 0.038f, 0.27f, 0.014f }, 0.012f, { -0.14f, -i * 0.13f, -i * 0.085f } );
        for ( float x : { -0.34f, 0.34f } )
        {
            kit.box( sp, GearE::CLOTH, s.m_main, { x, 0.5f, 0.0f }, { 0.13f, 0.08f, 0.15f }, 0.06f );
            kit.lamp( sp, s.m_light, { x, 0.585f, 0.0f }, { 0.03f, 0.01f, 0.09f } );
        }
    }
    else
    {
        // Square shoulder boxes and a drum across the back (the inspectorate, the harvest, the founders).
        for ( float x : { -1.0f, 1.0f } )
        {
            kit.box( sp, faction == "founders" ? GearE::BRASS : GearE::DARK, WHITE, { x * 0.35f, 0.53f, 0.0f },
                     { 0.15f, 0.09f, 0.17f }, faction == "founders" ? 0.08f : 0.025f );
            kit.lamp( sp, s.m_light, { x * 0.35f, 0.53f, 0.175f }, { 0.07f, 0.02f, 0.008f } );
        }
        kit.turned(
            sp, GearE::RUST, WHITE, { -0.25f, 0.33f, -0.3f }, { 0, 0, -PI * 0.5f },
            { { 0.0f, 0.0f }, { 0.17f, 0.0f }, { 0.17f, 0.0f }, { 0.17f, 0.5f }, { 0.17f, 0.5f }, { 0.0f, 0.5f } },
            16 );
    }
}

// ---------------------------------------------------------------------------------------------------------- factions

/** @brief The faction's clothes and head (the kinds' own gear comes over them). */
void dress( GearKit &kit, const FigureAsk &ask, const Style &s, FigureRecipe &out )
{
    const std::string       &f = ask.m_faction;
    const int                v = ask.m_variant;
    const bool               hooded = ask.m_kind == "cloak";   // the cloak's hood takes the head
    auto                     cloth = [&]( Color c ) { out.m_cloth = { c.r / 255.0f, c.g / 255.0f, c.b / 255.0f }; };
    static const char *const dockers[3] = { "docker1", "docker3", "docker2" };
    static const char *const hands[3] = { "worn1", "docker1", "crowd5" };
    if ( ask.m_kind == "firebrand" )   // the face wrapped against the fire
        kit.box( BoneE::HEAD, GearE::CLOTH, s.m_accent, { 0.0f, 0.07f, 0.055f }, { 0.094f, 0.055f, 0.074f }, 0.04f );
    if ( f == "unbedingt" )
    {
        // Dockers turned fighters: work clothes, the harness, a house's band; bare head, hood or head cloth.
        out.m_body = dockers[v];
        static const Color work[3] = { { 122, 88, 54, 255 }, { 84, 86, 66, 255 }, { 120, 62, 40, 255 } };
        cloth( work[v] );
        harness( kit );
        armband( kit, s.m_accent, v == 1 ? BoneE::UPPER_R : BoneE::UPPER_L );
        for ( BoneE shin : { BoneE::SHIN_L, BoneE::SHIN_R } )
            kit.box( shin, GearE::CLOTH, Strap, { 0.0f, -0.02f, 0.06f }, { 0.062f, 0.075f, 0.035f }, 0.025f );
        if ( v == 1 )
            hood( kit, s.m_main, false );
        else if ( v == 2 )
        {
            // A head cloth, knotted, its tails down the neck.
            kit.turned( BoneE::HEAD, GearE::CLOTH, s.m_accent, { 0.0f, 0.165f, 0.0f }, { -0.12f, 0, 0 },
                        { { 0.118f, 0.0f }, { 0.12f, 0.055f }, { 0.085f, 0.11f }, { 0.0f, 0.125f } }, 18,
                        { 1.0f, 1.12f } );
            for ( float x : { -0.035f, 0.035f } )
                kit.box( BoneE::HEAD, GearE::CLOTH, s.m_accent, { x, 0.09f, -0.15f }, { 0.022f, 0.085f, 0.012f },
                         0.008f, { 0.45f, 0.0f, x * 4.0f } );
        }
        else
        {
            // Bare-headed, a welder's goggles pushed up.
            for ( float x : { -0.043f, 0.043f } )
                kit.turned( BoneE::HEAD, GearE::BRASS, WHITE, { x, 0.215f, 0.092f }, { PI * 0.5f - 0.45f, 0, 0 },
                            { { 0.03f, 0.0f }, { 0.032f, 0.035f }, { 0.0f, 0.03f } }, 10 );
        }
    }
    else if ( f == "security" )
    {
        // The militia: long rubber coats, flat caps, lantern and whistle on the chest.
        out.m_body = dockers[v];
        cloth( s.m_main );
        longCoat( kit, s, 0.40f, 0.02f, s.m_second, true );
        sleeves( kit, s.m_main );
        chestLamp( kit, s.m_light );
        armband( kit, s.m_accent, BoneE::UPPER_L );
        for ( BoneE shin : { BoneE::SHIN_L, BoneE::SHIN_R } )
            kit.turned( shin, GearE::DARK, WHITE, { 0.0f, -0.4f, 0.0f }, {}, { { 0.08f, 0.0f }, { 0.09f, 0.24f } },
                        12 );
        if ( !hooded ) flatCap( kit, s.m_second, s.m_accent, v );
    }
    else if ( f == "salvage" )
    {
        // Wreckers: patched suits, one arm out of another machine, magnet boots, a sack of what they took.
        out.m_body = hands[v];
        static const Color rags[3] = { { 150, 118, 66, 255 }, { 104, 108, 98, 255 }, { 142, 88, 60, 255 } };
        cloth( rags[v] );
        magnetBoots( kit, s.m_light );
        sleeves( kit, rags[v], v == 1, v != 1 );
        kit.box( BoneE::SPINE, GearE::CLOTH, s.m_second, { 0.09f, 0.3f, 0.15f }, { 0.075f, 0.08f, 0.015f }, 0.01f,
                 { 0, 0, 0.2f } );
        kit.box( v == 1 ? BoneE::THIGH_R : BoneE::THIGH_L, GearE::CLOTH, s.m_accent, { 0.0f, -0.21f, 0.085f },
                 { 0.065f, 0.09f, 0.022f }, 0.012f, { 0, 0, -0.25f } );
        // The odd arm: a great iron forearm with a claw, on the one side or the other.
        const BoneE up = v == 1 ? BoneE::UPPER_R : BoneE::UPPER_L, fo = v == 1 ? BoneE::FORE_R : BoneE::FORE_L;
        kit.box( up, GearE::RUST, WHITE, { 0.0f, -0.06f, 0.0f }, { 0.12f, 0.1f, 0.12f }, 0.05f );
        kit.box( fo, GearE::RUST, WHITE, { 0.0f, -0.14f, 0.0f }, { 0.095f, 0.13f, 0.095f }, 0.03f );
        kit.box( fo, GearE::DARK, WHITE, { 0.0f, -0.29f, 0.0f }, { 0.08f, 0.04f, 0.08f }, 0.02f );
        for ( float x : { -0.065f, 0.065f } )
            kit.tube( fo, GearE::METAL, WHITE,
                      { { x, -0.3f, 0.0f }, { x * 1.5f, -0.38f, 0.02f }, { x * 0.6f, -0.44f, 0.05f } }, 0.018f, 5 );
        kit.lamp( fo, s.m_light, { 0.0f, -0.12f, 0.098f }, { 0.02f, 0.05f, 0.008f } );
        if ( ask.m_kind == "baton" || ask.m_kind == "gunner" || ask.m_kind == "shield" )
            sack( kit, Canvas, v == 2 ? 1.2f : 1.0f, { v == 1 ? 0.07f : -0.07f, 0.34f, -0.3f } );
        if ( v == 0 )
        {
            // A welder's mask.
            kit.box( BoneE::HEAD, GearE::DARK, WHITE, { 0.0f, 0.12f, 0.125f }, { 0.115f, 0.13f, 0.03f }, 0.028f );
            kit.lamp( BoneE::HEAD, s.m_light, { 0.0f, 0.15f, 0.158f }, { 0.07f, 0.018f, 0.006f } );
            kit.turned( BoneE::HEAD, GearE::RUST, WHITE, { 0.0f, 0.2f, 0.0f }, {},
                        { { 0.122f, 0.0f }, { 0.1f, 0.075f }, { 0.0f, 0.095f } }, 14 );
        }
        else if ( v == 1 )
        {
            // A miner's helmet with its lamp.
            kit.turned( BoneE::HEAD, GearE::CLOTH, s.m_accent, { 0.0f, 0.18f, 0.0f }, {},
                        { { 0.17f, 0.0f }, { 0.13f, 0.025f }, { 0.11f, 0.1f }, { 0.0f, 0.125f } }, 16 );
            kit.lamp( BoneE::HEAD, { 4.0f, 3.6f, 2.6f, 0.0f }, { 0.0f, 0.235f, 0.135f }, { 0.032f, 0.032f, 0.018f } );
        }
        else
            hood( kit, { 70, 70, 62, 255 }, false );
    }
    else if ( f == "collegium" )
    {
        // Observers: a closed white coat to the shins, no face, one upright light.
        out.m_body = "soldier";
        cloth( s.m_main );
        if ( hooded ) return;
        longCoat( kit, s, 0.34f, -0.03f, s.m_main, false );
        kit.box( BoneE::SPINE, GearE::CLOTH, s.m_second, { 0.0f, 0.24f, 0.19f }, { 0.012f, 0.24f, 0.008f }, 0.004f );
        // The faceless cowl: a smooth egg, taller in some, with the slit of light.
        const float tall = v == 2 ? 1.14f : 1.0f;
        kit.turned( BoneE::HEAD, GearE::CLOTH, s.m_main, { 0.0f, -0.02f, 0.005f }, {},
                    { { 0.085f, 0.0f },
                      { 0.125f, 0.07f },
                      { 0.135f, 0.17f * tall },
                      { 0.11f, 0.27f * tall },
                      { 0.06f, 0.325f * tall },
                      { 0.0f, 0.34f * tall } },
                    20, { 1.0f, 1.12f } );
        // No face: a blank white plate closes the cowl, the light stands upright on it.
        kit.box( BoneE::HEAD, GearE::CLOTH, s.m_second, { 0.0f, 0.1f, 0.088f }, { 0.088f, 0.125f, 0.062f }, 0.055f );
        kit.lamp( BoneE::HEAD, s.m_light, { 0.0f, 0.12f, 0.156f }, { 0.011f, 0.098f, 0.008f } );
        if ( v == 1 )
            kit.turned( BoneE::SPINE, GearE::CLOTH, s.m_second, { 0.0f, 0.4f, -0.02f }, {},
                        { { 0.27f, 0.0f }, { 0.2f, 0.07f }, { 0.12f, 0.13f } }, 20, { 1.08f, 0.8f } );
    }
    else if ( f == "citizen" )
    {
        // The inspectorate: lacquer tabards to the thigh, high square caps with flaps, a seal.
        out.m_body = "soldier";
        cloth( s.m_second );
        kit.drape(
            s.m_main,
            { { 1.50f, 0.2f, 0.14f }, { 1.38f, 0.265f, 0.19f }, { 1.05f, 0.22f, 0.175f }, { 0.72f, 0.28f, 0.23f } } );
        kit.box( BoneE::HEAD, GearE::CLOTH, s.m_main, { 0.0f, 0.26f + 0.01f * v, -0.005f },
                 { 0.11f, 0.075f + 0.012f * v, 0.125f }, 0.03f );
        kit.box( BoneE::HEAD, GearE::CLOTH, s.m_accent, { 0.0f, 0.2f, 0.0f }, { 0.116f, 0.016f, 0.131f }, 0.01f );
        for ( float x : { -0.125f, 0.125f } )
            kit.box( BoneE::HEAD, GearE::CLOTH, s.m_main, { x, 0.11f, -0.01f }, { 0.016f, 0.09f, 0.065f }, 0.012f,
                     { 0, 0, x * 1.6f } );
        kit.lamp( BoneE::HEAD, s.m_light, { 0.0f, 0.265f, 0.122f }, { 0.03f, 0.03f, 0.008f } );
        kit.turned( BoneE::SPINE, GearE::BRASS, WHITE, { -0.08f, 0.33f, 0.19f }, { PI * 0.5f, 0, 0 },
                    { { 0.0f, 0.0f }, { 0.055f, 0.0f }, { 0.05f, 0.02f }, { 0.0f, 0.025f } }, 14 );
        kit.box( BoneE::PELVIS, GearE::CLOTH, Leather, { -0.27f, 0.0f, 0.02f }, { 0.05f, 0.13f, 0.1f }, 0.02f );
    }
    else if ( f == "harvest" )
    {
        // The company: oilskin coats to the knee, a sou'wester falling far down the back.
        out.m_body = dockers[v];
        cloth( { 52, 54, 46, 255 } );
        longCoat( kit, s, 0.52f, 0.03f, s.m_second, false );
        sleeves( kit, s.m_main );
        if ( !hooded )
        {
            kit.turned( BoneE::HEAD, GearE::CLOTH, s.m_main, { 0.0f, 0.175f, -0.035f }, { -0.28f, 0, 0 },
                        { { 0.19f, -0.015f }, { 0.125f, 0.015f }, { 0.11f, 0.08f }, { 0.0f, 0.12f } }, 18,
                        { 1.0f, 1.25f } );
            kit.box( BoneE::HEAD, GearE::CLOTH, s.m_main, { 0.0f, 0.075f, -0.17f }, { 0.12f, 0.09f, 0.015f }, 0.012f,
                     { 0.35f, 0, 0 } );
        }
        for ( BoneE shin : { BoneE::SHIN_L, BoneE::SHIN_R } )
            kit.turned( shin, GearE::DARK, WHITE, { 0.0f, -0.4f, 0.0f }, {}, { { 0.082f, 0.0f }, { 0.096f, 0.3f } },
                        12 );
        kit.lamp( BoneE::SPINE, s.m_light, { 0.1f, 0.38f, 0.205f }, { 0.022f, 0.022f, 0.01f } );
    }
    else
    {
        // The founders' guard: an old uniform with tails, a crested helmet, a sash.
        out.m_body = "soldier";
        cloth( s.m_main );
        kit.drape( s.m_main, { { 1.08f, 0.21f, 0.17f }, { 0.85f, 0.26f, 0.22f }, { 0.42f, 0.3f, 0.3f, 0.05f } }, 1.9f,
                   2.0f * PI - 1.9f );
        kit.tube( BoneE::SPINE, GearE::CLOTH, s.m_accent,
                  { { 0.17f, 0.49f, 0.1f }, { 0.05f, 0.3f, 0.19f }, { -0.15f, 0.08f, 0.15f }, { -0.19f, 0.02f, 0.0f } },
                  0.04f );
        kit.turned( BoneE::HEAD, GearE::BRASS, WHITE, { 0.0f, 0.15f, 0.0f }, {},
                    { { 0.145f, 0.0f }, { 0.125f, 0.04f }, { 0.11f, 0.11f }, { 0.0f, 0.15f } }, 18, { 1.0f, 1.1f } );
        for ( int i = 0; i < 9; ++i )
        {
            const float a = -1.1f + i * 0.3f;
            kit.box( BoneE::HEAD, GearE::CLOTH, s.m_accent, { 0.0f, 0.2f + 0.14f * cosf( a ), 0.15f * sinf( a ) },
                     { 0.022f, 0.05f, 0.03f }, 0.012f, { a, 0, 0 } );
        }
        for ( float x : { -1.0f, 1.0f } )
            kit.box( BoneE::SPINE, GearE::BRASS, WHITE, { x * 0.28f, 0.49f, 0.0f }, { 0.1f, 0.03f, 0.11f }, 0.025f,
                     { 0, 0, -x * 0.25f } );
    }
}

}   // namespace

bool hanseRecipe( const FigureAsk &ask, GearKit &kit, FigureRecipe &out )
{
    static const std::pair<const char *, Style> styles[] = {
        { "unbedingt", { { 66, 56, 48, 255 }, { 90, 84, 72, 255 }, { 196, 52, 34, 255 }, Red } },
        { "security", { { 36, 50, 78, 255 }, { 28, 38, 62, 255 }, { 214, 150, 40, 255 }, Amber } },
        { "salvage", { { 150, 118, 66, 255 }, { 70, 104, 112, 255 }, { 208, 148, 36, 255 }, Amber } },
        { "collegium", { { 224, 228, 232, 255 }, { 156, 164, 176, 255 }, { 120, 130, 146, 255 }, Cold } },
        { "citizen", { { 36, 138, 128, 255 }, { 96, 100, 104, 255 }, { 208, 180, 80, 255 }, Amber } },
        { "harvest", { { 164, 148, 46, 255 }, { 92, 96, 52, 255 }, { 150, 64, 30, 255 }, { 3.0f, 3.8f, 0.8f, 0 } } },
        { "founders", { { 46, 118, 98, 255 }, { 36, 70, 60, 255 }, { 168, 34, 40, 255 }, Green } }
    };
    const Style *s = nullptr;
    for ( const auto &[name, style] : styles )
        if ( ask.m_faction == name ) s = &style;
    static const char *const kinds[] = { "baton",     "gunner",    "shield", "heavy", "netter",      "pulser",
                                         "harpooner", "firebrand", "cloak",  "roper", "mirrorshield" };
    bool                     known = false;
    for ( const char *kind : kinds ) known = known || ask.m_kind == kind;
    if ( !s || !known ) return false;
    dress( kit, ask, *s, out );
    out.m_gear.m_weapon = false;
    out.m_gear.m_shield = false;
    const std::string &k = ask.m_kind;
    if ( k == "baton" || k == "roper" || k == "cloak" )
        handWeapon( kit, ask.m_faction, *s, ask.m_variant );
    else if ( k == "shield" )
    {
        handWeapon( kit, ask.m_faction, *s, ask.m_variant );
        shield( kit, ask.m_faction, *s );
    }
    else if ( k == "mirrorshield" )
    {
        handWeapon( kit, ask.m_faction, *s, ask.m_variant );
        mirrorFan( kit, *s );
    }
    else if ( k != "firebrand" )
        gun( kit, ask.m_faction, *s );
    if ( k == "heavy" ) heavyKit( kit, ask.m_faction, *s );
    kindKit( kit, k, *s );
    return true;
}

std::vector<FigureSheet> hanseSheets()
{
    return { { "unbedingt", { "baton", "gunner", "shield", "heavy", "netter", "firebrand" } },
             { "security", { "baton", "gunner", "shield", "heavy", "netter", "pulser", "firebrand" } },
             { "salvage", { "baton", "gunner", "shield", "heavy", "harpooner" } },
             { "collegium", { "baton", "gunner", "shield", "heavy", "cloak", "mirrorshield" } },
             { "citizen", { "baton", "gunner", "shield", "heavy", "pulser" } },
             { "harvest", { "baton", "gunner", "shield", "heavy", "harpooner" } },
             { "founders", { "baton", "gunner", "shield", "heavy", "roper" } } };
}

}   // namespace spaceopera

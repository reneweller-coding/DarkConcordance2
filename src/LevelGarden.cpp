/**
 * @file    LevelGarden.cpp
 * @brief   The gardens: edges of rock and thicket along the paths, a strip of garden behind them, forest beyond (and
 *          past the level's edge), paths of trodden earth along the route, and the Concordance's bred plants: parasol
 *          trees with glowing pods, lantern willows, coiled topiary, coral tubes, fronds, firs. Part 2 grows them in a
 *          style per place (`garden`): the Hanse's green park, Brandt's copper and violet forest, Tamar's greenhouses,
 *          the Mill's planters, the founders' decks.
 * @author  Rene Weller
 */

#include "Level.h"

#include "MeshBuilder.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <deque>

namespace spaceopera
{

namespace
{

const int DR[4] = { -1, 0, 1, 0 };   ///< north, east, south, west (as Level.cpp)
const int DC[4] = { 0, 1, 0, -1 };

constexpr int           GardenDepth = 3;     ///< wall cells this deep behind the edge are garden, deeper ones forest
constexpr int           Skirt = 12;          ///< cells of forest beyond the level's edge
constexpr int           CropSkirt = 6;       ///< cells of a greenhouse's rows beyond it
constexpr float         Step = 0.9f;         ///< how much higher each planter stands than the one before it (the Mill)
constexpr unsigned char Far = 250;           ///< farther than anything counts
constexpr float         BankReach = 1.35f;   ///< a pond's bank rises to the lawn this far out (a share of its radius)
constexpr float         PondDepth = 0.4f;    ///< how deep its hollow goes under the water in the middle

/** @brief Dice from a hash: the same plant every time the level is built. */
struct Dice
{
    unsigned m_s;
    float operator()()
    {
        m_s = m_s * 1664525u + 1013904223u;
        return ( m_s >> 8 ) * ( 1.0f / 16777216.0f );
    }
    float in( float a, float b ) { return a + ( b - a ) * ( *this )(); }
    int pick( int n ) { return std::min( n - 1, (int)( ( *this )() * n ) ); }
};

// The tints multiply the foliage's grey leaves (as linear colour): greens as dark as the hedges, the bred ones'
// violet, rust, bronze, silver-blue and magenta; the forest darker.
const Color Greens[] = {
    { 36, 95, 26, 255 }, { 44, 102, 60, 255 }, { 52, 110, 34, 255 }, { 30, 88, 52, 255 }, { 58, 104, 30, 255 }
};
const Color Exotics[] = {
    { 87, 51, 116, 255 }, { 124, 51, 29, 255 }, { 109, 80, 22, 255 }, { 60, 96, 125, 255 }, { 140, 36, 84, 255 }
};
const Color Darks[] = { { 26, 70, 26, 255 }, { 22, 64, 48, 255 }, { 34, 74, 30, 255 }, { 28, 60, 58, 255 } };
const Color DarkExotics[] = { { 58, 38, 82, 255 }, { 90, 40, 26, 255 }, { 40, 66, 92, 255 } };
// Coral tubes and blooms on the gravel's sand (its colour is orange: these bend it).
const Color   Corals[] = { { 125, 72, 212, 255 }, { 105, 36, 255, 255 }, { 145, 105, 64, 255 }, { 40, 52, 255, 255 } };
const Vector4 Pods[] = { { 2.6f, 1.4f, 0.35f, 0.0f }, { 0.5f, 2.4f, 2.6f, 0.0f }, { 2.2f, 0.7f, 3.0f, 0.0f } };

// A garden's blooms (the Hanse's, the night shift's, the founders'): red, white, yellow, blue, pink; a copper beech.
const Color Blooms[] = {
    { 150, 34, 30, 255 }, { 190, 186, 170, 255 }, { 165, 130, 28, 255 }, { 70, 64, 150, 255 }, { 165, 70, 104, 255 }
};
const Color Beeches[] = { { 74, 38, 34, 255 }, { 60, 44, 30, 255 } };
// Brandt: leaves that catch the orange star's light with other pigments, copper, plum and violet; gold and magenta
// among them; the forest darker.
const Color Coppers[] = {
    { 128, 56, 30, 255 }, { 104, 42, 66, 255 }, { 80, 42, 104, 255 }, { 146, 76, 32, 255 }, { 96, 32, 44, 255 }
};
const Color CopperOdd[] = { { 168, 118, 36, 255 }, { 62, 40, 126, 255 }, { 150, 40, 76, 255 } };
const Color CopperDarks[] = { { 74, 32, 22, 255 }, { 60, 28, 50, 255 }, { 46, 28, 68, 255 }, { 84, 42, 24, 255 } };
const Color CopperDarkOdd[] = { { 36, 22, 62, 255 }, { 100, 60, 20, 255 } };
// Fruit on the sand's grain (its colour is orange: these bend it).
const Color Fruit[] = { { 255, 44, 30, 255 }, { 255, 34, 24, 255 }, { 255, 96, 30, 255 }, { 120, 170, 60, 255 } };
const Color Trodden = { 255, 255, 255, 255 };   ///< a style with paths of trodden earth (alpha 0: none)
const Color Earth = { 64, 52, 74, 255 };        ///< Brandt's paths and the beds' tops: the sand darkened to earth

/** @brief A palette: its colours and how many. */
struct Palette
{
    const Color *m_c;
    int          m_n;
    Color operator()( Dice &dice ) const { return m_c[dice.pick( m_n )]; }
};
template <size_t N>
Palette pal( const Color ( &c )[N] )
{
    return { c, (int)N };
}

/** @brief A garden's look by its style (Level::gardenStyle). */
struct Flora
{
    Palette m_greens;         ///< the leaves
    Palette m_odd;            ///< the other colours: the bred ones', blooms, a pigment of its own
    Palette m_darks;          ///< the forest's crowns
    Palette m_darkOdd;        ///< ... a few of them
    float   m_oddShare;       ///< plants in the other colours
    float   m_darkOddShare;   ///< forest trees in them
    bool    m_glow;           ///< pods, lanterns' lights, lit tubes
    PlantE  m_trees[7];       ///< a garden's trees
    float   m_under[4];       ///< the garden's cells with bushes, fronds, tubes, beds of blooms (each a share)
    Color   m_path;           ///< alpha 0: no paths
};

const Flora &flora( GardenE style )
{
    using P = PlantE;
    static const Flora Bred = { pal( Greens ),
                                pal( Exotics ),
                                pal( Darks ),
                                pal( DarkExotics ),
                                0.22f,
                                0.12f,
                                true,
                                { P::PARASOL, P::PARASOL, P::LANTERN, P::ORBS, P::SPIRAL, P::CANOPY, P::FIR },
                                { 0.24f, 0.1f, 0.08f, 0.08f },
                                Trodden };
    static const Flora Hanse = { pal( Greens ),
                                 pal( Blooms ),
                                 pal( Darks ),
                                 pal( Beeches ),
                                 0.14f,
                                 0.08f,
                                 false,
                                 { P::CANOPY, P::ORBS, P::SPIRAL, P::FIR, P::ORBS, P::CANOPY, P::FIR },
                                 { 0.3f, 0.05f, 0.0f, 0.14f },
                                 Trodden };
    static const Flora Copper = { pal( Coppers ),
                                  pal( CopperOdd ),
                                  pal( CopperDarks ),
                                  pal( CopperDarkOdd ),
                                  0.25f,
                                  0.2f,
                                  false,
                                  { P::CANOPY, P::PARASOL, P::LANTERN, P::CANOPY, P::FIR, P::CANOPY, P::PARASOL },
                                  { 0.26f, 0.2f, 0.0f, 0.08f },
                                  Trodden };
    static const Flora Crops = { pal( Greens ),
                                 pal( Blooms ),
                                 pal( Darks ),
                                 pal( Beeches ),
                                 0.1f,
                                 0.0f,
                                 false,
                                 { P::BUSH, P::BUSH, P::BUSH, P::BUSH, P::BUSH, P::BUSH, P::BUSH },
                                 { 0.0f, 0.0f, 0.0f, 0.0f },
                                 Trodden };
    static const Flora Kept = { pal( Greens ),
                                pal( Blooms ),
                                pal( Darks ),
                                pal( Beeches ),
                                0.2f,
                                0.1f,
                                false,
                                { P::CANOPY, P::PARASOL, P::CANOPY, P::BUSH, P::PARASOL, P::CANOPY, P::FIR },
                                { 0.3f, 0.15f, 0.0f, 0.2f },
                                { 0, 0, 0, 0 } };
    switch ( style )
    {
    case GardenE::HANSE: return Hanse;
    case GardenE::COPPER: return Copper;
    case GardenE::GREENHOUSE: return Crops;
    case GardenE::TERRACES:
    case GardenE::DECKS: return Kept;
    default: return Bred;
    }
}

Vector3 up( float y )
{
    return { 0.0f, y, 0.0f };
}

/**
 * @brief The lawn's colour at a point (it multiplies the grass): large patches of lush dark grass, plain grass and dry
 *        straw, one function for all cells, so that no seams and no squares show.
 */
Color meadow( float x, float z, float shade = 1.0f )
{
    float t = 1.6f * ( 0.65f * smoothNoise( { x * 0.11f, 0.5f, z * 0.11f }, 71u ) +
                       0.35f * smoothNoise( { x * 0.31f, 2.5f, z * 0.31f }, 73u ) );
    t = Clamp( t, -1.0f, 1.0f );
    Vector3 lush = { 0.6f, 0.7f, 0.58f }, plain = { 0.86f, 0.86f, 0.82f }, dry = { 1.0f, 0.88f, 0.58f };
    Vector3 c = Vector3Scale( t < 0.0f ? Vector3Lerp( plain, lush, -t ) : Vector3Lerp( plain, dry, t ), shade );
    return { (unsigned char)( c.x * 255.0f ), (unsigned char)( c.y * 255.0f ), (unsigned char)( c.z * 255.0f ), 255 };
}

/**
 * @brief Leaf clusters on cards round a crown or a bush (an ellipsoid), mostly on its top and sides, each half out of
 *        it: the crown ends in leaves, not in a smooth skin. Lit as the crown: each corner's normal from its middle
 *        (the light runs smoothly over the cards instead of breaking on each), the underside and the cards deeper in
 *        darker (the colour's alpha, the ambient light's occlusion). `inner` more cards deeper in the crown fill it (on
 *        dice of their own: the shared dice, and so the plants after, stay as they were).
 */
void leaves( MeshBuilder &cards, Vector3 centre, Vector3 radii, float turn, int count, Color tone, Dice &dice,
             float scale = 0.42f, int inner = 0, MeshBuilder *deepCards = nullptr )
{
    if ( !deepCards ) inner = 0;
    float size = scale * ( radii.x + radii.z ) * 0.5f;
    Dice  deep{ dice.m_s ^ 0x9e3779b9u };
    for ( int k = 0; k < count + inner; ++k )
    {
        Dice   &dd = k < count ? dice : deep;
        float   th = acosf( dd.in( -0.5f, 1.0f ) ), ph = turn + dd.in( 0.0f, 6.28f );
        float   depth = k < count ? dd.in( 0.72f, 1.0f ) : dd.in( 0.45f, 0.75f );
        Vector3 d = { sinf( th ) * cosf( ph ), cosf( th ), sinf( th ) * sinf( ph ) };
        Vector3 p = Vector3Add( centre, { d.x * radii.x * depth, d.y * radii.y * depth, d.z * radii.z * depth } );
        Vector3 n = Vector3Normalize( { d.x / radii.x, d.y / radii.y, d.z / radii.z } );
        Vector3 t1 = Vector3Normalize(
            Vector3CrossProduct( n, fabsf( n.y ) < 0.9f ? Vector3{ 0.0f, 1.0f, 0.0f } : Vector3{ 1.0f, 0.0f, 0.0f } ) );
        Vector3 t2 = Vector3CrossProduct( n, t1 );
        float   roll = dd.in( 0.0f, 6.28f ), half = std::max( 0.25f, size * dd.in( 0.8f, 1.2f ) );
        Vector3 u =
            Vector3Scale( Vector3Add( Vector3Scale( t1, cosf( roll ) ), Vector3Scale( t2, sinf( roll ) ) ), half );
        Vector3 v =
            Vector3Scale( Vector3Add( Vector3Scale( t1, -sinf( roll ) ), Vector3Scale( t2, cosf( roll ) ) ), half );
        Vector3 corner[4] = { Vector3Add( Vector3Subtract( p, u ), v ), Vector3Add( Vector3Add( p, u ), v ),
                              Vector3Subtract( Vector3Add( p, u ), v ), Vector3Subtract( Vector3Subtract( p, u ), v ) };
        Vector3 normal[4];
        for ( int i = 0; i < 4; ++i )
        {
            Vector3 q = Vector3Subtract( corner[i], centre );
            normal[i] = Vector3Normalize(
                Vector3Add( Vector3Scale( Vector3Normalize( { q.x / radii.x, q.y / radii.y, q.z / radii.z } ), 0.8f ),
                            Vector3Scale( n, 0.2f ) ) );
        }
        // Lit from above, shaded below and inside (as the sky reaches a crown).
        float        ao = Clamp( 0.62f + 0.3f * d.y + 0.35f * ( depth - 0.72f ), 0.32f, 1.0f );
        MeshBuilder &to = k < count ? cards : *deepCards;
        // Each card one of the atlas's four clumps (tools/make_garden.py), a little lighter or darker, warmer or
        // cooler than its crown: from a hash of where it hangs (the dice, and so every plant after, stay as they were).
        unsigned h = (unsigned)(int)floorf( p.x * 7.3f ) * 73856093u ^ (unsigned)(int)floorf( p.y * 5.1f ) * 19349663u ^
                     (unsigned)(int)floorf( p.z * 7.9f ) * 83492791u;
        h = ( h ^ ( h >> 13 ) ) * 0x5bd1e995u;
        h ^= h >> 15;
        float lit = 0.84f + 0.3f * ( ( h >> 4 ) % 64u ) / 63.0f, warm = ( ( h >> 10 ) % 64u ) / 63.0f - 0.5f;
        auto  channel = [&]( unsigned char v, float k ) { return (unsigned char)Clamp( v * lit * k, 0.0f, 255.0f ); };
        to.m_color = { channel( tone.r, 1.0f + 0.1f * warm ), channel( tone.g, 1.0f + 0.03f * warm ),
                       channel( tone.b, 1.0f - 0.1f * warm ), (unsigned char)( ao * 255.0f ) };
        to.card( corner, normal, { 0.5f * ( h & 1u ), 0.5f * ( ( h >> 1 ) & 1u ) }, 0.5f );
        to.m_color = WHITE;
    }
}

/** @brief A crown core: the same colour, darker (the leaf cards round it carry its outline and its light). */
Color shaded( Color c, float k )
{
    return { (unsigned char)( c.r * k ), (unsigned char)( c.g * k ), (unsigned char)( c.b * k ), c.a };
}

/** @brief A tuft of grass: two cards crossed, standing on the ground (lit as the ground is, so that it sits in it). */
void tuft( MeshBuilder &blades, Vector3 at, float width, float height, float turn, Color tone )
{
    blades.m_color = tone;
    for ( int k = 0; k < 2; ++k )
    {
        float   a = turn + k * PI * 0.5f;
        Vector3 t = { cosf( a ) * width * 0.5f, 0.0f, sinf( a ) * width * 0.5f };
        blades.card( Vector3Add( Vector3Subtract( at, t ), up( height ) ),
                     Vector3Add( Vector3Add( at, t ), up( height ) ), Vector3Add( at, t ), Vector3Subtract( at, t ),
                     { 0.0f, 1.0f, 0.0f } );
    }
    blades.m_color = WHITE;
}

/** @brief A thin box from a to e (a strand, a stalk). */
void rod( MeshBuilder &b, Vector3 a, Vector3 e, float half )
{
    Vector3 z = Vector3Subtract( e, a );
    float   len = Vector3Length( z );
    if ( len < 1e-4f ) return;
    z = Vector3Scale( z, 1.0f / len );
    Vector3 x = fabsf( z.y ) > 0.99f ? Vector3{ 1.0f, 0.0f, 0.0f }
                                     : Vector3Normalize( Vector3CrossProduct( { 0.0f, 1.0f, 0.0f }, z ) );
    b.box( frame( x, Vector3CrossProduct( z, x ), z, Vector3Lerp( a, e, 0.5f ) ), { half, half, len * 0.5f } );
}

}   // namespace

GardenE Level::gardenStyle() const
{
    static const char *Names[] = { "none", "bred", "hanse", "copper", "greenhouse", "terraces", "decks" };
    std::string        w = word( "garden" );
    for ( int i = 0; i < 7; ++i )
        if ( w == Names[i] ) return (GardenE)i;
    // Part 1's rule: a park that keeps its hedges grows the bred gardens.
    bool park =
        std::any_of( m_zones.begin(), m_zones.end(), []( const Zone &z ) { return z.m_theme == ThemeE::PARK; } );
    bool own = std::any_of( m_wallTex.begin(), m_wallTex.end(), []( const auto &wt ) { return wt.first == "park"; } );
    return park && !own ? GardenE::BRED : GardenE::NONE;
}

PlantE Level::gardenTree( unsigned h ) const
{
    // (The bred gardens as in part 1: a tree by a path is never forest.)
    static const PlantE Bred[4] = { PlantE::PARASOL, PlantE::LANTERN, PlantE::ORBS, PlantE::SPIRAL };
    if ( m_gardenStyle == GardenE::BRED ) return Bred[h % 4];
    return flora( m_gardenStyle ).m_trees[h % 6];
}

int Level::garden( int r, int c ) const
{
    if ( r < 0 || c < 0 || r >= m_rows || c >= m_cols || m_garden.empty() ) return 0;
    return m_garden[(size_t)r * m_cols + c];
}

void Level::planGarden( bool on )
{
    size_t cells = (size_t)m_rows * m_cols;
    m_garden.assign( cells, 0 );
    m_ponds.clear();
    if ( !on ) return;
    // Each wall cell's distance to the nearest open cell (diagonals count: a hedge closes round a room's corners) and
    // that cell's place.
    std::vector<unsigned char> depth( cells, Far );
    std::vector<ThemeE>        owner( cells, ThemeE::SERVICE );
    std::deque<int>            todo;
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
            if ( cell( r, c ).m_kind != CellE::ROCK )
            {
                size_t i = (size_t)r * m_cols + c;
                depth[i] = 0;
                owner[i] = theme( r, c );
                todo.push_back( (int)i );
            }
    while ( !todo.empty() )
    {
        int i = todo.front();
        todo.pop_front();
        int r = i / m_cols, c = i % m_cols;
        for ( int dr = -1; dr <= 1; ++dr )
            for ( int dc = -1; dc <= 1; ++dc )
            {
                int nr = r + dr, nc = c + dc;
                if ( nr < 0 || nc < 0 || nr >= m_rows || nc >= m_cols ) continue;
                size_t n = (size_t)nr * m_cols + nc;
                if ( depth[n] != Far || cell( nr, nc ).m_kind != CellE::ROCK ) continue;
                depth[n] = (unsigned char)std::min( depth[i] + 1, Far - 1 );
                owner[n] = owner[i];
                todo.push_back( (int)n );
            }
    }
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
        {
            size_t i = (size_t)r * m_cols + c;
            // Behind the walls of the park's service rooms the garden goes on too (they stand in it as small houses).
            if ( depth[i] == 0 || depth[i] == Far || ( owner[i] != ThemeE::PARK && owner[i] != ThemeE::SERVICE ) ||
                 ( owner[i] == ThemeE::SERVICE && depth[i] < 2 ) )
                continue;
            // A hedge only where every open cell round it is park: the walls of a clinic or an arena stay walls.
            bool park = true;
            for ( int dr = -1; dr <= 1; ++dr )
                for ( int dc = -1; dc <= 1; ++dc )
                {
                    const Cell &k = cell( r + dr, c + dc );
                    if ( k.m_kind != CellE::ROCK &&
                         ( theme( r + dr, c + dc ) != ThemeE::PARK || k.m_kind == CellE::VOID ) )
                        park = false;
                }
            if ( park ) m_garden[i] = depth[i];
        }
    planPonds();

    // The paths along the route (the ways, planWays: through each corridor, across each room, kept to the middle of
    // the open floor); only in the park. Planned before the build: the lawn keeps its tufts off them.
    m_path.assign( cells, 0 );
    if ( m_way.size() != cells ) return;
    for ( size_t i = 0; i < cells; ++i )
    {
        int r = (int)( i / m_cols ), c = (int)( i % m_cols );
        if ( m_way[i] && theme( r, c ) == ThemeE::PARK && cell( r, c ).m_kind == CellE::FLOOR &&
             cell( r, c ).m_height == 0.0f )
            m_path[i] = 1;
    }
}

void Level::gardenCell( int r, int c, GardenKit &kit )
{
    const int      depth = garden( r, c );
    const Flora   &f = flora( m_gardenStyle );
    const Vector3  mid = { ( c + 0.5f ) * CellSize, 0.0f, ( r + 0.5f ) * CellSize };
    const unsigned h = hashCell( r, c, 501 );
    Dice           dice{ h };
    if ( m_gardenStyle == GardenE::TERRACES )
    {
        terrace( r, c, kit );
        return;
    }
    if ( depth == 1 && m_gardenStyle == GardenE::GREENHOUSE )
    {
        cropEdge( r, c, kit );
        return;
    }
    // A wall standing behind the garden (a house's, the street's beyond): ivy down from its top now and then.
    for ( int d = 0; d < 4; ++d )
    {
        int nr = r + DR[d], nc = c + DC[d];
        if ( nr < 0 || nc < 0 || nr >= m_rows || nc >= m_cols || cell( nr, nc ).m_kind != CellE::ROCK ||
             garden( nr, nc ) )
            continue;
        unsigned hv = hashCell( r, c * 4 + d, 553 );
        if ( hv % 5 >= 3 ) continue;
        Vector3 rim = { mid.x + DC[d] * CellSize * 0.5f, m_wallHeight, mid.z + DR[d] * CellSize * 0.5f };
        creeper( rim, { (float)-DC[d], 0.0f, (float)-DR[d] }, m_wallHeight * ( 0.45f + 0.12f * ( hv % 4 ) ), hv, kit );
    }
    if ( depth == 1 )
    {
        // The garden's edge by the paths, as out in the wild: stretches of rock (boulders heaped, now and then a crag)
        // and stretches of thicket (bushes, a tree among them), one or the other along the edge as a slow noise has
        // it. A dark core closes the gaps at the foot; the lumps of the cells beside run into each other.
        float turn = dice.in( 0.0f, 6.28f );
        lawn( r, c, kit );   // the ground under it (between the lumps it shows)
        // (Brandt's forest has fewer rocks: mostly thicket.)
        float rocks = m_gardenStyle == GardenE::COPPER ? 0.4f : -0.05f;
        if ( smoothNoise( { mid.x * 0.07f, 1.5f, mid.z * 0.07f }, 61u ) > rocks )
        {
            // Boulders wider than high, sunk into the ground, now and then one lying on the others or a crag.
            int g = 175 + (int)( h % 50 );
            for ( int i = 0; i < 2; ++i )
            {
                Vector3 rr = { dice.in( 0.95f, 1.3f ), dice.in( 0.7f, 1.25f ), dice.in( 0.8f, 1.1f ) };
                Vector3 p = { mid.x + dice.in( -0.2f, 0.2f ), rr.y * dice.in( 0.2f, 0.4f ),
                              mid.z + dice.in( -0.2f, 0.2f ) };
                if ( i == 1 && dice() < 0.4f )
                {
                    rr = Vector3Scale( rr, 0.65f );   // lying on the first
                    p.y += 0.9f;
                }
                else if ( dice() < 0.1f )
                {
                    rr = { 1.2f, dice.in( 1.7f, 2.2f ), 1.15f };   // a crag
                    p.y = rr.y * 0.45f;
                }
                kit.m_stone.m_color = { (unsigned char)g, (unsigned char)( g + 2 ), (unsigned char)( g - 8 ), 255 };
                // Few facets and strong lumps: a stone's planes and edges, not a smooth egg; its clefts dark, moss on
                // top (phase F3: they read as smooth grey blobs), some lumpier than others (by the cell's hash: the
                // dice stay as they were).
                kit.m_stone.blob( place( p, { dice.in( -0.35f, 0.35f ), turn + i * 1.7f, dice.in( -0.35f, 0.35f ) } ),
                                  rr, 0.3f + 0.08f * (float)( ( h >> ( 6 + i ) ) % 3 ), h + i, 4, true );
                stand( p, rr, p.y + rr.y );
                // Moss and a bush in the clefts on top of some.
                if ( dice() < 0.35f )
                {
                    Vector3 top = Vector3Add( p, up( rr.y * 0.75f ) );
                    Vector3 bush = { 0.55f, 0.4f, 0.55f };
                    Color   tone = f.m_greens( dice );
                    kit.m_foliage.m_color = tone;
                    kit.m_foliage.blob( place( top ), bush, 0.35f, h + 9u + i, 4 );
                    kit.m_foliage.m_color = WHITE;
                    leaves( kit.m_cards, top, bush, turn, 3, tone, dice );
                    stand( top, bush, top.y + bush.y );
                }
            }
            kit.m_stone.m_color = WHITE;
        }
        else
        {
            Color tone = dice() < f.m_oddShare * 0.7f ? f.m_odd( dice ) : f.m_greens( dice );
            for ( int i = 0; i < 2; ++i )
            {
                Vector3 rr = { dice.in( 0.85f, 1.05f ), dice.in( 0.9f, 1.4f ), dice.in( 0.85f, 1.05f ) };
                Vector3 p = { mid.x + dice.in( -0.25f, 0.25f ), rr.y * 0.65f, mid.z + dice.in( -0.25f, 0.25f ) };
                kit.m_foliage.m_color = shaded( tone, 0.62f );
                kit.m_foliage.blob( place( p, { 0.0f, turn + i, 0.0f } ), Vector3Scale( rr, 0.75f ), 0.35f, h + i, 5 );
                kit.m_foliage.m_color = WHITE;
                leaves( kit.m_cards, p, rr, turn, 10, tone, dice, 0.32f, 3, &kit.m_deep );
                stand( p, rr, p.y + rr.y );
            }
            // Now and then a tree in the thicket, its crown over the path.
            if ( h % 3 == 0 )
            {
                float pick = dice();
                plant( pick < 0.4f   ? PlantE::CANOPY
                       : pick < 0.7f ? PlantE::FIR
                                     : f.m_trees[1],
                       { mid.x, 0.0f, mid.z }, dice.in( 0.6f, 0.75f ), h, kit );
            }
        }
        kit.m_stone.m_color = WHITE;
        return;
    }
    // Behind the edge and in the forest: lawn (never walked on; only its top is ever seen; the crowns shade it).
    lawn( r, c, kit );
    if ( m_gardenStyle == GardenE::GREENHOUSE )
    {
        // Behind the first rows more of them across the greenhouse, a path of earth between each two; the far ones
        // plainer.
        if ( r % 2 == 0 )
            cropRow( { c * CellSize, 0.0f, mid.z }, { ( c + 1 ) * CellSize, 0.0f, mid.z }, 0.95f, h, kit,
                     depth <= GardenDepth );
        return;
    }
    if ( depth > GardenDepth )
    {
        // Forest: a tree to each block of two by two cells; deeper in, where only their tops are seen, plainer.
        if ( r % 2 == 0 && c % 2 == 0 )
        {
            Vector3 at = { mid.x + CellSize * 0.5f + dice.in( -0.7f, 0.7f ), 0.0f,
                           mid.z + CellSize * 0.5f + dice.in( -0.7f, 0.7f ) };
            {
                bool   near = depth <= GardenDepth + 2;
                float  size = dice.in( 0.9f, 1.2f );   // (taken before the kind, as the call that had both did)
                PlantE kind = near && dice() < 0.3f ? PlantE::FIR : PlantE::CANOPY;
                if ( !inPond( at, 1.2f ) ) plant( kind, at, size, h, kit, near );
            }
        }
        return;
    }
    // The garden: a tree in some blocks of three by three cells (at most one), else bushes, beds of blooms, fronds,
    // coral tubes, lawn.
    int      br = r - r % 3, bc = c - c % 3;
    unsigned bh = hashCell( br, bc, 503 );
    Vector3  at = { mid.x + dice.in( -0.45f, 0.45f ), 0.0f, mid.z + dice.in( -0.45f, 0.45f ) };
    if ( r == br + (int)( bh % 3 ) && c == bc + (int)( ( bh >> 4 ) % 3 ) && ( bh >> 8 ) % 10 < 7 )
    {
        float size = dice.in( 0.85f, 1.15f );
        if ( !inPond( at, 1.2f ) ) plant( f.m_trees[( bh >> 12 ) % 7], at, size, h, kit );
        return;
    }
    for ( int i = 0; i < 2; ++i )
    {
        // (The dice in the order the call they were arguments of took them, right to left: the tufts stay put.)
        float   a = dice.in( 0.0f, 6.28f ), t = dice.in( 0.4f, 0.7f ), w = dice.in( 0.55f, 0.85f );
        float   x = mid.x + dice.in( -0.9f, 0.9f );
        Vector3 p = { x, 0.0f, mid.z + dice.in( -0.9f, 0.9f ) };
        if ( !inPond( p, 0.2f ) ) tuft( kit.m_blades, p, w, t, a, meadow( mid.x, mid.z ) );
    }
    float               roll = dice(), share = 0.0f;
    static const PlantE Under[4] = { PlantE::BUSH, PlantE::FRONDS, PlantE::TUBES, PlantE::BED };
    static const float  Size[4][2] = { { 0.8f, 1.3f }, { 0.8f, 1.2f }, { 0.8f, 1.2f }, { 0.8f, 1.1f } };
    for ( int k = 0; k < 4; ++k )
    {
        share += f.m_under[k];
        if ( roll >= share ) continue;
        float size = dice.in( Size[k][0], Size[k][1] );
        // (Nothing grows in a pond: its reeds and stones are its own, gardenPonds.)
        if ( !inPond( at, 0.9f ) ) plant( Under[k], at, size, h, kit );
        break;
    }
    Dice more{ hashCell( r, c, 521 ) };
    for ( int i = 0; i < 3; ++i )
    {
        Vector3 p = { mid.x + more.in( -0.95f, 0.95f ), 0.0f, mid.z + more.in( -0.95f, 0.95f ) };
        float   w = more.in( 0.45f, 0.7f ), t = more.in( 0.25f, 0.5f ), a = more.in( 0.0f, 6.28f );
        if ( !inPond( p, 0.2f ) ) tuft( kit.m_lush, p, w, t, a, meadow( p.x, p.z ) );
    }
}

void Level::cropEdge( int r, int c, GardenKit &kit )
{
    const Vector3  mid = { ( c + 0.5f ) * CellSize, 0.0f, ( r + 0.5f ) * CellSize };
    const unsigned h = hashCell( r, c, 521 );
    // The sides seen from the path (as a hedge's).
    bool seen[4];
    int  first = -1;
    for ( int d = 0; d < 4; ++d )
    {
        int nr = r + DR[d], nc = c + DC[d];
        seen[d] = garden( nr, nc ) != 1 && !( nr >= 0 && nc >= 0 && nr < m_rows && nc < m_cols &&
                                              cell( nr, nc ).m_kind == CellE::ROCK && garden( nr, nc ) == 0 );
        if ( seen[d] && garden( nr, nc ) == 0 && first < 0 ) first = d;
    }
    // Two rows of tomatoes on their beds along the path, filling the cell (it is a wall: one comes no closer).
    bool    ns = first < 0 || DR[first] != 0;   // the path to the north or south: the rows run east-west
    Vector3 along = ns ? Vector3{ 1.0f, 0.0f, 0.0f } : Vector3{ 0.0f, 0.0f, 1.0f };
    Vector3 across = { along.z, 0.0f, along.x };
    for ( int k = 0; k < 2; ++k )
    {
        Vector3 m = Vector3Add( mid, Vector3Scale( across, k ? 0.5f : -0.5f ) );
        cropRow( Vector3Subtract( m, along ), Vector3Add( m, along ), 0.95f, h + 13u * k, kit );
    }
    lawn( r, c, kit );
    stand( mid, { 1.0f, 0.0f, 1.0f }, 2.1f );
}

void Level::cropRow( Vector3 a, Vector3 b, float width, unsigned h, GardenKit &kit, bool full )
{
    // A bed of planks with earth on it; over it a body of leaves (hidden under its clumps), stakes through them,
    // trusses of tomatoes on both sides, ripe and not.
    Dice    dice{ h * 2246822519u + 3266489917u };
    Vector3 d = Vector3Subtract( b, a );
    float   len = Vector3Length( d );
    if ( len < 0.1f ) return;
    Vector3 along = Vector3Scale( d, 1.0f / len ), across = { along.z, 0.0f, -along.x };
    Vector3 m = Vector3Lerp( a, b, 0.5f );
    Matrix  turn = frame( along, up( 1.0f ), across, { m.x, 0.0f, m.z } );
    auto    at = [&]( float u, float y, float v )
    {
        return Vector3Add( m,
                           Vector3Add( Vector3Scale( along, u ), Vector3Add( up( y ), Vector3Scale( across, v ) ) ) );
    };
    kit.m_bark.m_color = { 150, 112, 84, 255 };
    kit.m_bark.box( MatrixMultiply( MatrixTranslate( 0.0f, 0.17f, 0.0f ), turn ), { len * 0.5f, 0.19f, width * 0.5f } );
    kit.m_bark.m_color = WHITE;
    kit.m_gravel.m_color = Earth;
    kit.m_gravel.quad( at( -len * 0.5f, 0.37f, -width * 0.45f ), at( len * 0.5f, 0.37f, -width * 0.45f ),
                       at( len * 0.5f, 0.37f, width * 0.45f ), at( -len * 0.5f, 0.37f, width * 0.45f ) );
    MeshBuilder &leaf = kit.m_foliage;
    leaf.m_color = Greens[2];
    leaf.box( MatrixMultiply( MatrixTranslate( 0.0f, 1.0f, 0.0f ), turn ), { len * 0.5f, 0.62f, width * 0.27f } );
    int n = std::max( 2, (int)( len / 0.45f ) );
    for ( int i = 0; i < n; ++i )
    {
        float u = ( ( i + 0.5f ) / n - 0.5f ) * len;
        for ( int s = -1; s <= 1; s += 2 )
        {
            leaf.m_color = Greens[dice.pick( 5 )];
            float rr = dice.in( 0.26f, 0.38f );
            leaf.blob( MatrixMultiply( MatrixTranslate( u + dice.in( -0.1f, 0.1f ), dice.in( 0.6f, 1.5f ),
                                                        s * width * dice.in( 0.22f, 0.3f ) ),
                                       turn ),
                       { rr, rr * dice.in( 1.0f, 1.5f ), rr * 0.8f }, 0.4f, h + 7u * i + ( s > 0 ), 4 );
        }
        leaf.m_color = Greens[dice.pick( 5 )];
        leaf.blob( MatrixMultiply( MatrixTranslate( u, dice.in( 1.6f, 1.8f ), 0.0f ), turn ),
                   { 0.32f, 0.22f, width * 0.32f }, 0.4f, h + 53u * i, 4 );
        if ( !full ) continue;
        if ( i % 2 == 0 ) rod( kit.m_bark, at( u, 0.35f, 0.0f ), at( u, dice.in( 1.95f, 2.15f ), 0.0f ), 0.018f );
        for ( int s = -1; s <= 1; s += 2 )
        {
            if ( dice() < 0.3f ) continue;
            // A truss: a few round fruit hanging together, out of the leaves.
            Color   tone = Fruit[dice() < 0.8f ? dice.pick( 3 ) : 3];
            Vector3 truss = at( u + dice.in( -0.15f, 0.15f ), dice.in( 0.65f, 1.45f ), s * width * 0.48f );
            kit.m_gravel.m_color = tone;
            int k = 2 + dice.pick( 3 );
            for ( int q = 0; q < k; ++q )
            {
                float rr = dice.in( 0.045f, 0.065f );
                kit.m_gravel.blob(
                    place( Vector3Add( truss, { dice.in( -0.08f, 0.08f ), -0.07f * q, dice.in( -0.06f, 0.06f ) } ) ),
                    { rr, rr * 0.9f, rr }, 0.05f, h + q, 3 );
            }
        }
    }
    kit.m_gravel.m_color = WHITE;
    leaf.m_color = WHITE;
}

void Level::terrace( int r, int c, GardenKit &kit )
{
    // A planter of the park's walls, a step higher the farther it lies from the path, up to the hull's height (and
    // that near the level's edge, where nothing is to be seen beyond); earth on top, plants in it; leaves hang down
    // its fronts where the next one lies lower.
    const Vector3  mid = { ( c + 0.5f ) * CellSize, 0.0f, ( r + 0.5f ) * CellSize };
    const unsigned h = hashCell( r, c, 531 );
    Dice           dice{ h };
    auto           height = [&]( int rr, int cc ) -> float
    {
        if ( rr < 0 || cc < 0 || rr >= m_rows || cc >= m_cols ) return m_wallHeight;
        if ( cell( rr, cc ).m_kind != CellE::ROCK ) return 0.0f;
        int g = garden( rr, cc );
        if ( g == 0 || std::min( { rr, cc, m_rows - 1 - rr, m_cols - 1 - cc } ) < 2 ) return m_wallHeight;
        return std::min( m_wallHeight, Step * g );
    };
    float        top = height( r, c );
    MeshBuilder &wall = kit.m_park( r, c, true );
    wall.box( place( { mid.x, ( top - 0.5f ) * 0.5f, mid.z } ),
              { CellSize * 0.5f, ( top + 0.5f ) * 0.5f, CellSize * 0.5f } );
    stand( mid, { 1.0f, 0.0f, 1.0f }, top );
    float x0 = c * CellSize, z0 = r * CellSize, x1 = x0 + CellSize, z1 = z0 + CellSize, y = top + 0.01f;
    kit.m_park( r, c, false ).quad( { x0, y, z0 }, { x1, y, z0 }, { x1, y, z1 }, { x0, y, z1 } );
    for ( int d = 0; d < 4; ++d )
    {
        float below = height( r + DR[d], c + DC[d] );
        if ( below > top - 0.5f || dice() > 0.5f ) continue;
        Vector3 n = { (float)DC[d], 0.0f, (float)DR[d] };
        Vector3 rim = Vector3Add( mid, Vector3Scale( n, CellSize * 0.5f ) );
        rim.y = top;
        creeper( rim, n, top - below - 0.15f, h + 17u * d, kit );
    }
    Vector3 at = { mid.x + dice.in( -0.4f, 0.4f ), top, mid.z + dice.in( -0.4f, 0.4f ) };
    float   roll = dice();
    if ( roll < 0.12f && top < 3.0f )
        plant( dice() < 0.5f ? PlantE::CANOPY : PlantE::PARASOL, at, dice.in( 0.5f, 0.65f ), h, kit );
    else if ( roll < 0.45f )
        plant( PlantE::BUSH, at, dice.in( 0.6f, 0.9f ), h, kit );
    else if ( roll < 0.6f )
        plant( PlantE::FRONDS, at, dice.in( 0.6f, 0.85f ), h, kit );
    else if ( roll < 0.85f )
        plant( PlantE::BED, at, dice.in( 0.7f, 1.0f ), h, kit );
}

void Level::creeper( Vector3 rim, Vector3 n, float drop, unsigned h, GardenKit &kit )
{
    const Flora &f = flora( m_gardenStyle );
    Dice         dice{ h * 747796405u + 2891336453u };
    MeshBuilder &leaf = kit.m_foliage;
    Vector3      along = { n.z, 0.0f, -n.x };
    if ( drop < 0.2f ) return;
    // Clumps over the rim, half over the edge.
    int clumps = 2 + dice.pick( 2 );
    for ( int i = 0; i < clumps; ++i )
    {
        Vector3 p = Vector3Add( rim, Vector3Add( Vector3Scale( along, dice.in( -0.75f, 0.75f ) ),
                                                 Vector3Scale( n, dice.in( -0.1f, 0.12f ) ) ) );
        p.y += dice.in( 0.0f, 0.1f );
        leaf.m_color = dice() < f.m_oddShare ? f.m_odd( dice ) : f.m_greens( dice );
        leaf.blob( place( p, { 0.0f, dice.in( 0.0f, 6.28f ), 0.0f } ),
                   { dice.in( 0.3f, 0.5f ), dice.in( 0.2f, 0.32f ), dice.in( 0.3f, 0.45f ) }, 0.35f, h + i, 4 );
    }
    // Ivy flat on the face below it.
    int ivy = 1 + dice.pick( 2 );
    for ( int i = 0; i < ivy; ++i )
    {
        float   len = dice.in( 0.45f, 1.0f ) * std::min( drop, 3.0f );
        Vector3 p =
            Vector3Add( rim, Vector3Add( Vector3Scale( along, dice.in( -0.6f, 0.6f ) ), Vector3Scale( n, 0.05f ) ) );
        p.y -= len * 0.5f;
        leaf.m_color = f.m_greens( dice );
        leaf.blob( frame( along, up( 1.0f ), n, p ), { dice.in( 0.3f, 0.55f ), len * 0.5f, 0.1f }, 0.4f, h + 11u * i,
                   4 );
    }
    // Strands hanging lower, leaves along them.
    int strands = dice.pick( 3 );
    for ( int i = 0; i < strands; ++i )
    {
        Vector3 a =
            Vector3Add( rim, Vector3Add( Vector3Scale( along, dice.in( -0.8f, 0.8f ) ), Vector3Scale( n, 0.08f ) ) );
        float                len = dice.in( 0.5f, 1.0f ) * std::min( drop * 1.4f, 3.5f );
        std::vector<Vector3> path;
        for ( int k = 0; k <= 3; ++k )
        {
            float t = k / 3.0f;
            path.push_back(
                Vector3Add( a, Vector3Add( Vector3Scale( n, 0.06f + 0.1f * sinf( t * PI ) ), up( -len * t ) ) ) );
        }
        leaf.m_color = f.m_greens( dice );
        leaf.tube( path, { 0.03f, 0.025f, 0.02f, 0.015f }, 4 );
        for ( int k = 1; k <= 3; ++k )
        {
            float rr = dice.in( 0.09f, 0.15f );
            leaf.blob( place( Vector3Add( path[k], Vector3Scale( n, 0.05f ) ) ), { rr, rr * 1.3f, rr * 0.7f }, 0.3f,
                       h + 101u * i + k, 3 );
        }
    }
    leaf.m_color = WHITE;
}

void Level::lawn( int r, int c, GardenKit &kit, float shade )
{
    static const std::vector<float> Steps = { 0.0f, 1.0f, 2.0f };
    // By a pond the ground sinks into its hollow (on a finer grid): mud under the water, dark and wet up its bank.
    for ( size_t i = 0; i < m_ponds.size(); ++i )
    {
        const Vector4 &p = m_ponds[i];
        float          reach = std::max( p.z, p.w ) * 1.16f * BankReach;
        float          dx = std::max( { c * CellSize - p.x, 0.0f, p.x - ( c + 1 ) * CellSize } ),
                       dz = std::max( { r * CellSize - p.y, 0.0f, p.y - ( r + 1 ) * CellSize } );
        if ( dx * dx + dz * dz >= reach * reach ) continue;
        static const std::vector<float> Fine = { 0.0f, 0.25f, 0.5f, 0.75f, 1.0f, 1.25f, 1.5f, 1.75f, 2.0f };
        kit.m_park( r, c, false )
            .field(
                c * CellSize, r * CellSize, Fine,
                [this]( float x, float z )
                {
                    float wet;
                    return pondGround( x, z, wet );
                },
                [this, shade]( float x, float z )
                {
                    float   wet;
                    float   g = pondGround( x, z, wet );
                    Color   m = meadow( x, z, shade );
                    Vector3 mud = { 0.36f, 0.31f, 0.22f };
                    float   k = wet * ( 0.55f + 0.45f * Clamp( -g / 0.2f, 0.0f, 1.0f ) );
                    float   damp = 1.0f - 0.3f * fminf( wet * 2.0f, 1.0f );   // the bank darker as it gets wetter
                    return Color{ (unsigned char)Lerp( m.r * damp, mud.x * 255.0f, k ),
                                  (unsigned char)Lerp( m.g * damp, mud.y * 255.0f, k ),
                                  (unsigned char)Lerp( m.b * damp, mud.z * 255.0f, k ),
                                  (unsigned char)( 255.0f * ( 1.0f - 0.35f * wet ) ) };
                } );
        return;
    }
    kit.m_park( r, c, false )
        .field(
            c * CellSize, r * CellSize, Steps, []( float, float ) { return 0.0f; },
            [shade]( float x, float z ) { return meadow( x, z, shade ); } );
}

void Level::groundTop( int r, int c, float h, GardenKit &kit )
{
    const std::vector<int> &props = m_propsByCell[(size_t)r * m_cols + c];
    // How far a point is from the foot of what stands: the edge's rocks and bushes and the walls (cells), the things
    // in the room (props).
    auto foot = [&]( float x, float z, bool walls )
    {
        float d = 9.0f;
        if ( walls )
            for ( int dr = -1; dr <= 1; ++dr )
                for ( int dc = -1; dc <= 1; ++dc )
                {
                    int rr = r + dr, cc = c + dc;
                    if ( cell( rr, cc ).m_kind != CellE::ROCK ) continue;
                    float ax = cc * CellSize, az = rr * CellSize;
                    float dx = std::max( { ax - x, 0.0f, x - ax - CellSize } ),
                          dz = std::max( { az - z, 0.0f, z - az - CellSize } );
                    d = std::min( d, sqrtf( dx * dx + dz * dz ) );
                }
        for ( int i : props )
            d = std::min( d, Vector2Distance( { x, z }, { m_props[i].m_pos.x, m_props[i].m_pos.z } ) -
                                 m_props[i].m_radius );
        return d;
    };
    Vector3 sight = m_sight[(size_t)r * m_cols + c];
    bool    crowned = sight.y < sight.z;   // a crown above
    // The lawn's top in its patches; by a path a little trodden, drier and darker; at the foot of what stands darker
    // (the sky does not reach in there; painted into the ground as Dark Alliance's are), darker too under a crown.
    auto colour = [&]( float x, float z )
    {
        Color m = meadow( x, z );
        float ao = 1.0f - 0.38f * ( 1.0f - Clamp( foot( x, z, true ) / 1.1f, 0.0f, 1.0f ) );
        ao *= crowned ? 0.86f : 1.0f;
        m = { (unsigned char)( m.r * ao ), (unsigned char)( m.g * ao ), (unsigned char)( m.b * ao ), 255 };
        float near = 9.0f;
        for ( int dr = -1; dr <= 1; ++dr )
            for ( int dc = -1; dc <= 1; ++dc )
            {
                int rr = (int)floorf( z / CellSize ) + dr, cc = (int)floorf( x / CellSize ) + dc;
                if ( rr < 0 || cc < 0 || rr >= m_rows || cc >= m_cols || !m_path[(size_t)rr * m_cols + cc] ) continue;
                near = std::min( near,
                                 Vector2Distance( { x, z }, { ( cc + 0.5f ) * CellSize, ( rr + 0.5f ) * CellSize } ) );
            }
        float   t = Clamp( 1.0f - ( near - 1.0f ) / 1.4f, 0.0f, 1.0f ) * 0.45f;
        Vector3 trodden = { 0.8f, 0.68f, 0.48f };
        return Color{ (unsigned char)Lerp( m.r, trodden.x * 255.0f, t ),
                      (unsigned char)Lerp( m.g, trodden.y * 255.0f, t ),
                      (unsigned char)Lerp( m.b, trodden.z * 255.0f, t ), 255 };
    };
    // Finer by what stands (the shadow at its foot is a metre wide), plain elsewhere.
    bool near = !props.empty();
    for ( int dr = -1; dr <= 1; ++dr )
        for ( int dc = -1; dc <= 1; ++dc ) near = near || cell( r + dr, c + dc ).m_kind == CellE::ROCK;
    static const std::vector<float> Plain = { 0.0f, 1.0f, 2.0f }, Fine = { 0.0f, 0.4f, 0.8f, 1.2f, 1.6f, 2.0f };
    kit.m_park( r, c, false )
        .field( c * CellSize, r * CellSize, near ? Fine : Plain, [h]( float, float ) { return h; }, colour );
    // Tufts of grass, more by the edges than in the middle, none on the path, none in what stands.
    if ( m_path[(size_t)r * m_cols + c] ) return;
    Dice dice{ hashCell( r, c, 513 ) };
    int  edge = 0;
    for ( int d = 0; d < 4; ++d ) edge += garden( r + DR[d], c + DC[d] ) == 1;
    int n = 1 + dice.pick( 3 ) + edge * 2;
    for ( int i = 0; i < n; ++i )
    {
        Vector3 p = { ( c + dice.in( 0.1f, 0.9f ) ) * CellSize, h, ( r + dice.in( 0.1f, 0.9f ) ) * CellSize };
        if ( foot( p.x, p.z, false ) < 0.2f ) continue;
        tuft( kit.m_blades, p, dice.in( 0.5f, 0.8f ), dice.in( 0.35f, 0.65f ), dice.in( 0.0f, 6.28f ),
              colour( p.x, p.z ) );
    }
    // On middle and high more of them, shorter, the lawn thicker by the edges (their own dice: the first stay).
    Dice more{ hashCell( r, c, 519 ) };
    int  extra = 2 + more.pick( 3 ) + edge;
    for ( int i = 0; i < extra; ++i )
    {
        Vector3 p = { ( c + more.in( 0.05f, 0.95f ) ) * CellSize, h, ( r + more.in( 0.05f, 0.95f ) ) * CellSize };
        float   w = more.in( 0.4f, 0.65f ), t = more.in( 0.22f, 0.45f ), a = more.in( 0.0f, 6.28f );
        if ( foot( p.x, p.z, false ) < 0.2f ) continue;
        tuft( kit.m_lush, p, w, t, a, colour( p.x, p.z ) );
    }
}

void Level::hedgeFoot( int r, int c, int d, GardenKit &kit )
{
    // Low and flat: the hero's feet go through them like through tall grass (none in front of a greenhouse's beds).
    if ( m_gardenStyle == GardenE::GREENHOUSE ) return;
    const Flora &f = flora( m_gardenStyle );
    Dice         dice{ hashCell( r, c * 4 + d, 511 ) };
    if ( dice() > 0.45f ) return;
    Vector3 n = { (float)-DC[d], 0.0f, (float)-DR[d] }, along = { n.z, 0.0f, -n.x };
    Vector3 face = { ( c + 0.5f + DC[d] * 0.5f ) * CellSize, 0.0f, ( r + 0.5f + DR[d] * 0.5f ) * CellSize };
    Color   bloom = dice() < 0.35f ? f.m_odd( dice ) : f.m_greens( dice );
    int     n2 = 2 + dice.pick( 3 );
    for ( int i = 0; i < n2; ++i )
    {
        float   rr = dice.in( 0.18f, 0.3f );
        Vector3 p = Vector3Add( face, Vector3Add( Vector3Scale( n, dice.in( 0.1f, 0.3f ) ),
                                                  Vector3Scale( along, dice.in( -0.8f, 0.8f ) ) ) );
        p.y = rr * 0.25f;
        kit.m_foliage.m_color = i % 2 ? bloom : f.m_greens( dice );
        kit.m_foliage.blob( place( p, { 0.0f, dice.in( 0.0f, 6.28f ), 0.0f } ), { rr, rr * 0.6f, rr }, 0.3f, dice.m_s,
                            3 );
    }
    kit.m_foliage.m_color = WHITE;
}

void Level::gardenEdges( GardenKit &kit )
{
    if ( m_gardenStyle == GardenE::DECKS )
    {
        // The founders' decks: along their edges over the void plants have grown over the rim and hang down the hull;
        // low clumps on the earth by the edge.
        for ( int r = 0; r < m_rows; ++r )
            for ( int c = 0; c < m_cols; ++c )
            {
                const Cell &k = cell( r, c );
                if ( k.m_kind != CellE::FLOOR || k.m_height != 0.0f || theme( r, c ) != ThemeE::HULLGARDEN ) continue;
                for ( int d = 0; d < 4; ++d )
                {
                    if ( cell( r + DR[d], c + DC[d] ).m_kind != CellE::VOID ) continue;
                    unsigned h = hashCell( r, c * 4 + d, 541 );
                    if ( h % 100 >= 60 ) continue;
                    Vector3 n = { (float)DC[d], 0.0f, (float)DR[d] };
                    Vector3 rim = { ( c + 0.5f + DC[d] * 0.5f ) * CellSize, 0.0f,
                                    ( r + 0.5f + DR[d] * 0.5f ) * CellSize };
                    creeper( rim, n, 1.2f, h, kit );
                }
            }
        return;
    }
    // Beyond the level's edge where a garden reaches it: more forest (a greenhouse's rows), so that the land of the
    // ring far below does not show at the edge. (The Mill's planters rise to the hull there.)
    if ( m_gardenStyle == GardenE::TERRACES ) return;
    for ( int r = -Skirt; r < m_rows + Skirt; ++r )
        for ( int c = -Skirt; c < m_cols + Skirt; ++c )
        {
            if ( r >= 0 && c >= 0 && r < m_rows && c < m_cols ) continue;
            int er = std::clamp( r, 0, m_rows - 1 ), ec = std::clamp( c, 0, m_cols - 1 );
            if ( garden( er, ec ) == 0 ) continue;
            Vector3 mid = { ( c + 0.5f ) * CellSize, 0.0f, ( r + 0.5f ) * CellSize };
            if ( m_gardenStyle == GardenE::GREENHOUSE )
            {
                if ( std::max( abs( r - er ), abs( c - ec ) ) > CropSkirt ) continue;
                lawn( r, c, kit );
                if ( ( r & 1 ) == 0 )
                    cropRow( { c * CellSize, 0.0f, mid.z }, { ( c + 1 ) * CellSize, 0.0f, mid.z }, 0.95f,
                             hashCell( r + 400, c + 400, 501 ), kit, false );
                continue;
            }
            lawn( r, c, kit );
            if ( ( r & 1 ) || ( c & 1 ) ) continue;
            Dice    dice{ hashCell( r, c, 501 ) };
            Vector3 at = { mid.x + CellSize * 0.5f + dice.in( -0.7f, 0.7f ), 0.0f,
                           mid.z + CellSize * 0.5f + dice.in( -0.7f, 0.7f ) };
            bool    near = garden( er, ec ) <= GardenDepth + 1 && std::max( abs( r - er ), abs( c - ec ) ) <= 2;
            plant( PlantE::CANOPY, at, dice.in( 0.9f, 1.25f ), dice.m_s, kit, near );
        }
}

void Level::gardenPaths( const LevelSurfaces &s )
{
    // Decals of trodden earth along the paths, one to a cell and wider than it, turned every which way and fading at
    // their rims (the next one's covers the gap); here and there a patch of earth in the grass.
    if ( !s.m_decals || m_path.empty() || flora( m_gardenStyle ).m_path.a == 0 ) return;
    int earth[2] = { -1, -1 };
    for ( size_t i = 0; i < s.m_decals->size(); ++i )
        for ( int k = 0; k < 2; ++k )
            if ( ( *s.m_decals )[i].m_name == ( k ? "path_2" : "path_1" ) ) earth[k] = (int)i;
    if ( earth[0] < 0 || earth[1] < 0 ) return;
    // Decals write their depth: two at one height fight over it where they overlap. So each has a height of its own
    // among those it may overlap (one reaches at most 1.4 m from its middle; those of one height lie four half cells
    // apart), the second kind all above the first, and both above the place's other floor decals (0.012-0.018 m);
    // laid from low to high, as they are drawn (by kind, then in order), each lies on what was drawn before it.
    std::vector<std::pair<float, Decal>> laid;
    auto                                 lay = [&]( int r, int c, float size, Dice &dice, float dr, float dc )
    {
        float   x = ( c + 0.5f + dc + dice.in( -0.12f, 0.12f ) ) * CellSize;
        float   z = ( r + 0.5f + dr + dice.in( -0.12f, 0.12f ) ) * CellSize;
        float   yaw = dice.in( 0.0f, 6.28f ), half = size * 0.5f;
        int     kind = dice.pick( 2 );
        int     hr = 2 * r + ( dr > 0.0f ? 1 : 0 ), hc = 2 * c + ( dc > 0.0f ? 1 : 0 );
        float   y = 0.019f + 0.0065f * kind + 0.0004f * (float)( ( hr & 3 ) * 4 + ( hc & 3 ) );
        Vector3 mid = { x, y, z };
        Vector3 right = { cosf( yaw ) * half, 0.0f, sinf( yaw ) * half };
        Vector3 down = { -sinf( yaw ) * half, 0.0f, cosf( yaw ) * half };
        Decal   d;
        d.m_def = earth[kind];
        d.m_corner[0] = Vector3Subtract( Vector3Subtract( mid, right ), down );
        d.m_corner[1] = Vector3Subtract( Vector3Add( mid, right ), down );
        d.m_corner[2] = Vector3Add( Vector3Add( mid, right ), down );
        d.m_corner[3] = Vector3Add( Vector3Subtract( mid, right ), down );
        d.m_cut = false;
        laid.push_back( { y, d } );
    };
    auto onPath = [&]( int r, int c )
    { return r >= 0 && c >= 0 && r < m_rows && c < m_cols && m_path[(size_t)r * m_cols + c]; };
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
        {
            Dice dice{ hashCell( r, c, 517 ) };
            if ( onPath( r, c ) )
            {
                lay( r, c, dice.in( 2.4f, 2.8f ), dice, 0.0f, 0.0f );
                // and halfway to the next cell of the path, so that the way has no gaps
                for ( int d = 1; d <= 2; ++d )
                    if ( onPath( r + DR[d], c + DC[d] ) )
                        lay( r, c, dice.in( 2.2f, 2.6f ), dice, DR[d] * 0.5f, DC[d] * 0.5f );
            }
            else if ( theme( r, c ) == ThemeE::PARK && cell( r, c ).m_kind == CellE::FLOOR && dice() < 0.035f )
                lay( r, c, dice.in( 1.3f, 2.0f ), dice, 0.0f, 0.0f );
        }
    std::stable_sort( laid.begin(), laid.end(), []( const auto &a, const auto &b ) { return a.first < b.first; } );
    for ( const auto &l : laid ) m_decals.push_back( l.second );
}

void Level::plant( PlantE kind, Vector3 at, float s, unsigned h, GardenKit &kit, bool full )
{
    const Flora &f = flora( m_gardenStyle );
    Dice         dice{ h * 2654435761u + 977u };
    MeshBuilder &leaf = kit.m_foliage, &bark = kit.m_bark;
    int          r = (int)floorf( at.z / CellSize ), c = (int)floorf( at.x / CellSize );
    auto         glow = [&]( Vector3 p, float half, Vector4 colour )
    { kit.m_glows.push_back( { p, { half, half * 1.3f, half }, colour, true } ); };
    // A trunk from the foot to `top`, bending through `bend` (sideways at its middle), thinner upwards.
    auto trunk = [&]( Vector3 top, Vector3 bend, float r0, float r1, int sides )
    {
        std::vector<Vector3> p;
        std::vector<float>   rad;
        for ( int i = 0; i <= 4; ++i )
        {
            float t = i / 4.0f;
            p.push_back( Vector3Add( Vector3Lerp( at, top, t ), Vector3Scale( bend, sinf( t * PI ) ) ) );
            rad.push_back( Lerp( r0, r1, t ) );
        }
        p.front().y -= 0.2f;   // into the ground
        bark.tube( p, rad, sides );
    };
    bool odd = dice() < f.m_oddShare;   // one of the other colours rather than green
    switch ( kind )
    {
    case PlantE::PARASOL:
    {
        // A slender trunk, a few short branches spreading at its top, a wide flat crown over them, pods glowing under
        // its rim.
        Vector3 top =
            Vector3Add( at, { dice.in( -0.5f, 0.5f ) * s, dice.in( 3.3f, 4.2f ) * s, dice.in( -0.5f, 0.5f ) * s } );
        trunk( top, { dice.in( -0.3f, 0.3f ) * s, 0.0f, dice.in( -0.3f, 0.3f ) * s }, 0.22f * s, 0.13f * s, 7 );
        leaf.m_color = odd ? f.m_odd( dice ) : f.m_greens.m_c[( 1 + dice.pick( 3 ) ) % f.m_greens.m_n];
        float turn = dice.in( 0.0f, 6.28f );
        int   n = 3 + dice.pick( 3 );
        for ( int k = 0; k < n; ++k )
        {
            float   a = turn + k * 2.0f * PI / n + dice.in( -0.3f, 0.3f ), reach = dice.in( 1.1f, 1.6f ) * s;
            Vector3 tip = Vector3Add( top, { cosf( a ) * reach, dice.in( 0.3f, 0.6f ) * s, sinf( a ) * reach } );
            bark.tube( { Vector3Subtract( top, up( 0.5f * s ) ), Vector3Lerp( top, tip, 0.5f ), tip },
                       { 0.09f * s, 0.06f * s, 0.035f * s }, 5 );
            Color tone = leaf.m_color;
            leaf.m_color = shaded( tone, 0.6f );
            leaf.blob( place( Vector3Add( tip, up( 0.2f * s ) ), { 0.0f, a, 0.0f } ),
                       { 0.72f * s, 0.28f * s, 0.68f * s }, 0.35f, h + k, 5 );
            leaf.m_color = tone;
            leaves( kit.m_cards, Vector3Add( tip, up( 0.2f * s ) ), { 1.1f * s, 0.42f * s, 1.0f * s }, a, 9, tone, dice,
                    0.3f, 3, &kit.m_deep );
            hang( tip, { 1.1f * s, 0.42f * s, 1.0f * s }, tip.y - 0.2f * s, tip.y + 0.65f * s );
        }
        Color tone = leaf.m_color;
        leaf.m_color = shaded( tone, 0.6f );
        leaf.blob( place( Vector3Add( top, up( 0.45f * s ) ), { 0.0f, turn, 0.0f } ),
                   { 1.85f * s, 0.4f * s, 1.75f * s }, 0.3f, h, 7 );
        leaf.m_color = tone;
        leaves( kit.m_cards, Vector3Add( top, up( 0.45f * s ) ), { 2.5f * s, 0.6f * s, 2.4f * s }, turn, 30, tone, dice,
                0.24f, 10, &kit.m_deep );
        hang( top, { 2.5f * s, 0.55f * s, 2.4f * s }, top.y + 0.1f * s, top.y + 1.0f * s );
        leaf.m_color = WHITE;
        if ( !f.m_glow ) break;
        Vector4 pod = Pods[dice.pick( 3 )];
        for ( int k = 0; k < 6; ++k )
        {
            float a = dice.in( 0.0f, 6.28f ), d = dice.in( 1.0f, 2.1f ) * s;
            glow( Vector3Add( top, { cosf( a ) * d, dice.in( -0.6f, -0.1f ) * s, sinf( a ) * d } ), 0.07f * s, pod );
        }
        break;
    }
    case PlantE::LANTERN:
    {
        // A bent trunk under a dome of leaves (the bred ones' silvery); strands hang from its rim, a light at each end
        // of the bred ones'.
        Vector3 top =
            Vector3Add( at, { dice.in( -0.3f, 0.3f ) * s, dice.in( 2.7f, 3.3f ) * s, dice.in( -0.3f, 0.3f ) * s } );
        trunk( top, { dice.in( -0.5f, 0.5f ) * s, 0.0f, dice.in( -0.5f, 0.5f ) * s }, 0.2f * s, 0.12f * s, 7 );
        Color tone = odd ? f.m_odd( dice ) : ( f.m_glow ? Color{ 74, 82, 98, 255 } : f.m_greens( dice ) );
        leaf.m_color = shaded( tone, 0.58f );
        leaf.blob( place( Vector3Add( top, up( 0.3f * s ) ), { 0.0f, dice.in( 0.0f, 6.28f ), 0.0f } ),
                   { 1.3f * s, 0.72f * s, 1.3f * s }, 0.3f, h, 6 );
        leaf.m_color = tone;
        leaves( kit.m_cards, Vector3Add( top, up( 0.3f * s ) ), { 1.75f * s, 1.0f * s, 1.75f * s }, 0.0f, 22, tone,
                dice, 0.26f, 9, &kit.m_deep );
        hang( top, { 1.75f * s, 1.0f * s, 1.75f * s }, top.y - 0.5f * s, top.y + 1.3f * s );
        Vector4 light = Pods[1 + dice.pick( 2 )];
        int     n = 10 + dice.pick( 5 );
        for ( int k = 0; k < n; ++k )
        {
            float   a = k * 2.0f * PI / n + dice.in( -0.15f, 0.15f ), d = dice.in( 1.3f, 1.65f ) * s;
            Vector3 root = Vector3Add( top, { cosf( a ) * d, -0.2f * s, sinf( a ) * d } );
            Vector3 end =
                Vector3Add( root, { cosf( a ) * 0.2f * s, -dice.in( 1.0f, 1.9f ) * s, sinf( a ) * 0.2f * s } );
            rod( leaf, root, end, 0.022f * s );
            if ( f.m_glow ) glow( end, 0.055f * s, light );
        }
        leaf.m_color = WHITE;
        break;
    }
    case PlantE::SPIRAL:
    {
        // A coil of clipped leaves wound up round a stalk, a ball on top.
        MeshBuilder &hedge = kit.m_park( r, c, true );
        float        hgt = dice.in( 2.4f, 3.2f ) * s, phase = dice.in( 0.0f, 6.28f ), turns = dice.in( 2.3f, 3.0f );
        bark.tube( { at, Vector3Add( at, up( hgt ) ) }, { 0.07f * s, 0.05f * s }, 6 );
        std::vector<Vector3> coil;
        std::vector<float>   rad;
        for ( int i = 0; i <= 40; ++i )
        {
            float t = i / 40.0f, a = phase + t * turns * 2.0f * PI, R = ( 0.62f - 0.45f * t ) * s;
            coil.push_back( Vector3Add( at, { cosf( a ) * R, 0.3f * s + t * ( hgt - 0.5f * s ), sinf( a ) * R } ) );
            rad.push_back( ( 0.3f - 0.17f * t ) * s );
        }
        hedge.m_color = { 220, 235, 215, 255 };
        hedge.tube( coil, rad, 7 );
        hedge.blob( place( Vector3Add( at, up( hgt ) ) ), { 0.26f * s, 0.26f * s, 0.26f * s }, 0.1f, h, 5 );
        stand( at, { 0.62f * s, 0.0f, 0.62f * s }, hgt + 0.26f * s );
        hedge.m_color = WHITE;
        break;
    }
    case PlantE::ORBS:
    {
        // Balls of clipped leaves stacked on a straight trunk.
        MeshBuilder &hedge = kit.m_park( r, c, true );
        bark.tube( { Vector3Subtract( at, up( 0.2f ) ), Vector3Add( at, up( 2.7f * s ) ) }, { 0.12f * s, 0.07f * s },
                   7 );
        const float ys[3] = { 1.05f, 1.95f, 2.7f }, rs[3] = { 0.8f, 0.6f, 0.4f };
        hedge.m_color = { 215, 230, 210, 255 };
        for ( int i = 0; i < 3; ++i )
            hedge.blob( place( Vector3Add( at, up( ys[i] * s ) ), { 0.0f, i * 1.3f, 0.0f } ),
                        { rs[i] * s, rs[i] * 0.92f * s, rs[i] * s }, 0.1f, h + i, 7 );
        stand( at, { 0.8f * s, 0.0f, 0.8f * s }, 3.1f * s );
        hedge.m_color = WHITE;
        break;
    }
    case PlantE::TUBES:
    {
        // Open tubes of a coral's colour, flaring at their mouths; some lit inside.
        Color tone = Corals[dice.pick( 4 )];
        int   n = 5 + dice.pick( 5 );
        kit.m_gravel.m_color = tone;
        for ( int k = 0; k < n; ++k )
        {
            float   a = dice.in( 0.0f, 6.28f ), d = dice.in( 0.0f, 0.45f ) * s;
            Vector3 foot = Vector3Add( at, { cosf( a ) * d, 0.0f, sinf( a ) * d } );
            float tall = dice.in( 0.45f, 1.5f ) * s, r0 = dice.in( 0.06f, 0.11f ) * s, r1 = r0 * dice.in( 1.5f, 2.2f );
            kit.m_gravel.lathe( place( foot, { cosf( a ) * 0.15f, 0.0f, sinf( a ) * 0.15f } ),
                                { { 0.0f, -0.1f },
                                  { r0, -0.1f },
                                  { r0 * 0.85f, tall * 0.55f },
                                  { r1, tall },
                                  { r1 * 0.8f, tall },
                                  { r1 * 0.55f, tall - 0.12f * s } },
                                7 );
            if ( dice() < 0.35f && f.m_glow )
                glow( Vector3Add( foot, { cosf( a ) * 0.15f * tall, tall - 0.06f * s, sinf( a ) * 0.15f * tall } ),
                      r1 * 0.45f, { 2.4f, 0.5f, 1.2f, 0.0f } );
        }
        kit.m_gravel.m_color = WHITE;
        stand( at, { 0.5f * s, 0.0f, 0.5f * s }, 1.5f * s );
        break;
    }
    case PlantE::FRONDS:
    {
        // Long blades out of the ground, rising and drooping at their tips; a ridge down each.
        leaf.m_color = odd ? f.m_odd.m_c[dice.pick( std::min( 3, f.m_odd.m_n ) )] : f.m_greens( dice );
        int   n = 7 + dice.pick( 6 );
        float turn = dice.in( 0.0f, 6.28f );
        for ( int k = 0; k < n; ++k )
        {
            float   a = turn + k * 2.0f * PI / n + dice.in( -0.2f, 0.2f ), len = dice.in( 1.0f, 1.7f ) * s,
                    rise = dice.in( 0.5f, 0.9f ) * len;
            Vector3 dir = { cosf( a ), 0.0f, sinf( a ) }, side = { -sinf( a ), 0.0f, cosf( a ) };
            std::vector<std::vector<Vector3>> rings;
            for ( int i = 0; i <= 6; ++i )
            {
                float   t = i / 6.0f, y = rise * ( 1.0f - ( 1.0f - t ) * ( 1.0f - t ) ) - 0.7f * rise * t * t * t;
                float   w = 0.17f * s * powf( sinf( PI * ( 0.12f + 0.88f * t ) ), 0.7f ) * ( 1.0f - 0.3f * t ) + 0.005f;
                Vector3 p = Vector3Add( at, Vector3Add( Vector3Scale( dir, len * t ), up( y ) ) );
                rings.push_back( { Vector3Subtract( p, Vector3Scale( side, w ) ), Vector3Add( p, up( w * 0.3f ) ),
                                   Vector3Add( p, Vector3Scale( side, w ) ) } );
            }
            leaf.loft( MatrixIdentity(), rings, false );
        }
        leaf.m_color = WHITE;
        break;
    }
    case PlantE::BUSH:
    {
        int n = 2 + dice.pick( 3 );
        leaf.m_color = odd ? f.m_odd( dice ) : f.m_greens( dice );
        for ( int k = 0; k < n; ++k )
        {
            Vector3 rr = { dice.in( 0.45f, 0.8f ) * s, dice.in( 0.4f, 0.65f ) * s, dice.in( 0.45f, 0.8f ) * s };
            Vector3 p = Vector3Add( at, { dice.in( -0.5f, 0.5f ) * s, rr.y * 0.7f, dice.in( -0.5f, 0.5f ) * s } );
            Color   tone = leaf.m_color;
            leaf.m_color = shaded( tone, 0.62f );
            leaf.blob( place( p, { 0.0f, dice.in( 0.0f, 6.28f ), 0.0f } ), Vector3Scale( rr, 0.75f ), 0.35f, h + k, 5 );
            leaf.m_color = tone;
            leaves( kit.m_cards, p, rr, 0.0f, 6, tone, dice, 0.34f, 2, &kit.m_deep );
            stand( p, rr, p.y + rr.y );
        }
        leaf.m_color = WHITE;
        break;
    }
    case PlantE::BED:
    {
        // A low patch of blooms in two colours among their leaves.
        Color bloom = f.m_odd( dice ), green = f.m_greens( dice );
        bloom = { (unsigned char)std::min( 255, bloom.r * 2 ), (unsigned char)std::min( 255, bloom.g * 2 ),
                  (unsigned char)std::min( 255, bloom.b * 2 ), 255 };
        for ( int k = 0; k < 6; ++k )
        {
            leaf.m_color = k % 3 ? bloom : green;
            float rr = dice.in( 0.22f, 0.34f ) * s;
            leaf.blob(
                place( Vector3Add( at, { dice.in( -0.65f, 0.65f ) * s, rr * 0.5f, dice.in( -0.65f, 0.65f ) * s } ) ),
                { rr, rr * 0.7f, rr }, 0.3f, h + k, 3 );
        }
        leaf.m_color = WHITE;
        break;
    }
    case PlantE::FIR:
    {
        // A fir: a straight trunk; round it tiers of branches (cards seen from above, their tips drooping), each tier
        // narrower, turned against the one below; inside a dark cone that throws the shadow and fills the gaps.
        float hgt = dice.in( 4.6f, 6.2f ) * s, base = dice.in( 1.8f, 2.3f ) * s;
        bark.tube( { Vector3Subtract( at, up( 0.2f ) ), Vector3Add( at, up( hgt ) ) }, { 0.22f * s, 0.06f * s }, 6 );
        Color tone = dice() < f.m_darkOddShare ? f.m_darkOdd( dice ) : f.m_darks( dice );
        tone = shaded( tone, 1.25f );
        leaf.m_color = shaded( tone, 0.6f );
        leaf.lathe( place( at ), { { base * 0.55f, 0.9f * s }, { base * 0.3f, hgt * 0.55f }, { 0.0f, hgt } }, 8 );
        leaf.m_color = WHITE;
        int   tiers = 6 + dice.pick( 3 );
        float turn = dice.in( 0.0f, 6.28f );
        kit.m_needles.m_color = tone;
        for ( int t = 0; t < tiers; ++t )
        {
            float tier = (float)t / tiers, y = 0.9f * s + tier * ( hgt - 1.2f * s ),
                  reach = base * ( 1.0f - tier ) + 0.35f * s;
            int   n = 7 - t / 3;
            for ( int k = 0; k < n; ++k )
            {
                float   a = turn + k * 2.0f * PI / n + t * 0.45f + dice.in( -0.15f, 0.15f );
                Vector3 out = { cosf( a ), 0.0f, sinf( a ) }, side = { -sinf( a ), 0.0f, cosf( a ) };
                Vector3 root = Vector3Add( at, up( y + 0.15f * s ) );
                Vector3 tip = Vector3Add( root, Vector3Add( Vector3Scale( out, reach ), up( -0.35f * reach ) ) );
                float   w = ( 0.35f + 0.3f * reach ) * dice.in( 0.85f, 1.15f );
                Vector3 n2 = Vector3Normalize( Vector3CrossProduct( Vector3Subtract( tip, root ), side ) );
                if ( n2.y < 0.0f ) n2 = Vector3Negate( n2 );
                n2 = Vector3Normalize( Vector3Add( n2, Vector3Scale( out, 0.4f ) ) );
                // Its tip at the picture's top: tip corners first.
                kit.m_needles.card( Vector3Subtract( tip, Vector3Scale( side, w ) ),
                                    Vector3Add( tip, Vector3Scale( side, w ) ),
                                    Vector3Add( root, Vector3Scale( side, w * 0.6f ) ),
                                    Vector3Subtract( root, Vector3Scale( side, w * 0.6f ) ), n2 );
            }
        }
        kit.m_needles.m_color = WHITE;
        hang( at, { base, 0.0f, base }, 0.9f * s, hgt );
        break;
    }
    default:   // CANOPY
    {
        // A forest tree: a short trunk into a big dark crown and a clump beside it, low and wide, so that the crowns
        // close over the forest; deep in it (`full` false) only the crown, a little wider. Their tops stay below the
        // game's camera, eight metres at most.
        float   hgt = dice.in( 3.2f, 4.2f ) * s;
        Vector3 top = Vector3Add( at, { dice.in( -0.4f, 0.4f ), hgt, dice.in( -0.4f, 0.4f ) } );
        if ( full )
            bark.tube( { Vector3Subtract( at, up( 0.2f ) ), Vector3Lerp( at, top, 0.5f ), top },
                       { 0.34f * s, 0.27f * s, 0.2f * s }, 6 );
        leaf.m_color = dice() < f.m_darkOddShare ? f.m_darkOdd( dice ) : f.m_darks( dice );
        Vector3 crown = { dice.in( 2.6f, 3.3f ) * s, dice.in( 1.3f, 1.7f ) * s, dice.in( 2.6f, 3.3f ) * s };
        float   turn = dice.in( 0.0f, 6.28f );
        if ( !full ) crown = Vector3Scale( crown, 1.15f );
        MeshBuilder &crowns = full ? leaf : kit.m_canopy;   // deep in the forest they throw no shadows (none is seen)
        crowns.m_color = shaded( leaf.m_color, full ? 0.62f : 0.75f );
        crowns.blob( place( Vector3Add( top, up( 0.8f * s ) ), { 0.0f, turn, 0.0f } ),
                     Vector3Scale( crown, full ? 0.72f : 0.85f ), 0.3f, h, full ? 5 : 4 );
        kit.m_canopy.m_color = WHITE;
        leaves( kit.m_cards, Vector3Add( top, up( 0.8f * s ) ), crown, turn, full ? 22 : 9, leaf.m_color, dice,
                full ? 0.26f : 0.34f, full ? 9 : 0, &kit.m_deep );
        hang( top, crown, top.y + 0.8f * s - crown.y * 0.6f, top.y + 0.8f * s + crown.y );
        for ( int k = 0; full && k < 3; ++k )
        {
            // Clumps round the middle at different heights: a crown of lumps, not one egg.
            float   a = turn + k * 2.09f + dice.in( -0.4f, 0.4f ), d = crown.x * dice.in( 0.55f, 0.8f );
            Vector3 p = Vector3Add( top, { cosf( a ) * d, dice.in( -0.2f, 1.1f ) * s, sinf( a ) * d } );
            Vector3 clump = Vector3Scale( crown, dice.in( 0.45f, 0.6f ) );
            Color   tone = leaf.m_color;
            // A bough from the trunk out under the clump (the crown stands on branches, not on a pole).
            Vector3 fork = Vector3Lerp( at, top, 0.62f ), under = Vector3Subtract( p, up( clump.y * 0.35f ) );
            bark.tube( { fork, Vector3Add( Vector3Lerp( fork, under, 0.55f ), up( 0.25f * s ) ), under },
                       { 0.15f * s, 0.1f * s, 0.05f * s }, 5 );
            leaf.m_color = shaded( tone, 0.62f );
            leaf.blob( place( p, { 0.0f, a, 0.0f } ), Vector3Scale( clump, 0.72f ), 0.35f, h + 7u + k, 4 );
            leaf.m_color = tone;
            leaves( kit.m_cards, p, clump, a, 7, tone, dice, 0.3f, 3, &kit.m_deep );
            hang( p, clump, p.y - clump.y * 0.6f, p.y + clump.y );
        }
        leaf.m_color = WHITE;
        break;
    }
    }
}

float Level::pondShape( size_t i, float angle ) const
{
    float a = (float)i * 2.39996f, b = (float)i * 4.1f + 1.3f;
    return 1.0f + 0.09f * sinf( 3.0f * angle + a ) + 0.06f * sinf( 5.0f * angle + b );
}

float Level::pondReach( size_t i, float x, float z ) const
{
    const Vector4 &p = m_ponds[i];
    float          u = ( x - p.x ) / p.z, v = ( z - p.y ) / p.w;
    return sqrtf( u * u + v * v ) / pondShape( i, atan2f( v, u ) );
}

float Level::shallowReach( size_t i, float x, float z ) const
{
    const Vector4 &p = m_shallows[i];
    float          u = ( x - p.x ) / p.z, v = ( z - p.y ) / p.w;
    return sqrtf( u * u + v * v ) / pondShape( i + 17, atan2f( v, u ) );
}

void Level::planShallows()
{
    m_shallows.clear();
    // (Part 2: none in Malin's greenhouse, whose paths are earth between the beds.)
    if ( m_way.empty() || m_garden.empty() || m_gardenStyle == GardenE::GREENHOUSE ) return;
    // Level lawn one walks on (the park's floor at its own height, no step, door or grating).
    auto lawn = [&]( int r, int c )
    {
        const Cell &k = cell( r, c );
        return k.m_kind == CellE::FLOOR && theme( r, c ) == ThemeE::PARK && k.m_height == 0.0f && !garden( r, c );
    };
    // The ways' cells over the lawn, in the order of a hash (the same level, the same water).
    std::vector<std::pair<unsigned, int>> way;
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
            if ( m_way[(size_t)r * m_cols + c] && lawn( r, c ) )
                way.push_back( { hashCell( r, c, 561 ), r * m_cols + c } );
    std::sort( way.begin(), way.end() );
    size_t want = std::clamp( way.size() / 45, (size_t)2, (size_t)6 );
    for ( const auto &[h, i] : way )
    {
        if ( m_shallows.size() >= want ) break;
        int   r = i / m_cols, c = i % m_cols;
        Dice  dice{ h };
        float x = ( c + 0.5f ) * CellSize + dice.in( -0.5f, 0.5f ),
              z = ( r + 0.5f ) * CellSize + dice.in( -0.5f, 0.5f );
        float rx = dice.in( 1.8f, 2.8f ), rz = dice.in( 1.4f, 2.4f );
        bool  ok = true;
        for ( const Vector4 &o : m_shallows ) ok = ok && Vector2Distance( { o.x, o.y }, { x, z } ) > 18.0f;
        for ( const Vector4 &o : m_ponds ) ok = ok && Vector2Distance( { o.x, o.y }, { x, z } ) > 8.0f;
        // All under it and its damp rim level lawn; nothing standing in its middle.
        float reach = std::max( rx, rz ) * 1.16f * 1.18f;
        int   span = (int)ceilf( reach / CellSize ) + 1;
        for ( int dr = -span; dr <= span && ok; ++dr )
            for ( int dc = -span; dc <= span && ok; ++dc )
            {
                int   rr = r + dr, cc = c + dc;
                float x0 = cc * CellSize, z0 = rr * CellSize;
                float dx = std::max( { x0 - x, 0.0f, x - x0 - CellSize } ),
                      dz = std::max( { z0 - z, 0.0f, z - z0 - CellSize } );
                if ( dx * dx + dz * dz < reach * reach && !lawn( rr, cc ) ) ok = false;
            }
        for ( const Prop &p : m_props )
            ok = ok && Vector2Distance( { p.m_pos.x, p.m_pos.z }, { x, z } ) > p.m_radius + std::min( rx, rz ) * 0.6f;
        if ( ok )
        {
            m_shallows.push_back( { x, z, rx, rz } );
            TraceLog( LOG_WARNING, "WATER: shallow at %.1f,%.1f (%.1f x %.1f m)", x, z, rx * 2.0f, rz * 2.0f );
        }
    }
}

bool Level::inPond( Vector3 p, float margin ) const
{
    for ( size_t i = 0; i < m_ponds.size(); ++i )
    {
        const Vector4 &q = m_ponds[i];
        float          u = ( p.x - q.x ) / ( q.z + margin ), v = ( p.z - q.y ) / ( q.w + margin );
        if ( sqrtf( u * u + v * v ) < 1.2f * pondShape( i, atan2f( v, u ) ) ) return true;
    }
    return false;
}

float Level::pondGround( float x, float z, float &wet ) const
{
    wet = 0.0f;
    float h = 0.0f;
    for ( size_t i = 0; i < m_ponds.size(); ++i )
    {
        float q = pondReach( i, x, z );
        if ( q >= BankReach ) continue;
        if ( q < 1.0f )
        {
            wet = 1.0f;
            return PondLevel - PondDepth * powf( 1.0f - q * q, 0.7f );
        }
        float t = ( q - 1.0f ) / ( BankReach - 1.0f ), k = t * t * ( 3.0f - 2.0f * t );
        wet = std::max( wet, 1.0f - k );
        h = std::min( h, PondLevel * ( 1.0f - k ) );
    }
    return h;
}

void Level::planPonds()
{
    // A few garden cells by a hash, far apart, where the bank stays clear of the edge and of every path (they only
    // show: nobody walks there, nothing in the fight changes). Part 2: not behind the greenhouse's beds and the Mill's
    // planters, which fill their gardens.
    if ( m_gardenStyle == GardenE::GREENHOUSE || m_gardenStyle == GardenE::TERRACES ) return;
    for ( int r = 0; r < m_rows; ++r )
        for ( int c = 0; c < m_cols; ++c )
        {
            int g = garden( r, c );
            if ( g < 2 || g > GardenDepth + 2 || m_ponds.size() >= 8 ) continue;
            unsigned h = hashCell( r, c, 531 );
            if ( h % 1000 >= 30 ) continue;
            Dice  dice{ h };
            float x = ( c + 0.5f ) * CellSize + dice.in( -0.4f, 0.4f );
            float z = ( r + 0.5f ) * CellSize + dice.in( -0.4f, 0.4f );
            float rx = dice.in( 1.2f, 1.8f ), rz = dice.in( 1.1f, 1.6f );
            bool  ok = true;
            for ( const Vector4 &o : m_ponds ) ok = ok && Vector2Distance( { o.x, o.y }, { x, z } ) > 16.0f;
            float reach = std::max( rx, rz ) * 1.16f * BankReach + 0.4f;
            int   span = (int)ceilf( reach / CellSize ) + 1;
            for ( int dr = -span; dr <= span && ok; ++dr )
                for ( int dc = -span; dc <= span && ok; ++dc )
                {
                    int   rr = r + dr, cc = c + dc;
                    float x0 = cc * CellSize, z0 = rr * CellSize;
                    float dx = std::max( { x0 - x, 0.0f, x - x0 - CellSize } );
                    float dz = std::max( { z0 - z, 0.0f, z - z0 - CellSize } );
                    if ( dx * dx + dz * dz < reach * reach && garden( rr, cc ) < 2 ) ok = false;
                }
            if ( ok ) m_ponds.push_back( { x, z, rx, rz } );
        }
}

void Level::gardenPonds( GardenKit &kit )
{
    for ( size_t i = 0; i < m_ponds.size(); ++i )
    {
        const Vector4 &p = m_ponds[i];
        Dice           dice{ (unsigned)( i * 7919u + 104729u ) };
        auto           at = [&]( float a, float t )
        {
            float k = t * pondShape( i, a );
            return Vector3{ p.x + cosf( a ) * p.z * k, 0.0f, p.y + sinf( a ) * p.w * k };
        };
        float wet;
        // Reeds in clumps along the shore, taller and greener than the lawn's grass, their feet in the water.
        int clumps = 3 + dice.pick( 3 );
        for ( int k = 0; k < clumps; ++k )
        {
            float a0 = dice.in( 0.0f, 6.28f );
            int   n = 4 + dice.pick( 5 );
            for ( int j = 0; j < n; ++j )
            {
                Vector3 q = at( a0 + dice.in( -0.35f, 0.35f ), dice.in( 0.9f, 1.1f ) );
                q.y = pondGround( q.x, q.z, wet );
                float w = dice.in( 0.3f, 0.5f ), t = dice.in( 0.7f, 1.2f ), turn = dice.in( 0.0f, 6.28f );
                tuft( kit.m_blades, q, w, t, turn, { 150, 185, 105, 255 } );
            }
        }
        // Stones on the bank, half in the water.
        int stones = 2 + dice.pick( 3 );
        for ( int k = 0; k < stones; ++k )
        {
            Vector3 q = at( dice.in( 0.0f, 6.28f ), dice.in( 0.95f, 1.12f ) );
            float   g = pondGround( q.x, q.z, wet );
            Vector3 rr = { dice.in( 0.22f, 0.45f ), dice.in( 0.12f, 0.22f ), dice.in( 0.2f, 0.4f ) };
            int     tone = 170 + dice.pick( 50 );
            float   turn = dice.in( 0.0f, 6.28f );
            kit.m_stone.m_color = { (unsigned char)tone, (unsigned char)( tone + 2 ), (unsigned char)( tone - 8 ),
                                    255 };
            kit.m_stone.blob( place( { q.x, g + rr.y * 0.3f, q.z }, { 0.0f, turn, 0.0f } ), rr, 0.3f, dice.m_s, 4,
                              true );
        }
        kit.m_stone.m_color = WHITE;
        // Leaves floating on it (discs with a notch), a bloom on some.
        int pads = 3 + dice.pick( 5 );
        for ( int k = 0; k < pads; ++k )
        {
            Vector3 q = at( dice.in( 0.0f, 6.28f ), dice.in( 0.2f, 0.75f ) );
            float   rad = dice.in( 0.14f, 0.26f ), turn = dice.in( 0.0f, 6.28f );
            kit.m_foliage.m_color = Greens[dice.pick( 5 )];
            kit.m_foliage.lathe( place( { q.x, PondLevel + 0.006f, q.z }, { 0.0f, turn, 0.0f } ),
                                 { { 0.0f, 0.0f }, { rad, 0.0f }, { rad, 0.012f }, { 0.0f, 0.016f } }, 12, 0.0f, 5.7f );
            if ( dice() < 0.35f )
            {
                kit.m_foliage.m_color = { 235, 150, 190, 255 };
                kit.m_foliage.blob( place( { q.x, PondLevel + 0.05f, q.z } ), { 0.07f, 0.05f, 0.07f }, 0.3f, dice.m_s,
                                    3 );
            }
        }
        kit.m_foliage.m_color = WHITE;
        TraceLog( LOG_WARNING, "GARDEN: a pond at %.1f,%.1f (%.1f by %.1f m)", p.x, p.y, p.z * 2.0f, p.w * 2.0f );
    }
}

}   // namespace spaceopera

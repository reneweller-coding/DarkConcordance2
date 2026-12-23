/**
 * @file GameRides.cpp
 * @brief What carries one and what drops on one: the living rafts of Brise (Treibende drifting to and fro over the
 *        haze between two decks), the lava sleds of Lohe (they cross the lava when one stands on them a moment, and
 *        come over when one waits at the far landing) and the gantry cranes over the open yards (they run on their
 *        rails, stop their load over whoever stands below, a red frame glows, and the container drops; Hedda knows
 *        each by name, LOTSE takes them over as harbour machines, and for those two they drop on their foes).
 *
 *        Each is switched on by its key in the level file (Level::m_keys):
 *          rafts n    up to n living rafts over gaps between the rooms where the way round is long
 *          sleds n    up to n lava sleds the same way
 *          cranes n   up to n cranes over the open yards where the level put a thing "crane"
 * @author Rene Weller
 */
#include "Game.h"
#include "GameShared.h"
#include "MeshBuilder.h"
#include "Text.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <queue>

namespace spaceopera
{

using namespace play;

namespace
{

constexpr float RideHalf = 1.4f;     ///< half a raft's or sled's deck
constexpr float CraneTop = 8.5f;     ///< the gantry's beam
constexpr float LoadHang = 4.6f;     ///< the container's bottom while it hangs
constexpr float LoadHalf = 0.65f;    ///< half the container's height
constexpr float CraneReach = 1.9f;   ///< what the dropped container hits
constexpr int   CraneNames = 8;      ///< crane.name.1 .. 8

/** @brief A sphere for the lathe (radius r about y = 0). */
std::vector<Vector2> ball( float r )
{
    std::vector<Vector2> p;
    for ( int k = 0; k <= 8; ++k )
    {
        float a = PI * k / 8.0f;
        p.push_back( { r * sinf( a ), -r * cosf( a ) } );
    }
    return p;
}

float flat( Vector3 a, Vector3 b )
{
    return Vector2Distance( { a.x, a.z }, { b.x, b.z } );
}

}   // namespace

bool Game::cranesOurs() const
{
    // Hedda knows the cranes by name; LOTSE is Sund's traffic control and takes them over.
    return m_heroKind == HeroE::HEDDA || m_heroKind == HeroE::LOTSE;
}

bool Game::rideUnder( Vector3 p, float &y ) const
{
    for ( const Ride &r : m_rides )
        if ( fabsf( p.x - r.m_pos.x ) < r.m_half.x && fabsf( p.z - r.m_pos.z ) < r.m_half.z )
        {
            y = r.m_pos.y;
            return true;
        }
    return false;
}

void Game::loadRides()
{
    int  want = (int)m_level.num( "rafts" );
    bool sled = false;
    if ( want <= 0 ) want = (int)m_level.num( "sleds" ), sled = want > 0;
    int  rows = m_level.rows(), cols = m_level.cols();
    auto isVoid = [&]( int r, int c ) { return m_level.cell( r, c ).m_kind == CellE::VOID; };
    auto land = [&]( int r, int c )
    {
        return m_level.walkable( r, c ) && m_level.cell( r, c ).m_kind == CellE::FLOOR &&
               !m_blocked.count( r * cols + c );
    };

    // Gaps between two landings straight across the void, open on both sides for a deck 2.8 m wide.
    struct Gap
    {
        int r, c, dr, dc, n, gain;
    };
    std::vector<Gap> gaps;
    for ( int r = 0; r < rows && want > 0; ++r )
        for ( int c = 0; c < cols; ++c )
        {
            if ( !land( r, c ) ) continue;
            for ( int d = 0; d < 2; ++d )
            {
                int  dr = d == 0 ? 1 : 0, dc = d == 0 ? 0 : 1, n = 0;
                bool clear = true;
                while ( n < 9 && isVoid( r + dr * ( n + 1 ), c + dc * ( n + 1 ) ) )
                {
                    int rr = r + dr * ( n + 1 ), cc = c + dc * ( n + 1 );
                    if ( !isVoid( rr + dc, cc + dr ) || !isVoid( rr - dc, cc - dr ) )
                    {
                        clear = false;
                        break;
                    }
                    ++n;
                }
                int br = r + dr * ( n + 1 ), bc = c + dc * ( n + 1 );
                if ( !clear || n < 3 || n > 8 || !land( br, bc ) ) continue;
                if ( !m_level.walkable( r - dr, c - dc ) || !m_level.walkable( br + dr, bc + dc ) ) continue;
                Vector3 a = m_level.centre( r, c ), b = m_level.centre( br, bc );
                if ( fabsf( m_level.floorAt( a.x, a.z ) - m_level.floorAt( b.x, b.z ) ) > 0.2f ) continue;
                // Not into the guardian's hall: the level's end stays where the way leads.
                if ( m_arenaAt.x != 0.0f && ( flat( a, m_arenaAt ) < 18.0f || flat( b, m_arenaAt ) < 18.0f ) ) continue;
                gaps.push_back( { r, c, dr, dc, n, 0 } );
            }
        }
    // The way round on foot, the longer the better.
    for ( Gap &g : gaps )
    {
        int              from = g.r * cols + g.c, to = ( g.r + g.dr * ( g.n + 1 ) ) * cols + g.c + g.dc * ( g.n + 1 );
        std::vector<int> dist( (size_t)rows * cols, -1 );
        std::queue<int>  q;
        q.push( from );
        dist[from] = 0;
        while ( !q.empty() && dist[to] < 0 )
        {
            int at = q.front();
            q.pop();
            const int DR[4] = { -1, 1, 0, 0 }, DC[4] = { 0, 0, -1, 1 };
            for ( int k = 0; k < 4; ++k )
            {
                int nr = at / cols + DR[k], nc = at % cols + DC[k];
                if ( nr < 0 || nc < 0 || nr >= rows || nc >= cols ) continue;
                int n = nr * cols + nc;
                if ( dist[n] >= 0 || !m_level.walkable( nr, nc ) ) continue;
                dist[n] = dist[at] + 1;
                q.push( n );
            }
        }
        g.gain = dist[to] < 0 ? 0 : dist[to] - ( g.n + 1 );
    }
    std::sort( gaps.begin(), gaps.end(), []( const Gap &a, const Gap &b ) { return a.gain > b.gain; } );
    for ( const Gap &g : gaps )
    {
        if ( (int)m_rides.size() >= want || g.gain < 12 ) break;
        Vector3 a = m_level.centre( g.r, g.c ),
                b = m_level.centre( g.r + g.dr * ( g.n + 1 ), g.c + g.dc * ( g.n + 1 ) );
        bool    near = false;
        for ( const Ride &o : m_rides )
            near = near || flat( a, o.m_landA ) < 20.0f || flat( a, o.m_landB ) < 20.0f ||
                   flat( b, o.m_landA ) < 20.0f || flat( b, o.m_landB ) < 20.0f;
        if ( near ) continue;
        Vector3 dir = { (float)g.dc, 0.0f, (float)g.dr };
        Ride    ride;
        ride.m_landA = a;
        ride.m_landB = b;
        ride.m_a = Vector3Add( a, Vector3Scale( dir, CellSize * 0.5f + RideHalf ) );
        ride.m_b = Vector3Subtract( b, Vector3Scale( dir, CellSize * 0.5f + RideHalf ) );
        ride.m_a.y = ride.m_b.y = m_level.floorAt( a.x, a.z );
        ride.m_half = { RideHalf, 0.0f, RideHalf };
        ride.m_sled = sled;
        ride.m_alongX = g.dc != 0;
        ride.m_phase = rnd() * 2.0f * PI;
        // A raft is somewhere on its way already; a sled waits at its landing.
        ride.m_t = sled ? 0.0f : rnd();
        ride.m_dir = sled ? 0 : 1;
        ride.m_pos = Vector3Lerp( ride.m_a, ride.m_b, ride.m_t );
        m_rides.push_back( ride );
    }
    if ( !m_rides.empty() )
    {
        std::string at;
        for ( const Ride &r : m_rides )
            at += TextFormat( " %.0f,%.0f-%.0f,%.0f", r.m_landA.x, r.m_landA.z, r.m_landB.x, r.m_landB.z );
        TraceLog( LOG_WARNING, "RIDES: %d %s at%s", (int)m_rides.size(), sled ? "sleds" : "rafts", at.c_str() );
        MeshBuilder deck, glow;
        if ( sled )
        {
            // A miners' sled: a low ceramic hull, runners, a rail round it and the heat shield glowing under it.
            deck.box( place( { 0.0f, -0.22f, 0.0f } ), { RideHalf - 0.05f, 0.22f, RideHalf - 0.05f } );
            for ( float x : { -0.9f, 0.9f } )
                deck.box( place( { x, -0.5f, 0.0f } ), { 0.14f, 0.08f, RideHalf + 0.15f } );
            for ( float x : { -1.0f, 1.0f } )
                for ( float z : { -1.0f, 1.0f } )
                    deck.cylinder( place( { x * ( RideHalf - 0.15f ), 0.0f, z * ( RideHalf - 0.15f ) } ), 0.04f, 1.0f,
                                   6 );
            for ( float x : { -1.0f, 1.0f } )
                deck.box( place( { x * ( RideHalf - 0.15f ), 1.0f, 0.0f } ), { 0.04f, 0.04f, RideHalf - 0.15f } );
            deck.box( place( { 0.0f, 0.55f, RideHalf - 0.3f } ), { 0.3f, 0.55f, 0.12f } );   // the lever's post
            glow.box( place( { 0.0f, -0.47f, 0.0f } ), { RideHalf - 0.15f, 0.03f, RideHalf - 0.15f } );
            glow.box( place( { 0.0f, 1.12f, RideHalf - 0.3f } ), { 0.08f, 0.04f, 0.08f } );
        }
        else
        {
            // A Treibender: a leathery skin stretched over its gas bladders, threads hanging into the haze.
            deck.lathe( place( { 0.0f, 0.0f, 0.0f } ),
                        { { 0.0f, -0.3f },
                          { 1.2f, -0.3f },
                          { 1.55f, -0.15f },
                          { 1.62f, -0.05f },
                          { 1.45f, 0.0f },
                          { 0.0f, 0.0f } },
                        20 );
            // The bladders bulge out round the rim (seen from above they glow round its edge).
            const Vector4 bladders[] = { { 1.25f, -0.45f, 0.9f, 0.62f }, { -1.2f, -0.5f, 1.0f, 0.55f },
                                         { 1.1f, -0.5f, -1.15f, 0.58f }, { -1.25f, -0.4f, -0.95f, 0.66f },
                                         { 0.0f, -0.55f, 1.55f, 0.5f },  { 0.0f, -0.5f, -1.6f, 0.52f },
                                         { 1.6f, -0.55f, 0.0f, 0.5f },   { -1.6f, -0.5f, 0.05f, 0.48f },
                                         { 0.0f, -1.3f, 0.0f, 0.9f } };
            for ( const Vector4 &b : bladders )
            {
                glow.lathe( place( { b.x, b.y, b.z } ), ball( b.w ), 12 );
                float len = 4.0f + rnd() * 7.0f;
                glow.cylinder( place( { b.x * 0.8f, b.y - b.w - len, b.z * 0.8f } ), 0.035f, len, 5 );
            }
        }
        m_rideMesh = deck.build().front();
        m_rideGlow = glow.build().front();
    }

    // Cranes over the open yards: their rails along the longer side, the beam across.
    int cranes = (int)m_level.num( "cranes" );
    for ( const Thing &t : m_level.m_things )
    {
        if ( t.m_name != "crane" || (int)m_cranes.size() >= cranes || !m_level.outdoor( t.m_row, t.m_col ) ) continue;
        auto run = [&]( int dr, int dc )
        {
            int n = 0;
            while ( n < 9 && m_level.walkable( t.m_row + dr * ( n + 1 ), t.m_col + dc * ( n + 1 ) ) ) ++n;
            return n;
        };
        int up = run( -1, 0 ), down = run( 1, 0 ), left = run( 0, -1 ), right = run( 0, 1 );
        if ( up + down < 4 || left + right < 4 ) continue;
        Crane k;
        k.m_min = { ( t.m_col - left ) * CellSize, 0.0f, ( t.m_row - up ) * CellSize };
        k.m_max = { ( t.m_col + right + 1 ) * CellSize, 0.0f, ( t.m_row + down + 1 ) * CellSize };
        bool overlap = false;
        for ( const Crane &o : m_cranes )
            overlap = overlap || ( k.m_min.x < o.m_max.x && k.m_max.x > o.m_min.x && k.m_min.z < o.m_max.z &&
                                   k.m_max.z > o.m_min.z );
        if ( overlap ) continue;
        // ("cranenorth": the beam lies east to west and rests north of the yard's middle, out of the way of the view.)
        const bool north = m_level.num( "cranenorth", 0.0f ) > 0.0f;
        k.m_alongX = !north && left + right >= up + down;
        k.m_floor = m_level.floorAt( t.m_pos.x, t.m_pos.z );
        k.m_hook = { t.m_pos.x, k.m_floor + LoadHang, t.m_pos.z };
        if ( north ) k.m_hook.z = k.m_min.z + 1.0f;
        k.m_name = 1 + ( (int)( rnd() * CraneNames ) + (int)m_cranes.size() * 3 ) % CraneNames;
        m_cranes.push_back( k );
    }
    if ( !m_cranes.empty() )
    {
        std::string at;
        for ( const Crane &k : m_cranes ) at += TextFormat( " %.0f,%.0f", k.m_hook.x, k.m_hook.z );
        TraceLog( LOG_WARNING, "CRANES: %d at%s", (int)m_cranes.size(), at.c_str() );
    }
}

void Game::updateRides( float dt )
{
    for ( Ride &r : m_rides )
    {
        Vector3 was = r.m_pos;
        // Aboard: on its deck and not on the landing beside it.
        bool        aboard = !m_dead && m_ground && fabsf( m_pos.x - was.x ) < r.m_half.x &&
                             fabsf( m_pos.z - was.z ) < r.m_half.z && fabsf( m_pos.y - was.y ) < 0.5f &&
                             m_level.floorAt( m_pos.x, m_pos.z ) < -100.0f;
        const char *near = r.m_sled ? "slednear" : "raftnear";
        if ( !m_fired.count( near ) && fminf( flat( m_pos, r.m_landA ), flat( m_pos, r.m_landB ) ) < 10.0f )
            fire( near );
        if ( r.m_dir == 0 )
        {
            r.m_wait += dt;
            if ( r.m_sled )
            {
                // A sled goes when one has stood on it a moment, and comes when one waits at the other landing.
                bool calling = !aboard && flat( m_pos, r.m_t < 0.5f ? r.m_landB : r.m_landA ) < 3.0f;
                r.m_on = aboard || calling ? r.m_on + dt : 0.0f;
                if ( r.m_on > ( aboard ? 0.6f : 0.9f ) )
                {
                    r.m_dir = r.m_t < 0.5f ? 1 : -1;
                    r.m_on = 0.0f;
                    m_audio.play( SfxE::THRUST, r.m_pos, m_camTarget, 0.5f );
                    if ( aboard ) fire( "sledride" );
                }
            }
            else if ( r.m_wait > 3.0f )
                r.m_dir = r.m_t < 0.5f ? 1 : -1;   // a raft drifts on by itself
        }
        else
        {
            float len = fmaxf( 1.0f, Vector3Distance( r.m_a, r.m_b ) );
            r.m_t = Clamp( r.m_t + r.m_dir * ( r.m_sled ? 4.0f : 2.0f ) * dt / len, 0.0f, 1.0f );
            if ( r.m_t <= 0.0f || r.m_t >= 1.0f ) r.m_dir = 0, r.m_wait = 0.0f;
            if ( r.m_sled && rnd() < dt * 30.0f )
                m_particles.push_back(
                    { Vector3Add( r.m_pos, { ( rnd() - 0.5f ) * 2.6f, -0.5f, ( rnd() - 0.5f ) * 2.6f } ),
                      { ( rnd() - 0.5f ) * 1.5f, 1.5f + rnd() * 2.0f, ( rnd() - 0.5f ) * 1.5f },
                      0.8f,
                      0.8f,
                      0.04f,
                      { 255, 140, 40, 255 },
                      3 } );
        }
        float s = r.m_t * r.m_t * ( 3.0f - 2.0f * r.m_t );   // softly off and softly in
        r.m_pos = Vector3Lerp( r.m_a, r.m_b, s );
        r.m_pos.y = r.m_a.y + ( r.m_sled ? 0.0f : 0.1f * sinf( m_time * 1.3f + r.m_phase ) );
        if ( aboard )
        {
            m_pos.x += r.m_pos.x - was.x;
            m_pos.z += r.m_pos.z - was.z;
            m_pos.y = r.m_pos.y;
        }
    }

    bool ours = cranesOurs();
    bool lotse = m_heroKind == HeroE::LOTSE;
    for ( Crane &k : m_cranes )
    {
        bool inYard = !m_dead && m_pos.x > k.m_min.x - 1.0f && m_pos.x < k.m_max.x + 1.0f &&
                      m_pos.z > k.m_min.z - 1.0f && m_pos.z < k.m_max.z + 1.0f;
        if ( inYard && !k.m_met )
        {
            // The first look up: a hijacked crane, for Hedda an old acquaintance, for LOTSE a machine of its own port.
            k.m_met = true;
            std::string name = tr( "crane.name." + std::to_string( k.m_name ) );
            const char *say = lotse ? "hud.cranelotse" : ours ? "hud.cranehedda" : "hud.crane";
            m_toast = TextFormat( tr( say ), name.c_str() );
            m_toastColor = ours ? Color{ 255, 200, 90, 255 } : Color{ 255, 120, 90, 255 };
            m_toastTimer = 3.0f;
            fire( "cranenear" );
        }
        // Whom it is after: the hero, or for Hedda and LOTSE the nearest of their foes in the yard.
        bool    has = false;
        Vector3 target = {};
        if ( inYard && k.m_met )
        {
            if ( !ours )
                has = true, target = m_pos;
            else
            {
                float best = 1e9f;
                for ( const Foe &f : m_foes )
                {
                    if ( !f.m_alive || f.m_hidden || !f.m_awake ) continue;
                    if ( f.m_pos.x < k.m_min.x || f.m_pos.x > k.m_max.x || f.m_pos.z < k.m_min.z ||
                         f.m_pos.z > k.m_max.z )
                        continue;
                    float d = flat( f.m_pos, m_pos );
                    if ( d < best && flat( f.m_pos, m_pos ) > CraneReach + 0.6f )
                        best = d, has = true, target = f.m_pos;
                }
            }
        }
        k.m_t -= dt;
        switch ( k.m_state )
        {
        case 0:
        {
            // Running on its rails (the gantry) and across (the trolley) until the load hangs over its target.
            Vector3 aim = has ? target : Vector3Scale( Vector3Add( k.m_min, k.m_max ), 0.5f );
            if ( !has && m_level.num( "cranenorth", 0.0f ) > 0.0f ) aim.z = k.m_min.z + 1.0f;
            float vx = k.m_alongX ? 2.2f : 2.8f, vz = k.m_alongX ? 2.8f : 2.2f;   // the gantry slower than the trolley
            k.m_hook.x += Clamp( aim.x - k.m_hook.x, -vx * dt, vx * dt );
            k.m_hook.z += Clamp( aim.z - k.m_hook.z, -vz * dt, vz * dt );
            k.m_hook.x = Clamp( k.m_hook.x, k.m_min.x + 1.0f, k.m_max.x - 1.0f );
            k.m_hook.z = Clamp( k.m_hook.z, k.m_min.z + 1.0f, k.m_max.z - 1.0f );
            if ( has && k.m_t <= 0.0f && flat( k.m_hook, aim ) < 0.6f )
            {
                k.m_state = 1;
                k.m_t = 1.0f;
                m_audio.play( SfxE::KLAXON, k.m_hook, m_camTarget, 0.35f );
            }
            break;
        }
        case 1:   // locked: the frame glows below
            if ( k.m_t <= 0.0f ) k.m_state = 2, k.m_vy = 0.0f;
            break;
        case 2:   // dropping
            k.m_vy += 30.0f * dt;
            k.m_hook.y -= k.m_vy * dt;
            if ( k.m_hook.y <= k.m_floor )
            {
                k.m_hook.y = k.m_floor;
                k.m_state = 3;
                k.m_t = 1.4f;
                craneDrop( k );
            }
            break;
        case 3:   // down
            if ( k.m_t <= 0.0f ) k.m_state = 4;
            break;
        default:   // hauled up again, a pause, then it hunts again
            k.m_hook.y += 2.8f * dt;
            if ( k.m_hook.y >= k.m_floor + LoadHang )
            {
                k.m_hook.y = k.m_floor + LoadHang;
                k.m_state = 0;
                k.m_t = 2.0f;
            }
            break;
        }
    }
}

void Game::craneDrop( const Crane &k )
{
    Vector3 at = { k.m_hook.x, k.m_floor, k.m_hook.z };
    m_audio.play( SfxE::SLAM, at, m_camTarget, 1.0f );
    m_shake = fmaxf( m_shake, 0.5f * fmaxf( 0.0f, 1.0f - flat( at, m_pos ) / 20.0f ) );
    sparks( Vector3Add( at, { 0.0f, 0.1f, 0.0f } ), { 0.0f, 1.0f, 0.0f }, 18, { 255, 200, 130, 255 }, 5.0f );
    for ( int i = 0; i < 26; ++i )
    {
        float a = i * 2.0f * PI / 26.0f;
        m_particles.push_back( { Vector3Add( at, { cosf( a ) * 1.4f, 0.2f, sinf( a ) * 1.4f } ),
                                 { cosf( a ) * 4.0f, 0.6f + rnd(), sinf( a ) * 4.0f },
                                 1.2f,
                                 1.2f,
                                 0.5f,
                                 { 150, 135, 115, 160 },
                                 5 } );
    }
    if ( !cranesOurs() && flat( at, m_pos ) < CraneReach && m_pos.y < at.y + 2.6f )
    {
        Vector3 push = { m_pos.x - at.x, 0.0f, m_pos.z - at.z };
        push =
            Vector3Length( push ) > 0.1f ? Vector3Scale( Vector3Normalize( push ), 6.0f ) : Vector3{ 6.0f, 0.0f, 0.0f };
        m_hurtBy = "crane";
        hurtHero( hpMax() * 0.3f, push, Vector3Add( at, { 0.0f, 5.0f, 0.0f } ) );
    }
    for ( Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || flat( f.m_pos, at ) > CraneReach + 0.3f ) continue;
        float   share = f.m_elite >= 2 ? 0.06f : ( f.m_elite == 1 ? 0.2f : 0.6f );
        Vector3 d = { f.m_pos.x - at.x, 0.0f, f.m_pos.z - at.z };
        dealHit( f, f.m_hpMax * share, Vector3Length( d ) > 0.1f ? Vector3Normalize( d ) : Vector3{ 0.0f, 0.0f, 1.0f },
                 f.m_pos );
        f.m_stun = fmaxf( f.m_stun, 1.5f );
    }
    fire( "cranedrop" );
}

void Game::poseRides( std::vector<Drawable> &out )
{
    for ( const Ride &r : m_rides )
    {
        Matrix   turn = MatrixMultiply( r.m_alongX ? MatrixRotateY( PI * 0.5f ) : MatrixIdentity(),
                                        r.m_sled ? MatrixIdentity()
                                                 : MatrixRotateXYZ( { 0.04f * sinf( m_time * 0.9f + r.m_phase ), 0.0f,
                                                                      0.04f * cosf( m_time * 0.7f + r.m_phase ) } ) );
        Drawable d;
        d.m_mesh = m_rideMesh;
        d.m_surface = r.m_sled ? S_DARK : S_DRIFTER;
        d.m_transform = MatrixMultiply( turn, MatrixTranslate( r.m_pos.x, r.m_pos.y, r.m_pos.z ) );
        out.push_back( d );
        d.m_mesh = m_rideGlow;
        d.m_surface = S_GLOW;
        float pulse = 0.8f + 0.2f * sinf( m_time * ( r.m_sled ? 3.0f : 1.1f ) + r.m_phase );
        d.m_emissive = r.m_sled ? Vector4{ 9.0f * pulse, 2.6f * pulse, 0.5f * pulse, 0.0f }
                                : Vector4{ 1.5f * pulse, 0.55f * pulse, 0.62f * pulse, 0.0f };
        d.m_sunShadow = d.m_spotShadow = false;
        out.push_back( d );
    }
    for ( const Crane &k : m_cranes )
    {
        // The gantry: legs at both ends of the beam, on their rails at the yard's sides.
        auto box = [&]( Vector3 at, Vector3 size, int surface )
        {
            Drawable d;
            d.m_mesh = m_cutMesh;
            d.m_surface = surface;
            d.m_transform =
                MatrixMultiply( MatrixScale( size.x, size.y, size.z ), MatrixTranslate( at.x, at.y, at.z ) );
            out.push_back( d );
        };
        float lo = k.m_alongX ? k.m_min.z - 0.4f : k.m_min.x - 0.4f,
              hi = k.m_alongX ? k.m_max.z + 0.4f : k.m_max.x + 0.4f;
        float span = hi - lo, mid = ( lo + hi ) * 0.5f, top = k.m_floor + CraneTop;
        float g = k.m_alongX ? k.m_hook.x : k.m_hook.z;
        auto  at = [&]( float along, float y, float across )
        { return k.m_alongX ? Vector3{ along, y, across } : Vector3{ across, y, along }; };
        auto size = [&]( float along, float y, float across )
        { return k.m_alongX ? Vector3{ along, y, across } : Vector3{ across, y, along }; };
        float railLen = k.m_alongX ? k.m_max.x - k.m_min.x : k.m_max.z - k.m_min.z;
        float railMid = k.m_alongX ? ( k.m_min.x + k.m_max.x ) * 0.5f : ( k.m_min.z + k.m_max.z ) * 0.5f;
        for ( float side : { lo, hi } )
        {
            box( at( railMid, k.m_floor + 0.06f, side ), size( railLen, 0.12f, 0.3f ), S_METAL );
            box( at( g, k.m_floor + CraneTop * 0.5f, side ), size( 0.5f, CraneTop, 0.5f ), S_FOREMAN );
            box( at( g, k.m_floor + 0.3f, side ), size( 1.8f, 0.5f, 0.8f ), S_DARK );
        }
        box( at( g, top, mid ), size( 0.7f, 0.7f, span + 0.5f ), S_FOREMAN );
        float across = k.m_alongX ? k.m_hook.z : k.m_hook.x;
        box( at( g, top - 0.6f, across ), size( 1.2f, 0.5f, 1.4f ), S_DARK );
        float cableTop = top - 0.85f, cableLow = k.m_hook.y + LoadHalf * 2.0f + 0.15f;
        if ( cableTop > cableLow )
            box( at( g, ( cableTop + cableLow ) * 0.5f, across ), size( 0.06f, cableTop - cableLow, 0.06f ), S_DARK );
        box( at( g, k.m_hook.y + LoadHalf * 2.0f + 0.08f, across ), size( 1.5f, 0.15f, 3.0f ), S_HAZARD );
        box( at( g, k.m_hook.y + LoadHalf, across ), size( 1.4f, LoadHalf * 2.0f, 2.8f ), S_BOX );
        if ( k.m_state == 1 || k.m_state == 2 )
        {
            // The frame where it will land, glowing red.
            float   blink = 0.6f + 0.4f * sinf( m_time * 18.0f );
            Vector4 red = { 30.0f * blink, 2.0f, 1.5f, 0.0f };
            for ( float s : { -1.0f, 1.0f } )
            {
                box( at( g + s * 0.8f, k.m_floor + 0.03f, across ), size( 0.1f, 0.03f, 3.2f ), S_GLOW );
                out.back().m_emissive = red, out.back().m_sunShadow = out.back().m_spotShadow = false;
                box( at( g, k.m_floor + 0.03f, across + s * 1.55f ), size( 1.7f, 0.03f, 0.1f ), S_GLOW );
                out.back().m_emissive = red, out.back().m_sunShadow = out.back().m_spotShadow = false;
            }
        }
    }
}

}   // namespace spaceopera

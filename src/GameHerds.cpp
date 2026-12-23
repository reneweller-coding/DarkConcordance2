/**
 * @file GameHerds.cpp
 * @brief Brise's herds and the one who counts them: the harvest company's winches stand on the decks' edges, their
 *        catch lines down in the haze in the Treibenden's flesh. Cut one loose (as a terminal is used) and its herd
 *        drifts free. If at least half of them were cut loose before the slaughter ship's fight, COUNTER decides to
 *        help: its harvest drones take over the ship's machines for a while and cut into the ship itself; if not, it
 *        stays out. Cut loose by half or more is remembered ("herds.freed": COUNTER's greeting, the Losrat).
 *
 *        Switched on by the level file: "winches n" (up to n winches where the level put a thing "winch").
 * @author Rene Weller
 */
#include "Game.h"
#include "GameShared.h"

#include "MeshBuilder.h"
#include "Text.h"

#include <raymath.h>

#include <cmath>

namespace spaceopera
{

using namespace play;

namespace
{

constexpr float WinchSee = 9.0f;      ///< metres: the first winch seen ("winchnear")
constexpr int   HelpTakes = 3;        ///< machines COUNTER's drones take over when the ship's fight begins
constexpr float HelpTime = 25.0f;     ///< seconds they fight for the hero
constexpr float HelpReach = 60.0f;    ///< metres round the hero where it looks for them (asleep or awake)
constexpr float HelpCut = 0.15f;      ///< what of the ship's health its drones cut away
constexpr float HelpWindow = 20.0f;   ///< seconds its drones look for machines once the fight has begun
constexpr int   HelpZaps = 6;         ///< cuts at the ship\'s men when there is no machine to take

}   // namespace

void Game::loadHerds()
{
    int most = (int)m_level.num( "winches" );
    if ( most <= 0 ) return;
    auto isVoid = [&]( int r, int c ) { return m_level.cell( r, c ).m_kind == CellE::VOID; };
    for ( const Thing &t : m_level.m_things )
    {
        if ( t.m_name != "winch" || m_winches >= most || !m_level.walkable( t.m_row, t.m_col ) ) continue;
        // At a deck's edge, its line over the void (the nearest edge within six cells of where the level put it); the
        // hero stands on the deck's side of it.
        const int dr[4] = { -1, 1, 0, 0 }, dc[4] = { 0, 0, -1, 1 };
        int       edge = -1, step = 0;
        for ( ; step <= 6 && edge < 0; ++step )
            for ( int k = 0; k < 4 && edge < 0; ++k )
            {
                int r = t.m_row + dr[k] * step, c = t.m_col + dc[k] * step;
                if ( m_level.walkable( r, c ) && isVoid( r + dr[k], c + dc[k] ) ) edge = k;
            }
        if ( edge < 0 ) continue;
        --step;
        Usable u;
        u.m_kind = 3;
        u.m_row = t.m_row + dr[edge] * step;
        u.m_col = t.m_col + dc[edge] * step;
        bool taken = false;
        for ( const Usable &o : m_usables ) taken = taken || ( o.m_row == u.m_row && o.m_col == u.m_col );
        if ( taken ) continue;
        u.m_out = { (float)dc[edge], 0.0f, (float)dr[edge] };
        u.m_at = Vector3Add( t.m_pos, Vector3Scale( u.m_out, CellSize * ( step + 0.3f ) ) );
        u.m_at.y = m_level.floorAt( u.m_at.x, u.m_at.z );
        u.m_pos = Vector3Subtract( u.m_at, Vector3Scale( u.m_out, 1.1f ) );
        m_usables.push_back( u );
        m_level.m_props.push_back( { u.m_at, 0.55f } );
        ++m_winches;
    }
    if ( m_winches == 0 ) return;
    std::string at;
    for ( const Usable &u : m_usables )
        if ( u.m_kind == 3 ) at += TextFormat( " %.0f,%.0f", u.m_at.x, u.m_at.z );
    TraceLog( LOG_WARNING, "WINCHES: %d at%s", m_winches, at.c_str() );
    // A frame on the deck, its drum across, the line from the drum over the edge.
    MeshBuilder frame;
    for ( float x : { -0.55f, 0.55f } ) frame.box( place( { x, 0.45f, 0.0f } ), { 0.08f, 0.45f, 0.3f } );
    frame.box( place( { 0.0f, 0.06f, 0.0f } ), { 0.7f, 0.06f, 0.42f } );
    m_winchMesh = frame.build().front();
    MeshBuilder drum;
    drum.cylinder( MatrixMultiply( MatrixRotateZ( PI * 0.5f ), MatrixTranslate( 0.5f, 0.0f, 0.0f ) ), 0.3f, 1.0f, 14 );
    m_winchDrum = drum.build().front();
}

void Game::useWinch( Usable &u )
{
    // Cut loose: the drum spins out, the line whips away into the haze.
    u.m_used = true;
    ++m_winchesCut;
    Vector3 drum = Vector3Add( u.m_at, { 0.0f, 0.75f, 0.0f } );
    sparks( drum, u.m_out, 22, { 255, 210, 150, 255 }, 3.0f );
    for ( int i = 0; i < 14; ++i )
        m_particles.push_back( { Vector3Add( drum, Vector3Scale( u.m_out, 0.3f + i * 0.25f ) ),
                                 Vector3Add( Vector3Scale( u.m_out, 4.0f ), { 0.0f, -3.0f - rnd() * 2.0f, 0.0f } ),
                                 1.0f,
                                 1.0f,
                                 0.02f,
                                 { 60, 55, 50, 255 },
                                 1 } );
    m_audio.play( SfxE::SLAM, drum, m_camTarget, 0.6f );
    m_toast = TextFormat( tr( "hud.winch" ), m_winchesCut, m_winches );
    m_toastColor = { 255, 190, 170, 255 };
    m_toastTimer = 3.0f;
    fire( "winch" );
    TraceLog( LOG_WARNING, "WINCH: %d of %d cut loose", m_winchesCut, m_winches );
    if ( m_winchesCut * 2 >= m_winches && !m_progress.m_flags.count( "herds.freed" ) )
    {
        m_progress.m_flags.insert( "herds.freed" );
        fire( "herds.freed" );
    }
}

void Game::updateHerds( float dt )
{
    if ( m_winches == 0 ) return;
    for ( Usable &u : m_usables )
    {
        if ( u.m_kind != 3 ) continue;
        if ( !u.m_used && Vector3Distance( u.m_at, m_pos ) < WinchSee ) fire( "winchnear" );
        if ( u.m_used && u.m_open < 1.0f ) u.m_open = fminf( 1.0f, u.m_open + dt * 0.4f );
    }
    // The machines COUNTER's drones have taken (Malin's swarm runs them for her; for the others they run here).
    if ( m_heroKind != HeroE::MALIN ) updateHacked( dt );
    // While its drones are out (a while after the fight began): they take what comes into the fight.
    if ( m_helpT > 0.0f )
    {
        m_helpT -= dt;
        if ( fmodf( m_helpT, 1.5f ) < dt ) helpTake();
    }
    if ( m_herdsJudged || !m_fired.count( "bossstart" ) ) return;
    m_herdsJudged = true;
    if ( m_winchesCut * 2 < m_winches )
    {
        fire( "zaehler.away" );
        TraceLog( LOG_WARNING, "COUNTER: stays out (%d of %d cut)", m_winchesCut, m_winches );
        return;
    }
    // COUNTER helps: its harvest drones come down out of the haze onto the ship, then onto its machines.
    Vector3 sky = Vector3Add( m_pos, { 0.0f, 30.0f, 0.0f } );
    int     b = boss();
    m_helpT = HelpWindow;
    helpTake();
    // The ship itself, if it is a foe of its own (a machine of weak points is cut into once it fights: helpTake).
    if ( b >= 0 )
    {
        Foe    &ship = m_foes[b];
        Vector3 at = Vector3Add( ship.m_pos, { 0.0f, foeHeight( ship ), 0.0f } );
        m_tracers.push_back( { sky, at, 0.5f } );
        sparks( at, { 0.0f, 1.0f, 0.0f }, 30, { 255, 200, 160, 255 }, 3.5f );
        hurtFoe( ship, ship.m_hpMax * HelpCut, { 0.0f, -1.0f, 0.0f } );
    }
    m_audio.play( SfxE::HACK, m_pos, m_camTarget, 0.9f );
    m_toast = tr( "hud.zaehlerhelps" );
    m_toastColor = { 255, 200, 150, 255 };
    m_toastTimer = 4.0f;
    fire( "zaehler.helps" );
    TraceLog( LOG_WARNING, "COUNTER: helps" );
}

void Game::helpTake()
{
    // The ship as a machine of weak points (Brise's Bell): each cut into, once it fights.
    Vector3 sky = Vector3Add( m_pos, { 0.0f, 30.0f, 0.0f } );
    int     b = boss();
    if ( !m_helpShip && m_tugOn && partsLive() )
    {
        m_helpShip = true;
        for ( int i = 0; i < (int)m_parts.size(); ++i )
            if ( m_parts[i].m_hp > 0.0f )
            {
                m_tracers.push_back( { sky, m_parts[i].m_pos, 0.5f } );
                hitPart( i, m_parts[i].m_max * HelpCut, m_parts[i].m_pos );
            }
        TraceLog( LOG_WARNING, "COUNTER: cut into the ship's weak points" );
    }
    // The ship's machines within reach, awake or not (not the ship itself), up to HelpTakes in all.
    for ( int i = 0; i < (int)m_foes.size() && m_helpTaken < HelpTakes; ++i )
    {
        Foe &f = m_foes[i];
        if ( i == b || !f.m_alive || f.m_hidden || f.m_hacked > 0.0f || !hackable( i ) ||
             Vector3Distance( f.m_pos, m_pos ) > HelpReach )
            continue;
        f.m_hacked = HelpTime;
        f.m_zapT = 0.4f;
        f.m_state = FoeStateE::CHASE;
        f.m_fuse = -1.0f;
        f.m_awake = true;
        m_tracers.push_back( { sky, Vector3Add( f.m_pos, { 0.0f, foeHeight( f ), 0.0f } ), 0.5f } );
        ++m_helpTaken;
        TraceLog( LOG_WARNING, "COUNTER: took a machine (%d)", m_helpTaken );
        return;
    }
    // No machine to take: its drones cut at whoever fights for the ship near the hero.
    for ( Foe &f : m_foes )
    {
        if ( m_helpZaps >= HelpZaps || &f - m_foes.data() == b || !f.m_alive || f.m_hidden || !f.m_awake ||
             f.m_hacked > 0.0f || Vector3Distance( f.m_pos, m_pos ) > 20.0f )
            continue;
        Vector3 at = Vector3Add( f.m_pos, { 0.0f, foeHeight( f ), 0.0f } );
        m_tracers.push_back( { sky, at, 0.4f } );
        sparks( at, { 0.0f, 1.0f, 0.0f }, 12, { 255, 200, 160, 255 }, 2.5f );
        hurtFoe( f, f.m_hpMax * 0.35f, { 0.0f, -1.0f, 0.0f } );
        ++m_helpZaps;
        TraceLog( LOG_WARNING, "COUNTER: cut at an enemy (%d)", m_helpZaps );
        return;
    }
}

bool Game::autoWork( GameInput &in )
{
    // The autopilot: a winch or a charge close by, on this floor, the way there clear, and no foe awake near: go and
    // work it (while a charge is being stilled, stand).
    if ( m_winches == 0 && m_charges.empty() && !m_level.num( "mirrors" ) ) return false;
    if ( m_defusing >= 0 ) return true;
    for ( const Foe &f : m_foes )
        if ( f.m_alive && !f.m_hidden && f.m_awake && f.m_hacked <= 0.0f && Vector3Distance( f.m_pos, m_pos ) < 10.0f )
            return false;
    int   best = -1;
    float bestDist = 12.0f;
    for ( size_t i = 0; i < m_usables.size(); ++i )
    {
        const Usable &u = m_usables[i];
        if ( u.m_kind < 3 || u.m_used || fabsf( u.m_at.y - m_pos.y ) > 0.6f ) continue;
        float d = Vector2Distance( { m_pos.x, m_pos.z }, { u.m_pos.x, u.m_pos.z } );
        if ( d >= bestDist ||
             !los( Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } ), Vector3Add( u.m_at, { 0.0f, 0.8f, 0.0f } ) ) )
            continue;
        bool floor = true;
        for ( float t = 0.5f; t < d && floor; t += 0.5f )
        {
            Vector3 p = Vector3Lerp( m_pos, u.m_pos, t / d );
            floor = fabsf( groundAt( { p.x, m_pos.y + 0.5f, p.z } ) - m_pos.y ) < 0.6f;
            // (Nothing standing in the way either, but for what it is fixed to: it ran against two centrifuges for good.)
            for ( const Prop &q : m_level.m_props )
                floor = floor && ( Vector2Distance( { q.m_pos.x, q.m_pos.z }, { p.x, p.z } ) > q.m_radius + 0.3f ||
                                   Vector2Distance( { q.m_pos.x, q.m_pos.z }, { u.m_at.x, u.m_at.z } ) < 0.6f );
        }
        if ( floor ) bestDist = d, best = (int)i;
    }
    if ( best < 0 ) return false;
    const Usable &u = m_usables[best];
    if ( bestDist > 0.9f )
        in.m_move = Vector2Normalize( { u.m_pos.x - m_pos.x, u.m_pos.z - m_pos.z } );
    else
        in.m_use = true;
    return true;
}

void Game::poseWinch( const Usable &u, Matrix place, std::vector<Drawable> &out )
{
    Drawable d;
    d.m_cutaway = true;
    d.m_transform = place;
    d.m_mesh = m_winchMesh;
    d.m_surface = S_METAL;
    out.push_back( d );
    // The drum turns slowly while it holds (the herd pulls), and spins out once cut loose.
    float spin = u.m_used ? 40.0f * ( 1.0f - ( 1.0f - u.m_open ) * ( 1.0f - u.m_open ) ) : 0.3f * sinf( m_time * 0.7f );
    Matrix drum =
        MatrixMultiply( MatrixMultiply( MatrixRotateX( spin ), MatrixTranslate( 0.0f, 0.75f, 0.0f ) ), place );
    d.m_transform = drum;
    d.m_mesh = m_winchDrum;
    d.m_surface = S_HAZARD;
    out.push_back( d );
    if ( u.m_used ) return;
    // The catch line, from the drum over the edge and down into the haze.
    Vector3 top = Vector3Add( u.m_at, { 0.0f, 0.75f, 0.0f } );
    Vector3 low = Vector3Add( top, Vector3Add( Vector3Scale( u.m_out, 2.5f ), { 0.0f, -14.0f, 0.0f } ) );
    Vector3 mid = Vector3Scale( Vector3Add( top, low ), 0.5f );
    Vector3 dir = Vector3Normalize( Vector3Subtract( low, top ) );
    float   len = Vector3Distance( top, low );
    Matrix  turn = MatrixMultiply( MatrixRotateX( -acosf( Clamp( -dir.y, -1.0f, 1.0f ) ) ),
                                   MatrixRotateY( atan2f( u.m_out.x, u.m_out.z ) ) );
    d.m_transform = MatrixMultiply( MatrixMultiply( MatrixScale( 0.04f, len, 0.04f ), turn ),
                                    MatrixTranslate( mid.x, mid.y, mid.z ) );
    d.m_mesh = m_cutMesh;
    d.m_surface = S_DARK;
    d.m_sunShadow = d.m_spotShadow = false;
    out.push_back( d );
}

}   // namespace spaceopera

/**
 * @file GameCharges.cpp
 * @brief The archive's return: the Unconditionals have wired the racks with charges, each on its own fuse. One stays
 *        at a charge a moment to defuse it (its light turns green); a fuse that runs out blows its row of racks. If Jens
 *        was spared in Kehr he is in the far rows and has stilled a third of them before the hero comes. How the
 *        archive came through is remembered for the epilogue ("archive.whole" or "archive.scarred").
 *
 *        Switched on by the level file: "charges n first last" (up to n charges where the level put a thing "charge",
 *        their fuses running out between first and last seconds).
 * @author Rene Weller
 */
#include "Game.h"
#include "GameShared.h"

#include "Text.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>

namespace spaceopera
{

using namespace play;

namespace
{

constexpr float DefuseTime = 2.2f;    ///< seconds at a charge to still it
constexpr float DefuseReach = 1.8f;   ///< metres one may stand from it while at work
constexpr float BlastHurt = 40.0f;    ///< what a charge does to whoever stands by it
constexpr float BlastReach = 3.4f;    ///< and how far

}   // namespace

void Game::loadCharges()
{
    int most = (int)m_level.num( "charges" );
    if ( most <= 0 ) return;
    float first = m_level.num( "charges", 1, 240.0f ), last = m_level.num( "charges", 2, 720.0f );
    for ( const Thing &t : m_level.m_things )
    {
        if ( t.m_name != "charge" || (int)m_charges.size() >= most || !m_level.walkable( t.m_row, t.m_col ) ) continue;
        Usable u;
        u.m_kind = 4;
        u.m_row = t.m_row;
        u.m_col = t.m_col;
        u.m_at = t.m_pos;
        u.m_pos = t.m_pos;
        m_usables.push_back( u );
        m_level.m_props.push_back( { u.m_at, 0.4f } );
        m_charges.push_back( { (int)m_usables.size() - 1, 0.0f, 0 } );
    }
    if ( m_charges.empty() ) return;
    // The fuses: the nearest charge runs out first (one can reach it), the farthest last.
    std::sort( m_charges.begin(), m_charges.end(),
               [&]( const Charge &a, const Charge &b )
               {
                   return Vector3Distance( m_usables[a.m_usable].m_at, m_pos ) <
                          Vector3Distance( m_usables[b.m_usable].m_at, m_pos );
               } );
    int n = (int)m_charges.size();
    for ( int i = 0; i < n; ++i )
        m_charges[i].m_fuse = first + ( last - first ) * ( n > 1 ? (float)i / ( n - 1 ) : 0.0f );
    // Jens in the far rows: a third of them (the farthest) are still before the hero gets there.
    if ( m_progress.m_flags.count( "jens.spared" ) || m_fired.count( "jens.spared" ) )
        for ( int i = n - 1; i >= n - std::max( 1, n / 3 ); --i )
        {
            m_charges[i].m_state = 1;
            m_usables[m_charges[i].m_usable].m_used = true;
        }
    TraceLog( LOG_WARNING, "CHARGES: %d", n );
}

void Game::startDefuse( int usable )
{
    m_defusing = usable;
    m_audio.play( SfxE::BLOCK, m_usables[usable].m_at, m_camTarget, 0.4f );
    fire( "defusing" );
}

void Game::updateCharges( float dt )
{
    if ( m_charges.empty() ) return;
    if ( m_time > 4.0f && m_fired.count( "jens.spared" ) ) fire( "jenshelps" );
    int still = 0, blown = 0;
    for ( Charge &c : m_charges )
    {
        Usable &u = m_usables[c.m_usable];
        if ( c.m_state == 0 && m_defusing == c.m_usable )
        {
            // At work on it: as long as one stays by it.
            if ( m_dead || Vector2Distance( { m_pos.x, m_pos.z }, { u.m_at.x, u.m_at.z } ) > DefuseReach )
                m_defusing = -1;
            else if ( ( u.m_open += dt / DefuseTime ) >= 1.0f )
            {
                c.m_state = 1;
                u.m_used = true;
                m_defusing = -1;
                m_audio.play( SfxE::PICKUP, u.m_at, m_camTarget, 0.8f );
                fire( "defused" );
                TraceLog( LOG_WARNING, "CHARGES: one stilled at %.0f,%.0f", u.m_at.x, u.m_at.z );
            }
        }
        if ( c.m_state == 0 && !m_finished && m_time > c.m_fuse )
        {
            // Its fuse ran out: the row of racks goes with it.
            c.m_state = 2;
            u.m_used = true;
            if ( m_defusing == c.m_usable ) m_defusing = -1;
            blast( Vector3Add( u.m_at, { 0.0f, 0.5f, 0.0f } ), BlastHurt, BlastReach );
            if ( Vector3Distance( u.m_at, m_pos ) < BlastReach )
            {
                m_hurtBy = "charge";
                hurtHero( BlastHurt, Vector3Scale( Vector3Normalize( Vector3Subtract( m_pos, u.m_at ) ), 5.0f ),
                          u.m_at );
            }
            m_toast = tr( "hud.chargeblown" );
            m_toastColor = { 255, 120, 90, 255 };
            m_toastTimer = 3.0f;
            fire( "chargeblown" );
            TraceLog( LOG_WARNING, "CHARGES: one blown at %.0f,%.0f t=%.0f", u.m_at.x, u.m_at.z, m_time );
        }
        still += c.m_state == 1 ? 1 : 0;
        blown += c.m_state == 2 ? 1 : 0;
    }
    if ( still + blown == (int)m_charges.size() ) fire( "charges.done" );
    // How the archive came through, once its fight is over.
    if ( m_fired.count( "bossdead" ) && !m_fired.count( "chargescounted" ) )
    {
        fire( "chargescounted" );
        m_progress.m_flags.insert( blown == 0 ? "archive.whole" : "archive.scarred" );
        TraceLog( LOG_WARNING, "CHARGES: %d stilled, %d blown", still, blown );
    }
}

void Game::poseCharge( const Usable &u, Matrix place, std::vector<Drawable> &out )
{
    const Charge *c = nullptr;
    for ( const Charge &k : m_charges )
        if ( &m_usables[k.m_usable] == &u ) c = &k;
    if ( !c || c->m_state == 2 ) return;
    Drawable d;
    d.m_cutaway = true;
    d.m_mesh = m_cutMesh;
    d.m_surface = S_DARK;
    d.m_transform = MatrixMultiply(
        MatrixMultiply( MatrixScale( 0.55f, 0.32f, 0.36f ), MatrixTranslate( 0.0f, 0.16f, 0.0f ) ), place );
    out.push_back( d );
    d.m_surface = S_HAZARD;
    d.m_transform = MatrixMultiply(
        MatrixMultiply( MatrixScale( 0.57f, 0.06f, 0.38f ), MatrixTranslate( 0.0f, 0.2f, 0.0f ) ), place );
    out.push_back( d );
    // The light: red, blinking faster as the fuse runs down; green once still.
    float left = c->m_fuse - m_time;
    float rate = left < 30.0f ? 6.0f : ( left < 90.0f ? 3.0f : 1.2f );
    bool  on = c->m_state == 1 || fmodf( m_time * rate, 1.0f ) < 0.5f;
    d.m_surface = S_GLOW;
    d.m_transform = MatrixMultiply(
        MatrixMultiply( MatrixScale( 0.1f, 0.06f, 0.1f ), MatrixTranslate( 0.0f, 0.36f, 0.0f ) ), place );
    d.m_emissive = c->m_state == 1 ? Vector4{ 0.3f, 3.0f, 0.6f, 0.0f }
                   : on            ? Vector4{ 6.0f, 0.4f, 0.2f, 0.0f }
                                   : Vector4{ 0.4f, 0.05f, 0.03f, 0.0f };
    d.m_sunShadow = d.m_spotShadow = false;
    out.push_back( d );
}

void Game::drawChargesHud( int w, int h, float s )
{
    if ( m_charges.empty() || m_finished ) return;
    int   still = 0, blown = 0;
    float next = -1.0f;
    for ( const Charge &c : m_charges )
    {
        still += c.m_state == 1 ? 1 : 0;
        blown += c.m_state == 2 ? 1 : 0;
        if ( c.m_state == 0 && ( next < 0.0f || c.m_fuse < next ) ) next = c.m_fuse;
    }
    std::string line = TextFormat( tr( "hud.charges" ), still, (int)m_charges.size() );
    if ( blown > 0 ) line += TextFormat( tr( "hud.chargeslost" ), blown );
    if ( next > 0.0f )
    {
        int left = (int)fmaxf( 0.0f, next - m_time );
        line += TextFormat( tr( "hud.chargenext" ), left / 60, left % 60 );
    }
    Vector2 m = MeasureTextEx( m_font, line.c_str(), 20 * s, 1.0f );
    Vector2 p = { w - 40.0f * s - m.x, 40.0f * s };
    DrawTextEx( m_font, line.c_str(), { p.x + 2.0f * s, p.y + 2.0f * s }, 20 * s, 1.0f, { 0, 0, 0, 180 } );
    DrawTextEx( m_font, line.c_str(), p, 20 * s, 1.0f, { 255, 200, 180, 230 } );
    // The work in hand: how far along.
    if ( m_defusing >= 0 )
    {
        const Usable &u = m_usables[m_defusing];
        Vector2       at = GetWorldToScreenEx( Vector3Add( u.m_at, { 0.0f, 1.4f, 0.0f } ), m_cam, w, h );
        DrawRing( at, 16.0f * s, 21.0f * s, -90.0f, -90.0f + 360.0f * u.m_open, 32, { 140, 255, 160, 230 } );
    }
}

}   // namespace spaceopera

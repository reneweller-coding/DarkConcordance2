/**
 * @file GameMirrors.cpp
 * @brief The mirror field: the Collegium has turned Sund's light mirrors onto a ring of homes, and their beams burn
 *        lines across the foil (the level's "pulses"). Small steering mirrors stand on the foil; turn one (as a terminal
 *        is used) and the next beams come down along the row where most of the enemies stand, never along the hero's
 *        own row or column.
 *
 *        Switched on by the level file: "mirrors n" (up to n mirrors where the level put a thing "mirror"); each one
 *        turned sends MirrorShots beams.
 * @author Rene Weller
 */
#include "Game.h"
#include "GameShared.h"

#include "Text.h"

#include <raymath.h>

#include <cmath>
#include <cstdlib>

namespace spaceopera
{

using namespace play;

namespace
{

constexpr int   MirrorShots = 3;     ///< beams one turned mirror sends onto the enemies
constexpr float MirrorAim = 22.0f;   ///< metres round the hero where it looks for them

}   // namespace

void Game::loadMirrors()
{
    int most = (int)m_level.num( "mirrors" );
    if ( most <= 0 ) return;
    int n = 0;
    for ( const Thing &t : m_level.m_things )
    {
        if ( t.m_name != "mirror" || n >= most || !m_level.walkable( t.m_row, t.m_col ) ) continue;
        Usable u;
        u.m_kind = 5;
        u.m_row = t.m_row;
        u.m_col = t.m_col;
        u.m_at = t.m_pos;
        u.m_out = { 0.0f, 0.0f, 1.0f };
        u.m_pos = Vector3Add( u.m_at, { 0.0f, 0.0f, 1.0f } );
        m_usables.push_back( u );
        m_level.m_props.push_back( { u.m_at, 0.45f } );
        ++n;
    }
    if ( n > 0 ) TraceLog( LOG_WARNING, "MIRRORS: %d", n );
}

void Game::turnMirror( Usable &u )
{
    u.m_used = true;
    m_mirrorShots += MirrorShots;
    sparks( Vector3Add( u.m_at, { 0.0f, 1.6f, 0.0f } ), { 0.0f, 1.0f, 0.0f }, 16, { 255, 245, 210, 255 }, 2.5f );
    m_audio.play( SfxE::DOOR, u.m_at, m_camTarget, 0.6f );
    m_toast = TextFormat( tr( "hud.mirror" ), m_mirrorShots );
    m_toastColor = { 255, 235, 180, 255 };
    m_toastTimer = 3.0f;
    fire( "mirror" );
    TraceLog( LOG_WARNING, "MIRROR: turned, %d beams to send", m_mirrorShots );
}

bool Game::mirrorCut( Cut &cut )
{
    // Along the row (or column) through an enemy that has the most others in it, within seven cells either way;
    // never the hero's own row or column.
    if ( m_mirrorShots <= 0 ) return false;
    int hr, hc;
    m_level.cellOf( m_pos, hr, hc );
    int  best = 0, br = 0, bc = 0;
    bool bx = true;
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || !f.m_awake || f.m_hacked > 0.0f || f.m_kind == FoeE::TAXATOR ||
             Vector3Distance( f.m_pos, m_pos ) > MirrorAim )
            continue;
        int fr, fc;
        m_level.cellOf( f.m_pos, fr, fc );
        for ( bool alongX : { true, false } )
        {
            if ( alongX ? fr == hr : fc == hc ) continue;
            int count = 0;
            for ( const Foe &o : m_foes )
            {
                if ( !o.m_alive || o.m_hidden || o.m_hacked > 0.0f ) continue;
                int r, c;
                m_level.cellOf( o.m_pos, r, c );
                count += alongX ? ( r == fr && abs( c - fc ) <= 7 ) : ( c == fc && abs( r - fr ) <= 7 );
            }
            if ( count > best ) best = count, br = fr, bc = fc, bx = alongX;
        }
    }
    if ( best == 0 ) return false;
    cut.m_dr = bx ? 0 : 1;
    cut.m_dc = bx ? 1 : 0;
    cut.m_len = 15;
    cut.m_r0 = bx ? br : br - 7;
    cut.m_c0 = bx ? bc - 7 : bc;
    --m_mirrorShots;
    fire( "mirrorbeam" );
    TraceLog( LOG_WARNING, "MIRROR: a beam onto %d enemies", best );
    return true;
}

void Game::poseMirror( const Usable &u, Matrix place, std::vector<Drawable> &out )
{
    // A post, and on it a panel that turns once the mirror is set (it shines while its beams are still to come).
    Drawable d;
    d.m_cutaway = true;
    d.m_mesh = m_cutMesh;
    d.m_surface = S_METAL;
    d.m_transform = MatrixMultiply(
        MatrixMultiply( MatrixScale( 0.12f, 1.3f, 0.12f ), MatrixTranslate( 0.0f, 0.65f, 0.0f ) ), place );
    out.push_back( d );
    float  turn = u.m_used ? 0.9f : 0.15f * sinf( m_time * 0.5f + u.m_col );
    Matrix panel = MatrixMultiply( MatrixMultiply( MatrixRotateX( -0.6f ), MatrixRotateY( turn ) ),
                                   MatrixMultiply( MatrixTranslate( 0.0f, 1.55f, 0.0f ), place ) );
    d.m_transform = MatrixMultiply( MatrixScale( 1.3f, 0.95f, 0.05f ), panel );
    d.m_surface = S_METAL;
    out.push_back( d );
    float shine = u.m_used && m_mirrorShots > 0 ? 3.5f : 0.6f;
    d.m_transform = MatrixMultiply(
        MatrixMultiply( MatrixScale( 1.18f, 0.83f, 0.02f ), MatrixTranslate( 0.0f, 0.0f, 0.03f ) ), panel );
    d.m_surface = S_GLOW;
    d.m_emissive = { 1.0f * shine, 0.95f * shine, 0.8f * shine, 0.0f };
    d.m_sunShadow = d.m_spotShadow = false;
    out.push_back( d );
}

}   // namespace spaceopera

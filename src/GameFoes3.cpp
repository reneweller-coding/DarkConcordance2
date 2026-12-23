/**
 * @file GameFoes3.cpp
 * @brief Part 2's foot soldiers: the Collegium's holding drones (they grip the hero and carry them off), cloaked agents
 *        and mirror shields; the militia's net throwers; the Prüfstelle's shutdown gunners; the harvest company's
 *        harpooners; the Unconditionals' fire throwers; the founders' guard dropping on ropes. A level turns a share
 *        of its foot soldiers into them ("foevariant netter 0.3"); the factions of part 2 in their own colours.
 * @author Rene Weller
 */
#include "Game.h"
#include "GameShared.h"

#include "MeshBuilder.h"

#include <raymath.h>

#include <cmath>

namespace spaceopera
{

using namespace play;

namespace
{

constexpr float NetReach = 12.0f;     ///< a net thrower throws this far
constexpr float NetTime = 2.2f;       ///< the hero crawls this long in a net
constexpr float NetGrace = 3.0f;      ///< after a net no other catches the hero this long
constexpr float PulseCharge = 1.2f;   ///< a shutdown gunner's pulse charges this long (a blue ring shows it)
constexpr float PulseTime = 4.0f;     ///< the hero's skills stay dark this long
constexpr float HarpoonAim = 0.8f;    ///< a harpooner aims this long
constexpr float HarpoonPull = 8.0f;   ///< the line pulls the hero in this hard
constexpr float GripTime = 3.5f;      ///< a holding drone holds on this long at most
constexpr float GripPull = 1.7f;      ///< and carries the hero off this fast
constexpr float GripBreak = 0.25f;    ///< this share of its health shot off, it lets go
constexpr float CloakSeen = 5.0f;     ///< a cloaked agent shows this close
constexpr float RopeHeight = 7.0f;    ///< a rope dropper waits this high
constexpr float RopeWake = 7.0f;      ///< and drops when the hero comes this near

}   // namespace

bool Game::foeVariantNamed( const std::string &name, FoeE &kind, int &variant )
{
    static const std::pair<const char *, std::pair<FoeE, int>> named[] = {
        { "holder", { FoeE::DRONE, v2::Holder } },        { "cloak", { FoeE::BATON, v2::Cloak } },
        { "roper", { FoeE::BATON, v2::Roper } },          { "mirrorshield", { FoeE::SHIELD, v2::Mirror } },
        { "netter", { FoeE::GUNNER, v2::Netter } },       { "pulser", { FoeE::GUNNER, v2::Pulser } },
        { "harpooner", { FoeE::GUNNER, v2::Harpooner } }, { "firebrand", { FoeE::GUNNER, v2::Firebrand } }
    };
    for ( const auto &[n, kv] : named )
        if ( name == n )
        {
            kind = kv.first;
            variant = kv.second;
            return true;
        }
    return false;
}

void Game::buildFoes3()
{
    // The new kinds in the place's colours: each carries its own tool.
    dropLooks();
    int armour = factionArmour( m_level.m_faction );
    if ( armour < 0 ) armour = S_SECURITY;
    Vector4 visor = factionVisor( m_level.m_faction );
    auto    make = [&]( Figure &fig, WeaponE weapon, int shape, int heft, Vector3 scale, int metal )
    {
        FigureSurfaces s = { armour, S_DARK, metal, S_GLOW };
        s.m_visor = visor;
        s.m_weapon = weapon;
        s.m_shape = shape;
        s.m_heft = heft;
        s.m_scale = scale;
        fig.build( s );
    };
    make( m_netterFigure, WeaponE::RIFLE, 2, 0, { 1.05f, 1.0f, 1.05f }, S_METAL );    // a scatter tube: the nets
    make( m_pulserFigure, WeaponE::RIFLE, 5, 1, { 1.0f, 1.0f, 1.0f }, S_METAL );      // an arc emitter
    make( m_harpoonFigure, WeaponE::RIFLE, 3, 0, { 1.08f, 1.02f, 1.05f }, S_RUST );   // a long rail: the harpoon
    make( m_firebrandFigure, WeaponE::NONE, 0, 0, { 0.98f, 1.0f, 0.98f }, S_RUST );   // hands free to throw
    make( m_cloakFigure, WeaponE::BATON, 0, 0, { 0.95f, 1.02f, 0.95f }, S_METAL );    // slim, a blade-baton
    make( m_roperFigure, WeaponE::HAMMER, 1, 1, { 1.08f, 1.0f, 1.08f }, S_FOIL );     // a boarding axe, brass
    make( m_mirrorFigure, WeaponE::HAMMER, 3, 1, { 1.05f, 1.0f, 1.05f }, S_FOIL );    // a mirror shield, a maul
    // A holding drone's claws: four hooked arms under the body.
    MeshBuilder claws;
    for ( int i = 0; i < 4; ++i )
    {
        float   a = PI * 0.25f + i * PI * 0.5f;
        Vector3 root = { cosf( a ) * 0.22f, -0.12f, sinf( a ) * 0.22f };
        Vector3 knee = { cosf( a ) * 0.42f, -0.42f, sinf( a ) * 0.42f };
        Vector3 tip = { cosf( a ) * 0.22f, -0.7f, sinf( a ) * 0.22f };
        for ( auto [p, q] : { std::pair{ root, knee }, std::pair{ knee, tip } } )
        {
            Vector3 d = Vector3Subtract( q, p );
            Vector3 y = Vector3Normalize( d );
            Vector3 x = Vector3Normalize( Vector3CrossProduct( { 0.0f, 1.0f, 0.0f }, y ) );
            if ( Vector3Length( x ) < 0.5f ) x = { 1.0f, 0.0f, 0.0f };
            claws.box( frame( x, y, Vector3CrossProduct( x, y ), Vector3Lerp( p, q, 0.5f ) ),
                       { 0.03f, Vector3Length( d ) * 0.5f, 0.03f } );
        }
    }
    m_holderClaws = claws.build().front();
    // Part 2's men in frames, each in its own body: the Dyke Breaker (mud-black and Hallig's turquoise, a pile driver),
    // Jens Brock's shutdown exoskeleton (white, a maul), Inspector Oltmanns with the heavy shutdown device (grey and
    // gold, an emitter), the militia's enforcer walker (militia blue, hazard joints, a net cannon), Fenja Roloff's
    // archive frame (frost blue, a pick).
    auto frameOf = [&]( Figure &fig, int plates, int metal, WeaponE weapon, int shape, float size, Vector4 eye )
    {
        FigureSurfaces s = { plates, S_DARK, metal, S_GLOW };
        s.m_visor = eye;
        s.m_weapon = weapon;
        s.m_shape = shape;
        s.m_heft = 2;
        s.m_scale = { size * 1.15f, size, size * 1.1f };
        fig.build( s );
    };
    frameOf( m_dykeFigure, S_DYKE, S_RUST, WeaponE::HAMMER, 4, 2.45f, { 0.6f, 3.6f, 3.2f, 0.0f } );
    frameOf( m_jensFigure, S_MENDER, S_METAL, WeaponE::HAMMER, 3, 1.95f, { 1.0f, 2.2f, 4.4f, 0.0f } );
    frameOf( m_oltmannsFigure, S_INSPECTOR, S_FOIL, WeaponE::RIFLE, 5, 2.05f, { 0.8f, 1.8f, 4.6f, 0.0f } );
    frameOf( m_enforcerFigure, S_SECURITY, S_HAZARD, WeaponE::RIFLE, 2, 2.25f, { 4.0f, 2.0f, 0.3f, 0.0f } );
    frameOf( m_fenjaFigure, S_ARCHIVE, S_METAL, WeaponE::HAMMER, 2, 1.9f, { 2.4f, 3.6f, 4.8f, 0.0f } );
}

const char *Game::bossKey2( int variant )
{
    return variant == v2::Dyke       ? "boss.dyke"
           : variant == v2::Jens     ? "boss.jens"
           : variant == v2::Oltmanns ? "boss.oltmanns"
           : variant == v2::Enforcer ? "boss.enforcer"
                                     : "boss.fenja";
}

Figure &Game::bossFigure2( int variant )
{
    return variant == v2::Dyke       ? m_dykeFigure
           : variant == v2::Jens     ? m_jensFigure
           : variant == v2::Oltmanns ? m_oltmannsFigure
           : variant == v2::Enforcer ? m_enforcerFigure
                                     : m_fenjaFigure;
}

void Game::bossHelp2( Foe &f, int stage )
{
    // Each calls its own: the Dyke Breaker the militia's nets, then the worms out of the mud; Jens his squad (and his
    // pulse goes out); Oltmanns his shutdown gunners; the enforcer net throwers and batons; Fenja the archive's
    // holding drones, then its frost.
    struct Help
    {
        FoeE        kind;
        int         variant;
        const char *family;
    };
    std::vector<Help> help;
    switch ( f.m_variant )
    {
    case v2::Dyke:
        help = stage == 1 ? std::vector<Help>{ { FoeE::GUNNER, v2::Netter, nullptr },
                                               { FoeE::GUNNER, v2::Netter, nullptr },
                                               { FoeE::SHIELD, 0, nullptr } }
                          : std::vector<Help>{ { FoeE::CREATURE, 0, "mudworm" },
                                               { FoeE::CREATURE, 0, "mudworm" },
                                               { FoeE::CREATURE, 0, "mudworm" } };
        break;
    case v2::Jens:
        help = stage == 1 ? std::vector<Help>{ { FoeE::BATON, 0, nullptr },
                                               { FoeE::BATON, 0, nullptr },
                                               { FoeE::GUNNER, v2::Pulser, nullptr } }
                          : std::vector<Help>{ { FoeE::GUNNER, v2::Pulser, nullptr },
                                               { FoeE::SHIELD, 0, nullptr },
                                               { FoeE::BATON, 0, nullptr } };
        m_rings.push_back( { f.m_pos, 0.5f, 8.0f, 11.0f, 0, false } );
        m_audio.play( SfxE::HACK, f.m_pos, m_camTarget, 1.0f );
        break;
    case v2::Oltmanns:
        help = stage == 1 ? std::vector<Help>{ { FoeE::GUNNER, v2::Pulser, nullptr },
                                               { FoeE::GUNNER, v2::Pulser, nullptr },
                                               { FoeE::SHIELD, 0, nullptr } }
                          : std::vector<Help>{ { FoeE::GUNNER, v2::Pulser, nullptr },
                                               { FoeE::BATON, 0, nullptr },
                                               { FoeE::BATON, 0, nullptr },
                                               { FoeE::SHIELD, 0, nullptr } };
        break;
    case v2::Enforcer:
        help = stage == 1 ? std::vector<Help>{ { FoeE::GUNNER, v2::Netter, nullptr },
                                               { FoeE::GUNNER, v2::Netter, nullptr },
                                               { FoeE::BATON, 0, nullptr } }
                          : std::vector<Help>{ { FoeE::BATON, 0, nullptr },
                                               { FoeE::BATON, 0, nullptr },
                                               { FoeE::GUNNER, v2::Netter, nullptr },
                                               { FoeE::SHIELD, 0, nullptr } };
        break;
    default:
        help = stage == 1 ? std::vector<Help>{ { FoeE::DRONE, v2::Holder, nullptr },
                                               { FoeE::DRONE, v2::Holder, nullptr },
                                               { FoeE::DRONE, 0, nullptr } }
                          : std::vector<Help>{ { FoeE::CREATURE, 0, "frost" },
                                               { FoeE::CREATURE, 0, "frost" },
                                               { FoeE::DRONE, v2::Holder, nullptr } };
        break;
    }
    for ( const Help &h : help )
        for ( int t = 0; t < 12; ++t )
        {
            // From the room's edges, where there is floor at the boss's own height (as part 1's do).
            float   a = rnd() * 6.283f;
            Vector3 p = Vector3Add(
                f.m_pos, { cosf( a ) * ( 8.0f + rnd() * 4.0f ), 0.0f, sinf( a ) * ( 8.0f + rnd() * 4.0f ) } );
            float floor = groundAt( p );
            if ( floor < -100.0f || floor > 100.0f || fabsf( floor - f.m_pos.y ) > 1.0f ||
                 !los( Vector3Add( f.m_pos, { 0, 1.5f, 0 } ), Vector3Add( p, { 0, 1.5f, 0 } ) ) )
                continue;
            p.y = h.kind == FoeE::DRONE ? floor + 1.75f : floor;
            Summon s{ h.kind, p, h.variant };
            if ( h.family )
            {
                s.family = familyIndex( h.family );
                s.tier = std::min( 2, stage );
            }
            m_summons.push_back( s );
            break;
        }
}

void Game::bossStomp2( Foe &f, float dist, Vector3 dir )
{
    // The Dyke Breaker's stomp sends a surge of water out; Fenja's a ring of frost (a jump or a dodge clears it: a pool
    // at her feet held whoever fought her up close in the cold) and a little rime where she stood.
    (void)dist, (void)dir;
    if ( f.m_variant == v2::Dyke )
    {
        m_rings.push_back( { f.m_pos, 0.5f, 9.0f, 10.0f, 1, false } );
        for ( int i = 0; i < 40; ++i )
        {
            float a = i * PI * 2.0f / 40.0f;
            m_particles.push_back( { Vector3Add( f.m_pos, { 0.0f, 0.2f, 0.0f } ),
                                     { cosf( a ) * 7.0f, 1.5f + rnd(), sinf( a ) * 7.0f },
                                     0.8f,
                                     0.8f,
                                     0.12f,
                                     { 120, 200, 210, 160 },
                                     1 } );
        }
    }
    if ( f.m_variant == v2::Fenja )
    {
        m_rings.push_back( { f.m_pos, 0.5f, 7.0f, 9.0f, 2, false } );
        m_hazards.push_back( { f.m_pos, 1.5f, 3.0f, 3.0f, 0.0f, 2 } );
    }
}

void Game::bossExtra2( Foe &f, float dt, float dist )
{
    // Oltmanns' device sends rings that shut the skills; the enforcer's cannon throws nets now and then.
    f.m_zapT -= dt;
    if ( f.m_zapT > 0.0f || !f.m_awake ) return;
    if ( f.m_variant == v2::Oltmanns && dist < 14.0f )
    {
        m_rings.push_back( { f.m_pos, 0.5f, 7.0f, 13.0f, 0, false } );
        m_audio.play( SfxE::HACK, f.m_pos, m_camTarget, 1.0f );
        f.m_zapT = 9.0f - 2.0f * f.m_stage;
    }
    else if ( f.m_variant == v2::Enforcer && dist > 4.0f && dist < 15.0f && f.m_los && m_netFree <= 0.0f )
    {
        Vector3 fwd = { sinf( f.m_yaw ), 0.0f, cosf( f.m_yaw ) };
        enemyShot( Vector3Add( f.m_pos, { fwd.x * 1.5f, 2.6f, fwd.z * 1.5f } ),
                   Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } ), 16.0f, 6.0f, 8, 0.4f );
        m_audio.play( SfxE::THROW, f.m_pos, m_camTarget, 0.9f );
        f.m_zapT = 7.0f - f.m_stage;
    }
    else
        f.m_zapT = 1.0f;
}

void Game::updateRings( float dt )
{
    // A ring runs out over the floor; who stands on the ground where it passes is caught (a jump or a dodge clears it):
    // a shutdown ring darkens the skills, a surge of water throws the hero out, frost slows them.
    for ( size_t i = 0; i < m_rings.size(); )
    {
        Ring &r = m_rings[i];
        r.m_r += r.m_speed * dt;
        // It catches each of the two once (the partner's check with its state swapped in).
        auto catches = [&]()
        {
            float flat = Vector2Distance( { r.m_at.x, r.m_at.z }, { m_pos.x, m_pos.z } );
            if ( fabsf( flat - r.m_r ) >= 0.7f || fabsf( m_pos.y - r.m_at.y ) >= 1.5f || !m_ground || m_invuln > 0.0f ||
                 m_dead )
                return false;
            Vector3 out = Vector3Normalize( { m_pos.x - r.m_at.x + 1e-3f, 0.0f, m_pos.z - r.m_at.z } );
            if ( r.m_kind == 0 )
            {
                m_hurtBy = "shock";
                hurtHero( 6.0f, { out.x * 2.0f, 0.4f, out.z * 2.0f }, r.m_at );
                m_shutdown = PulseTime;
                fire( "shutdown" );
            }
            else if ( r.m_kind == 2 )
            {
                m_hurtBy = "frost";
                hurtHero( 6.0f, { out.x * 1.5f, 0.3f, out.z * 1.5f }, r.m_at );
                m_chill = fmaxf( m_chill, 2.5f );
            }
            else
                hurtHero( 10.0f, { out.x * 7.0f, 2.0f, out.z * 7.0f }, r.m_at );
            return true;
        };
        if ( !r.m_hit ) r.m_hit = catches();
        if ( !r.m_mateHit ) r.m_mateHit = asPartner( catches );
        if ( r.m_r > r.m_max )
        {
            m_rings[i] = m_rings.back();
            m_rings.pop_back();
        }
        else
            ++i;
    }
}

int Game::factionArmour( const std::string &faction ) const
{
    return faction == "concession"  ? S_CONCESSION
           : faction == "clearance" ? S_CLEARANCE
           : faction == "security"  ? S_SECURITY
           : faction == "collegium" ? S_COLLEGIUM
           : faction == "citizen"   ? S_CITIZEN
           : faction == "harvest"   ? S_HARVEST
           : faction == "unbedingt" ? S_UNBEDINGT
           : faction == "founders"  ? S_FOUNDERS
           : faction == "salvage"   ? S_SALVAGE
                                    : -1;
}

Vector4 Game::factionVisor( const std::string &faction ) const
{
    return faction == "collegium"   ? Vector4{ 2.6f, 3.0f, 3.6f, 0.0f }
           : faction == "citizen"   ? Vector4{ 3.4f, 2.2f, 0.6f, 0.0f }
           : faction == "security"  ? Vector4{ 3.6f, 1.8f, 0.3f, 0.0f }
           : faction == "clearance" ? Vector4{ 2.5f, 3.2f, 0.6f, 0.0f }
           : faction == "harvest"   ? Vector4{ 2.8f, 3.4f, 0.8f, 0.0f }
           : faction == "unbedingt" ? Vector4{ 4.0f, 4.0f, 4.2f, 0.0f }
           : faction == "founders"  ? Vector4{ 0.8f, 3.6f, 2.6f, 0.0f }
           : faction == "salvage"   ? Vector4{ 4.0f, 2.6f, 0.4f, 0.0f }
                                    : Vector4{ 3.8f, 1.6f, 0.3f, 0.0f };
}

void Game::foeVariants()
{
    // "foevariant netter 0.3": that share of the foot soldiers of its kind become net throwers (each soldier once;
    // the guards and bosses that come later stay as they are called).
    std::vector<bool> taken( m_foes.size(), false );
    for ( const auto &[name, share] : m_level.m_foeVariants )
    {
        FoeE kind;
        int  variant;
        if ( !foeVariantNamed( name, kind, variant ) ) continue;
        for ( size_t i = 0; i < m_foes.size(); ++i )
        {
            Foe &f = m_foes[i];
            // Gunners from gunners and boarders alike (a carbine for a net or a harpoon); cloaks and ropers from the
            // baton men; mirror shields from shields; holding drones from drones.
            bool fits = f.m_kind == kind || ( kind == FoeE::GUNNER && f.m_kind == FoeE::BATON ) ||
                        ( kind == FoeE::BATON && f.m_kind == FoeE::GUNNER );
            if ( taken[i] || !f.m_alive || f.m_variant != 0 || f.m_elite == 2 || f.m_hidden || !fits || rnd() >= share )
                continue;
            taken[i] = true;
            Vector3 at = f.m_pos;
            if ( kind == FoeE::DRONE && f.m_kind != FoeE::DRONE ) at.y += 1.75f;
            f.m_kind = kind;
            f.m_variant = variant;
            f.m_home = at;
            if ( kind == FoeE::BATON && variant == v2::Roper )
            {
                // Up on its rope, out of sight, until the hero comes under it.
                f.m_hidden = true;
                f.m_pos = { at.x, at.y + RopeHeight, at.z };
            }
            if ( kind == FoeE::GUNNER && variant == v2::Pulser ) f.m_crouch = 2.0f + rnd() * 2.0f;
        }
    }
}

void Game::updateRopers()
{
    // A rope dropper lets go when the hero comes under it.
    for ( Foe &f : m_foes )
        if ( f.m_alive && f.m_hidden && f.m_kind == FoeE::BATON && f.m_variant == v2::Roper &&
             Vector2Distance( { f.m_pos.x, f.m_pos.z }, { m_pos.x, m_pos.z } ) < RopeWake && !m_dead )
        {
            f.m_hidden = false;
            f.m_awake = true;
            f.m_ground = false;
            f.m_stage = 1;
            f.m_vel = { 0.0f, -3.0f, 0.0f };
            m_audio.play( SfxE::SWING, f.m_pos, m_camTarget, 0.8f );
            fire( "roper" );
        }
}

bool Game::updateFoes3( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    bool mine = ( f.m_kind == FoeE::DRONE && f.m_variant == v2::Holder ) ||
                ( f.m_kind == FoeE::BATON && ( f.m_variant == v2::Cloak || f.m_variant == v2::Roper ) ) ||
                ( f.m_kind == FoeE::GUNNER && f.m_variant >= v2::Netter && f.m_variant <= v2::Firebrand );
    if ( !mine ) return false;
    Vector3 chest = Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } );
    Vector3 fwd = { sinf( f.m_yaw ), 0.0f, cosf( f.m_yaw ) };
    Vector3 muzzle = Vector3Add( f.m_pos, { fwd.x * 0.7f, 1.35f, fwd.z * 0.7f } );
    f.m_crouch = fmaxf( 0.0f, f.m_crouch - dt );   // the new kinds' own cooldown
    if ( f.m_kind == FoeE::DRONE && f.m_variant == v2::Holder )
    {
        updateHolder( f, dt, dir, dist, path, want, faceYaw );
        return true;
    }
    if ( f.m_kind == FoeE::BATON && f.m_variant == v2::Cloak )
    {
        // Unseen until close or hit; its first blow out of the cloak hits twice as hard. Seen, it fights as any;
        // left alone a while and far enough, it fades again.
        if ( f.m_stage == 0 && dist < CloakSeen ) f.m_stage = 1, f.m_crouch = 6.0f, fire( "cloak" );
        if ( f.m_stage == 1 && f.m_crouch <= 0.0f && dist > CloakSeen + 3.0f && f.m_flash <= 0.0f ) f.m_stage = 0;
        float scale = m_hitScale;
        if ( f.m_stage == 0 || f.m_crouch > 5.0f ) m_hitScale *= 2.0f;
        updateBoarder( f, dt, dir, dist, path, want, faceYaw );
        m_hitScale = scale;
        want = Vector3Scale( want, 1.15f );
        if ( f.m_stage == 0 && rnd() < dt * 6.0f )
            m_particles.push_back(
                { Vector3Add( f.m_pos, { ( rnd() - 0.5f ) * 0.6f, 0.3f + rnd() * 1.4f, ( rnd() - 0.5f ) * 0.6f } ),
                  { 0.0f, 0.2f, 0.0f },
                  0.5f,
                  0.5f,
                  0.02f,
                  { 170, 210, 255, 160 },
                  0 } );
        return true;
    }
    if ( f.m_kind == FoeE::BATON && f.m_variant == v2::Roper )
    {
        // Coming down the rope; the landing is a blow all round. After that a boarder like any.
        if ( f.m_stage == 1 )
        {
            want = { 0.0f, 0.0f, 0.0f };
            faceYaw = atan2f( dir.x, dir.z );
            if ( f.m_ground )
            {
                f.m_stage = 2;
                Vector3 floor = { f.m_pos.x, f.m_pos.y + 0.05f, f.m_pos.z };
                for ( int i = 0; i < 32; ++i )
                {
                    float a = i * PI * 2.0f / 32.0f;
                    m_particles.push_back( { floor,
                                             { cosf( a ) * 5.0f, 0.3f + rnd() * 0.4f, sinf( a ) * 5.0f },
                                             0.6f,
                                             0.6f,
                                             0.3f,
                                             { 200, 180, 150, 30 },
                                             5 } );
                }
                m_audio.play( SfxE::SLAM, f.m_pos, m_camTarget, 0.9f );
                m_shake = fmaxf( m_shake, 0.25f );
                if ( dist < 2.4f && fabsf( m_pos.y - f.m_pos.y ) < 1.5f && !m_dead )
                    hurtHero( 14.0f * m_hitScale, { dir.x * 4.0f, 1.2f, dir.z * 4.0f }, f.m_pos );
            }
            return true;
        }
        updateBoarder( f, dt, dir, dist, path, want, faceYaw );
        return true;
    }
    if ( f.m_kind != FoeE::GUNNER || f.m_variant < v2::Netter || f.m_variant > v2::Firebrand ) return false;
    switch ( f.m_variant )
    {
    case v2::Netter:
        // Between the carbine's bursts it throws a weighted net (not at one already caught).
        if ( f.m_crouch <= 0.0f && f.m_los && dist > 3.5f && dist < NetReach && m_netFree <= 0.0f && f.m_burst == 0 )
        {
            faceYaw = atan2f( dir.x, dir.z );
            enemyShot( muzzle, Vector3Add( chest, { m_vel.x * 0.3f, 0.0f, m_vel.z * 0.3f } ), 15.0f, 4.0f, 8, 0.4f );
            m_audio.play( SfxE::THROW, muzzle, m_camTarget, 0.7f );
            f.m_crouch = 5.0f + rnd() * 2.0f;
            return true;
        }
        break;
    case v2::Pulser:
        // The pulse charges (a blue ring at the emitter), then a slow ball of it: hit, the hero's skills go dark.
        if ( f.m_torch > 0.0f )
        {
            want = { 0.0f, 0.0f, 0.0f };
            faceYaw = atan2f( dir.x, dir.z );
            f.m_torch += dt / PulseCharge;
            if ( !f.m_los ) f.m_torch = 0.0f;
            if ( f.m_torch >= 1.0f )
            {
                enemyShot( muzzle, chest, 9.0f, 6.0f, 9, 0.2f );
                m_audio.play( SfxE::HACK, muzzle, m_camTarget, 0.9f );
                f.m_torch = 0.0f;
                f.m_crouch = 6.0f + rnd() * 2.0f;
            }
            return true;
        }
        if ( f.m_crouch <= 0.0f && f.m_los && dist < 16.0f && m_shutdown <= 0.0f && f.m_burst == 0 )
        {
            f.m_torch = 0.01f;
            m_audio.play( SfxE::CRACKLE, muzzle, m_camTarget, 0.6f );
            return true;
        }
        break;
    case v2::Harpooner:
        // It aims a while (a line shows it), then the harpoon: on a line that pulls the hero in.
        if ( f.m_torch > 0.0f )
        {
            want = { 0.0f, 0.0f, 0.0f };
            faceYaw = atan2f( dir.x, dir.z );
            f.m_torch += dt / HarpoonAim;
            if ( !f.m_los ) f.m_torch = 0.0f;
            if ( f.m_torch >= 1.0f )
            {
                enemyShot( muzzle, chest, 34.0f, 10.0f, 10, 0.3f );
                m_shotsInFlight.back().m_from = muzzle;
                m_audio.play( SfxE::GUNSHOT, muzzle, m_camTarget, 0.5f );
                f.m_torch = 0.0f;
                f.m_crouch = 4.5f + rnd() * 2.0f;
            }
            return true;
        }
        if ( f.m_crouch <= 0.0f && f.m_los && dist > 5.0f && dist < 15.0f && f.m_burst == 0 )
        {
            f.m_torch = 0.01f;
            return true;
        }
        break;
    case v2::Firebrand:
        // It keeps its distance and throws bottles of fire; close by, the carbine.
        if ( f.m_crouch <= 0.0f && f.m_los && dist > 4.5f && dist < 13.0f && f.m_burst == 0 )
        {
            faceYaw = atan2f( dir.x, dir.z );
            lob( Vector3Add( f.m_pos, { fwd.x * 0.3f, 1.8f, fwd.z * 0.3f } ), m_pos, 2, 9.0f );
            f.m_crouch = 3.0f + rnd() * 1.5f;
            return true;
        }
        break;
    default: break;
    }
    float scale = m_hitScale;
    m_hitScale *= 0.75f;   // the carbine is not what they are for
    updateBoarder( f, dt, dir, dist, path, want, faceYaw );
    m_hitScale = scale;
    return true;
}

void Game::updateHolder( Foe &f, float dt, Vector3 dir, float dist, Vector3 path, Vector3 &want, float &faceYaw )
{
    // A holding drone flies at the hero, grips them from above and carries them back the way it came. It hurts
    // nobody; enough shot into it, a dodge, or its time up, and it lets go.
    f.m_spin += dt * 45.0f;
    faceYaw = atan2f( dir.x, dir.z );
    if ( f.m_stage == 1 )
    {
        f.m_timer -= dt;
        bool hit = f.m_hp < f.m_aim - f.m_hpMax * GripBreak;
        if ( f.m_timer <= 0.0f || hit || m_dash > 0.0f || m_dead )
        {
            f.m_stage = 0;
            f.m_crouch = 3.5f;   // until it may grip again
            m_gripped = 0.0f;
            f.m_vel = { -dir.x * 3.0f, 3.0f, -dir.z * 3.0f };
            m_audio.play( SfxE::CRACKLE, f.m_pos, m_camTarget, 0.6f );
            return;
        }
        // Over the hero; the hero drawn towards where it came from, where there is floor.
        m_gripped = 0.2f;
        Vector3 to = Vector3Subtract( f.m_home, m_pos );
        to.y = 0.0f;
        if ( Vector3Length( to ) > 0.5f )
        {
            Vector3 step = Vector3Scale( Vector3Normalize( to ), GripPull * dt );
            Vector3 next = Vector3Add( m_pos, step );
            if ( groundAt( next ) > -100.0f && fabsf( groundAt( next ) - m_pos.y ) < 0.6f )
            {
                m_pos = next;
                m_level.collide( m_pos, 0.4f, StepUp );
            }
        }
        f.m_pos = Vector3Add( m_pos, { 0.0f, 2.15f, 0.0f } );
        f.m_vel = { 0.0f, 0.0f, 0.0f };
        want = { 0.0f, 0.0f, 0.0f };
        return;
    }
    float hover = m_pos.y + 2.2f + 0.15f * sinf( m_time * 2.0f + f.m_id );
    want = !f.m_los && dist > 6.0f ? Vector3Scale( path, 3.4f ) : Vector3Scale( dir, f.m_crouch > 0.0f ? -1.5f : 3.6f );
    want.y = ( hover - f.m_pos.y ) * 3.0f;
    if ( f.m_crouch <= 0.0f && dist < 1.2f && fabsf( f.m_pos.y - hover ) < 0.8f && m_gripped <= 0.0f && !m_dead &&
         m_dash <= 0.0f )
    {
        f.m_stage = 1;
        f.m_timer = GripTime;
        f.m_aim = f.m_hp;
        m_audio.play( SfxE::HACK, f.m_pos, m_camTarget, 0.8f );
        fire( "holder" );
    }
}

void Game::poseFoes3( std::vector<Drawable> &out )
{
    // The holding drones' claws, closed while they hold.
    for ( const Foe &f : m_foes )
    {
        if ( !f.m_alive || f.m_hidden || f.m_kind != FoeE::DRONE || f.m_variant != v2::Holder ) continue;
        float    close = f.m_stage == 1 ? 0.75f : 1.0f;
        Drawable d;
        d.m_mesh = m_holderClaws;
        d.m_surface = S_METAL;
        d.m_transform =
            MatrixMultiply( MatrixMultiply( MatrixScale( 1.3f * close, 1.3f, 1.3f * close ), MatrixRotateY( f.m_yaw ) ),
                            MatrixTranslate( f.m_pos.x, f.m_pos.y, f.m_pos.z ) );
        out.push_back( d );
    }
}

bool Game::unseen( const Foe &f ) const
{
    return burrowed( f ) || ( f.m_kind == FoeE::BATON && f.m_variant == v2::Cloak && f.m_stage == 0 );
}

void Game::partTwoShotEffect( const Shot &s )
{
    // A net: the hero crawls; a pulse: the skills go dark; a harpoon: the line pulls.
    switch ( s.m_kind )
    {
    case 8:
        if ( m_netFree > 0.0f ) break;   // one net at a time, and a breath after it: no chain of nets
        m_netted = NetTime;
        m_netFree = NetTime + NetGrace;
        sparks( s.m_pos, { 0.0f, 1.0f, 0.0f }, 16, { 230, 225, 210, 255 }, 2.0f );
        fire( "netted" );
        break;
    case 9:
        m_shutdown = PulseTime;
        sparks( s.m_pos, { 0.0f, 1.0f, 0.0f }, 24, { 120, 180, 255, 255 }, 3.5f );
        m_flashes.push_back( { s.m_pos, { 3.0f, 6.0f, 14.0f }, 5.0f, 0.4f, 0.4f } );
        m_audio.play( SfxE::CRACKLE, s.m_pos, m_camTarget, 1.0f );
        fire( "shutdown" );
        break;
    case 10:
    {
        Vector3 pull = Vector3Subtract( s.m_from, m_pos );
        pull.y = 0.0f;
        if ( Vector3Length( pull ) > 0.5f && !m_dead )
        {
            pull = Vector3Normalize( pull );
            m_vel = Vector3Add( m_vel, { pull.x * HarpoonPull, 1.5f, pull.z * HarpoonPull } );
            m_ground = false;
            m_tracers.push_back( { Vector3Add( m_pos, { 0.0f, 1.2f, 0.0f } ), s.m_from, 0.35f } );
        }
        fire( "harpooned" );
        break;
    }
    default: break;
    }
}

void Game::updateHeroBinds( float dt )
{
    updateRings( dt );
    m_netted = fmaxf( 0.0f, m_netted - dt * ( m_dash > 0.0f ? 6.0f : 1.0f ) );   // a dodge tears it sooner
    m_netFree = fmaxf( 0.0f, m_netFree - dt );
    m_shutdown = fmaxf( 0.0f, m_shutdown - dt );
    m_gripped = fmaxf( 0.0f, m_gripped - dt );
    if ( m_netted > 0.0f && rnd() < dt * 10.0f )
        m_particles.push_back(
            { Vector3Add( m_pos, { ( rnd() - 0.5f ) * 0.7f, 0.2f + rnd() * 1.4f, ( rnd() - 0.5f ) * 0.7f } ),
              { 0.0f, -0.2f, 0.0f },
              0.4f,
              0.4f,
              0.015f,
              { 220, 215, 200, 255 },
              0 } );
    if ( m_shutdown > 0.0f && rnd() < dt * 8.0f )
        m_particles.push_back(
            { Vector3Add( m_pos, { ( rnd() - 0.5f ) * 0.6f, 0.6f + rnd() * 1.0f, ( rnd() - 0.5f ) * 0.6f } ),
              { 0.0f, 0.4f, 0.0f },
              0.5f,
              0.5f,
              0.02f,
              { 120, 180, 255, 255 },
              0 } );
}

}   // namespace spaceopera

/**
 * @file GameLooks.cpp
 * @brief Which figure a man has: his faction's look of his kind (FigureKinds.h) on a person's body, a few variants of
 *        each shared by all who look so; and the figures' pages of them.
 * @author Rene Weller
 */
#include "Game.h"
#include "GameShared.h"

#include "FigureKinds.h"

#include <raymath.h>

#include <cmath>

namespace spaceopera
{

using namespace play;

namespace
{

constexpr int Variants = 3;   ///< how many small differences the men of one kind have

}   // namespace

/** @brief The name of a man's kind, for his look (nullptr: none of his own). */
const char *Game::lookKind( const Foe &f )
{
    switch ( f.m_kind )
    {
    case FoeE::BATON: return f.m_variant == v2::Cloak ? "cloak" : ( f.m_variant == v2::Roper ? "roper" : "baton" );
    case FoeE::SHIELD: return f.m_variant == v2::Mirror ? "mirrorshield" : "shield";
    case FoeE::HEAVY: return "heavy";
    case FoeE::GUNNER:
        return f.m_variant == v2::Netter      ? "netter"
               : f.m_variant == v2::Pulser    ? "pulser"
               : f.m_variant == v2::Harpooner ? "harpooner"
               : f.m_variant == v2::Firebrand ? "firebrand"
                                              : "gunner";
    default: return nullptr;
    }
}

Figure &Game::foeFigure( const Foe &f )
{
    Figure     &plain = plainFigure( f );
    const char *kind = lookKind( f );
    if ( !kind ) return plain;
    // A level of no faction keeps its boarders; in the depths they are wreckers.
    std::string faction = m_level.m_faction;
    if ( faction.empty() && m_level.m_act == "act.depths" ) faction = "salvage";
    Figure *own = lookFigure( faction, kind, f.m_id % Variants, plain );
    return own ? *own : plain;
}

Figure *Game::lookFigure( const std::string &faction, const std::string &kind, int variant, const Figure &like )
{
    if ( !m_skins || faction.empty() ) return nullptr;
    const std::string key = faction + "/" + kind + "/" + std::to_string( variant );
    auto              known = m_looks.find( key );
    if ( known != m_looks.end() ) return known->second.get();
    FigureRecipe recipe;
    recipe.m_surfaces = like.look();
    const GearSurfaces surfaces = { m_garmentSurface, S_METAL, S_DARK, S_RUST, S_FOIL, S_GLOW };
    if ( !figureRecipe( { faction, kind, variant }, surfaces, recipe ) )
    {
        m_looks[key] = nullptr;
        return nullptr;
    }
    auto figure = std::make_unique<Figure>();
    figure->build( recipe.m_surfaces );
    const int body = recipe.m_body.empty() ? -1 : dressed( recipe.m_body );
    if ( body >= 0 )
    {
        FigureBody b;
        b.m_model = &m_dressed[body].m_model;
        b.m_surfaces = m_dressed[body].m_surfaces;
        b.m_dressed = true;
        b.m_cloth = recipe.m_cloth;
        figure->body( b );
    }
    // (The gear's meshes go with the last figure that wears them.)
    figure->wear( std::shared_ptr<const FigureGear>( new FigureGear( std::move( recipe.m_gear ) ),
                                                     []( const FigureGear *gear )
                                                     {
                                                         for ( const FigurePiece &p : gear->m_pieces )
                                                             UnloadMesh( p.m_mesh );
                                                         for ( const FigureDrape &d : gear->m_drapes )
                                                             UnloadMesh( d.m_mesh );
                                                         delete gear;
                                                     } ) );
    return ( m_looks[key] = std::move( figure ) ).get();
}

void Game::dropLooks()
{
    m_looks.clear();
}

void Game::looksSheet( int sheet )
{
    const std::vector<FigureSheet> sheets = figureSheets();
    if ( sheet < 0 || sheet >= (int)sheets.size() ) return;
    const FigureSheet &page = sheets[sheet];
    // A column a kind, a row a pose: standing, walking, striking (or shooting), lying; the hero in their midst.
    const float rows[4] = { -6.2f, -3.8f, -1.4f, 2.2f };
    m_lined.clear();
    for ( size_t k = 0; k < page.m_kinds.size(); ++k )
    {
        const std::string &kind = page.m_kinds[k];
        const Figure      &like = kind == "shield"         ? m_guardFigure
                                  : kind == "mirrorshield" ? m_mirrorFigure
                                  : kind == "heavy"        ? m_heavyFigure
                                  : kind == "baton"        ? m_boarderBaton
                                  : kind == "cloak"        ? m_cloakFigure
                                  : kind == "roper"        ? m_roperFigure
                                  : kind == "netter"       ? m_netterFigure
                                  : kind == "pulser"       ? m_pulserFigure
                                  : kind == "harpooner"    ? m_harpoonFigure
                                  : kind == "firebrand"    ? m_firebrandFigure
                                                           : m_boarderGun;
        for ( int row = 0; row < 4; ++row )
        {
            Figure *figure = lookFigure( page.m_faction, kind, row % Variants, like );
            if ( !figure ) continue;
            const bool  gun = figure->look().m_weapon == WeaponE::RIFLE;
            const float x = m_pos.x + ( (float)k - ( page.m_kinds.size() - 1 ) * 0.5f ) * 2.1f;
            FigurePose  p;
            p.m_time = 1.3f;
            p.m_pos = { x, m_pos.y, m_pos.z + rows[row] };
            if ( row == 1 )
            {
                p.m_yaw = PI * 0.3f;
                p.m_vel = { sinf( p.m_yaw ) * 2.6f, cosf( p.m_yaw ) * 2.6f };
                p.m_phase = 1.2f;
            }
            if ( row == 2 )
            {
                p.m_yaw = -PI * 0.12f;
                if ( gun )
                    p.m_recoil = 0.7f;
                else
                    p.m_swing = 0, p.m_swingT = 0.5f;
            }
            if ( row == 3 ) p.m_down = 1.0f, p.m_yaw = PI * 0.6f;
            m_lined.push_back( { figure, p } );
        }
    }
}

}   // namespace spaceopera

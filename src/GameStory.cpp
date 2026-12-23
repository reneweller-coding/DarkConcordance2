/**
 * @file GameStory.cpp
 * @brief What runs through the whole story: the deaths counted since the prologue (Ysolde knows the number at the end
 *        of Act III), the night shift's trust (how the hero dealt with control cores on the way: it opens the third
 *        ending), the act's end card (white, then its words), the endings and the epilogue's cards (one per great
 *        choice and per figure), and the Collegium's mark on every respawn once one knows who prints the bodies.
 * @author Rene Weller
 */
#include "Files.h"
#include "Ledger.h"
#include "Game.h"
#include "GameShared.h"
#include "Journal.h"
#include "PlayLog.h"
#include "Text.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <ctime>
#include <filesystem>
#include <string>
#include <vector>

namespace spaceopera
{

using namespace play;

namespace
{

/** @brief Choices that count for LOTSE's trust: a machine (or a man) treated as someone, not as something. */
const char *const Trust[] = { "name.lotse", "saat.awake", "lotse.respected", "jens.spared" };
constexpr int     TrustNeeded = 2;   ///< of the four, for LOTSE to ask the Hanse itself (one: it withdraws)

/** @brief The great choices in the order of the story: the card's title, then the flag of each way it went. */
struct Choice
{
    const char               *m_title;
    std::vector<const char *> m_ways;
};

const Choice Choices[] = {
    { "epi.t.archive", { "archiv.spared", "archiv.broken" } },
    { "epi.t.charges", { "archive.whole", "archive.scarred" } },
    { "epi.t.saat", { "saat.awake", "saat.off" } },
    { "epi.t.jens", { "jens.spared", "jens.taken" } },
    { "epi.t.copy", { "copy.used", "copy.kept" } },
    { "epi.t.tiedemann", { "tiedemann.speaks", "tiedemann.arrested" } },
    { "epi.t.gifts", { "gift.3", "gift.1" } },
};

constexpr float CardMin = 1.5f;       ///< seconds a card shows before it can be turned
constexpr int   PlaqueFirst = 2301;   ///< the first plaque after the archive's 2300 (as in GameMalin.cpp)
constexpr int   PlaqueWords = 24;     ///< last words to choose from (wall.w.1 ...)
constexpr int   PlaqueRows = 10;      ///< plaques shown on the wall's card
constexpr float CardAuto = 2.5f;      ///< ... before the autopilot turns it

/** @brief Splits a text into lines no wider than `width` in this font and size. */
std::vector<std::string> lines( const Font &font, const std::string &t, float size, float width )
{
    std::vector<std::string> out;
    std::string              line, word;
    auto                     flush = [&]()
    {
        std::string test = line.empty() ? word : line + " " + word;
        if ( MeasureTextEx( font, test.c_str(), size, 1.0f ).x > width && !line.empty() )
        {
            out.push_back( line );
            line = word;
        }
        else
            line = test;
        word.clear();
    };
    for ( char ch : t )
    {
        if ( ch == ' ' )
            flush();
        else
            word += ch;
    }
    flush();
    if ( !line.empty() ) out.push_back( line );
    return out;
}

}   // namespace

void Game::loadStory()
{
    // Nobody has died since the prologue: Ysolde's line is another one.
    if ( m_progress.m_deaths == 0 ) m_fired.insert( "deaths.none" );
    int trust = 0;
    for ( const char *t : Trust ) trust += m_fired.count( t ) ? 1 : 0;
    if ( trust >= TrustNeeded ) m_fired.insert( "trust" );
    if ( trust >= 1 ) m_fired.insert( "trust1" );
    // Who is played (who sits at the table and who tells): "hero.hedda" and so on.
    m_fired.insert( std::string( "hero." ) + heroKey( m_tale ? m_realHero : m_heroKind ) );
}

std::string Game::spoken( const std::string &key ) const
{
    // "{deaths}": every respawn since the prologue (this level's too).
    std::string t = trAs( key, heroKey( m_heroKind ) );
    size_t      at = t.find( "{deaths}" );
    if ( at != std::string::npos ) t.replace( at, 8, std::to_string( m_progress.m_deaths + m_deaths ) );
    return t;
}

const Texture2D *Game::portrait( const std::string &who )
{
    // A speaker's face (assets/textures/portrait_<who>.png), loaded the first time it is wanted.
    auto at = m_portraits.find( who );
    if ( at != m_portraits.end() ) return &at->second;
    const std::string face = m_assets + "/textures/portrait_" + who + ".png";
    if ( !FileExists( face.c_str() ) ) return nullptr;
    Texture2D t = ownTexture( LoadTexture( face.c_str() ) );
    SetTextureFilter( t, TEXTURE_FILTER_BILINEAR );
    return &( m_portraits[who] = t );
}

float Game::speak( const std::string &key )
{
    // The voice in the chosen language, else the German one (under the chosen language's subtitles). Each hero has
    // their own take of what they say, as has a line written differently for them: "<key>.<hero>" before "<key>".
    const std::string own = key + "." + heroKey( m_heroKind );
    for ( const std::string &lang : { language(), std::string( "de" ) } )
        for ( const std::string &file : { own, key } )
        {
            float len = m_audio.voice( m_assets + "/voice/" + lang + "/" + file );
            if ( len > 0.0f ) return len;
        }
    return 0.0f;
}

bool Game::startFilm( const std::string &name )
{
    if ( m_autoplay || !m_film.open( m_assets + "/films/" + name ) ) return false;
    m_audio.stopVoice();
    m_filmCue = 0;
    m_filmKey.clear();
    m_filmLineT = m_filmSkipT = 0.0f;
    return true;
}

bool Game::updateFilm( float dt, const GameInput &in )
{
    if ( !m_film.playing() ) return false;
    m_film.update( dt );
    m_filmLineT -= dt;
    m_filmSkipT -= dt;
    if ( m_filmLineT <= 0.0f ) m_filmKey.clear();
    // The next line once its time has come and the one before it has been said (the languages differ in length).
    if ( m_filmCue < m_film.m_cues.size() && m_film.time() >= m_film.m_cues[m_filmCue].m_at && m_filmLineT <= 0.1f )
    {
        const FilmCue &c = m_film.m_cues[m_filmCue++];
        float          said = speak( c.m_key );
        m_filmWho = c.m_who == "hero" ? heroKey( m_heroKind ) : c.m_who;
        m_filmKey = c.m_key;
        m_filmLineT = said > 0.0f ? said + 0.3f
                                  : 1.5f + 0.055f * (float)GetCodepointCount( trAs( c.m_key, heroKey( m_heroKind ) ) );
    }
    // A press asks whether to skip; a second one skips.
    bool press = in.m_confirm || in.m_use || in.m_jump || in.m_special;
    bool skip = press && m_filmSkipT > 0.0f;
    if ( press && !skip ) m_filmSkipT = 3.0f;
    if ( skip || ( m_film.over() && m_filmCue >= m_film.m_cues.size() && m_filmLineT <= 0.0f ) )
    {
        m_film.close();
        m_audio.stopVoice();
        m_filmKey.clear();
    }
    return true;
}

void Game::drawFilm( int w, int h, float s )
{
    if ( !m_film.playing() ) return;
    m_film.draw( w, h );   // the subtitle is drawn by drawHud, with the lines' wrapping
    if ( m_filmSkipT > 0.0f )
    {
        const char *t = tr( "film.skip" );
        Vector2     m = MeasureTextEx( m_font, t, 18 * s, 1.0f );
        DrawTextEx( m_font, t, { w - m.x - 30 * s, 24 * s }, 18 * s, 1.0f,
                    { 200, 200, 205, (unsigned char)( 220 * fminf( 1.0f, m_filmSkipT ) ) } );
    }
}

void Game::startEpilogue()
{
    // The ending from Hedda's vote and LOTSE's choice (the Hansetag's last talk): 1 accession, 2 wall, 3 charter,
    // 4 the case of protection.
    m_ending = "1";
    for ( const char *e : { "2", "3", "4" } )
        if ( m_fired.count( std::string( "end." ) + e ) ) m_ending = e;
    m_cards.clear();
    m_cards.push_back( { "epi.t.end." + m_ending, "epi.end." + m_ending } );
    // One card per great choice the hero made (a place not visited, a choice not met: none).
    for ( const Choice &c : Choices )
        for ( const char *way : c.m_ways )
            if ( m_fired.count( way ) )
            {
                m_cards.push_back( { c.m_title, std::string( "epi." ) + way } );
                break;
            }
    // The archive's memorial wall: a plaque for every machine Malin froze (her card even when there is none).
    std::string hero = heroKey( m_heroKind );
    int         frozen = plaques();
    if ( frozen > 0 || hero == std::string( "malin" ) )
        m_cards.push_back(
            { "epi.t.wall", frozen == 0 ? "epi.wall.none" : ( frozen < 10 ? "epi.wall.few" : "epi.wall.many" ) } );
    // Beside them the heroes of other games who had one life and lost it.
    if ( !journal::metWith( "fallen." ).empty() ) m_cards.push_back( { "epi.t.fallen", "epi.fallen" } );
    // The figures, by the ending: the hero and the other two, LOTSE (by what it chose), Tiedemann, Lind, Merle,
    // Ysolde (by how part 1 ended, where there is a card of its own).
    m_cards.push_back( { "hero." + hero, "epi." + hero + "." + m_ending } );
    for ( const char *other : { "hedda", "kasimir", "malin" } )
        if ( hero != other )
            m_cards.push_back( { std::string( "hero." ) + other, std::string( "epi." ) + other + "." + m_ending } );
    std::string chose = "withdrew";
    for ( const char *c : { "citizen", "stored", "zaehler", "submitted" } )
        if ( m_fired.count( std::string( "lotse." ) + c ) ) chose = c;
    m_cards.push_back( { "epi.t.lotse", "epi.lotse." + m_ending + "." + chose } );
    m_cards.push_back( { "epi.t.tiedemann", "epi.tiedemann." + m_ending } );
    m_cards.push_back( { "epi.t.lind", "epi.lind." + m_ending } );
    if ( m_fired.count( "merle.met" ) ) m_cards.push_back( { "epi.t.merle", "epi.merle." + m_ending } );
    // The awake machines met on the way: SIEL of Ebbhafen, COUNTER of Brise (with LOTSE, if it went to the herds).
    if ( m_fired.count( "siel.met" ) ) m_cards.push_back( { "epi.t.siel", "epi.siel." + m_ending } );
    if ( m_fired.count( "zaehler.met" ) )
        m_cards.push_back( { "epi.t.zaehler", m_ending == "2" && chose == "zaehler" ? "epi.zaehler.2.lotse"
                                                                                    : "epi.zaehler." + m_ending } );
    std::string variant = m_fired.count( "var.c" ) ? "c" : ( m_fired.count( "var.b" ) ? "b" : "a" );
    std::string ysolde = "epi.ysolde." + m_ending + "." + variant;
    m_cards.push_back( { "epi.t.ysolde", hasText( ysolde ) ? ysolde : "epi.ysolde." + m_ending } );
    m_card = 0;
    m_cardT = 0.0f;
}

bool Game::updateEpilogue( float dt, GameInput &in )
{
    if ( m_level.m_epilogue.empty() ) return false;
    if ( m_card < 0 )
    {
        // It begins once its event has happened and the conversation that set it off is closed.
        if ( !m_fired.count( m_level.m_epilogue ) || m_talk ) return false;
        startEpilogue();
        startFilm( "end_" + m_ending );   // the ending's film first, the cards after it
    }
    if ( m_finished ) return true;
    // Each card is read out as it shows (the first one after the ending's film).
    if ( m_card != m_cardSpoken && m_card < (int)m_cards.size() && !m_film.playing() )
    {
        m_cardSpoken = m_card;
        speak( m_cards[m_card].second );
    }
    m_cardT += dt;
    bool turn = ( in.m_confirm || in.m_jump || in.m_use || in.m_fire ) && m_cardT > CardMin;
    if ( m_autoplay && m_cardT > CardAuto ) turn = true;
    if ( turn )
    {
        m_cardT = 0.0f;
        m_audio.stopVoice();
        if ( ++m_card >= (int)m_cards.size() )
        {
            runEvent( "gamedone" );
            m_progress.m_flags.insert( "gamedone" );   // a new game+ and Albtraum open in the title menu
            journal::win( "act4" );
            journal::win( "ending_" + m_ending );
            journal::win( std::string( "hero_" ) + heroKey( m_heroKind ) );
            if ( m_progress.m_flags.count( "hardcore" ) ) journal::win( "one_life" );
            if ( !m_autoplay || !m_legacyPath.empty() ) writeLegacy();
            if ( journal::won( "ending_1" ) && journal::won( "ending_2" ) && journal::won( "ending_3" ) &&
                 journal::won( "ending_4" ) )
                journal::win( "all_endings" );
            m_finished = true;
        }
    }
    return true;
}

void Game::drawPlaques( int w, float y, float s, unsigned char a )
{
    // The plaques in the order she wrote them: number, place, the last words (chosen by the number); the rest counted.
    std::vector<std::pair<int, std::string>> wall;
    for ( const std::string &k : m_progress.m_flags )
    {
        if ( k.compare( 0, 7, "frozen." ) != 0 ) continue;
        size_t dot = k.find( '.', 7 );
        if ( dot != std::string::npos ) wall.push_back( { atoi( k.c_str() + 7 ), k.substr( dot + 1 ) } );
    }
    std::sort( wall.begin(), wall.end() );
    for ( size_t i = 0; i < wall.size() && i < (size_t)PlaqueRows; ++i )
    {
        int         no = PlaqueFirst + wall[i].first - 1;
        std::string words = tr( "wall.w." + std::to_string( no * 7 % PlaqueWords + 1 ) );
        std::string t = TextFormat( tr( "wall.plaque" ), no, tr( wall[i].second ), words.c_str() );
        Vector2     m = MeasureTextEx( m_font, t.c_str(), 19 * s, 1.0f );
        DrawTextEx( m_font, t.c_str(), { w * 0.5f - m.x * 0.5f, y }, 19 * s, 1.0f, { 160, 200, 230, a } );
        y += 19 * 1.45f * s;
    }
    if ( wall.size() > (size_t)PlaqueRows )
    {
        const char *t = TextFormat( tr( "wall.more" ), (int)wall.size() - PlaqueRows );
        Vector2     m = MeasureTextEx( m_font, t, 19 * s, 1.0f );
        DrawTextEx( m_font, t, { w * 0.5f - m.x * 0.5f, y + 6 * s }, 19 * s, 1.0f, { 130, 160, 185, a } );
    }
}

void Game::writeLegacy() const
{
    // One "key value" a line, the newest run through only (written whole: a part 3 reads it as part 2 reads part 1's
    // saves). The keys stay as they are; new ones may come after them.
    static const char *const Endings[5] = { "", "accession", "wall", "charter", "protection" };
    static const char *const Difficulties[4] = { "easy", "normal", "hard", "nightmare" };
    std::string out = "# DARK CONCORDANCE II: how a run ended, for part 3 (docs/ENGINE.md, \"For part 3\").\n";
    auto        put = [&]( const std::string &key, const std::string &value ) { out += key + " " + value + "\n"; };
    auto        has = [&]( const std::string &f ) { return m_fired.count( f ) || m_progress.m_flags.count( f ); };
    put( "game", "darkconcordance2" );
    put( "version", SPACEOPERA_VERSION );
    put( "when", std::to_string( (long long)time( nullptr ) ) );
    put( "hero", heroKey( m_heroKind ) );
    put( "herolevel", std::to_string( m_progress.m_heroLevel ) );
    put( "cycle", std::to_string( m_progress.m_cycle ) );
    put( "difficulty", Difficulties[std::clamp( (int)m_difficulty, 0, 3 )] );
    put( "onelife", has( "hardcore" ) ? "yes" : "no" );
    int ending = std::clamp( atoi( m_ending.c_str() ), 1, 4 );
    put( "ending", std::to_string( ending ) + " " + Endings[ending] );
    put( "partone", has( "var.c" ) ? "c" : ( has( "var.b" ) ? "b" : "a" ) );
    std::string lotse = "withdrew";
    for ( const char *c : { "citizen", "stored", "zaehler", "submitted" } )
        if ( has( std::string( "lotse." ) + c ) ) lotse = c;
    put( "lotse", lotse );
    put( "plaques", std::to_string( plaques() ) );
    // The great choices (as the epilogue's cards show them): archiv, archive, saat, jens, copy, tiedemann, gift.
    for ( const Choice &c : Choices )
        for ( const char *way : c.m_ways )
            if ( has( way ) )
            {
                std::string w = way;
                size_t      dot = w.find( '.' );
                put( w.substr( 0, dot ), w.substr( dot + 1 ) );
                break;
            }
    std::string met;
    for ( const char *who : { "siel", "zaehler", "merle" } )
        if ( has( std::string( who ) + ".met" ) ) met += std::string( met.empty() ? "" : " " ) + who;
    put( "met", met.empty() ? "-" : met );
    std::string path = m_legacyPath.empty() ? userDir() + "legacy.txt" : m_legacyPath, part = path + ".part";
    if ( FILE *f = fopen( part.c_str(), "w" ) )
    {
        bool ok = fputs( out.c_str(), f ) >= 0;
        ok = fclose( f ) == 0 && ok;
        std::error_code e;
        if ( ok ) std::filesystem::rename( part, path, e );
    }
}

void Game::fall()
{
    // One life, and it is spent: the hero stays where they fell, the save is closed (main.cpp), and the journal keeps
    // a plaque for every later game's epilogue: when, who, how far, where.
    m_fallen = true;
    std::string place = m_level.m_name.empty() ? m_levelFile : m_level.m_name;
    journal::meet( TextFormat( "fallen.%lld.%s.%d.%s", (long long)time( nullptr ), heroKey( m_heroKind ),
                               m_progress.m_heroLevel, place.c_str() ) );
    journal::count( "fallen" );
    journal::flush();
    playlog::line( "fallen %s hero %s level %d cause %s", m_levelFile.c_str(), heroKey( m_heroKind ),
                   m_progress.m_heroLevel, m_hurtBy );
}

void Game::drawFallenCard( int w, int h, float s )
{
    // Over the black of the death: who fell where; after a while, how to go on (to the title).
    float a = Clamp( ( m_deadTimer - 1.7f ) / 1.2f, 0.0f, 1.0f );
    if ( a <= 0.0f ) return;
    auto text = [&]( const std::string &t, float y, float size, Color c )
    {
        Vector2 m = MeasureTextEx( m_font, t.c_str(), size * s, 1.0f );
        DrawTextEx( m_font, t.c_str(), { w * 0.5f - m.x * 0.5f, y }, size * s, 1.0f, c );
    };
    unsigned char ta = (unsigned char)( 255 * a );
    text( tr( "fallen.title" ), h * 0.3f, 60, { 230, 120, 100, ta } );
    text( TextFormat( tr( "fallen.line" ), tr( std::string( "hero." ) + heroKey( m_heroKind ) ), m_progress.m_heroLevel,
                      tr( m_level.m_name ) ),
          h * 0.3f + 84 * s, 26, { 240, 235, 230, ta } );
    text( tr( "fallen.about" ), h * 0.3f + 130 * s, 20, { 190, 190, 195, ta } );
    if ( m_deadTimer > 4.0f ) text( tr( "hud.next" ), h * 0.62f, 22, { 150, 150, 155, ta } );
}

void Game::drawFallen( int w, float y, float s, unsigned char a )
{
    // The fallen of other games, the newest first: hero, level, place, the day.
    std::vector<std::string> all = journal::metWith( "fallen." );
    std::reverse( all.begin(), all.end() );
    int shown = 0;
    for ( const std::string &k : all )
    {
        // fallen.<time>.<hero>.<level>.<place>
        size_t t = k.find( '.', 7 ), h = k.find( '.', t + 1 ), l = k.find( '.', h + 1 );
        if ( t == std::string::npos || h == std::string::npos || l == std::string::npos ) continue;
        time_t when = (time_t)atoll( k.c_str() + 7 );
        char   day[32] = "";
        strftime( day, sizeof( day ), "%d.%m.%Y", localtime( &when ) );
        std::string line = TextFormat( tr( "fallen.plaque" ), tr( "hero." + k.substr( t + 1, h - t - 1 ) ),
                                       atoi( k.c_str() + h + 1 ), tr( k.substr( l + 1 ) ), day );
        Vector2     m = MeasureTextEx( m_font, line.c_str(), 19 * s, 1.0f );
        DrawTextEx( m_font, line.c_str(), { w * 0.5f - m.x * 0.5f, y }, 19 * s, 1.0f, { 220, 170, 150, a } );
        y += 19 * 1.45f * s;
        if ( ++shown >= PlaqueRows ) break;
    }
}

void Game::drawEndCard( int w, int h, float s )
{
    auto text = [&]( const char *t, float x, float y, float size, Color col )
    {
        Vector2 m = MeasureTextEx( m_font, t, size * s, 1.0f );
        DrawTextEx( m_font, t, { x - m.x * 0.5f, y }, size * s, 1.0f, col );
    };
    // The act's end: white over everything, then its words; once it is over, how to go on.
    if ( m_whiteT > 3.0f )
    {
        float a = Clamp( ( m_whiteT - 3.0f ) / 2.5f, 0.0f, 1.0f );
        DrawRectangle( 0, 0, w, h, { 255, 255, 255, (unsigned char)( 255 * a ) } );
        if ( m_whiteT > 6.5f )
        {
            unsigned char t = (unsigned char)( 255 * Clamp( ( m_whiteT - 6.5f ) / 1.5f, 0.0f, 1.0f ) );
            text( tr( m_level.m_endCard ), w * 0.5f, h * 0.45f, 40, { 60, 60, 70, t } );
        }
        if ( m_finished )
        {
            unsigned char t = (unsigned char)( 200 * Clamp( m_endTimer - 1.0f, 0.0f, 1.0f ) );
            text( tr( "hud.next" ), w * 0.5f, h * 0.58f, 22, { 90, 90, 100, t } );
        }
    }
    // The epilogue: a card at a time on black.
    if ( m_card >= 0 )
    {
        DrawRectangle( 0, 0, w, h, { 0, 0, 0, 255 } );
        if ( m_card < (int)m_cards.size() )
        {
            float         fade = Clamp( m_cardT * 1.5f, 0.0f, 1.0f );
            unsigned char a = (unsigned char)( 255 * fade );
            float         y = h * 0.24f;
            text( tr( m_card == 0 ? "epi.ending" : "epi.head" ), w * 0.5f, y, 24, { 255, 190, 120, a } );
            text( tr( m_cards[m_card].first ), w * 0.5f, y + 36 * s, 54, { 240, 235, 230, a } );
            y += 140 * s;
            for ( const std::string &l : lines( m_font, tr( m_cards[m_card].second ), 30 * s, w * 0.58f ) )
            {
                text( l.c_str(), w * 0.5f, y, 30, { 215, 210, 200, a } );
                y += 30 * 1.3f * s;
            }
            if ( m_cards[m_card].first == "epi.t.wall" ) drawPlaques( w, y + 24 * s, s, a );
            if ( m_cards[m_card].first == "epi.t.fallen" ) drawFallen( w, y + 24 * s, s, a );
            if ( m_cardT > CardMin )
                text( tr( "talk.next" ), w * 0.5f, h * 0.9f, 20, { 150, 150, 150, (unsigned char)( 200 * fade ) } );
        }
        else
        {
            text( tr( "epi.fin" ), w * 0.5f, h * 0.42f, 48, { 235, 230, 225, 255 } );
            text( tr( "hud.next" ), w * 0.5f, h * 0.56f, 22, { 150, 150, 155, 220 } );
        }
    }
    // The Collegium's mark on a respawn: a closed eye in a ring, for a moment.
    if ( m_markT > 0.0f )
    {
        float   a = fminf( 1.0f, m_markT ) * fminf( 1.0f, ( 1.6f - m_markT ) * 4.0f );
        Color   c = { 235, 240, 250, (unsigned char)( 220 * a ) };
        Vector2 m = { w * 0.5f, h * 0.42f };
        float   r = 70.0f * s;
        DrawRing( m, r - 3.0f * s, r, 0.0f, 360.0f, 64, c );
        DrawRing( { m.x, m.y - r * 0.55f }, r * 0.95f, r * 0.95f + 3.0f * s, 125.0f, 235.0f, 32, c );
        DrawLineEx( { m.x - r * 0.62f, m.y }, { m.x + r * 0.62f, m.y }, 3.0f * s, c );
        for ( int k = -2; k <= 2; ++k )
            DrawLineEx( { m.x + k * r * 0.2f, m.y + 2.0f * s }, { m.x + k * r * 0.24f, m.y + r * 0.22f }, 2.0f * s, c );
    }
}

}   // namespace spaceopera

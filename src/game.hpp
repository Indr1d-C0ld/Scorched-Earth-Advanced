// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "scene.hpp"
#include "corrector.hpp"
#include "timing.hpp"
#include "terrain.hpp"
#include <SDL3/SDL.h>

namespace sea {
enum class Phase { Title, Challenges, Setup, Players, Catalog, Seed, Aim, Action, Review, Over };
enum class Dialog { None, Pause, Guide, Abandon };
enum class Controller { Local, Classic, Corrector };
enum class CpuTime { One, Three, Manual };
struct CpuButton {
    int x,y,w,h;
    constexpr bool contains(float px,float py) const {
        return px>=x&&px<x+w&&py>=y&&py<y+h;
    }
};
constexpr CpuButton CpuSetup{822,492,130,38},CpuClock{20,475,104,46},CpuGo{836,475,104,46};
constexpr int CpuGuideY=414;
enum class Format { Duel, Practice, Series };

// Columns always identify the two players. Guns and terrain stay on their side.
struct SeriesScore {
    std::array<int,2> outward{},returning{};
    void record(bool second,const duel::Match& finished) {
        auto& row=second?returning:outward;
        for(int side=0;side<2;++side) row[side^int(second)]=finished.units[side].hp;
    }
    int total(int player) const {return outward[player]+returning[player];}
    int winner() const {return total(0)==total(1)?2:int(total(1)>total(0));}
};
constexpr int SeriesButtonsY=339, PauseButtonsY=218, ConfirmButtonsY=251;
enum SetupRow { Ada, Berto, Terrain, Deploy, Weather, Intensity, Move, Assist,
                Mode, Opponent, Begin, Back, NumRows };
constexpr int SetupY=127, SetupStep=29, TitleY=159;
void portrait(Frame& f,int x,int y,int id,int side,int pose=0,int scale=2);
constexpr int LandscapeY=6,LandscapeH=54;
constexpr int WindButtonY=429,WindButtonH=57;
constexpr int BadgeX=22, BadgeStep=736, BadgeY=66, BadgeW=180, BadgeH=228;
const char* playerName(int id);
void cardPortrait(Frame&,int cx,int y,int id,int side);
constexpr int ChallengesRow=4, ChallengeButtonsY=284;
class Game {
public:
    explicit Game(const Art& resources);
    void event(const SDL_Event&);
    void step(double dt,const bool* keys=nullptr);
    void draw(Frame&) const;
    bool running=true;
    bool atCape() const { return coast; }
    bool practice() const { return format==Format::Practice; }
    bool series() const { return format==Format::Series; }
    bool secondLeg() const { return series()&&swapped; }
    const SeriesScore& scores() const { return score; }
    bool hasTrebuchet() const {return options.pieces[0]==duel::Piece::Trebuchet||options.pieces[1]==duel::Piece::Trebuchet;}
    CpuTime cpuTime() const { return cpuDelay; }
    Controller opponent() const {return controller;}
    bool hasComputer() const {return controller!=Controller::Local;}
    std::size_t confirmedShots() const {return memory.count();}
    duel::Intent intention() const {return intent;}
    bool cpuTurn() const { return hasComputer()&&(state.active^int(swapped))==1; }
    int playerID(int side) const {return players[side^int(swapped)];}
    bool challengePassed() const;
    std::string challengeIssue() const;
    int challengeHeavyShots() const {return challenge.heavy;}
    void start();
    void preset(int index);
    void key(SDL_Keycode code,bool repeat=false,bool fast=false);
    int selection() const { return cursor; }
    Phase mode() const { return phase; }
    const duel::Match& match() const { return state; }
    const Camera& camera() const {return view;}
    const duel::Event& trajectory() const {return prediction;}
    const duel::Aim& controls() const {return aim;}
    const duel::Settings& settings() const {return options;}
    std::string mapCode() const {return generated?duel::terrainCode(seed):"";}
private:
    const Art& art;
    // The scenario replaces the session setup only for the duration of a run.
    struct SetupSnapshot {
        duel::Settings options;
        std::array<int,2> players;
        std::uint32_t seed;
        Format format;
        bool generated,assisted,swapped,hud;
        Controller controller;
    } personal{};
    struct Challenge {
        int id=0,shots=0,heavy=0;
        bool active=false,hint=false;
        std::string violation;
        duel::Match field;
    } challenge;
    void showChallenges(int id);
    void challengeKey(SDL_Keycode k,bool enter);
    void challengeTap(float x,float y);
    void startChallenge();
    void leaveChallenge(bool cards);
    void recordChallenge();
    void drawChallenges(Frame&) const;
    void drawChallengePanel(Frame&,bool pause) const;
    void drawChallengeStatus(Frame&) const;
    bool coast=false;  // Session-only scenery preference, independent of the terrain seed.
    duel::Settings options{};
    duel::Match state{}, next{}, resolved{};
    // `next` is the response as shown before confirmation. `resolved` also
    // includes the falling stone and the next turn's wind.
    bool descending=false;
    duel::Event lineOfFire{},estimate{};
    bool incoming() const {return !descending&&state.pending[1-state.active].due!=0;}
    bool willFall() const {return incoming()&&resolved.falling.kind!=duel::Hit::Invalid;}
    void accept();
    void drawWarning(Frame&) const;
    void drawMark(Frame&,const duel::Pending&) const;
    std::string fallResult(const duel::Event&) const;
    duel::Profile initial{};
    duel::Aim aim{}, beforeMove{};
    duel::Event prediction{};
    Phase phase=Phase::Title;
    std::array<int,2> players{0,1},draftPlayers{};
    int editing=0;
    void openPlayers(int player);
    void playersKey(SDL_Keycode k,bool enter);
    void playersTap(float x,float y);
    void drawPlayers(Frame&) const;
    void drawBadges(Frame&) const;
    void drawPausePair(Frame&) const;
    const char* first(int player) const;
    const char* full(int player) const;
    Phase catalogOrigin=Phase::Title;
    int catalogItem=0,catalogSide=0,catalogPin=-1;
    bool generated=false;
    std::uint32_t seed=162950,draftSeed=0;
    int digit=0;
    bool typedLast=false;
    Dialog dialog=Dialog::None,fromGuide=Dialog::None;
    int cursor=0,pauseChoice=0;
    Format format=Format::Duel;
    SeriesScore score;
    bool assisted=true,swapped=false,hud=true,drag=false,outline=false;
    bool guideDetails=false,muted=false;
    Controller controller=Controller::Local;
    // Session preference, independent of the match, challenge and player side.
    CpuTime cpuDelay=CpuTime::One;
    double aimTime=0;
    duel::Corrector memory;
    duel::Intent intent=duel::Intent::Ready;
    double elapsed=0,noticeTime=0;
    std::string notice;
    Camera view;
    float mouseX=-1,mouseY=-1;
    struct Handoff {
        Uint64 when=0;
        SDL_Keycode key=0; // zero denotes the left mouse button
        float x=0,y=0;
        bool active=false;
    } handoff;
    int count() const;
    void setupOption(int row,int direction);
    void prepare(int row=Ada);
    void openCatalog();
    void catalogKey(SDL_Keycode k,bool enter);
    void catalogTap(float x,float y);
    void drawCatalog(Frame&) const;
    void resetField();
    void startLeg();
    void leaveSeries();
    void drawScore(Frame&) const;
    void openSeed();
    void seedKey(SDL_Keycode k,bool enter);
    void seedTap(float x,float y);
    void drawSeed(Frame&) const;
    void choose(int row);
    void fire();
    void turn();
    void preview();
    bool repairing() const { return aim.gap>=0; }
    void repairKey(SDL_Keycode k);
    void drawRepairPanel(Frame&) const;
    void drawCut(Frame&) const;
    void aimKey(SDL_Keycode code,int unit);
    void tap(float x,float y);
    void drawMenu(Frame&) const;
    void drawGuide(Frame&) const;
    void drawHUD(Frame&) const;
    void drawField(Frame&) const;
    void drawEffect(Frame&,double t) const;
    bool inMatch() const { return phase==Phase::Aim||phase==Phase::Action||phase==Phase::Review; }
    bool movedOnly() const {return aim.move&&state.units[state.active].piece==duel::Piece::Napoleon;}
    double moveTime() const {return aim.move?.48:0;}
    bool stoneShot() const {return aim.shot==duel::Shot::Boulder||aim.shot==duel::Shot::Delayed;}
    double launchTime() const {return descending?0.:stoneShot()?animation::release:moveTime();}
    double impact() const {return launchTime()+prediction.seconds;}
    std::array<double,2> winch{-1.,-1.},rate{1.,1.};
    double duration() const {return repairing()?.55:impact()+(movedOnly()?.08:prediction.kind==duel::Hit::Launched?.28:.84);}
    bool landed() const {return (phase==Phase::Review||phase==Phase::Over)||(phase==Phase::Action&&elapsed>=impact());}
    const char* name(int side) const {return full(side^int(swapped));}
};
}

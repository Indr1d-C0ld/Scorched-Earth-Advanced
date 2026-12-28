// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "scene.hpp"
#include <SDL3/SDL.h>

namespace sea {
enum class Phase { Title, Setup, Aim, Action, Review, Over };
enum class Dialog { None, Pause, Guide };
enum SetupRow { Ada, Berto, Terrain, Deploy, Weather, Intensity, Move, Assist,
                Mode, Opponent, Begin, Back, NumRows };
constexpr int SetupY=127, SetupStep=29;
class Game {
public:
    explicit Game(const Art& resources);
    void event(const SDL_Event&);
    void step(double dt,const bool* keys=nullptr);
    void draw(Frame&) const;
    bool running=true;
    bool practice() const { return training; }
    bool cpuTurn() const { return cpu&&(state.active^int(swapped))==1; }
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
private:
    const Art& art;
    duel::Settings options{};
    duel::Match state{}, next{};
    duel::Profile initial{};
    duel::Aim aim{}, beforeMove{};
    duel::Event prediction{};
    Phase phase=Phase::Title;
    Dialog dialog=Dialog::None,fromGuide=Dialog::None;
    int cursor=0,pauseChoice=0;
    bool training=false,assisted=true,swapped=false,hud=true,drag=false,outline=false;
    bool cpu=false,guideDetails=false,muted=false;
    double elapsed=0,noticeTime=0;
    std::string notice;
    Camera view;
    float mouseX=-1,mouseY=-1;
    int count() const;
    void setupOption(int row,int direction);
    void choose(int row);
    void fire();
    void turn();
    void preview();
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
    double impact() const {return moveTime()+prediction.seconds;}
    double duration() const {return impact()+(movedOnly()?.08:.84);}
    bool landed() const {return (phase==Phase::Review||phase==Phase::Over)||(phase==Phase::Action&&elapsed>=impact());}
    const char* name(int side) const {return (side^int(swapped))==0?"ADA FERRI":"BERTO RIVA";}
};
}

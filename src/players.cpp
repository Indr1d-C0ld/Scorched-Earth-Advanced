// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include "portraits.hpp"
#include "sound.hpp"
#include <utility>

namespace sea {
namespace {
struct Person { const char *first,*name,*role,*story; };
constexpr Person roster[]={
    {"ADA","ADA FERRI","PILOTA","SI FIDA DEL SUO ISTINTO. NON AMA RIPETERE UN TIRO."},
    {"BERTO","BERTO RIVA","CAPITANO","PAZIENTE E TACITURNO. FISCHIA QUANDO CAMBIA IL VENTO."},
    {"NORA","NORA SESTI","CARTOGRAFA","CURIOSA E PRECISA. ANNOTA OGNI CRATERE SULLA MAPPA."},
    {"TITO","TITO BRUNI","MECCANICO","RIDE ANCHE SE PERDE. SMONTA TUTTO PER CAPIRE COME FUNZIONA."}
};
constexpr int X=46, Step=220, W=208, Y=132, H=220;
constexpr int TabY=77, ButtonY=458;
constexpr Index colors[]={Teal,Orange};
void face(Frame& f,int x,int y,int id,int side,int pose,bool card,int scale) {
    const auto* pixels=card?portraits::cards[id][pose]:portraits::hud[id][pose];
    const int size=card?64:24;
    const bool mirror=(id&1)!=side;
    for(int row=0;row<size;++row)for(int col=0;col<size;++col){
        const auto color=pixels[row*size+(mirror?size-1-col:col)];
        if(color)f.rect(x+col*scale,y+row*scale,scale,scale,color);
    }
}
void card(Frame& f,int cx,int y,int id,int side){
    f.rect(cx-65,y-1,130,130,Black);
    f.rect(cx-64,y,128,128,side?Oak:Steel);
    f.rect(cx-64,y+74,128,54,side?Bronze:Navy);
    face(f,cx-64,y,id,side,0,true,2);
}
void button(Frame& f,int x,int y,int w,const std::string& label,bool selected) {
    f.rect(x,y,w,40,Black);
    f.rect(x+1,y+1,w-2,37,selected?Oak:Steel);
    f.rect(x+1,y+1,w-2,1,selected?Gold:Lilac);
    f.rect(x+1,y+21,w-2,17,selected?Bronze:Navy);
    f.centered(x+w/2+1,y+14,label,Black);
    f.centered(x+w/2,y+12,label,selected?Ivory:Silver);
}
}

void portrait(Frame& f,int x,int y,int id,int side,int pose,int scale) {
    f.rect(x-1,y-1,24*scale+2,24*scale+2,Black);
    f.rect(x,y,24*scale,24*scale,side?Oak:Steel);
    f.rect(x,y+14*scale,24*scale,10*scale,side?Bronze:Navy);
    face(f,x,y,id,side,pose,false,scale);
}
const char* playerName(int id) {return roster[id].name;}
void cardPortrait(Frame& f,int cx,int y,int id,int side){card(f,cx,y,id,side);}
const char* Game::first(int player) const {return roster[players[player]].first;}
const char* Game::full(int player) const {return roster[players[player]].name;}
void Game::openPlayers(int player) {
    draftPlayers=players;editing=player;phase=Phase::Players;
}
void Game::playersKey(SDL_Keycode k,bool enter) {
    int& pick=draftPlayers[editing];
    int& other=draftPlayers[editing^1];
    if(k==SDLK_ESCAPE||enter){
        if(enter){players=draftPlayers;sound::play(sound::Cue::Confirm);}
        phase=Phase::Setup;
    } else if(k==SDLK_TAB) editing^=1;
    else if(k==SDLK_LEFT||k==SDLK_RIGHT||k==SDLK_UP||k==SDLK_DOWN){
        const int step=k==SDLK_LEFT||k==SDLK_UP?3:1;
        do pick=(pick+step)%4; while(pick==other);
    } else if((k>=SDLK_1&&k<=SDLK_4)||(k>=SDLK_KP_1&&k<=SDLK_KP_4)){
        int id=int(k-(k>=SDLK_KP_1?SDLK_KP_1:SDLK_1));
        if(id==other)std::swap(pick,other);
        else pick=id;
    }
}
void Game::playersTap(float x,float y) {
    if(y>=TabY&&y<TabY+40) {
        if(x>=X&&x<X+428)editing=0;
        if(x>=X+440&&x<X+868)editing=1;
    }
    if(y>=Y&&y<Y+H)
        for(int i=0;i<4;++i)
            if(x>=X+Step*i&&x<X+Step*i+W)playersKey(SDLK_1+i,false);
    if(y>=ButtonY&&y<ButtonY+40){
        if(x>=X&&x<X+238)key(SDLK_ESCAPE);
        if(x>=296&&x<664)key(SDLK_TAB);
        if(x>=676&&x<914)key(SDLK_RETURN);
    }
}
void Game::drawBadges(Frame& f) const {
    for(int i=0;i<2;++i){
        int x=BadgeX+i*BadgeStep,cx=x+BadgeW/2;
        f.panel(x,BadgeY,BadgeW,BadgeH);
        f.centered(cx,BadgeY+13,i&&hasComputer()?"DX / CPU":i?"DX / LOCALE":"SX / LOCALE",colors[i]);
        card(f,cx,BadgeY+37,players[i],i);
        f.centered(cx,BadgeY+176,full(i),Ivory);
        f.rect(x+10,BadgeY+197,BadgeW-20,22,Steel);
        f.centered(cx,BadgeY+201,"P  CAMBIA",Cream);
    }
}
void Game::drawPausePair(Frame& f) const {
    for(int i=0;i<2;++i){
        const int player=i^int(swapped);
        const int x=267+i*221;
        portrait(f,x,174,players[player],i,0,1);
        std::string label=series()?std::string(first(player))+"  "+std::to_string(score.outward[player])+" PT":full(player);
        if(hasComputer()&&player==1)label+=" CPU";
        f.text(x+33,179,label,colors[i]);
    }
}
void Game::drawPlayers(Frame& f) const {
    art.land(f,view,state.ground,initial,coast);
    f.panel(28,14,904,508);
    f.centered(480,34,"SCEGLI I CONCORRENTI",Cream,3);
    for(int i=0;i<2;++i){
        std::string label=i?(hasComputer()?"DX / CPU":"DX / LOCALE"):"SX / LOCALE";
        label+="   ";label+=roster[draftPlayers[i]].name;
        button(f,X+440*i,TabY,428,(editing==i?"> ":"  ")+label,editing==i);
    }
    for(int i=0;i<4;++i){
        int x=X+Step*i,cx=x+W/2;
        int side=i==draftPlayers[0]?0:i==draftPlayers[1]?1:-1;
        bool active=side==editing;
        f.rect(x,Y,W,H,active?Index(Gold):side>=0?colors[side]:Index(Steel));
        f.rect(x+2,Y+2,W-4,H-4,active?Umber:Navy);
        f.text(x+11,Y+14,std::to_string(i+1),active?Gold:Silver);
        card(f,cx,Y+12,i,side<0?int(i>=2):side);
        f.centered(cx,Y+153,roster[i].name,Ivory);
        f.centered(cx,Y+176,roster[i].role,Silver);
        if(side>=0) f.centered(cx,Y+198,side?"DESTRA":"SINISTRA",colors[side]);
    }
    f.centered(480,368,roster[draftPlayers[editing]].story,Cream);
    f.centered(480,400,"FRECCE O 1-4   /   SCEGLI IL RIVALE PER SCAMBIARE I POSTI",Silver);
    f.centered(480,424,"NESSUN BONUS. LE REGOLE RESTANO LE STESSE.",Teal);
    button(f,X,ButtonY,238,"ESC  ANNULLA",false);
    button(f,296,ButtonY,368,"TAB  CAMBIA LATO",false);
    button(f,676,ButtonY,238,"INVIO  CONFERMA",true);
}
}

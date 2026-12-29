// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include "sound.hpp"
#include <array>

namespace sea {
namespace {
constexpr int digitX=312,digitStep=56,top=53;
constexpr std::array<int,6> place={100000,10000,1000,100,10,1};
void button(Frame& f,int x,int y,int w,std::string_view text,Index fill,Index color){
    f.rect(x,y,w,34,Black);
    f.rect(x+1,y+1,w-2,30,fill);
    f.rect(x+1,y+1,w-2,1,color);
    f.centered(x+w/2+1,y+10,text,Black);
    f.centered(x+w/2,y+9,text,color);
}
}
void Game::openSeed(){
    phase=Phase::Seed;
    draftSeed=seed;typedLast=false;
    digit=0;
}

void Game::seedKey(SDL_Keycode k,bool enter){
    if(k==SDLK_ESCAPE){phase=Phase::Setup;return;}
    if(enter){
        seed=draftSeed;
        generated=true; options.field=duel::Field::Ridge;
        phase=Phase::Setup; cursor=Terrain;
        resetField();sound::play(sound::Cue::Confirm);
        return;
    }
    // Typing the sixth digit wraps the cursor. Only an immediate Backspace
    // should return to that last digit from the first position.
    if(k==SDLK_BACKSPACE) {
        if(typedLast)digit=5;
        else if(digit>0)--digit;
    }
    typedLast=false;
    const int unit=place[digit],old=(draftSeed/unit)%10;
    auto change=[&](int n){draftSeed=unsigned(int(draftSeed)+(n-old)*unit);};
    if(k>=SDLK_KP_1&&k<=SDLK_KP_9)k=SDLK_1+k-SDLK_KP_1;
    if(k==SDLK_KP_0)k=SDLK_0;
    if(k>=SDLK_0&&k<=SDLK_9) {
        change(int(k-SDLK_0));typedLast=digit==5;digit=(digit+1)%6;return;
    }
    switch(k) {
    case SDLK_LEFT:digit=(digit+5)%6;break;
    case SDLK_RIGHT:case SDLK_TAB:digit=(digit+1)%6;break;
    case SDLK_HOME:digit=0;break;
    case SDLK_END:digit=5;break;
    case SDLK_BACKSPACE:case SDLK_DELETE:change(0);break;
    case SDLK_UP:change((old+1)%10);break;
    case SDLK_DOWN:change((old+9)%10);break;
    case SDLK_PLUS:case SDLK_EQUALS:case SDLK_KP_PLUS:draftSeed=(draftSeed+1)%duel::terrainSeedCount;break;
    case SDLK_MINUS:case SDLK_KP_MINUS:draftSeed=(draftSeed+duel::terrainSeedCount-1)%duel::terrainSeedCount;break;
    case SDLK_R:
        draftSeed=(draftSeed+1+SDL_rand(duel::terrainSeedCount-1))%duel::terrainSeedCount;
        digit=0;break;
    }
}

void Game::seedTap(float x,float y){
    if(x>=digitX&&x<digitX+digitStep*6&&y>=top&&y<top+75){
        digit=int(x-digitX)/digitStep;typedLast=false;
        if(y<top+20)key(SDLK_UP);
        if(y>=top+55)key(SDLK_DOWN);
    }
    if(y>=73&&y<107){
        if(x>=159&&x<301)key(SDLK_MINUS);
        if(x>=659&&x<801)key(SDLK_PLUS);
    }
    if(y>=486&&y<520){
        if(x>=158&&x<360)key(SDLK_ESCAPE);
        if(x>=368&&x<570)key(SDLK_R);
        if(x>=578&&x<802)key(SDLK_RETURN);
    }
}

void Game::drawSeed(Frame& f) const {
    // The preview uses a fresh match. Escape leaves settings and the live field untouched.
    auto copy=options;
    copy.field=duel::Field::Ridge;copy.terrainSeed=draftSeed;
    const auto sample=duel::start(copy,duel::generateTerrain(art.base,draftSeed));
    const Camera cam{};
    art.land(f,cam,sample.ground,sample.ground,coast,&sample);
    for(int i=0;i<2;++i)art.piece(f,cam,sample.units[i],i);
    f.panel(146,9,668,157);
    f.centered(480,23,"TERRENO DA SEME",Cream,3);
    const auto code=duel::terrainCode(draftSeed);
    for(int i=0;i<6;++i) {
        const int center=digitX+digitStep*i+digitStep/2;
        const bool active=digit==i;
        const Index ink=active?Gold:Lilac;
        f.rect(center-25,top,50,75,Black);
        f.rect(center-24,top+1,48,73,active?Bronze:Navy);
        f.rect(center-24,top+18,48,39,active?Oak:Steel);
        f.centered(center,top+24,code.substr(i,1),active?Ivory:White,4);
        for(int j=0;j<7;++j) {
            f.rect(center-j,top+5+j,j*2+1,1,ink);
            f.rect(center-j,top+69-j,j*2+1,1,ink);
        }
    }
    button(f,159,73,142,"SEME - 1",Steel,Ice);
    button(f,659,73,142,"SEME + 1",Steel,Ice);
    f.centered(480,138,"DIGITA SEI CIFRE O CAMBIALE CON LE FRECCE",Silver);
    f.panel(146,474,668,57);
    button(f,158,486,202,"ESC  ANNULLA",Steel,Ivory);
    button(f,368,486,202,"R  CASUALE",Pine,Ice);
    button(f,578,486,224,"INVIO  USA SEME",Oak,Cream);
}
}

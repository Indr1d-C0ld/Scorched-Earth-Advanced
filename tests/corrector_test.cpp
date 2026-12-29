// SPDX-License-Identifier: GPL-3.0-only
#include "corrector.hpp"
#include "terrain.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
using namespace duel;
using enum Piece;
using enum Shot;
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
bool same(const Decision& a,const Decision& b){
    return a.aim.angle==b.aim.angle&&a.aim.power==b.aim.power&&a.aim.move==b.aim.move&&
           a.aim.shot==b.aim.shot&&a.aim.gap==b.aim.gap&&a.intent==b.intent;
}
struct Duel {
    Match m;
    Corrector players[2];
    explicit Duel(Match match):m(match){}
    Decision choice(bool arcade=true) const{return players[m.active].choose(m,arcade);}
    void accept(Aim aim){
        auto old=m;
        auto event=play(m,aim);
        require(event.kind!=Hit::Invalid,"illegal command");
        players[old.active].confirm(old,aim,event);
        if(m.falling.kind!=Hit::Invalid)players[1-old.active].land(m.falling);
    }
};
void cases(const Profile& field){
    const auto hill=generateTerrain(field,170343);
    Settings s;s.pieces={Trebuchet,Hwangja};
    for(bool arcade:{true,false}){
        Duel game(start(s,hill));
        const auto first=game.choice(arcade);
        game.accept({67,100,Boulder});
        game.accept({65,75,Ball});
        const auto winning=game.choice(arcade);
        require(winning.intent==Intent::Repeat&&winning.aim.shot==Boulder,"remember direct win");
        game.players[0].reset();
        require(!game.players[0].count()&&same(game.players[0].choose(start(s,hill),arcade),first),"reset confirmed shots");
        game.accept(winning.aim);require(game.m.winner==0,"immediate win");
    }
    for(bool layers:{false,true})for(int angle:{5,63}){
        s.strata=layers?Strata::Vein:Strata::Off;s.terrainSeed=170343;
        Duel game(start(s,hill));
        game.accept({69,87,Boulder});
        game.accept({85,100,Ball});
        game.accept({angle,100,Delayed});
        require(game.players[0].count()==1,"pending shot has no observed contact yet");
        const auto answer=game.choice();
        require((answer.aim.gap>=0)==(!layers&&angle==5),"repair only when it helps");
        const auto limited=game.choice(false);
        auto copy=game;
        copy.m.pending[0].vx=0;copy.m.pending[0].vy=0;copy.m.pending[0].sample=0;
        require(same(copy.choice(false),limited),"Tattica ignores hidden flight state");
        game.accept(answer.aim);
        require(game.players[0].count()==2,"landing completes the delayed observation");
    }
    s=Settings{};s.pieces={Trebuchet,Trebuchet};
    Duel two(start(s,field));
    two.accept({67,100,Boulder});two.accept({67,100,Delayed});
    const auto win=two.choice();
    require(win.aim.shot==Boulder,"immediate victory before descent");
    two.accept(win.aim);
    require(two.m.winner==0&&two.players[1].count()==0&&!two.m.pending[1].due,"cancelled descent");
    s.pieces={Trebuchet,Ballista};
    Duel siege(start(s,field));
    require(siege.choice().aim.shot==Delayed,"one centre saved");
    s.pieces={Trebuchet,Paladin};
    Duel moving(start(s,generateTerrain(field,792021)));
    moving.accept({63,100,Delayed});
    require(moving.choice().aim.move&&moving.choice().aim.shot==Low,"return fire on the move");
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    Profile field{};
    std::ifstream in(argv[1]);for(int& x:field)if(!(in>>x))return 2;
    cases(field);
    int turns=0;
    for(int f=0;f<8;++f)for(int pair=0;pair<2;++pair)for(int w=0;w<2;++w)
    for(int d=0;d<4;++d)for(bool arcade:{false,true}){
        Settings s;
        s.pieces=pair?std::array{Hwangja,Trebuchet}:std::array{Trebuchet,Hwangja};
        s.deployment=Deployment(d);s.field=f<5?Field(f):Field::Ridge;
        s.twoWinds=w;s.terrainSeed=f<5?0:std::array{170343,792021,358}[f-5];
        Duel duel(start(s,f>=5?generateTerrain(field,s.terrainSeed):field));
        while(duel.m.winner<0){
            auto a=duel.choice(arcade);
            require(same(a,duel.choice(arcade)),"unchanged match, different decision");
            duel.accept(a.aim);++turns;
        }
    }
    require(turns==971,"reference length");
    std::cout<<"256 complete duels, "<<turns<<" legal and repeatable commands.\n";
}

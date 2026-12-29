// SPDX-License-Identifier: GPL-3.0-only
#include "duel.hpp"
#include "terrain.hpp"
#include "bot.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
namespace {
using namespace duel;
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
bool identical(const Event& a,const Event& b){
    if(a.kind!=b.kind||a.target!=b.target||a.damage!=b.damage||a.seconds!=b.seconds||
       a.path.size()!=b.path.size())return false;
    for(std::size_t i=0;i<a.path.size();++i)
        if(a.path[i].x!=b.path[i].x||a.path[i].y!=b.path[i].y)return false;
    return true;
}
void arcs(const Profile& field,Settings s){
    auto classic=s;
    classic.twoWinds=false;classic.wind=s.reverseWinds?Wind::Right:Wind::Left;
    classic.strength=s.layerStrength;
    const auto fresh=start(s,field);
    const int magnitude=s.layerStrength==1?3:s.layerStrength==2?5:8;
    require(fresh.wind==(s.reverseWinds?magnitude:-magnitude)&&fresh.upperWind==-fresh.wind,"pair");
    for(int angle:{30,31,34,35,36,37,64,65,66}){
        auto low=start(classic,field),m=fresh;
        const Aim a{angle,70,Shot::Ball};
        const auto e=play(m,a),uniform=play(low,a);
        int above=0,passes=0;bool old=false;
        for(auto p:e.path){const bool high=p.y<WindLine;above+=high;passes+=old!=high;old=high;}
        if(angle<=35){
            require(!above&&identical(e,uniform)&&m.ground==low.ground,"unchanged low arc");
        }else{
            require(passes==2&&above>0&&!identical(e,uniform),"enter and leave upper band");
            if(angle==36)require(above==36,"threshold");
        }
        if(angle==30||angle==65)require((e.target==1)==((angle==30)==s.reverseWinds),"opposite openings");
        require(m.wind==fresh.wind&&m.upperWind==fresh.upperWind,"same weather on reply");
    }
    auto m=fresh;
    play(m,{s.reverseWinds?30:65,70,Shot::Ball});
    play(m,{75,87,Shot::Low});
    require(m.wind==-fresh.wind&&m.upperWind==-fresh.upperWind,"turn 3 switch");
    play(m,{s.reverseWinds?65:30,70,Shot::Ball});
    require(m.turn==3&&m.winner==0,"switch arc after reversal");
    m=fresh;
    play(m,{15,75,Shot::Ball,true});
    const auto move=play(m,{75,87,Shot::Low,true});
    require(!move.path.empty()&&m.units[0].moved&&m.units[1].moved&&m.wind==-fresh.wind,"manoeuvres");
}
void flights(const Profile& base){
    Settings s;s.twoWinds=true;s.pieces={Piece::Trebuchet,Piece::Trebuchet};
    constexpr Aim miss{0,40,Shot::Boulder},late{60,100,Shot::Delayed};
    for(int angle:{60,67}){
        auto m=start(s,base);
        const Aim launch{angle,100,Shot::Delayed};
        play(m,miss);play(m,launch);
        require(m.wind==3&&m.pending[1].wind==-3&&m.pending[1].upperWind==3,"launch pair");
        const auto first=predictReply(m,1,launch);
        Match before;
        play(m,launch,&before);
        require(before.pending[0].due==5&&before.pending[1].due==4&&m.pending[0].wind==3&&
                m.pending[0].upperWind==-3&&identical(first.impact,m.falling),"double flight");
        const auto second=predictFall(m,0,false);
        play(m,miss);
        const int expected=angle==60?1:4;
        require(m.turn==5&&m.wind==-3&&identical(second,m.falling)&&
                m.units[0].hp==expected&&m.units[1].hp==expected,"two landings");
    }
    auto m=start(s,base);
    play(m,{70,100,Shot::Boulder});play(m,late);
    require(m.pending[1].due==4&&predictReply(m,1,{60,100,Shot::Boulder}).cancelled,"pending cancellation");
    play(m,{60,100,Shot::Boulder});
    require(m.winner==0&&m.turn==3&&!m.pending[1].due&&m.falling.kind==Hit::Invalid,"early closure");
    m=start(s,base);
    for(int t=1;t<=12;++t){
        require(m.wind==(((t-1)/2)%2?3:-3)&&m.upperWind==-m.wind,"all turn pairs");
        require(available(m,Shot::Delayed,false)==(t<=10),"last launch");
        if(t==12)require(m.falling.damage==3,"turn twelve fall");
        play(m,t==10?late:miss);
    }
    require(m.winner==1,"turn limit");
}
}
int main(int argc,char** argv){
    require(argc==2,"profile path");
    std::ifstream in(argv[1]);Profile p;
    for(int& h:p)require(bool(in>>h),"profile");
    static_assert(Current{3,-3}.at(500)==-3&&Current{3,-3}.at(499.999)==3);
    const auto field=generateTerrain(p,170343);
    for(int level:{1,2,3})for(bool rev:{false,true}){
        Settings s;s.twoWinds=true;s.reverseWinds=rev;s.layerStrength=level;
        arcs(field,s);
        auto m=start(s,field);
        for(int i=0;i<12&&m.winner<0;++i){
            const auto a=chooseBot(m),b=chooseBot(m);
            require(a.shot==b.shot&&a.move==b.move&&a.angle==b.angle&&a.power==b.power,"bot replay");
            require(play(m,a).kind!=Hit::Invalid,"bot legality");
        }
        require(m.winner>=0,"bot finish");
    }
    flights(p);
    std::cout<<"OK 54 arcs, six switches, moves, computer, two stones, cancellation and limit.\n";
}

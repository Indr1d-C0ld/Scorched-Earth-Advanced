// SPDX-License-Identifier: GPL-3.0-only
#include "duel.hpp"
#include "terrain.hpp"
#include "bot.hpp"
#include "timing.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {
using namespace duel;
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
using enum Shot;
using enum Piece;
using enum Hit;
constexpr Aim direct{67,100,Boulder},high{67,100,Delayed},stone{71,100,Stone};
void replay(const Profile& field,int test){
    const int side=(test%4>=2);
    const bool mobile=test>=4,late=mobile||test%2;
    Settings s;s.pieces[side]=Trebuchet;s.pieces[1-side]=mobile?Paladin:Ballista;
    auto m=start(s,mobile?generateTerrain(field,792021):field);
    require(!m.units[side].cover&&m.units[side].charge,"initial supply");
    auto act=[&](Aim a){
        auto e=play(m,a);require(e.kind!=Invalid,"illegal shot");
        for(int i:{0,1})require(supported(m.units[i],i,m.ground),"support");
    };
    if(side)act(mobile?Aim{75,87,High}:stone);
    require(!canMove(m),"fixed machine");
    const int angle=!mobile?67:test>=10?18:test>=8?63:62+test%2;
    const auto old=m;
    act({angle,100,late?Delayed:Boulder});
    if(late)require(m.pending[side].due==m.turn+1&&!m.units[side].charge&&m.ground==old.ground,
                    "charge and unchanged ground");
    Aim reply=mobile?Aim{76,97,Low,true}:stone;
    if(test==8)reply={9,21,Low,true};
    if(test==9)reply={85,48,Low,true};
    if(test==10)reply={75,97,Low,true};
    const auto warning=predictReply(m,side,reply);
    act(reply);
    if(late)require(warning.impact.kind==m.falling.kind&&warning.impact.target==m.falling.target&&
        warning.impact.damage==m.falling.damage&&warning.cancelled==(test==3),"forecast");
    if(test==8||test==9)require(warning.spent==(test==9)&&warning.covered==(test==8),"remaining cover");
    const int post[]={23,22,30,40,34,33,41,31,43,42,41,31};
    auto score=[&]{return m.units[0].hp*10+m.units[1].hp;};
    require(score()==post[test],"reply score");
    if(test>=8)return;
    if(m.winner<0)act(mobile?Aim{70,99,Boulder}:direct);
    if(m.winner<0)act(mobile?Aim{76,85,High}:stone);
    if(m.winner<0)act({70,99,Boulder});
    if(m.winner<0)act({76,97,Low});
    const int final[]={1,20,30,40,1,10,30,10},turns[]={4,3,3,3,6,5,5,5};
    require(m.winner>=0&&m.turn==turns[test]&&score()==final[test],"closing score");
    std::cout<<test+1<<" turn "<<m.turn<<" "<<m.units[0].hp<<"-"<<m.units[1].hp<<"\n";
}
void pairs(const Profile& field){
    Settings s;s.pieces={Trebuchet,Trebuchet};s.wind=Wind::Gusts;s.strength=3;
    auto m=start(s,field);
    require(play(m,high).kind==Launched,"first stone");
    const auto first=predictFall(m,0,false);
    require(play(m,high).kind==Launched&&m.pending[1].due==4&&!m.pending[0].due&&
        m.falling.damage==3&&first.path.back().x==m.falling.path.back().x&&m.wind==11,"two flights");
    play(m,{0,40,Boulder});
    require(m.turn==4&&m.wind==-6&&m.units[0].hp==1&&m.units[1].hp==1,"second fall");
    s.wind=Wind::Calm;
    m=start(s,field);
    play(m,direct);play(m,high);
    auto win=m;
    require(chooseBot(win).shot==Boulder,"instant kill");
    play(win,chooseBot(win));
    require(win.winner==0&&!win.pending[1].due&&win.falling.kind==Invalid,"win before fall");
    play(m,high);
    require(m.units[0].hp==1&&m.units[1].hp==2&&m.pending[0].due==5,"two live orders");
    play(m,direct);
    require(m.winner==1&&!m.pending[0].due,"second cancelled");
    s.pieces={Ballista,Trebuchet};
    m=start(s,field);m.active=1;m.turn=10;
    auto late=m;
    play(m,high);play(m,stone);
    require(m.turn==12&&m.falling.damage==2&&m.winner<0,"last legal fall");
    play(m,direct);
    require(m.winner==1,"last shot");
    for(int t:{11,12}){
        late.turn=t;
        require(!available(late,Delayed,false)&&play(late,high).kind==Invalid&&late.units[1].charge,
                "no arrival turn");
    }
}
void computer(const Profile& field){
    Settings s;s.pieces={Trebuchet,Ballista};
    auto m=start(s,field);
    const auto launch=chooseBot(m);
    require(launch.shot==Delayed,"fixed target");
    play(m,launch);play(m,chooseBot(m));
    require(m.units[0].hp==2&&m.units[1].hp==2,"ballista returns fire");
    play(m,chooseBot(m));require(m.winner==0&&m.turn==3,"bot finish");
    s.pieces={Ballista,Trebuchet};
    m=start(s,field);play(m,stone);
    require(chooseBot(m).shot==Boulder,"unsafe delay");
    play(m,high);play(m,chooseBot(m));
    require(m.winner==0&&m.turn==3&&!m.pending[1].due,"interrupt flight");
    s.pieces={Trebuchet,Paladin};
    m=start(s,generateTerrain(field,792021));
    require(chooseBot(m).shot==Boulder,"mobile target");
    play(m,{63,100,Delayed});
    const auto defence=chooseBot(m);
    require(defence.move&&defence.shot==Low,"seek cover");
    play(m,defence);
    std::cout<<"Defence "<<defence.angle<<"/"<<defence.power<<" "<<m.units[0].hp<<"-"<<m.units[1].hp<<"\n";
    for(auto rival:{Trebuchet,Paladin,Ballista,Napoleon})for(int side:{0,1})
    for(auto wind:{Wind::Calm,Wind::Gusts,Wind::Left,Wind::Right}){
        s.pieces[side]=Trebuchet;s.pieces[1-side]=rival;s.wind=wind;
        auto duel=start(s,field);
        for(int n=0;n<12&&duel.winner<0;++n){
            auto a=chooseBot(duel),b=chooseBot(duel);
            require(a.shot==b.shot&&a.move==b.move&&a.angle==b.angle&&a.power==b.power,"bot replay");
            require(play(duel,a).kind!=Invalid,"legal order");
        }
        require(duel.winner>=0&&!duel.pending[0].due&&!duel.pending[1].due,"bot closure");
    }
}
}
int main(int argc,char** argv){
    require(argc==2,"profile path");
    std::ifstream in(argv[1]);Profile profile;
    for(int& h:profile)require(bool(in>>h),"profile");
    require(animation::poseAt(.879)==13&&animation::poseAt(.88)==14&&animation::poseAt(8.04)==95,"release frame");
    for(int i=0;i<12;++i)replay(profile,i);
    pairs(profile);computer(profile);
    std::cout<<"OK 8 matches, 4 replies, two simultaneous launches, last turn and 32 bot replays.\n";
}

// SPDX-License-Identifier: GPL-3.0-only
#include "duel.hpp"
#include "terrain.hpp"
#include "bot.hpp"
#include "warwick.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <algorithm>
namespace {
using namespace duel;
using enum Shot;
using enum Piece;
void expect(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
constexpr Aim out{85,100,Ball},answer{65,75,Ball};
Aim fill(int id){return {0,0,Ball,false,id};}
bool sameEvent(const Event& a,const Event& b){
    if(a.kind!=b.kind||a.target!=b.target||a.damage!=b.damage||a.path.size()!=b.path.size())return false;
    for(size_t i=0;i<a.path.size();i++)if(a.path[i].x!=b.path[i].x||a.path[i].y!=b.path[i].y)return false;
    return true;
}
void score(const Match& m,int owner,int left,int right){
    expect(m.units[owner].hp==left&&m.units[1-owner].hp==right,"integrity");
}
int remaining(const Match& m){
    int n=0;const auto& cut=m.cuts.front();
    for(int i=0;i<int(cut.depth.size());i++)n+=std::max(0,cut.depth[i]-m.ground[cut.left+i]);
    return n;
}
void summit(const Profile& field,int side,bool injured,bool high){
    Settings s;s.field=Field::Summit;s.movement=false;
    s.pieces[side]=Trebuchet;s.pieces[1-side]=Hwangja;
    Match m=start(s,field);
    if(side)expect(play(m,out).kind==Hit::LeftField,"pass");
    for(int angle:{45,42}){
        expect(play(m,{angle,100,Boulder}).kind==Hit::Ground,"dig outside");
        play(m,injured&&angle==42?answer:out);
    }
    score(m,side,injured?2:4,4);
    play(m,side?Aim{25,70,Boulder}:Aim{32,67,Boulder});
    expect(choices(m).size()==1,"unique cut");
    play(m,out);
    auto launch=high?Aim{63,100,Delayed}:side?Aim{8,100,Delayed}:Aim{15,85,Delayed};
    expect(play(m,launch).kind==Hit::Launched&&m.pending[side].marked==1-side,"marked");
    expect(!canMove(m)&&choices(m).size()==1,"independent of movement");
    auto open=m;play(open,out);score(open,side,injured?2:4,1);
    auto shot=m;play(shot,answer);
    score(shot,side,injured?0:2,injured?4:1);
    if(injured)expect(shot.winner==1-side&&shot.falling.kind==Hit::Invalid,"winning reply");
    Match before;
    auto restored=m;
    auto prediction=predictReply(restored,side,fill(0));
    expect(play(restored,fill(0),&before).kind==Hit::Repaired,"restore");
    expect(sameEvent(prediction.impact,restored.falling),"response forecast");
    expect(!before.units[1-side].charge&&!before.units[1-side].cover,"one use without cover");
    const int pixels=side?(high?618:167):(high?863:541);
    expect(remaining(restored)==pixels,"residual terrain");
    score(restored,side,injured?2:4,high?1:4);
    auto repeat=play(restored,side?Aim{18,78,Boulder}:Aim{19,78,Boulder});
    expect(repeat.kind==Hit::Ground&&choices(restored).empty(),"reopen without second charge");
    std::cout<<"Summit side "<<side<<" injured "<<injured<<" high "<<high<<" left "<<pixels<<" px\n";
}
void seeded(Profile p){
    Settings s;s.pieces={Trebuchet,Hwangja};
    Match m=start(s,generateTerrain(p,170343));
    play(m,{69,87,Boulder});
    for(bool close:{false,true}){
        auto x=m;play(x,close?fill(0):out);
        auto y=x;play(y,{5,100,Boulder});score(y,0,4,close?4:2);
        play(x,{45,100,Boulder});play(x,{23,79,Ball});score(x,0,close?4:2,4);
    }
    play(m,out);
    for(int angle:{5,63}){
        auto trial=m;play(trial,{angle,100,Delayed});
        const auto choice=chooseBot(trial);
        expect((choice.gap>=0)==(angle==5),"bot chooses only useful repair");
        auto cpu=trial;play(cpu,choice);
        score(cpu,0,angle==5?4:2,angle==5?4:1);
        play(trial,fill(0));expect(remaining(trial)==(angle==5?165:858),"seeded residue");
        auto low=trial;play(low,{5,100,Boulder});score(low,0,4,angle==5?4:1);
        play(trial,{67,100,Boulder});score(trial,0,4,angle==5?2:0);
    }
}
void safe(const Profile& p){
    Settings s;s.pieces={Hwangja,Hwangja};s.field=Field::Summit;
    auto m=start(s,p);
    expect(choices(m).empty(),"no gap");
    for(int i=0;i<2;++i)play(m,{15,30,Ball});
    expect(choices(m)==std::vector<int>({0,1}),"two gaps");
    const int col=m.cuts[0].left;
    for(int i=0;i<11;++i){
        Match x=m;
        switch(i){
        case 0:x.turn=12;break;
        case 1:x.winner=1;break;
        case 2:x.crest[col-CrestLeft]--;break;
        case 3:x.ground[col]++;break;
        case 4:x.units[1].x=col;break;
        case 5:x.units[0].x=col;break;
        case 6:x.cuts[0].mixed=true;break;
        case 7:x.cuts[0].closed=true;break;
        case 8:x.cuts[0].left=789;break;
        case 9:x.pending[1].due=4;x.pending[1].top={double(col),double(m.crest[col-CrestLeft])};break;
        case 10:x.cuts.clear();break;
        }
        auto original=x;
        expect(play(x,fill(0)).kind==Hit::Invalid&&x.turn==original.turn&&x.active==original.active&&
               x.units[0].charge&&x.ground==original.ground,"rejected without cost");
        if(i==4)expect(choices(x)==std::vector<int>({1}),"only the occupied one");
    }
    auto conflict=m;
    play(conflict,{15,30,Ball});
    expect(conflict.cuts[0].mixed&&choices(conflict)==std::vector<int>({1}),"overlapping excavation");
    play(m,fill(1));expect(choices(m)==std::vector<int>({0}),"other defender");
    play(m,fill(0));expect(!m.units[0].charge&&!m.units[1].charge&&choices(m).empty(),"no second use");
    while(m.winner<0)expect(play(m,out).kind==Hit::LeftField,"end");
    expect(m.turn==12&&m.winner==2,"turn twelve");
}
void winds(const Profile& p){
    for(int side:{0,1})for(int strength:{1,2,3})for(bool rev:{false,true}){
        Settings s;s.field=Field::Summit;s.twoWinds=true;s.layerStrength=strength;s.reverseWinds=rev;
        s.pieces[side]=Trebuchet;s.pieces[1-side]=Hwangja;
        auto m=start(s,p);if(side)play(m,out);
        // Each current needs its own opening. Search by visible terrain hit.
        for(int power=52;power<=95;power++){
            auto trial=m;play(trial,{30,power,Boulder});
            if(!choices(trial).empty()){m=trial;break;}
        }
        expect(!choices(m).empty(),"wind cut");
        play(m,out);play(m,{63,100,Delayed});
        const auto mark=m.pending[side];
        expect(mark.due&&mark.top.y<WindLine,"launch in upper layer");
        auto fx=predictReply(m,side,fill(0)).impact;
        auto wrong=m;wrong.pending[side].wind*=-1;wrong.pending[side].upperWind*=-1;
        auto changed=predictReply(wrong,side,fill(0)).impact;
        play(m,fill(0));
        expect(m.wind==-mark.wind&&m.upperWind==-mark.upperWind&&sameEvent(m.falling,fx)&&!sameEvent(changed,fx),
               "original wind after repair");
    }
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    Profile p;std::ifstream input(argv[1]);for(int& x:p)expect(bool(input>>x),"terrain");
    for(int side:{0,1})for(bool injured:{false,true})for(bool high:{false,true})summit(p,side,injured,high);
    seeded(p);safe(p);winds(p);
    std::cout<<"OK restoration, seed 170343, decisions, safety, overlapping cuts, dual charges, winds.\n";
}

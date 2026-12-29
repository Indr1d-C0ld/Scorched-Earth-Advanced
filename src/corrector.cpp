// SPDX-License-Identifier: GPL-3.0-only
#include "corrector.hpp"
#include <algorithm>
#include <cassert>
#include <cstdlib>

namespace duel {
void Corrector::Entry::observe(const Event& e){
    kind=e.kind;
    target=e.target;
    x=int(e.marker().x);
    path.insert(path.end(),e.path.begin(),e.path.end());
}

bool Corrector::Entry::repeats(const Match& m) const{
    if(kind!=Hit::Unit||target!=1-m.active||upper!=m.upperWind||lower!=m.wind)return false;
    for(int i=0;i<2;++i){
        const auto& a=pieces[i];
        const auto& b=m.units[i];
        if(a.piece!=b.piece||a.x!=b.x||a.y!=b.y||a.pitch!=b.pitch)return false;
        if(i==target&&a.piece!=Piece::Trebuchet&&a.aim.angle!=b.aim.angle)return false;
    }
    // A conservative clearance check against the previously observed arc.
    // Excavating elsewhere cannot invalidate a proven shot.
    const int r=aim.shot==Shot::Boulder||aim.shot==Shot::Delayed?10:projectileRadius;
    for(auto p:path)if(p.y>=300)
        for(int col=std::max(0,int(p.x)-r);col<=std::min(W-1,int(p.x)+r);++col)
            if(m.ground[col]<surface[col]&&m.ground[col]<=int(p.y)+r)return false;
    return true;
}

void Corrector::confirm(const Match& m,Aim aim,const Event& event){
    if(event.kind==Hit::Invalid||event.kind==Hit::Moved||event.kind==Hit::Repaired)return;
    Entry entry{aim,m.upperWind,m.wind,m.units,m.ground,Hit::Invalid,0,-1,{}};
    if(aim.move)entry.pieces[m.active].x=moveTarget(m);
    entry.observe(event);
    if(event.kind==Hit::Launched)suspended=std::move(entry);
    else previous.push_back(std::move(entry));
}

void Corrector::land(const Event& event){
    if(!suspended||event.kind==Hit::Invalid)return;
    suspended->observe(event);
    previous.push_back(std::move(*suspended));
    suspended.reset();
}

const Corrector::Entry* Corrector::recent(const Match& m,Shot shot) const{
    for(auto i=previous.rbegin();i!=previous.rend();++i)
        if(i->aim.shot==shot&&i->upper==m.upperWind&&i->lower==m.wind)return &*i;
    return nullptr;
}

namespace {
struct Candidate {
    Decision decision;
    bool certain=false;
};
using Rank=std::array<int,8>;
int cost(Aim a){
    return int(a.gap>=0||a.move||a.shot==Shot::Delayed||a.shot==Shot::High||a.shot==Shot::Shell);
}

// Tattica reads the announced mark and past hits. Never query the landing
// or simulate the result of a candidate in this branch.
Rank tactical(const Match& m,const Candidate& c){
    const int side=m.active,other=1-side;
    const auto& self=m.units[side];
    const auto& rival=m.units[other];
    const auto& mark=m.pending[other];
    const auto [aim,intent]=c.decision;
    const bool direct=aim.gap<0&&!(aim.move&&self.piece==Piece::Napoleon)&&aim.shot!=Shot::Delayed;
    const int damage=direct&&c.certain?stats(aim.shot).damage-int(rival.cover):0;
    const bool urgent=mark.due&&mark.marked==side;
    const bool correction=intent==Intent::More||intent==Intent::Less||intent==Intent::ChangeArc;
    const bool opening=self.piece==Piece::Hwangja&&intent==Intent::Ready&&m.upperWind*(side?-1:1)>=0;
    const int plan=correction?6:opening?5:intent==Intent::Opening?4:intent==Intent::HighArc?3:
                   intent==Intent::Ready?2:1;
    return {int(damage>=rival.hp),damage,int(urgent&&aim.move),int(direct),plan,-cost(aim),0,0};
}

// Arcade may preview the current command and the one already announced
// descent. Do not query another player's choices or next turn's weather.
Rank assisted(const Match& m,Candidate& c){
    const int side=m.active,other=1-side;
    auto& [aim,intent]=c.decision;
    auto result=m;
    const auto event=play(result,aim);
    assert(event.kind!=Hit::Invalid);
    const auto& self=result.units[side];
    const auto& rival=result.units[other];
    const bool win=result.winner==side;
    const int closing=win?(result.falling.kind==Hit::Invalid?3:2):result.winner==other?-2:0;
    int margin=self.hp-rival.hp,cut=0;
    if(event.kind==Hit::Ground&&event.contact.x>=CrestLeft&&event.contact.x<=CrestRight){
        for(int x=0;x<W&&cut<500;++x)cut+=std::max(0,result.ground[x]-m.ground[x]);
        cut=std::min(500,cut);
    }
    if(event.kind==Hit::Launched&&result.winner<0){
        if(self.hp<=2)margin-=2;
        else{
            const auto estimate=predictFall(result,side,false);
            const bool fixed=!m.options.movement||rival.moved||rival.piece==Piece::Trebuchet||
                             rival.piece==Piece::Hwangja||rival.piece==Piece::Ballista;
            const int points=rival.hp+int(rival.cover);
            const bool fewer=1+(std::max(0,points-3)+1)/2<(points+1)/2;
            if(estimate.target==other&&fixed&&fewer){
                margin+=estimate.damage;
                intent=Intent::Delay;
            }
        }
    }
    if(win&&event.target==other&&!c.certain)intent=Intent::Finish;
    return {closing,margin,self.hp,int(self.cover),int(cut>0),-cost(aim),int(c.certain),cut};
}
}

Decision Corrector::choose(const Match& m,bool arcade) const{
    using enum Shot;
    const int side=m.active,other=1-side;
    const auto& self=m.units[side];
    const bool close=std::abs(self.x-m.units[other].x)<620;
    bool gap=false;
    for(int x=CrestLeft;x<=CrestRight;++x)gap|=m.ground[x]>m.crest[x-CrestLeft]+3;

    // Freeze the shortlist before comparing results. Three distinct settings
    // per ammunition, also allowing the Paladin to use the same shot on the move.
    std::vector<Candidate> offers;
    for(Shot shot:{Stone,Ball,Shell,Low,High,Boulder,Delayed}){
        if(!available(m,shot,false))continue;
        const Entry* last=recent(m,shot);
        const auto first=last?last->aim:self.aim;
        std::array<std::pair<int,int>,3> seen{};
        int used=0;
        auto add=[&](int angle,int power,Intent intent,bool certain=false){
            power=std::clamp(power,1,100);
            if(used==3)return;
            for(int j=0;j<used;++j)if(seen[j]==std::pair{angle,power})return;
            seen[used++]={angle,power};
            Aim a{angle,power,shot};
            offers.push_back({{a,intent},certain});
            if(self.piece==Piece::Paladin&&available(m,shot,true)){
                a.move=true;
                offers.push_back({{a,Intent::Advance}});
            }
        };
        bool proven=last&&last->repeats(m);
        add(first.angle,first.power,proven?Intent::Repeat:last?Intent::Retry:Intent::Ready,proven);
        bool ridge=last&&last->kind==Hit::Ground&&last->x>=CrestLeft&&last->x<=CrestRight;
        if(last&&!ridge&&last->target!=other){
            const bool shortShot=(last->x-m.units[other].x)*(side?-1:1)<0;
            add(first.angle,first.power+(shortShot?5:-5),shortShot?Intent::More:Intent::Less);
        }
        auto high=[&](int a,int p){add(a,p,ridge?Intent::ChangeArc:Intent::HighArc);};
        auto low=[&](int a,int p){add(a,p,gap?Intent::Opening:Intent::LowArc);};
        switch(self.piece){
        case Piece::Trebuchet:high(67,close?95:100);low(gap?5:18,100);high(63,100);break;
        case Piece::Hwangja:high(65,close?70:75);low(23,close?74:79);high(70,95);break;
        case Piece::Ballista:high(71,100);low(30,85);break;
        case Piece::Paladin:high(75,97);high(75,87);break;
        case Piece::Napoleon:high(65,75);low(22,88);break;
        }
    }
    if(self.piece==Piece::Napoleon&&canMove(m)){
        auto a=self.aim;a.move=true;
        offers.push_back({{a,Intent::Shelter}});
    }
    for(int id:choices(m)){
        auto a=self.aim;a.gap=id;
        offers.push_back({{a,Intent::Repair}});
    }
    assert(!offers.empty());
    Rank best{-1000};
    Decision choice{};
    for(auto offer:offers){
        auto score=arcade?assisted(m,offer):tactical(m,offer);
        if(score>best){best=score;choice=offer.decision;}
    }
    if(m.pending[other].due&&choice.intent==Intent::Finish)choice.intent=Intent::BeforeFall;
    return choice;
}
}

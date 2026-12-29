// SPDX-License-Identifier: GPL-3.0-only
#include "game.hpp"
#include "fragments.hpp"
#include <algorithm>
#include <cmath>

namespace sea {
using namespace duel;
namespace {
constexpr double tau=6.283185307179586;
double ease(double t){t=std::clamp(t,0.,1.);return t*t*(3.-2.*t);}
int mix(int from,int to,double t){return int(std::round(from+(to-from)*t));}
void target(Frame& f,int x,int y,Index color){
    for(int dir:{-1,1}){
        f.rect(x+dir*6-4,y-1,9,3,Black);f.rect(x-1,y+dir*6-4,3,9,Black);
        f.line(x+dir*3,y,x+dir*9,y,color);f.line(x,y+dir*3,x,y+dir*9,color);
    }
    f.put(x,y,White);
}
Point sample(const Event& e,double t) {
    double p=std::clamp(t,0.,1.)*(e.path.size()-1);
    auto i=size_t(p);
    auto a=e.path[i],b=e.path[std::min(e.path.size()-1,i+1)];
    return {a.x+(b.x-a.x)*(p-i),a.y+(b.y-a.y)*(p-i)};
}
}

void Game::drawEffect(Frame& f,double t) const {
    if(t<0||prediction.kind==Hit::Launched||prediction.path.empty()||prediction.kind==Hit::LeftField) return;
    Point c=prediction.marker();
    const double radius=std::clamp(1.05*prediction.radius,24.,99.);
    const int column=std::clamp(int(c.x),0,W-1);
    const double drop=std::max(0,next.ground[column]-state.ground[column])*ease(t/.275);
    auto x=[&](double dx){return view.screenX(c.x+dx*radius);};
    auto y=[&](double dy){return view.screenY(c.y+drop*.52+dy*radius);};
    auto size=[&](double scale){return std::max(1,int(std::round(radius*view.z*scale)));};
    const bool burst=!stoneShot()&&aim.shot!=Shot::Stone&&aim.shot!=Shot::Ball;
    // Layer each cloud from shadow to rim light. Flight and impact run on the game clock.
    const auto& stone=state.pending[state.active];
    const Current flow=descending?Current{stone.upperWind,stone.wind}:Current{state.upperWind,state.wind};
    const double drift=options.twoWinds?flow.at(c.y):state.wind;
    for(int i=0;i<39;++i){
        double age=t-.009*(i%15);
        if(age<0||age>.69) continue;
        double a=i*2.39;
        double s=(.045+.19*std::sin(age*4.55))*(1-age*.65);
        int px=x(.33*std::cos(a)*(.65+age)+drift*.025*age+.25*age);
        int py=y(-.09-(1.99+.08*(i%9))*age+.23*std::sin(a));
        int r=size(s*(.55+(i%6)*.10));
        f.disc(px,py,r,Soot);f.disc(px,py-r/4,r*4/5,i%3?Smoke:Bronze);
        f.disc(px-r/6,py-r/2,r/2,i%3?Ash:Copper);
        if(i%3==0)f.disc(px-r/4,py-r/2,r/3,Pearl);
    }
    if(fragments::applies(options.strata,prediction))
        fragments::draw(f,view,prediction,next.ground,t);
    else for(int i=0;i<83;++i){
        double age=t-.008*(i%5);
        if(age<0) continue;
        double a=.2+(i*19%41)/41.*2.72;
        double v=1.6+(i*37%47)*.139;
        double dx=std::cos(a)*v*age,dy=-std::sin(a)*v*age+7.5*age*age;
        if(dy>.1)continue;
        int px=x(dx),py=y(dy);
        if(i%3==0) {
            int r=size(.026+.009*(i%4));
            f.disc(px,py,r,Umber);
            f.rect(px-r+1,py-r,r+1,r,i%2?Oak:Smoke);
            f.rect(px-r+1,py-r,r,1,i%2?Copper:Pearl);
        } else {
            f.line(x(dx*.91),y(dy*.93),px,py,burst?Orange:Copper);
            f.put(px,py,burst?Flash:Bronze);
        }
    }
    if(t<.37){
        const double s=std::sin((t+.04)*7.65);
        // Paint the ejecta as tapering rays. Heat retreats from the rock as the dust rises.
        for(int i=0;i<27;++i) {
            double a=tau*(.02+.47*(i*17%27)/27.);
            double length=(.27+.079*(i%9))*s;
            f.line(x(0),y(.09),x(std::cos(a)*length),y(-std::sin(a)*length),burst?Gold:Oak);
        }
        for(int i=0;i<52;++i) {
            double a=i*2.39;
            int px=x(std::cos(a)*s*(.18+.064*(i%6)));
            int py=y(.05+std::sin(a)*s*(.12+.051*(i%5)));
            int r=size(s*(.075+.031*(i%4)));
            f.disc(px,py,r,burst?Rust:Umber);
            f.disc(px-r/6,py-1,r*3/4,burst?Orange:Oak);
            f.disc(px-r/5,py-2,r*2/5,burst?Sun:Copper);
        }
        for(int i=0;i<28;++i) {
            double a=i*2.39;
            double spread=.17+.023*(i%5);
            int px=x(std::cos(a)*s*spread);
            int py=y(.05+std::sin(a)*s*spread);
            int r=size(s*(.08+.018*(i%7)));
            f.disc(px,py,r,burst?Sun:Copper);
            f.disc(px,py,r*3/4,burst?Flash:Amber);
        }
        for(int i=0;i<12;++i){
            double a=i*2.39;
            f.disc(x(std::cos(a)*s*.1),y(.08+std::sin(a)*s*.12),size(s*(.07+.035*(i%4))),burst?Glow:Cream);
        }
    }
}

void Game::drawField(Frame& f) const {
    bool shot=phase==Phase::Action;
    bool before=phase==Phase::Aim;
    bool after=landed();
    double since=elapsed-impact();
    const auto& shown=after?next:state;
    Profile surface;
    const bool digging=shot&&after&&prediction.kind==Hit::Ground&&since<.28;
    if(shot&&repairing()) {
        double k=ease(elapsed/.46);
        for(int i=0;i<W;++i)surface[i]=mix(state.ground[i],next.ground[i],k);
        art.land(f,view,surface,initial,coast,&state);
    }else if(digging) {
        double k=ease(since/.275);
        for(int i=0;i<W;++i)surface[i]=mix(state.ground[i],next.ground[i],k);
        art.land(f,view,surface,initial,coast,&state);
    } else art.land(f,view,shown.ground,initial,coast,&state);
    if(before&&repairing()&&hud)drawCut(f);
    if(after&&outline&&hud) {
        for(int x=0;x<W;++x) if(state.ground[x]!=next.ground[x]&&(x%8<5)) {
            int y=view.screenY(state.ground[x]);
            int l=view.screenX(x),r=view.screenX(x+1);
            f.rect(l,y-1,r-l,3,Black);f.rect(l,y,r-l,1,Cream);
        }
    }
    double launch=elapsed-launchTime();
    for(int i=0;i<2;++i){
        Unit u=shown.units[i];
        double kick=0;
        bool active=i==state.active;
        if(shot&&aim.move&&active&&!after) {
            u.x=mix(u.x,next.units[i].x,ease(elapsed/moveTime()));
            settle(u,i,state.ground);
        }
        if(digging)settle(u,i,surface);
        if(shot&&!stoneShot()&&active&&!movedOnly()&&launch>=0&&launch<.21)
            kick=std::sin(launch/.21*3.14159265)*6.;
        if(shot&&after&&prediction.target==i)
            u.x+=int(4*std::sin(since*78)*std::max(0.,1.-since*3.));
        if(u.hp>0&&u.piece==Piece::Trebuchet)art.machine(f,view,u,i,animation::poseAt(winch[i]));
        else if(u.hp>0) art.armed(f,view,u,i,active?aim.angle:u.aim.angle,kick,
                shot&&active&&!repairing()&&!descending&&launch>=0?int(launch*1000.+1e-7):0);
        else {
            int x=view.screenX(u.x),y=view.screenY(u.y);
            int r=int(25*view.z);
            f.rect(x-r,y-4,r*2,4,Black);
            for(int j=0;j<7;++j) f.disc(x-r+2*r*j/6,y-3,std::max(1,r/5),Soot);
        }
        if(before&&active&&hud) {
            int x=view.screenX(u.x),y=view.screenY(u.y-(u.piece==Piece::Trebuchet?226:u.piece==Piece::Paladin?137:110));
            if(u.piece==Piece::Hwangja){
                const auto tip=muzzle(u,i,aim.angle);
                y=view.screenY(std::min(u.y-92.,tip.y-16.))-8;
            }
            for(int row=0;row<8;++row)f.rect(x-8+row,y+row,17-2*row,1,Black);
            for(int row=0;row<6;++row)f.rect(x-6+row,y+1+row,13-2*row,1,i==0?Teal:Orange);
            if(aim.move) {
                int tx=view.screenX(next.units[i].x),ty=view.screenY(next.units[i].y)+10;
                f.line(x,ty,tx,ty,Flash);
                target(f,tx,ty,Flash);
            }
        }
    }
    if(incoming())art.rock(f,view,state.pending[1-state.active].top);
    if(after&&prediction.kind==Hit::Launched)art.rock(f,view,prediction.path.back());
    if(prediction.path.empty()) return;
    const auto& line=before&&!lineOfFire.path.empty()?lineOfFire:prediction;
    auto xy=[&](double t) {
        Point p=sample(line,t);
        return std::pair(view.screenX(p.x),view.screenY(p.y));
    };
    auto marker=[&] {
        auto p=line.marker();
        return std::pair(view.screenX(p.x),view.screenY(p.y));
    };
    if(shot&&launch>=0) {
        auto [x,y]=xy(0);
        if(launch<.26&&!stoneShot()&&aim.shot!=Shot::Stone) {
            int r=std::max(2,int(14.*view.z*(1.-launch/.26)));
            f.disc(x,y,r,Orange);f.disc(x,y,r*3/4,Glow);
            for(int j=0;j<4;++j) f.disc(x+(j-2)*r/3,y-int(120*launch)*j/4,r/2,j%2?Silver:Smoke);
        }
        if(!after) {
            double t=launch/std::max(.001,prediction.seconds);
            auto [px,py]=xy(t);
            // Rim the filament at display resolution, even at the overview scale.
            // Draw the whole rim first so that bends never overwrite a lit pixel.
            for(bool rim:{true,false}) for(int n=0;n<13;++n) {
                auto [a,b]=xy(t-.004*n);
                auto [c,d]=xy(t-.004*(n+1));
                if(rim) {
                    f.line(a-1,b,c-1,d,Midnight);f.line(a+1,b,c+1,d,Midnight);
                    f.line(a,b-1,c,d-1,Midnight);f.line(a,b+1,c,d+1,Midnight);
                } else f.line(a,b,c,d,n<3?Ivory:n<8?Gold:Pearl);
            }
            if(stoneShot()){art.rock(f,view,sample(prediction,t));return;}
            int r=std::max(2,int(projectileRadius*view.z));
            f.disc(px,py,r+1,Ivory);f.disc(px,py,r,Black);f.disc(px-1,py-1,r/2,Orange);
        } else drawEffect(f,since);
    }
    if(before&&hud) {
        double arc=0.;
        auto [px,py]=xy(0);
        int dots=0;
        for(const auto& p:line.path){
            int x=view.screenX(p.x),y=view.screenY(p.y);
            arc+=std::hypot(x-px,y-py);px=x;py=y;
            if(arc<13.)continue;
            arc=0; ++dots;
            if(!assisted&&dots>4)break;
            f.disc(x,y,2,Black);f.disc(x,y,1,dots%2?Cream:White);
        }
        if(assisted) {
            auto [x,y]=marker();target(f,x,y,Glow);
        }
    }
    if(phase==Phase::Review&&hud) {
        auto [x,y]=marker();
        target(f,x,y,Glow);
    }
}
}

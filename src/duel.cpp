// SPDX-License-Identifier: GPL-3.0-only
#include "duel.hpp"
#include "strata.hpp"
#include <utility>
#include "contact.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

namespace duel {
namespace {

// All motion, including the preview, takes place in the same game pixels.
// These values describe a small arcade landscape, not physical equipment.
struct Flight {
    double speed, drag; // speed per power notch, damping
    int radius, damage;
};
constexpr Flight flight(Shot shot) {
    switch (shot) {
    case Shot::Boulder: case Shot::Delayed: return {7.7,.14,32,2};
    case Shot::Stone: return {7.7, .14, 29, 2};
    case Shot::Ball:  return {8.6, .05, 24, 2};
    case Shot::Shell: return {8.4, .11, 112, 1};
    case Shot::Low:   return {8.2, .08, 26, 1};
    case Shot::High:  return {9.0, .04, 35, 2};
    }
    return {};
}

constexpr Aim opening(Piece piece) {
    switch (piece) {
    case Piece::Hwangja: return {65,75,Shot::Ball};
    case Piece::Trebuchet: return {40,87,Shot::Boulder};
    case Piece::Ballista: return {18, 83, Shot::Stone};
    case Piece::Napoleon: return {15, 75, Shot::Shell};
    case Piece::Paladin:  return {9, 92, Shot::Low};
    }
    return {};
}

constexpr int windAt(const Settings& options, int turn) {
    constexpr std::array gusts{0, 0, 7, -4, 6, 2, -8, 3, 0, 5, -6, -2};
    if(options.twoWinds){
        const int magnitude=(5*std::clamp(options.layerStrength,1,3)+1)/2;
        const bool right=options.reverseWinds!=bool(((turn-1)/2)%2);
        return right?magnitude:-magnitude;
    }
    int amount = 0;
    switch (options.wind) {
    case Wind::Calm:  return 0;
    case Wind::Left:  amount = -5; break;
    case Wind::Right: amount = 5; break;
    case Wind::Gusts: amount = gusts[(turn-1) % gusts.size()]; break;
    }
    const int magnitude = (std::abs(amount)*std::clamp(options.strength,1,3)+1)/2;
    return amount < 0 ? -magnitude : magnitude;
}

void setWind(Match& m) {
    m.wind=windAt(m.options,m.turn);
    m.upperWind=m.options.twoWinds?-m.wind:m.wind;
}

constexpr int direction(int side) { return side ? -1 : 1; }
constexpr double rad(int degrees) { return degrees * std::numbers::pi / 180.; }

// Hermite segments with flat tangents keep the crests distinct and join the
// original slopes outside the firing platforms. Short-scale rock detail comes
// from the original terrain and is independent of the selected deployment.
void reshape(Profile& ground, const Profile& base, Field field) {
    if (field == Field::Ridge) return;
    if (field == Field::Pass || field == Field::Summit) {
        int lift = field == Field::Pass ? -54 : 86;
        for (int x = W/2 - 150; x <= W/2 + 150; ++x) {
            double d = (x - W/2) / 150.;
            double k = 1.-d*d;
            ground[x] = std::clamp(base[x] - int(std::round(lift*k*k)), 0, H);
        }
        return;
    }

    struct Landmark { int x, rise; };
    using Contour = std::array<Landmark,5>;
    constexpr Contour twins{{{796,0}, {892,129}, {960,21}, {1027,111}, {1124,0}}};
    constexpr Contour saddle{{{796,0}, {886,152}, {991,7}, {1053,39}, {1124,0}}};
    const auto& contour = field == Field::Twin ? twins : saddle;
    const int left = contour.front().x, right = contour.back().x;
    for (std::size_t i=1; i<contour.size(); ++i) {
        auto a = contour[i-1], b = contour[i];
        for (int x=a.x; x<b.x; ++x) {
            const double t = double(x-a.x)/(b.x-a.x);
            const double bed = std::lerp(base[left],base[right],double(x-left)/(right-left));
            const double rise = std::lerp(a.rise,b.rise,t*t*(3.-2.*t));
            const int grain = std::clamp(base[x]-(base[x-6]+base[x+6])/2,-4,4);
            const int edge = std::min(x-left,right-x);
            ground[x] = std::clamp(int(std::round(bed-rise))+std::clamp(grain,-edge,edge),0,H);
        }
    }
}

// Lower outlines in the native sprite grid. Positive x faces the enemy.
// The trail and curved wheel can support a gun on opposite sides of a hole.
constexpr Point frame[]={{-35,0},{52,0}};
constexpr Point carriage[]={{-70,-1},{-65,0},{-46,0},{-36,-5},{-10,-20},
    {-6,-13},{-3,-9},{0,-6},{6,-2},{13,0},{22,0},{28,-2},{34,-5},
    {39,-10},{43,-16},{45,-24}};
constexpr Point runners[]={{-65,-6},{-59,0},{-35,0},{-35,-1},{23,-1},{23,0},{47,0},{55,-6}};
constexpr Point sled[]={{-89,0},{74,0}};
constexpr Point tracks[]={{-105,-15},{-89,0},{37,0},{55,-14}};
constexpr int limit=45;
struct Footprint {
    int first=110,last=-110;
    std::array<int,220> bottom{};
    template<std::size_t N>
    void trace(const Point (&line)[N],int pitch) {
        const double cs=std::cos(rad(pitch)),sn=std::sin(rad(pitch));
        bottom.fill(-H);
        for(std::size_t i=1;i<N;++i) {
            const Point a=line[i-1],b=line[i];
            const int count=int(4*std::hypot(b.x-a.x,b.y-a.y))+1;
            for(int j=0;j<=count;++j) {
                double x=std::lerp(a.x,b.x,double(j)/count);
                double y=std::lerp(a.y,b.y,double(j)/count);
                const int col=int(std::floor(x*cs-y*sn));
                first=std::min(first,col);last=std::max(last,col);
                int& z=bottom[col+110];
                z=std::max(z,int(std::round(x*sn+y*cs)));
            }
        }
    }
};
const Footprint& sole(Piece piece,int pitch) {
    static const auto shapes=[] {
        std::array<std::array<Footprint,2*limit+1>,5> table{};
        for(int p=-limit;p<=limit;++p) {
            table[0][p+limit].trace(frame,p);
            table[1][p+limit].trace(carriage,p);
            table[2][p+limit].trace(tracks,p);
            table[3][p+limit].trace(sled,p);
            table[4][p+limit].trace(runners,p);
        }
        return table;
    }();
    return shapes[int(piece)][pitch+limit];
}

void excavate(Match& m, Point p, int radius) {
    int center = int(p.x),first=W,last=-1;
    const bool track=m.units[0].piece==Piece::Hwangja||m.units[1].piece==Piece::Hwangja;
    bool mixed=false;
    for (int x = std::max(0,center-radius); x <= std::min(W-1,center+radius); ++x) {
        double arc = std::sqrt(radius*radius - (x-center)*(x-center));
        int bottom = std::min(H-1, int(p.y + .68*arc));
        bottom=excavatedRow(m,x,bottom);
        if(bottom<=m.ground[x])continue;
        if(track) {
            first=std::min(first,x);last=x;
            if(x>=CrestLeft&&x<=CrestRight&&m.ground[x]!=m.crest[x-CrestLeft])mixed=true;
        }
        m.ground[x]=bottom;
    }
    if(last>=CrestLeft&&first<=CrestRight){
        // Keep exact, independent cuts. A later overlapping excavation
        // invalidates both records, even if only one column changed.
        for(auto& hole:m.cuts)if(!hole.closed&&hole.left<=last&&
                first<hole.left+int(hole.depth.size()))hole.mixed=mixed=true;
        if(first>=CrestLeft&&last<=CrestRight)
            m.cuts.push_back({first,{m.ground.begin()+first,m.ground.begin()+last+1},
                {m.crest.begin()+(first-CrestLeft),m.crest.begin()+(last-CrestLeft+1)},mixed});
    }
    for (int side : {0,1}) settle(m.units[side], side, m.ground);
}

struct Contacts {
    bool large,cleared,departing;
    Point previous;
    int highest;
    contact::Shape units[2];
    Contacts(const Match& m,int angle,bool big,bool falling):
        large(big),cleared(falling),departing(!falling),
        previous(muzzle(m.units[m.active],m.active,angle)),highest(*std::min_element(m.ground.begin(),m.ground.end())),
        units{{m.units[0],0,m.active==0?angle:m.units[0].aim.angle,big},
              {m.units[1],1,m.active==1?angle:m.units[1].aim.angle,big}}{}
    bool soil(const Profile& g,Point p,Point& hit) const {
        // Preserve the centre-based ground contact of the original projectiles.
        // The large, opaque stone has a separate, authored outline.
        if(!large){
            hit=p;
            return p.y>=g[int(p.x)];
        }
        constexpr int r=10;
        const int x=int(p.x),y=int(p.y);
        if(y+r<highest)return false;
        int deepest=-1;
        for(int i=std::max(-r,-x);i<=std::min(r,W-1-x);i++){
            int depth=y+masks::stone[i+10]-g[x+i];
            if(depth>deepest) {
                hit={double(x+i),double(g[x+i])};
                deepest=depth;
            }
        }
        return deepest>=0;
    }
};
bool collide(Match& m, Event& e, Point p, Flight f,const Pending* falling,Contacts& masks) {
    if (p.x < 0 || p.x >= W || p.y < 0 || p.y >= H) {
        e.kind = Hit::LeftField;
        return true;
    }
    if (masks.soil(m.ground,p,e.contact)) {
        e.kind = Hit::Ground;
        e.layer=layer(m,int(e.contact.x),int(e.contact.y));
        e.radius = f.radius;
        excavate(m,e.contact,f.radius);
        return true;
    }
    for (int side : {0, 1}) {
        auto& target = m.units[side];
        Point pixel;
        bool hit=masks.units[side].touch(p,pixel);
        // A subpixel gap inside a rasterised muzzle is not a departure.
        // Re-entry after the apex or wind reversal is a genuine self-hit.
        // A suspended stone resumes already detached from its launcher.
        if(side==m.active){
            masks.departing=masks.departing&&p.y<=masks.previous.y&&
                            (p.x-masks.previous.x)*direction(side)>=0;
            masks.previous=p;
            if(masks.departing||!masks.cleared){
                masks.cleared=!hit;
                continue;
            }
        }
        if(!hit)continue;
        e.contact=pixel;
        e.kind = Hit::Unit;
        e.target = side;
        const bool marked=falling && falling->marked==side && target.x==falling->platform;
        e.damage = std::min(target.hp, f.damage + int(marked) - int(target.cover));
        target.hp -= e.damage;
        target.cover = false;
        e.radius = 36;
        return true;
    }
    return false;
}

// Save the highest unblocked simulation sample, including horizontal releases.
// Resume from its exact state. Ignore the launcher's later pose and the new wind.
Event travel(Match& m,Shot shot,Current flow,Point p,double vx,double vy,
             int angle,Pending* forecast=nullptr,const Pending* falling=nullptr) {
    constexpr double dt=1./120;
    constexpr double fall=540.;
    const Flight f=flight(shot);
    Contacts masks(m,angle,shot==Shot::Boulder||shot==Shot::Delayed,falling!=nullptr);
    Event e;
    e.path.reserve(256);
    e.path.push_back(p);
    if (forecast) {
        forecast->top=p; forecast->vx=vx; forecast->vy=vy;
        forecast->sample=0; forecast->wind=flow.lower; forecast->upperWind=flow.upper;
    }
    if (collide(m, e, p, f,falling,masks)) return e;
    // Keep samples uniformly spaced for the animator. Probe the intervening
    // segment at sub-pixel intervals so narrow ridges cannot be skipped.
    for (;;) {
        const double ax = 18. * flow.at(p.y) - f.drag*vx;
        const double ay = fall - f.drag*vy;
        const double dx = dt*(vx + ax*.5*dt);
        const double dy = dt*(vy + ay*.5*dt);
        const int probes = 1 + int(2*std::max(std::abs(dx), std::abs(dy)));
        for (int i = 1; i <= probes; ++i) {
            double t = double(i) / probes;
            Point q{p.x + t*dx, p.y + t*dy};
            if (collide(m, e, q, f,falling,masks)) {
                e.path.push_back(q);
                e.seconds += dt*t;
                return e;
            }
        }
        p.x += dx;
        p.y += dy;
        vx += ax*dt;
        vy += ay*dt;
        if(forecast && p.y<forecast->top.y) {
            forecast->top=p; forecast->vx=vx; forecast->vy=vy;
            forecast->sample=e.path.size();
        }
        e.path.push_back(p);
        e.seconds += dt;
    }
}

Event shoot(Match& m,Aim aim) {
    Point origin=muzzle(m.units[m.active],m.active,aim.angle);
    const double speed=aim.power*flight(aim.shot).speed;
    const double vx=direction(m.active)*speed*std::cos(rad(aim.angle));
    const double vy=-speed*std::sin(rad(aim.angle));
    const Current flow{m.options.twoWinds?m.upperWind:m.wind,m.wind};
    if(aim.shot!=Shot::Delayed) return travel(m,aim.shot,flow,origin,vx,vy,aim.angle);

    // Prediction affects a copy only, so neither the terrain nor cover changes.
    Match preview=m;
    Pending mark;
    Event e=travel(preview,aim.shot,flow,origin,vx,vy,aim.angle,&mark);
    m.units[m.active].charge=false;
    if(e.kind==Hit::LeftField) return e;
    mark.due=m.turn+2;
    mark.contact=e.marker();
    if(e.target==1-m.active) {
        mark.marked=e.target;
        mark.platform=m.units[e.target].x;
    }
    m.pending[m.active]=mark;
    e.path.resize(mark.sample+1);
    e.seconds=double(mark.sample)/120.;
    e.kind=Hit::Launched; e.target=-1; e.damage=0; e.radius=0;
    return e;
}

Event fall(Match& m,Pending mark) {
    return travel(m,Shot::Delayed,{mark.upperWind,mark.wind},mark.top,mark.vx,mark.vy,0,nullptr,&mark);
}

bool finish(Match& m,bool checkLimit) {
    const int left=m.units[0].hp,right=m.units[1].hp;
    if(left&&right&&(!checkLimit||m.turn<12)) return false;
    m.winner=left==right?2:left>right?0:1;
    m.pending={};
    return true;
}

void endTurn(Match& m) {
    m.falling={};
    if(finish(m,true)) return;
    m.active^=1;
    ++m.turn;
    setWind(m);
    if(m.pending[m.active].due==m.turn) {
        const auto mark=m.pending[m.active];
        m.pending[m.active]={};
        m.falling=fall(m,mark);
        finish(m,false);
    }
}

} // namespace

void settle(Unit& u,int side,const Profile& ground) {
    // Maximise the supported drop at fixed horizontal deployment. Keep the
    // most stable contact, then the smallest inclination, when heights tie.
    const int origin=u.x-side, sign=direction(side);
    u.pitch=0;
    u.y=-H;
    bool balanced=false;
    auto trySlope=[&](int angle) {
        const auto& s=sole(u.piece,angle);
        int y=H,lo=s.last,hi=s.first;
        for(int i=s.first;i<=s.last;++i) {
            const int x=std::clamp(origin+sign*i,0,W-1);
            const int contact=ground[x]-s.bottom[110+i];
            if(contact<y){ y=contact;lo=hi=i; }
            else if(contact==y)hi=i;
            if(y<u.y || (y==u.y && balanced))return false;
        }
        const bool spans=lo<0 && hi>=0;
        if(y>u.y || spans) {
            u.y=y;u.pitch=angle;balanced=spans;
        }
        return spans;
    };
    if(trySlope(0))return;
    for(int p=1;p<=limit;++p) {
        trySlope(p);
        trySlope(-p);
    }
}

bool supported(const Unit& u,int side,const Profile& ground) {
    if(std::abs(u.pitch)>limit)return false;
    const auto& s=sole(u.piece,u.pitch);
    bool touches=false;
    for(int i=s.first;i<=s.last;++i) {
        const int x=u.x-side+direction(side)*i;
        if(x<0||x>=W)return false;
        int gap=ground[x]-u.y-s.bottom[110+i];
        if(gap<0)return false;
        if(gap==0)touches=true;
    }
    return touches;
}

ShotStats stats(Shot shot) {
    const Flight f=flight(shot);
    return {f.radius,f.damage};
}

Match start(const Settings& options, const Profile& base) {
    Match m;
    m.options = options;
    m.ground = base;
    setWind(m);
    reshape(m.ground,base,options.field);
    std::copy(m.ground.begin()+CrestLeft,m.ground.begin()+CrestRight+1,m.crest.begin());
    for(int x=CrestLeft;x<=CrestRight;++x){
        const int cover=coverDepth(options.strata,x,options.terrainSeed);
        m.rock[x-CrestLeft]=cover<0?H:m.ground[x]+cover;
    }
    for (int side : {0, 1}) {
        Unit& u = m.units[side];
        u.piece = options.pieces[side];
        const auto forward = side ? Deployment::RightForward : Deployment::LeftForward;
        const bool closer = options.deployment == Deployment::Close || options.deployment == forward;
        u.x = (side ? 1280 : 620) + direction(side)*(closer ? 34 : 0);
        u.aim = opening(u.piece);
        u.cover = u.piece == Piece::Ballista;
        u.shell = u.piece == Piece::Napoleon;
        settle(u,side,m.ground);
    }
    return m;
}

bool canMove(const Match& m) {
    const Unit& u = m.units[m.active];
    return m.winner < 0 && m.options.movement && !u.moved && u.piece != Piece::Ballista && u.piece!=Piece::Trebuchet && u.piece!=Piece::Hwangja;
}

int moveTarget(const Match& m) {
    return m.units[m.active].x + direction(m.active)*60;
}

bool available(const Match& m, Shot shot, bool move) {
    if (m.winner >= 0 || (move && !canMove(m))) return false;
    const auto& u = m.units[m.active];
    switch (u.piece) {
    case Piece::Trebuchet: return shot==Shot::Boulder ||
        (shot==Shot::Delayed && u.charge && m.turn<=10);
    case Piece::Hwangja:  return shot==Shot::Ball;
    case Piece::Ballista: return shot == Shot::Stone;
    case Piece::Napoleon: return !move && (shot == Shot::Ball || (shot == Shot::Shell && u.shell));
    case Piece::Paladin:  return shot == Shot::Low || (shot == Shot::High && !move && u.highReady);
    }
    return false;
}

Point pivot(const Unit& u,int side) {
    const Barrel b=barrel(u.piece);
    const double cs=std::cos(rad(u.pitch)),sn=std::sin(rad(u.pitch));
    return {u.x+direction(side)*(cs*b.pivotX-sn*b.pivotY),
            u.y+sn*b.pivotX+cs*b.pivotY};
}

Point muzzle(const Unit& u, int side, int angle) {
    const auto p=pivot(u,side);
    if(u.piece==Piece::Trebuchet) {
        // F14 at 880 ms, (-60,-125) relative to its pivot.
        const double cs=std::cos(rad(u.pitch)),sn=std::sin(rad(u.pitch));
        return {p.x+direction(side)*(-60*cs+125*sn),p.y-60*sn-125*cs};
    }
    const double length=barrel(u.piece).length;
    return {p.x + direction(side)*length*std::cos(rad(angle)),
            p.y - length*std::sin(rad(angle))};
}

Event predictFall(const Match& state,int owner,bool move,int replyAngle) {
    if(owner<0||owner>1||!state.pending[owner].due || (move && !canMove(state))) return {};
    auto copy=state;
    if(replyAngle>=0&&replyAngle<=85)copy.units[copy.active].aim.angle=replyAngle;
    if(move) {
        auto& u=copy.units[copy.active];
        u.x=moveTarget(copy); u.cover=u.moved=true;
        settle(u,copy.active,copy.ground);
    }
    copy.active=owner;
    return fall(copy,copy.pending[owner]);
}

Reply predictReply(const Match& state,int owner,Aim aim) {
    Reply forecast;
    if(owner!=1-state.active||state.pending[owner].due!=state.turn+1)return forecast;
    Match result=state, before;
    forecast.response=play(result,aim,&before);
    if(forecast.response.kind==Hit::Invalid)return forecast;
    forecast.impact=std::move(result.falling);
    forecast.cancelled=forecast.impact.kind==Hit::Invalid;
    forecast.covered=before.units[state.active].cover;
    forecast.spent=(state.units[state.active].cover||aim.move)&&!forecast.covered;
    return forecast;
}

Repair repairStatus(const Match& m,int id){
    const auto& u=m.units[m.active];
    if(m.winner>=0||u.piece!=Piece::Hwangja)return Repair::Forbidden;
    if(m.turn>=12)return Repair::Last;
    if(!u.charge)return Repair::Spent;
    if(unsigned(id)>=m.cuts.size())return Repair::None;
    const auto& hole=m.cuts[id];
    if(hole.closed)return Repair::Closed;
    if(hole.mixed||hole.original.size()!=hole.depth.size())return Repair::Changed;
    if(hole.left<CrestLeft||hole.left+int(hole.depth.size())>CrestRight+1)return Repair::None;
    bool any=false;
    for(int i=0;i<int(hole.depth.size());i++) {
        const int x=hole.left+i;
        const int y=m.crest[x-CrestLeft];
        if(y!=hole.original[i]||m.ground[x]!=hole.depth[i]||m.ground[x]<y)return Repair::Changed;
        if(m.ground[x]==y)continue;
        any=true;
        for(auto& unit:m.units){
            const int half=unit.piece==Piece::Trebuchet?176:unit.piece==Piece::Paladin?108:72;
            if(x>=unit.x-half&&x<unit.x+half)return Repair::Occupied;
        }
        // Only the current suspended silhouette can obstruct a fill.
        // Samples already traversed stay in the past.
        for(auto& stone:m.pending)if(stone.due) {
            const int dx=x-int(stone.top.x);
            if(std::abs(dx)<=10&&int(stone.top.y)+masks::stone[dx+10]>=y&&
                int(stone.top.y)-masks::stone[dx+10]<m.ground[x])return Repair::Stone;
        }
    }
    return any?Repair::Ready:Repair::Closed;
}

std::vector<int> choices(const Match& m,Repair* why){
    std::vector<int> result;
    Repair status=repairStatus(m,-1);
    for(int i=0;i<int(m.cuts.size());++i){
        auto r=repairStatus(m,i);
        if(r==Repair::Ready)result.push_back(i);
        else if(r!=Repair::None)status=status==Repair::None||status==r?r:Repair::Blocked;
    }
    std::sort(result.begin(),result.end(),[&](int a,int b){return m.cuts[a].left<m.cuts[b].left;});
    if(why)*why=result.empty()?status:Repair::Ready;
    return result;
}

Event play(Match& m, Aim aim, Match* beforeFall) {
    if(aim.gap>=0){
        if(aim.move||repairStatus(m,aim.gap)!=Repair::Ready)return {};
        auto& cut=m.cuts[aim.gap];
        for(int i=0;i<int(cut.depth.size());++i)
            m.ground[cut.left+i]=m.crest[cut.left+i-CrestLeft];
        cut.closed=true;
        m.units[m.active].charge=false;
        if(beforeFall)*beforeFall=m;
        endTurn(m);
        Event e;e.kind=Hit::Repaired;
        return e;
    }
    if (m.winner >= 0 || (aim.move && !canMove(m))) return {};
    Unit& u = m.units[m.active];
    const bool moveOnly = aim.move && u.piece == Piece::Napoleon;
    if (!moveOnly && (aim.angle < 0 || aim.angle > 85 || aim.power < 1 ||
        aim.power > 100 || !available(m, aim.shot, aim.move))) return {};

    if (aim.move) {
        u.x = moveTarget(m);
        u.cover = u.moved = true;
        settle(u,m.active,m.ground);
    }
    Event e;
    if (moveOnly) {
        e.kind = Hit::Moved;
    } else {
        e = shoot(m, aim);
        u.aim = aim;
        u.aim.move = false;
        if(aim.shot==Shot::Delayed) u.aim.shot=Shot::Boulder;
        if (aim.shot == Shot::Shell) {
            u.shell = false;
            u.aim.shot = Shot::Ball;
        }
        if (u.piece == Piece::Paladin) {
            u.highReady = aim.shot != Shot::High;
            if (!u.highReady) u.aim.shot = Shot::Low;
        }
    }
    if(beforeFall)*beforeFall=m;
    endTurn(m);
    return e;
}
} // namespace duel

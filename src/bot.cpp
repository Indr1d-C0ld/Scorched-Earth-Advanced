// SPDX-License-Identifier: GPL-3.0-only
#include "bot.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <tuple>

namespace duel {
namespace {

// Stable local variations based only on what the players can observe now.
// No clock, global generator, future wind or opponent's queued commands.
class Dice {
    std::uint32_t value = 2166136261u;
    void mix(int n) { value = (value ^ std::uint32_t(n)) * 16777619u; }
public:
    explicit Dice(const Match& m) {
        mix(m.turn);
        mix(m.active);
        mix(m.wind);
        for (auto& u:m.units) {
            mix(int(u.piece)); mix(u.hp); mix(u.x); mix(u.cover);
        }
        for (int x=0; x<W; x+=24) mix(m.ground[x]/8);
        value |= 1;
    }
    int between(int low, int high) {
        value ^= value << 13;
        value ^= value >> 17;
        value ^= value << 5;
        return low + int(value % std::uint32_t(high-low+1));
    }
};

// A glance at the silhouette, in coarse blocks. A narrow breach may go
// unnoticed and the estimated wind is not exact.
Match survey(const Match& source, Dice& dice) {
    Match seen = source;
    for (int x=0; x<W; ++x) {
        int sample = std::min(W-1,x/16*16 + 8);
        seen.ground[x] = std::clamp((source.ground[sample]+4)/8*8,0,H);
    }
    // Read both public arrows exactly. In two-current play the inaccuracy
    // remains in the observed terrain and the final hand adjustment.
    if (!source.options.twoWinds && source.wind) seen.wind += dice.between(-1,1);
    return seen;
}

double score(const Match& seen, Aim a, bool cautious) {
    Match trial = seen;
    const auto e = play(trial,a);
    const int side = seen.active;
    const auto& other = seen.units[1-side];
    const auto& self = seen.units[side];
    if (e.kind == Hit::Invalid || e.kind == Hit::LeftField || e.target == side) return -100.;
    if (e.kind == Hit::Moved) {
        // Duck behind cover when threatened. Do not spend the last turn
        // repositioning if behind on health.
        if (seen.turn == 12 && self.hp < other.hp) return -50.;
        if (self.hp < other.hp || self.hp <= 2) return cautious ? 99. : 64.;
        return 36.;
    }
    double weight = a.move ? 22. : 0.;
    if (a.move && self.hp <= 2) weight += 10.;
    if (e.kind == Hit::Unit) {
        weight += 62. + 24.*e.damage;
        if (trial.winner == side) weight += 20.;
    } else {
        const auto p = e.path.back();
        int centre = (self.x + other.x)/2;
        double miss = std::abs(p.x - other.x);
        weight += std::max(0.,42.-miss*.20);
        // Favour a visible breach over digging another pit at the target's feet.
        if (std::abs(p.x-centre) < 140 && p.y < self.y-28)
            weight += a.shot == Shot::Shell ? (cautious ? 101. : 51.) : 24.;
    }
    return weight;
}

// Only used when one of the players brought a trebuchet. Compare a
// small number of gestures on the same visible field as a human player.
// No search for single-pixel evasions and no simulation of a future command.
Aim siegeChoice(const Match& m) {
    const int me=m.active,other=me^1;
    const auto& self=m.units[me];
    const auto& rival=m.units[other];
    const bool threatened=m.pending[other].due!=0;
    using Rank=std::tuple<int,int,int,int,int,int>;
    Rank best{-2,0,0,0,0,0};
    Aim choice=self.aim;
    auto compare=[&](Aim a){
        auto result=m;
        const auto event=play(result,a);
        if(event.kind==Hit::Invalid)return;
        const auto& mine=result.units[me];
        const auto& theirs=result.units[other];
        const int victory=result.winner==me?(result.falling.kind==Hit::Invalid?2:1):
                          result.winner==other?-1:0;
        const int cost=int(a.gap>=0)+int(a.move)+int(a.shot==Shot::High||a.shot==Shot::Shell);
        const int opening=event.kind==Hit::Ground?
            -std::abs(int(event.contact.x)-rival.x):event.target==other?0:-W;
        const Rank rank{victory,mine.hp-theirs.hp,mine.hp,int(mine.cover),-cost,opening};
        if(rank>best){best=rank;choice=a;}
    };
    auto test=[&](Shot shot,int angle,int power){
        if(!available(m,shot,false))return;
        compare({angle,power,shot});
        if(self.piece==Piece::Paladin&&available(m,shot,true))compare({angle,power,shot,true});
    };
    auto saved=[&](Shot shot){test(shot,self.aim.angle,self.aim.power);};
    switch(self.piece){
    case Piece::Hwangja:
        if(threatened)for(int id:choices(m)){Aim a=self.aim;a.gap=id;compare(a);}
        saved(Shot::Ball);test(Shot::Ball,65,75);test(Shot::Ball,70,95);test(Shot::Ball,75,100);
        break;
    case Piece::Ballista:
        saved(Shot::Stone);test(Shot::Stone,71,100);test(Shot::Stone,65,95);
        break;
    case Piece::Napoleon:
        for(auto shot:{Shot::Ball,Shot::Shell}){
            saved(shot);test(shot,70,95);test(shot,75,100);
        }
        if(canMove(m)){auto step=self.aim;step.move=true;compare(step);}
        break;
    case Piece::Paladin:
        for(auto shot:{Shot::Low,Shot::High}){
            saved(shot);test(shot,75,97);test(shot,75,87);
        }
        break;
    case Piece::Trebuchet:
        saved(Shot::Boulder);test(Shot::Boulder,67,100);
        test(Shot::Boulder,63,100);test(Shot::Boulder,70,99);test(Shot::Boulder,18,100);
        break;
    }
    if(self.piece==Piece::Trebuchet&&!threatened&&available(m,Shot::Delayed,false)){
        const bool stationary=!m.options.movement||rival.moved||
            rival.piece==Piece::Ballista||rival.piece==Piece::Trebuchet||rival.piece==Piece::Hwangja;
        const int points=rival.hp+int(rival.cover);
        const bool fewer=1+(std::max(0,points-3)+1)/2 < (points+1)/2;
        // A two-point reply must leave time for the stone to arrive.
        if(stationary&&fewer&&self.hp>2&&std::get<0>(best)==0){
            auto immediate=m;
            if(play(immediate,choice).target==other)choice.shot=Shot::Delayed;
        }
    }
    return choice;
}
} // namespace

Aim chooseBot(const Match& match) {
    const Unit& self = match.units[match.active];
    if (match.winner >= 0) return self.aim;
    if(self.piece==Piece::Trebuchet||match.units[match.active^1].piece==Piece::Trebuchet)
        return siegeChoice(match);
    Dice dice(match);
    const Match seen = survey(match,dice);
    Aim choice = self.aim;
    double best = -200.;
    const bool cautious = dice.between(0,3) == 0;
    const auto consider = [&](Aim a) {
        double rating = score(seen,a,cautious) + dice.between(-9,9);
        if (rating > best) {
            best = rating;
            choice = a;
        }
    };
    if (canMove(match) && self.piece == Piece::Napoleon) {
        Aim move = self.aim;
        move.move = true;
        consider(move);
    }

    // Try remembered settings, a few corrections and a handful of different
    // arcs. Firing uses the same publicly available play() as a human turn.
    for (auto shot:{Shot::Stone, Shot::Ball, Shot::Shell, Shot::Low, Shot::High}) {
        if (!available(match,shot,false)) continue;
        const bool mobile = self.piece == Piece::Paladin && available(match,shot,true);
        consider({self.aim.angle,self.aim.power,shot});
        if (mobile) consider({self.aim.angle,self.aim.power,shot,true});
        for (int i=0; i<5; ++i) {
            consider({std::clamp(self.aim.angle+dice.between(-6,6),0,85),
                      std::clamp(self.aim.power+dice.between(-9,9),1,100),
                      shot, mobile && i%2==1});
        }
        for (int i=0; i<12; ++i) {
            int angle = 12 + i*5 + dice.between(-2,2);
            int power = dice.between(51,84);
            consider({angle,power,shot,mobile && i%2==0});
        }
    }

    // Commit once, with a small aiming error. Never inspect the actual
    // result of the final shot and retry it to obtain a better outcome.
    if (!(choice.move && self.piece == Piece::Napoleon)) {
        const int spread = match.turn <= 2 ? 4 : match.turn <= 6 ? 3 : 2;
        choice.angle = std::clamp(choice.angle + dice.between(-spread,spread),0,85);
        int step = 2*spread + 1;
        choice.power = std::clamp(choice.power + dice.between(-step,step),1,100);
    }
    return choice;
}
} // namespace duel
